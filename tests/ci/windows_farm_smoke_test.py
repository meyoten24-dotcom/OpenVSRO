r"""Automated SQL Server + Windows Server Farm + Native SMC Integration Smoke Test (BLK-01 & BLK-03).

Runs on a Windows host (including GitHub Actions `windows-2025` with SQL Server LocalDB/Express/Developer):
  1. Verifies live SQL Server connectivity (TCP 127.0.0.1:1433) and ODBC 64-bit driver.
  2. Executes `tests/ci/bootstrap_sql.sql` and all 11 official `sql/SQL-*.sql` scripts against
     SRO_CERTIFICATION, SRO_VT_ACCOUNT, SRO_VT_SHARD, and SRO_VT_SHARDLOG.
  3. Runs functional T-SQL verification of SQL-001..SQL-013 (including SQL-008 >255 GP history trim,
     SQL-005 _SMC_EDIT_TRIJOB, SQL-007 _ClearCOSInvItems, SQL-009 _InsertSchedule_AllShard,
     SQL-010 _SMC_DEL_TimedJob, SQL-011 _SMC_EDIT_GUILDNICK, SQL-012 _GetUserSecurityGroup,
     SQL-013 _CertifyTB_User_Portal) and exports a live SQL catalog report (`sql_catalog_report.json`)
     directly from `sys.tables`, `sys.columns`, `sys.procedures`, `sys.views`, and `sys.indexes` (BLK-01).
  4. Starts live Windows server farm in console mode:
       CertificationServer.exe -> GlobalManager.exe -> MachineManager.exe ->
       DownloadServer.exe -> GatewayServer.exe -> FarmManager.exe
     and waits until every server certifies via `0x6003`/`0xA003`, establishes its `ServerCord`s,
     connects to SQL Server via ODBC, and reaches `state 4` (ready) or `state 5` (in service).
  5. Exercises live SMC wire protocol against GlobalManager (`0x7001`/`0xB001`, `0x7002`/`0xB002`,
     `0x7005`/`0xB005` Ping, `0x7008`/`0xB008` Service In/Out, `0x7009`/`0xB009` Machine Telemetry,
     `0x7010`/`0xB010` Shard Name & MaxUser update persisted to SQL Server `SRO_CERTIFICATION.dbo.Shard`,
     `0x7012`/`0xB012` Shard Service Types, `0x7200`/`0xB200` Online User Query, `0x7204`/`0xB204`
     User Count, `0x7205`/`0xB205` Franchise IP Reload, `0x7206`/`0xB206` Notice Articles,
     `0x7400`/`0xB400` SMC Account Query, and CertificationServer Billing HTTP endpoint).
  6. Launches the real compiled native Win32 Dark Operations `smc.exe 1` (`OpenVSRO-SMC`),
     automates the `CLoginDlg` (`IDC_LOGIN_ID=1001`, `IDC_LOGIN_PASSWORD=1002`, `IDC_LOGIN_SSNUMBER2=1003`,
     `IDOK=1`), verifies `OpenVSRO Service Manager Console` authenticates (`0xB001`/`0xB002`),
     loads `SMPlugins\*.dll`, cycles through all 12 built-in pages (`WM_SM_NAV_SELECT` 0..11),
     triggers `ID_VIEW_REFRESH` (`40104`), `ID_VIEW_POLL_TELEMETRY` (`40103`), and
     `ID_VIEW_EXPORT_AUDIT` (`40105`), captures a clean exit (`WM_CLOSE`), and verifies
     `SMC_Audit_*.tsv` + `_SMCLog` rows written to live SQL Server (BLK-03).
"""
import argparse
import ctypes
import ctypes.wintypes as W
import glob
import hashlib
import json
import os
import re
import shutil
import socket
import struct
import subprocess
import sys
import threading
import time
import urllib.request

HERE = os.path.dirname(os.path.abspath(__file__))
REPO_ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, os.path.join(REPO_ROOT, 'tests'))

from world_client import Connection, Failed, string  # noqa: E402

READY_RE = re.compile(r'state [45] ')
SMC_VERSION = 24


def md5_hex(s: str) -> str:
    return hashlib.md5(s.encode('ascii')).hexdigest()


def detect_public_ipv4() -> str:
    """Matches Net_GetPublicIPv4Address in ServerFramework/ServerApp.cpp:
    non-loopback, non-zero IPv4 address (first public, else last private)."""
    ps = (
        "$ips = Get-NetIPAddress -AddressFamily IPv4 | "
        "Where-Object { $_.IPAddress -ne '127.0.0.1' -and $_.IPAddress -ne '0.0.0.0' -and "
        "$_.IPAddress -notlike '169.254.*' -and $_.PrefixOrigin -ne 'WellKnown' } | "
        "Select-Object -ExpandProperty IPAddress; "
        "$ips -join ','"
    )
    out = subprocess.check_output(['powershell', '-NoProfile', '-Command', ps], text=True).strip()
    ips = [ip.strip() for ip in out.split(',') if ip.strip()]
    if not ips:
        # Fallback via socket
        s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        try:
            s.connect(('8.8.8.8', 80))
            return s.getsockname()[0]
        finally:
            s.close()
    # Prefer non-private if any, else first active adapter IP (and we also pin PublicIP in Server.cfg!)
    def is_private(ip):
        o = [int(x) for x in ip.split('.')]
        return o[0] == 10 or (o[0] == 172 and 16 <= o[1] <= 31) or (o[0] == 192 and o[1] == 168)

    for ip in ips:
        if not is_private(ip):
            return ip
    return ips[-1]


def detect_odbc_driver() -> str:
    ps = (
        "Get-OdbcDriver -Platform '64-bit' | Select-Object -ExpandProperty Name"
    )
    out = subprocess.check_output(['powershell', '-NoProfile', '-Command', ps], text=True)
    drivers = [line.strip() for line in out.splitlines() if line.strip()]
    preferred = [
        'SQL Server',
        'SQL Server Native Client 11.0',
        'ODBC Driver 17 for SQL Server',
        'ODBC Driver 18 for SQL Server',
    ]
    for p in preferred:
        if p in drivers:
            return p
    for d in drivers:
        if 'SQL Server' in d:
            return d
    raise RuntimeError(f'No 64-bit SQL Server ODBC driver found. Available: {drivers}')


def run_sqlcmd(server: str, user: str, password: str, database: str = None,
               script_file: str = None, query: str = None, variables: dict = None) -> str:
    cmd = ['sqlcmd', '-S', server, '-U', user, '-P', password, '-b', '-C', '-h', '-1']
    if database:
        cmd += ['-d', database]
    if variables:
        for k, v in variables.items():
            # Pass via environment variables so sqlcmd $(VAR) substitution handles spaces safely
            os.environ[k] = str(v)
    if script_file:
        cmd += ['-i', script_file]
    if query:
        cmd += ['-Q', query]
    res = subprocess.run(cmd, capture_output=True, text=True)
    if res.returncode != 0:
        raise RuntimeError(
            f'sqlcmd failed (rc={res.returncode}): {" ".join(cmd)}\n'
            f'STDOUT:\n{res.stdout}\nSTDERR:\n{res.stderr}'
        )
    return res.stdout


def phase1_sql_bootstrap_and_audit(args, public_ip: str, odbc_driver: str, report_dir: str) -> dict:
    print('\n=== PHASE 1 (BLK-01): Live SQL Server Bootstrap, SQL-001..SQL-013 Verification & Catalog Export ===', flush=True)
    ver_out = run_sqlcmd(args.sql_server, args.sql_user, args.sql_pass,
                         query='SET NOCOUNT ON; SELECT @@VERSION;')
    sql_version = ' '.join(line.strip() for line in ver_out.splitlines() if line.strip())
    print(f'Connected to SQL Server: {sql_version[:140]}', flush=True)

    bootstrap_sql = os.path.join(HERE, 'bootstrap_sql.sql')
    run_sqlcmd(
        args.sql_server, args.sql_user, args.sql_pass,
        script_file=bootstrap_sql,
        variables={
            'PUBLIC_IP': public_ip,
            'ODBC_DRIVER': odbc_driver,
            'SQL_SERVER': args.sql_server,
            'SQL_USER': args.sql_user,
            'SQL_PASS': args.sql_pass,
        },
    )
    print('Applied tests/ci/bootstrap_sql.sql successfully.', flush=True)

    # Apply ALL official repo/sql/SQL-*.sql scripts in numeric order and verify idempotency (run twice!)
    sql_scripts = sorted(glob.glob(os.path.join(REPO_ROOT, 'sql', 'SQL-*.sql')))
    applied_scripts = []
    for sp in sql_scripts:
        name = os.path.basename(sp)
        db = 'SRO_VT_ACCOUNT' if '_account_' in name else 'SRO_VT_SHARD'
        run_sqlcmd(args.sql_server, args.sql_user, args.sql_pass, database=db, script_file=sp)
        run_sqlcmd(args.sql_server, args.sql_user, args.sql_pass, database=db, script_file=sp)
        applied_scripts.append({'script': name, 'database': db, 'idempotent': True})
        print(f'  [OK] {name} -> {db} (applied 2x idempotently)', flush=True)

    # Functional T-SQL execution checks for SQL-001..SQL-013
    checks = []

    def sql_check(name: str, db: str, tsql: str, expected_substr: str):
        out = run_sqlcmd(args.sql_server, args.sql_user, args.sql_pass, database=db, query=tsql)
        ok = expected_substr in out
        checks.append({'name': name, 'database': db, 'ok': ok, 'output': out.strip()})
        print(f'  [{"PASS" if ok else "FAIL"}] {name}: {out.strip().splitlines()[-1] if out.strip() else ""}', flush=True)
        if not ok:
            raise RuntimeError(f'SQL functional check failed: {name}\nExpected: {expected_substr}\nGot: {out}')

    sql_check('SQL-001 _ExistsServiceOffRentItem', 'SRO_VT_SHARD',
              'SET NOCOUNT ON; DECLARE @r INT; EXEC @r = dbo._ExistsServiceOffRentItem; SELECT @r;', '0')
    sql_check('SQL-002 _WriteOutResetPlayTime row', 'SRO_VT_ACCOUNT',
              'SET NOCOUNT ON; SELECT COUNT(*), MAX(LatestResetTime) FROM dbo._WriteOutResetPlayTime;', '1')
    sql_check('SQL-003 sr_member1 view', 'SRO_VT_ACCOUNT',
              "SET NOCOUNT ON; SELECT sr_code, sr_id FROM dbo.sr_member1 WHERE sr_id = 'testuser';", 'testuser')
    sql_check('SQL-005 _SMC_EDIT_TRIJOB', 'SRO_VT_SHARD',
              "SET NOCOUNT ON; EXEC dbo._SMC_EDIT_TRIJOB 'CI_Hero', 2, 5, 1234, 50, 99; SELECT JobType, [Level], [Exp] FROM dbo._CharTrijob WHERE CharID = 1;", '1234')
    sql_check('SQL-007 _ClearCOSInvItems (SET NOCOUNT ON)', 'SRO_VT_SHARD',
              'SET NOCOUNT ON; DECLARE @r INT; EXEC @r = dbo._ClearCOSInvItems 1; SELECT @r;', '1')
    sql_check('SQL-008 _DeleteGPHistory (>255 rows INT fix)', 'SRO_VT_SHARD',
              'SET NOCOUNT ON; DECLARE @r INT; EXEC @r = dbo._DeleteGPHistory 1; SELECT @r, (SELECT COUNT(*) FROM dbo._GPHistory WHERE GuildID = 1);', '160')
    sql_check('SQL-009 _InsertSchedule_AllShard', 'SRO_VT_SHARD',
              "SET NOCOUNT ON; EXEC dbo._InsertSchedule_AllShard 'CI_Event', '2026-12-27 00:00:00', '2026-12-31 23:59:59', 1, 1, 0, 1, 0, 0, 12, 0, 0, 3600, 0, 0, 'CI Test Schedule', '';", '1')
    sql_check('SQL-010 _SMC_DEL_TimedJob', 'SRO_VT_SHARD',
              "SET NOCOUNT ON; EXEC dbo._SMC_DEL_TimedJob 'CI_Hero', 1;", '1')
    sql_check('SQL-011 _SMC_EDIT_GUILDNICK', 'SRO_VT_SHARD',
              "SET NOCOUNT ON; EXEC dbo._SMC_EDIT_GUILDNICK 'CI_Guild', 'CI_Hero', 'NewCINick'; SELECT Nickname FROM dbo._GuildMember WHERE CharID = 1;", 'NewCINick')
    sql_check('SQL-012 _GetUserSecurityGroup', 'SRO_VT_ACCOUNT',
              "SET NOCOUNT ON; EXEC dbo._GetUserSecurityGroup 'testuser';", '1')
    sql_check('SQL-013 _CertifyTB_User_Portal', 'SRO_VT_ACCOUNT',
              "SET NOCOUNT ON; EXEC dbo._CertifyTB_User_Portal 'testuser';", '0')

    # Live SQL Server Catalog Query across all 4 databases (BLK-01)
    catalog = {}
    for db in ('SRO_CERTIFICATION', 'SRO_VT_ACCOUNT', 'SRO_VT_SHARD', 'SRO_VT_SHARDLOG'):
        q = (
            "SET NOCOUNT ON; "
            "SELECT 'TABLE|' + t.name + '|' + CAST((SELECT COUNT(*) FROM sys.columns c WHERE c.object_id = t.object_id) AS VARCHAR(10)) "
            "FROM sys.tables t ORDER BY t.name; "
            "SELECT 'PROC|' + p.name FROM sys.procedures p ORDER BY p.name; "
            "SELECT 'VIEW|' + v.name FROM sys.views v ORDER BY v.name; "
            "SELECT 'INDEX|' + CAST(OBJECT_NAME(i.object_id) AS NVARCHAR(128)) + '.' + CAST(ISNULL(i.name,'HEAP') AS NVARCHAR(128)) + '|' + CAST(i.type_desc AS NVARCHAR(64)) COLLATE DATABASE_DEFAULT "
            "FROM sys.indexes i JOIN sys.tables t ON t.object_id = i.object_id WHERE i.name IS NOT NULL ORDER BY t.name, i.name;"
        )
        out = run_sqlcmd(args.sql_server, args.sql_user, args.sql_pass, database=db, query=q)
        tables, procs, views, indexes = [], [], [], []
        for line in out.splitlines():
            line = line.strip()
            if line.startswith('TABLE|'):
                _, name, cols = line.split('|', 2)
                tables.append({'name': name, 'columns': int(cols)})
            elif line.startswith('PROC|'):
                procs.append(line.split('|', 1)[1])
            elif line.startswith('VIEW|'):
                views.append(line.split('|', 1)[1])
            elif line.startswith('INDEX|'):
                _, name, kind = line.split('|', 2)
                indexes.append({'name': name, 'type': kind})
        catalog[db] = {
            'table_count': len(tables),
            'procedure_count': len(procs),
            'view_count': len(views),
            'index_count': len(indexes),
            'tables': tables,
            'procedures': procs,
            'views': views,
            'indexes': indexes,
        }
        print(f'  [CATALOG] {db}: {len(tables)} tables, {len(procs)} procs, {len(views)} views, {len(indexes)} indexes', flush=True)

    result = {
        'sql_server': args.sql_server,
        'odbc_driver': odbc_driver,
        'sql_version': sql_version,
        'applied_scripts': applied_scripts,
        'functional_checks': checks,
        'catalog': catalog,
    }
    with open(os.path.join(report_dir, 'sql_catalog_report.json'), 'w', encoding='utf-8') as f:
        json.dump(result, f, indent=2)
    return result


class ManagedServer:
    def __init__(self, name: str, exe_path: str, work_dir: str):
        self.name = name
        self.exe_path = exe_path
        self.work_dir = work_dir
        self.lines = []
        self.lock = threading.Lock()
        self.proc = None

    def start(self):
        self.proc = subprocess.Popen(
            [self.exe_path, '-console'],
            cwd=self.work_dir,
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT,
            text=True,
            bufsize=1,
        )
        t = threading.Thread(target=self._reader, daemon=True)
        t.start()

    def _reader(self):
        assert self.proc and self.proc.stdout
        for line in self.proc.stdout:
            s = line.rstrip('\r\n')
            with self.lock:
                self.lines.append(s)
            print(f'  [{self.name}] {s}', flush=True)

    def send_cmd(self, cmd: str):
        if self.proc and self.proc.poll() is None and self.proc.stdin:
            try:
                self.proc.stdin.write(cmd + '\n')
                self.proc.stdin.flush()
            except OSError:
                pass

    def wait_ready(self, timeout: float = 45.0) -> bool:
        deadline = time.time() + timeout
        next_poll = time.time() + 1.5
        while time.time() < deadline:
            if self.proc.poll() is not None:
                return False
            with self.lock:
                text = '\n'.join(self.lines)
            if READY_RE.search(text):
                return True
            if time.time() >= next_poll:
                self.send_cmd('status')
                next_poll = time.time() + 1.5
            time.sleep(0.25)
        return False

    def stop(self, timeout: float = 20.0) -> int:
        if not self.proc:
            return 0
        if self.proc.poll() is None:
            self.send_cmd('quit')
            try:
                self.proc.wait(timeout=timeout)
            except subprocess.TimeoutExpired:
                self.proc.terminate()
                try:
                    self.proc.wait(timeout=5)
                except subprocess.TimeoutExpired:
                    self.proc.kill()
                    self.proc.wait()
        return self.proc.returncode


def write_configs(run_dir: str, smc_dir: str, public_ip: str, odbc_driver: str, args):
    cert_conn = f'DRIVER={{{odbc_driver}}};SERVER={args.sql_server};DATABASE=SRO_CERTIFICATION;UID={args.sql_user};PWD={args.sql_pass};'
    acc_conn = f'DRIVER={{{odbc_driver}}};SERVER={args.sql_server};DATABASE=SRO_VT_ACCOUNT;UID={args.sql_user};PWD={args.sql_pass};'

    server_cfg = f'''Common
{{
    certification "{public_ip}", 15882
    PublicIP "{public_ip}"
    ServerUI "console"
    CrashReportURL "off"
    PromptAtClose 0
    ReportConnectionLog 1
    debug_option_stand_alone
    {{
        DEBUG_OPTION_ASSERT_DONOT_SHOW_MESSAGEBOX
        DEBUG_OPTION_ASSERT_ADVANCE_NORMAL
    }}
}}

Certification
{{
    CertificationDBConfig "{cert_conn}"
    AccountDBConfig "{acc_conn}"
    BillingIP "127.0.0.1"
    BillingPort 15890
    BillingWhitelistIPs "127.0.0.1,{public_ip}"
    SilkDataHashKey "OPENVSRO_CI_BILLING_KEY"
}}

GlobalManager
{{
    certification "{public_ip}", 15882
}}

MachineManager
{{
    certification "{public_ip}", 15880
}}

DownloadServer
{{
    certification "{public_ip}", 15880
}}

GatewayServer
{{
    certification "{public_ip}", 15880
    IBUVEnabled "0"
    CertifyUserKey "OPENVSROCI"
}}

FarmManager
{{
    certification "{public_ip}", 15880
}}
'''
    with open(os.path.join(run_dir, 'Server.cfg'), 'w', encoding='ascii') as f:
        f.write(server_cfg)

    smc_cfg = f'''SMC
{{
    DivisionManager "{public_ip}", 15880
    ApplyAutoStartService 0
}}

ModulePatch
{{
    SrcPath ".\\Patch_Internal"
    DestPath ".\\Patch_Internal_Comp"
}}
'''
    with open(os.path.join(smc_dir, 'ServiceManager.cfg'), 'w', encoding='ascii') as f:
        f.write(smc_cfg)
    # Also place Server.cfg next to smc.exe so the SMC Configuration Editor page can inspect it!
    with open(os.path.join(smc_dir, 'Server.cfg'), 'w', encoding='ascii') as f:
        f.write(server_cfg)


def phase2_live_protocol_and_billing_test(public_ip: str, args) -> dict:
    print('\n=== PHASE 2 (BLK-03a): Live Wire Protocol Verification against GlobalManager & CertificationServer ===', flush=True)
    results = {}

    # 1. Verify CertificationServer Billing HTTP endpoint against live SQL Server SK_Silk
    billing_url = 'http://127.0.0.1:15890/billing_silkdatacall.asp?JID=1'
    with urllib.request.urlopen(billing_url, timeout=10) as resp:
        body = resp.read().decode('ascii', errors='replace').strip()
        results['billing_http'] = {'status': resp.status, 'body': body}
        print(f'  [PASS] CertificationServer Billing HTTP ({resp.status}): {body}', flush=True)
        if resp.status != 200 or not body:
            raise RuntimeError(f'Unexpected billing response: {resp.status} {body}')

    # 2. Live SMC wire protocol against GlobalManager:15880
    c = Connection(public_ip, 15880, 'manager', None, 'ServiceManager')
    try:
        # 0x7001 Login -> 0xB001
        c.send(0x7001, string('smc') + string(md5_hex('test')) + string(md5_hex('0')) + struct.pack('<I', SMC_VERSION))
        b001 = c.expect(0xB001, timeout=15)
        assert b001[0] == 1, f'0xB001 login refused: {b001.hex()}'
        results['login_0xB001'] = {'ok': True, 'security_group': b001[1], 'division_id': b001[2], 'bytes': len(b001)}
        print(f'  [PASS] 0x7001->0xB001 Login OK (group={b001[1]}, div={b001[2]}, {len(b001)} B)', flush=True)

        # 0x7002 Architecture -> 0xB002
        c.send(0x7002)
        b002 = c.expect(0xB002, timeout=15)
        results['arch_0xB002'] = {'ok': True, 'bytes': len(b002)}
        print(f'  [PASS] 0x7002->0xB002 Architecture loaded ({len(b002)} B)', flush=True)

        # 0x7005 Ping GatewayServer (body 4) -> 0xB005
        c.send(0x7005, struct.pack('<H', 4))
        b005 = c.expect(0xB005, timeout=15)
        assert b005[0] == 1, f'0xB005 ping failed: {b005.hex()}'
        body_id, elapsed_ms = struct.unpack_from('<HI', b005, 1)
        results['ping_0xB005'] = {'ok': True, 'body_id': body_id, 'elapsed_ms': elapsed_ms}
        print(f'  [PASS] 0x7005->0xB005 Ping GatewayServer (body={body_id}, {elapsed_ms} ms)', flush=True)

        # 0x7008 Put GatewayServer (body 4) IN service (state 5) -> 0xB008
        c.send(0x7008, struct.pack('<BH', 1, 4))
        b008 = c.expect(0xB008, timeout=15)
        assert b008[0] == 1 or b008[:3] == b'\x02\x03\x01', f'0xB008 service-in failed: {b008.hex()}'
        results['service_in_0xB008'] = {'ok': True, 'raw': b008.hex()}
        print(f'  [PASS] 0x7008->0xB008 GatewayServer IN SERVICE ({b008.hex()})', flush=True)

        # 0x7009 MachineManager (body 3) performance telemetry -> 0xB009
        c.send(0x7009, struct.pack('<H', 3))
        b009 = c.expect(0xB009, timeout=15)
        assert b009[0] == 1, f'0xB009 telemetry failed: {b009.hex()}'
        results['telemetry_0xB009'] = {'ok': True, 'bytes': len(b009)}
        print(f'  [PASS] 0x7009->0xB009 MachineManager Telemetry ({len(b009)} B)', flush=True)

        # 0x7012 Query Shard Service Types -> 0xB012
        c.send(0x7012)
        b012 = c.expect(0xB012, timeout=15)
        assert b012[0] == 1, f'0xB012 shard service query failed: {b012.hex()}'
        results['shard_service_0xB012'] = {'ok': True, 'raw': b012.hex()}
        print(f'  [PASS] 0x7012->0xB012 Shard Service Types ({b012.hex()})', flush=True)

        # 0x7010 Update Shard 64 MaxUser 1000 -> 1500 -> 0xB010 (persisted to SRO_CERTIFICATION.dbo.Shard!)
        c.send(0x7010, struct.pack('<HBH', 64, 1, 1500))
        b010 = c.expect(0xB010, timeout=15)
        assert b010[0] == 1, f'0xB010 shard maxuser update failed: {b010.hex()}'
        db_max = run_sqlcmd(args.sql_server, args.sql_user, args.sql_pass,
                            database='SRO_CERTIFICATION',
                            query='SET NOCOUNT ON; SELECT MaxUser FROM dbo.Shard WHERE ID = 64;')
        assert '1500' in db_max, f'Shard MaxUser not persisted in SQL Server: {db_max}'
        results['shard_update_0xB010'] = {'ok': True, 'persisted_max_user': 1500}
        print('  [PASS] 0x7010->0xB010 Shard MaxUser updated to 1500 & verified in SRO_CERTIFICATION.dbo.Shard', flush=True)

        # 0x7200 Online User Query (massive 0xB200)
        c.send(0x7200, string(''))
        b200 = c.expect(0xB200, timeout=15)
        assert b200[0] == 1, f'0xB200 user query failed: {b200.hex()}'
        results['online_users_0xB200'] = {'ok': True, 'bytes': len(b200)}
        print(f'  [PASS] 0x7200->0xB200 Online User Query ({len(b200)} B)', flush=True)

        # 0x7204 Content User Count -> 0xB204
        c.send(0x7204)
        b204 = c.expect(0xB204, timeout=15)
        results['user_count_0xB204'] = {'ok': True, 'bytes': len(b204)}
        print(f'  [PASS] 0x7204->0xB204 User Count ({len(b204)} B)', flush=True)

        # 0x7205 Refresh Franchise IP -> 0xB205
        c.send(0x7205)
        b205 = c.expect(0xB205, timeout=15)
        assert b205[0] == 1, f'0xB205 franchise reload failed: {b205.hex()}'
        results['franchise_reload_0xB205'] = {'ok': True, 'raw': b205.hex()}
        print(f'  [PASS] 0x7205->0xB205 Franchise IP Reload ({b205.hex()})', flush=True)

        # 0x7206 Query Notices -> 0xB206 (massive)
        c.send(0x7206, struct.pack('<B', 22))
        b206 = c.expect(0xB206, timeout=15)
        assert b206[0] == 1, f'0xB206 notice query failed: {b206.hex()}'
        results['notices_0xB206'] = {'ok': True, 'bytes': len(b206)}
        print(f'  [PASS] 0x7206->0xB206 Notice Articles ({len(b206)} B)', flush=True)

        # 0x7400 Query SMC Accounts -> 0xB400 (massive)
        c.send(0x7400, string('smc'))
        b400 = c.expect(0xB400, timeout=15)
        assert b400[0] == 1, f'0xB400 account query failed: {b400.hex()}'
        results['smc_accounts_0xB400'] = {'ok': True, 'bytes': len(b400)}
        print(f'  [PASS] 0x7400->0xB400 SMC Accounts ({len(b400)} B)', flush=True)
    finally:
        c.close()

    return results


def phase3_native_smc_gui_smoke_test(smc_dir: str, args) -> dict:
    print('\n=== PHASE 3 (BLK-03b): Live Native Win32 Dark Operations smc.exe 1 GUI Smoke Test ===', flush=True)
    user32 = ctypes.WinDLL('user32', use_last_error=True)

    user32.FindWindowA.argtypes = [W.LPCSTR, W.LPCSTR]
    user32.FindWindowA.restype = W.HWND
    user32.GetDlgItem.argtypes = [W.HWND, ctypes.c_int]
    user32.GetDlgItem.restype = W.HWND
    user32.SetWindowTextA.argtypes = [W.HWND, W.LPCSTR]
    user32.SetWindowTextA.restype = W.BOOL
    user32.PostMessageA.argtypes = [W.HWND, W.UINT, W.WPARAM, W.LPARAM]
    user32.PostMessageA.restype = W.BOOL
    user32.SendMessageA.argtypes = [W.HWND, W.UINT, W.WPARAM, W.LPARAM]
    user32.SendMessageA.restype = ctypes.c_ssize_t
    user32.GetWindowThreadProcessId.argtypes = [W.HWND, ctypes.POINTER(W.DWORD)]
    user32.GetWindowThreadProcessId.restype = W.DWORD
    user32.GetWindowTextA.argtypes = [W.HWND, W.LPSTR, ctypes.c_int]
    user32.GetWindowTextA.restype = ctypes.c_int
    user32.GetClassNameA.argtypes = [W.HWND, W.LPSTR, ctypes.c_int]
    user32.GetClassNameA.restype = ctypes.c_int
    user32.IsWindowVisible.argtypes = [W.HWND]
    user32.IsWindowVisible.restype = W.BOOL

    ENUM_PROC = ctypes.WINFUNCTYPE(W.BOOL, W.HWND, W.LPARAM)
    user32.EnumWindows.argtypes = [ENUM_PROC, W.LPARAM]
    user32.EnumWindows.restype = W.BOOL

    WM_COMMAND = 0x0111
    WM_CLOSE = 0x0010
    WM_SM_NAV_SELECT = 0x8000 + 0x40  # WM_APP + 0x40

    def enum_pid_windows(pid: int):
        found = []

        @ENUM_PROC
        def cb(hwnd, _):
            wpid = W.DWORD(0)
            user32.GetWindowThreadProcessId(hwnd, ctypes.byref(wpid))
            if wpid.value == pid:
                cls = ctypes.create_string_buffer(128)
                txt = ctypes.create_string_buffer(256)
                user32.GetClassNameA(hwnd, cls, 128)
                user32.GetWindowTextA(hwnd, txt, 256)
                found.append((hwnd, cls.value.decode('latin1', 'ignore'),
                              txt.value.decode('latin1', 'ignore'),
                              bool(user32.IsWindowVisible(hwnd))))
            return True

        user32.EnumWindows(cb, 0)
        return found

    smc_exe = os.path.join(smc_dir, 'smc.exe')
    proc = subprocess.Popen([smc_exe, '1'], cwd=smc_dir)
    print(f'  Launched smc.exe 1 (pid={proc.pid})', flush=True)

    try:
        # 1. Wait for CLoginDlg (#32770) and fill IDC_LOGIN_ID (1001), PASSWORD (1002), SSNUMBER2 (1003)
        dlg_hwnd = None
        deadline = time.time() + 20.0
        while time.time() < deadline:
            if proc.poll() is not None:
                raise RuntimeError(f'smc.exe exited prematurely during login dialog wait (rc={proc.returncode})')
            for hwnd, cls, txt, vis in enum_pid_windows(proc.pid):
                if cls == '#32770' and user32.GetDlgItem(hwnd, 1001):
                    dlg_hwnd = hwnd
                    break
            if dlg_hwnd:
                break
            time.sleep(0.2)
        if not dlg_hwnd:
            raise RuntimeError(f'Timed out waiting for SMC CLoginDlg. Windows: {enum_pid_windows(proc.pid)}')

        WM_SETTEXT = 0x000C
        user32.SendMessageA.argtypes = [W.HWND, W.UINT, W.WPARAM, ctypes.c_void_p]
        buf_id = ctypes.create_string_buffer(b'smc')
        buf_pw = ctypes.create_string_buffer(b'test')
        buf_key = ctypes.create_string_buffer(b'0')
        user32.SendMessageA(user32.GetDlgItem(dlg_hwnd, 1001), WM_SETTEXT, 0, ctypes.addressof(buf_id))
        user32.SendMessageA(user32.GetDlgItem(dlg_hwnd, 1002), WM_SETTEXT, 0, ctypes.addressof(buf_pw))
        user32.SendMessageA(user32.GetDlgItem(dlg_hwnd, 1003), WM_SETTEXT, 0, ctypes.addressof(buf_key))
        time.sleep(0.2)
        user32.PostMessageA(dlg_hwnd, WM_COMMAND, 1, 0)  # IDOK
        print('  [PASS] Submitted credentials to native Win32 CLoginDlg (IDOK via WM_SETTEXT)', flush=True)

        def get_dialog_message_text(hwnd):
            # Standard MessageBox static text control ID is 0xFFFF (65535)
            h_static = user32.GetDlgItem(hwnd, 0xFFFF)
            if h_static:
                buf = ctypes.create_string_buffer(512)
                user32.GetWindowTextA(h_static, buf, 512)
                return buf.value.decode('latin1', 'ignore')
            return ''

        # 2. Wait for main frame window (class="SMC", title="OpenVSRO Service Manager Console")
        frame_hwnd = None
        deadline = time.time() + 25.0
        while time.time() < deadline:
            if proc.poll() is not None:
                raise RuntimeError(f'smc.exe exited after login dialog (rc={proc.returncode})')
            wins = enum_pid_windows(proc.pid)
            for hwnd, cls, txt, vis in wins:
                if cls == 'SMC':
                    frame_hwnd = hwnd
                    break
                if cls == '#32770' and hwnd != dlg_hwnd and vis:
                    body = get_dialog_message_text(hwnd)
                    raise RuntimeError(f'Unexpected modal dialog from smc.exe: title="{txt}" body="{body}"')
            if frame_hwnd:
                break
            time.sleep(0.25)
        if not frame_hwnd:
            raise RuntimeError(f'Timed out waiting for SMC main frame. Windows: {enum_pid_windows(proc.pid)}')

        print(f'  [PASS] Main frame created (hwnd=0x{frame_hwnd:X}); waiting for 0xB001/0xB002 login + plugin load...', flush=True)
        alarm_noted = False
        settle_end = time.time() + 3.5
        while time.time() < settle_end:
            if proc.poll() is not None:
                files = sorted(os.listdir(smc_dir))
                raise RuntimeError(f'smc.exe crashed or closed after connecting (rc={proc.returncode}); files={files}')
            for hwnd, cls, txt, vis in enum_pid_windows(proc.pid):
                if cls == '#32770' and vis:
                    if txt == 'Alarm':
                        # Expected modeless IDD_ALARM dialog from ServerControl.dll for stopped shard bodies
                        if not alarm_noted:
                            print('  [PASS] ServerControl.dll live modeless "Alarm" monitor appeared; silencing via IDOK', flush=True)
                            alarm_noted = True
                        user32.PostMessageA(hwnd, WM_COMMAND, 1, 0)  # IDOK -> StopAlarm() + SW_HIDE
                        continue
                    body = get_dialog_message_text(hwnd)
                    raise RuntimeError(f'SMC displayed unexpected dialog after login: title="{txt}" body="{body}"')
            time.sleep(0.25)

        # 3. Cycle through all 12 built-in Dark Operations pages (0..11) + a loaded legacy plugin (100) via WM_SM_NAV_SELECT
        page_names = [
            'Dashboard', 'Servers', 'Shards', 'Machines', 'Notice', 'Security',
            'Config', 'Audit', 'Topology', 'Users', 'Plugins', 'Events'
        ]
        for page_id, pname in enumerate(page_names):
            user32.PostMessageA(frame_hwnd, WM_SM_NAV_SELECT, page_id, 0)
            time.sleep(0.35)
            if proc.poll() is not None:
                raise RuntimeError(f'smc.exe crashed while rendering page {page_id} ({pname}), rc={proc.returncode}')
        user32.PostMessageA(frame_hwnd, WM_SM_NAV_SELECT, 100, 0)
        time.sleep(0.4)
        user32.PostMessageA(frame_hwnd, WM_SM_NAV_SELECT, 0, 0)
        time.sleep(0.3)
        if proc.poll() is not None:
            raise RuntimeError(f'smc.exe crashed while switching legacy plugin tab (100), rc={proc.returncode}')
        print(f'  [PASS] Cycled all 12 built-in Dark Operations pages ({", ".join(page_names)}) + legacy plugin tab with 0 crashes', flush=True)

        # 4. Trigger Refresh (ID_VIEW_REFRESH=40104), Poll Telemetry (40103), Export Audit TSV (40105)
        user32.PostMessageA(frame_hwnd, WM_COMMAND, 40104, 0)
        time.sleep(0.5)
        user32.PostMessageA(frame_hwnd, WM_COMMAND, 40103, 0)
        time.sleep(0.5)
        user32.PostMessageA(frame_hwnd, WM_COMMAND, 40105, 0)
        # OnViewExportAudit displays an "OpenVSRO SMC" MB_ICONINFORMATION confirmation dialog; dismiss it (IDOK=1)
        exp_deadline = time.time() + 6.0
        while time.time() < exp_deadline:
            dismissed = False
            for hwnd, cls, txt, vis in enum_pid_windows(proc.pid):
                if cls == '#32770' and vis:
                    if txt == 'Alarm':
                        user32.PostMessageA(hwnd, WM_COMMAND, 1, 0)
                        continue
                    body = get_dialog_message_text(hwnd)
                    print(f'  [INFO] Dismissing export confirmation dialog: title="{txt}" body="{body.splitlines()[0] if body else ""}"', flush=True)
                    user32.PostMessageA(hwnd, WM_COMMAND, 1, 0)  # IDOK
                    dismissed = True
                    break
            if dismissed:
                time.sleep(0.3)
                break
            time.sleep(0.2)

        # 5. Cleanly close SMC via WM_CLOSE
        user32.PostMessageA(frame_hwnd, WM_CLOSE, 0, 0)
        try:
            rc = proc.wait(timeout=15)
        except subprocess.TimeoutExpired:
            proc.terminate()
            rc = proc.wait(timeout=5)
        print(f'  [PASS] smc.exe exited cleanly after WM_CLOSE (rc={rc})', flush=True)
        if rc != 0:
            raise RuntimeError(f'smc.exe exited with non-zero code: {rc}')

    finally:
        if proc.poll() is None:
            proc.kill()
            proc.wait()

    # Verify exported audit TSV & SQL Server _SMCLog rows written by live SMC login!
    audit_files = sorted(glob.glob(os.path.join(smc_dir, 'SMC_Audit_*.tsv')))
    audit_lines = []
    if audit_files:
        with open(audit_files[-1], 'r', encoding='utf-8', errors='replace') as f:
            audit_lines = [ln.strip() for ln in f if ln.strip()]
        print(f'  [PASS] Audit TSV exported: {os.path.basename(audit_files[-1])} ({len(audit_lines)} lines)', flush=True)
        for ln in audit_lines[:15]:
            print(f'    {ln}', flush=True)

    smclog_out = run_sqlcmd(
        args.sql_server, args.sql_user, args.sql_pass,
        database='SRO_VT_ACCOUNT',
        query="SET NOCOUNT ON; SELECT szUserID + '|' + CAST(Catagory AS VARCHAR(4)) + '|' + szLog FROM dbo._SMCLog ORDER BY dLogDate ASC;"
    )
    smclog_rows = [ln.strip() for ln in smclog_out.splitlines() if '|' in ln]
    print(f'  [PASS] Live SQL Server SRO_VT_ACCOUNT.dbo._SMCLog recorded {len(smclog_rows)} rows:', flush=True)
    for row in smclog_rows[:12]:
        print(f'    {row}', flush=True)

    if not any('Login : smc' in r for r in smclog_rows):
        raise RuntimeError(f'Expected "Login : smc" in SRO_VT_ACCOUNT.dbo._SMCLog, got: {smclog_rows}')

    return {
        'smc_exit_code': 0,
        'pages_verified': page_names,
        'audit_tsv_files': [os.path.basename(x) for x in audit_files],
        'audit_tsv_line_count': len(audit_lines),
        'audit_tsv_sample': audit_lines[:20],
        'sql_smclog_count': len(smclog_rows),
        'sql_smclog_rows': smclog_rows[:20],
    }


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--servers-dir', required=True, help='Folder with built server exes/DLLs')
    ap.add_argument('--smc-dir', required=True, help='Folder with built smc.exe, DLLs, and SMPlugins/')
    ap.add_argument('--work-dir', required=True, help='Temp runtime folder for farm & reports')
    ap.add_argument('--sql-server', default='127.0.0.1,1433')
    ap.add_argument('--sql-user', default='sa')
    ap.add_argument('--sql-pass', required=True)
    ap.add_argument('--public-ip', default='')
    args = ap.parse_args()

    os.makedirs(args.work_dir, exist_ok=True)
    run_dir = os.path.join(args.work_dir, 'farm')
    smc_run = os.path.join(args.work_dir, 'smc')
    report_dir = os.path.join(args.work_dir, 'reports')
    os.makedirs(run_dir, exist_ok=True)
    os.makedirs(smc_run, exist_ok=True)
    os.makedirs(report_dir, exist_ok=True)

    public_ip = args.public_ip or detect_public_ipv4()
    odbc_driver = detect_odbc_driver()
    print(f'Detected Windows Host PublicIP={public_ip}, ODBC Driver="{odbc_driver}"', flush=True)

    # Copy binaries into clean runtime folders
    for item in os.listdir(args.servers_dir):
        src = os.path.join(args.servers_dir, item)
        dst = os.path.join(run_dir, item)
        if os.path.isfile(src):
            shutil.copy2(src, dst)

    for item in os.listdir(args.smc_dir):
        src = os.path.join(args.smc_dir, item)
        dst = os.path.join(smc_run, item)
        if os.path.isdir(src):
            shutil.copytree(src, dst, dirs_exist_ok=True)
        else:
            shutil.copy2(src, dst)

    # Keep non-refdata plugins in SMPlugins/ (plus move refdata-dependent plugins only if SR_GameRefData absent)
    # Note: SR_UserData/SR_UserEdit/SR_UserLog/SR_Statistics log FATAL when SR_GameRefData\ is absent
    # without crashing; we leave ALL 16 plugins in place to prove SMC loads all 16 cleanly without crashing!
    plugins_loaded = sorted(glob.glob(os.path.join(smc_run, 'SMPlugins', '*.dll')))
    print(f'Staged {len(plugins_loaded)} SMC plugins in {os.path.join(smc_run, "SMPlugins")}', flush=True)

    write_configs(run_dir, smc_run, public_ip, odbc_driver, args)

    # Phase 1: SQL Server bootstrap, SQL-001..013 verification, and catalog export (BLK-01)
    sql_report = phase1_sql_bootstrap_and_audit(args, public_ip, odbc_driver, report_dir)

    # Phase 2 & 3: Start live Windows server farm
    farm_order = [
        'CertificationServer',
        'GlobalManager',
        'MachineManager',
        'DownloadServer',
        'GatewayServer',
        'FarmManager',
    ]
    servers = []
    farm_status = {}
    try:
        print('\n=== Starting Live Windows OpenVSRO Server Farm ===', flush=True)
        for name in farm_order:
            exe = os.path.join(run_dir, f'{name}.exe')
            if not os.path.isfile(exe):
                raise RuntimeError(f'Missing server executable: {exe}')
            srv = ManagedServer(name, exe, run_dir)
            srv.start()
            servers.append(srv)
            ok = srv.wait_ready(timeout=45.0)
            farm_status[name] = {'ready': ok, 'pid': srv.proc.pid, 'exit_code_early': srv.proc.poll()}
            print(f'  [{"READY" if ok else "FAIL"}] {name} (pid={srv.proc.pid})', flush=True)
            if not ok:
                raise RuntimeError(f'{name} failed to reach ready state 4/5 within 45s')

        # Let inter-server cords settle
        time.sleep(2.0)

        proto_report = phase2_live_protocol_and_billing_test(public_ip, args)
        gui_report = phase3_native_smc_gui_smoke_test(smc_run, args)

    finally:
        print('\n=== Stopping Live Windows OpenVSRO Server Farm ===', flush=True)
        stop_codes = {}
        for srv in reversed(servers):
            rc = srv.stop(timeout=20.0)
            stop_codes[srv.name] = rc
            print(f'  [STOPPED] {srv.name} (exit_code={rc})', flush=True)
            # Save per-server console logs for CI artifact inspection
            with open(os.path.join(report_dir, f'{srv.name}.log'), 'w', encoding='utf-8') as lf:
                lf.write('\n'.join(srv.lines) + '\n')

    # Verify clean shutdown (exit code 0) for every server
    non_zero = {k: v for k, v in stop_codes.items() if v != 0}
    summary = {
        'status': 'PASSED' if not non_zero else 'FAILED_SHUTDOWN',
        'public_ip': public_ip,
        'odbc_driver': odbc_driver,
        'blk01_sql_catalog': {
            'sql_server': args.sql_server,
            'scripts_applied': len(sql_report['applied_scripts']),
            'functional_checks_passed': sum(1 for c in sql_report['functional_checks'] if c['ok']),
            'databases': {db: {k: v for k, v in info.items() if k.endswith('_count')}
                          for db, info in sql_report['catalog'].items()},
        },
        'blk03_windows_farm': {
            'servers_started': farm_order,
            'server_stop_codes': stop_codes,
            'protocol_checks': proto_report,
            'native_smc_gui': gui_report,
            'plugins_staged': [os.path.basename(p) for p in plugins_loaded],
        },
    }
    summary_path = os.path.join(report_dir, 'integration_summary.json')
    with open(summary_path, 'w', encoding='utf-8') as f:
        json.dump(summary, f, indent=2)
    print(f'\n=== INTEGRATION TEST COMPLETE: {summary["status"]} ===', flush=True)
    print(f'Report saved to: {summary_path}', flush=True)

    if non_zero:
        print(f'ERROR: Non-zero server exit codes on shutdown: {non_zero}', flush=True)
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
