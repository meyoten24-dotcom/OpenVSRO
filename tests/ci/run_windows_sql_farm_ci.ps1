<#
.SYNOPSIS
    Bootstraps SQL Server Express on TCP 127.0.0.1:1433 (Mixed-Mode auth, sa login)
    and executes tests\ci\windows_farm_smoke_test.py against the freshly built
    OpenVSRO Windows servers and native Win32 Dark Operations SMC.
#>
param(
    [Parameter(Mandatory = $true)]
    [string]$BinDir,
    [string]$SqlPass = "OpenVsroCi#2026!",
    [string]$WorkDir = "",
    [string]$StampFile = ""
)

$ErrorActionPreference = "Stop"

$RepoRoot = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
if ([string]::IsNullOrWhiteSpace($WorkDir)) {
    $baseTemp = if ($env:RUNNER_TEMP) { $env:RUNNER_TEMP } else { $env:TEMP }
    $WorkDir = Join-Path $baseTemp "openvsro_sql_farm_ci"
}
New-Item -ItemType Directory -Force -Path $WorkDir | Out-Null

Write-Host "=== [BLK-01 & BLK-03] Provisioning SQL Server on 127.0.0.1:1433 ==="
$svc = Get-Service -Name 'MSSQL$SQLEXPRESS','MSSQLSERVER' -ErrorAction SilentlyContinue | Select-Object -First 1
if (-not $svc) {
    Write-Host "No SQL Server Windows service detected; checking LocalDB / installing SQL Server 2022 Express Core..."
    $instDir = Join-Path $WorkDir "sql_install"
    New-Item -ItemType Directory -Force -Path $instDir | Out-Null
    $exe = Join-Path $instDir "SQL2022-SSEI-Expr.exe"
    Invoke-WebRequest -Uri "https://go.microsoft.com/fwlink/p/?linkid=2216019" -OutFile $exe -UseBasicParsing
    $mediaDir = Join-Path $instDir "media"
    $p1 = Start-Process -FilePath $exe -ArgumentList "/Action=Download","/MediaPath=$mediaDir","/MediaType=Core","/Quiet" -Wait -PassThru
    if ($p1.ExitCode -ne 0) { throw "SQL Express download failed with exit code $($p1.ExitCode)" }
    $setup = Get-ChildItem -Path $mediaDir -Filter "SQLEXPR*.exe" -Recurse | Select-Object -First 1
    if (-not $setup) { throw "SQLEXPR*.exe not found after download in $mediaDir" }
    $extDir = Join-Path $instDir "extracted"
    $p2 = Start-Process -FilePath $setup.FullName -ArgumentList "/Q","/X:$extDir" -Wait -PassThru
    if ($p2.ExitCode -ne 0) { throw "SQLEXPR extract failed with exit code $($p2.ExitCode)" }
    $setupExe = Join-Path $extDir "SETUP.EXE"
    $p3 = Start-Process -FilePath $setupExe -ArgumentList @(
        "/Q", "/ACTION=Install", "/IACCEPTSQLSERVERLICENSETERMS",
        "/FEATURES=SQLENGINE", "/INSTANCENAME=SQLEXPRESS", "/SECURITYMODE=SQL",
        "/SAPWD=$SqlPass", "/TCPENABLED=1", "/NPENABLED=0",
        "/SQLSYSADMINACCOUNTS=BUILTIN\Administrators", "/UPDATEENABLED=0"
    ) -Wait -PassThru
    if ($p3.ExitCode -ne 0 -and $p3.ExitCode -ne 3010) {
        throw "SQL Server Express SETUP.EXE failed with exit code $($p3.ExitCode)"
    }
    $svc = Get-Service -Name 'MSSQL$SQLEXPRESS' -ErrorAction Stop
}

Write-Host "SQL Server service: $($svc.Name) (Status=$($svc.Status))"
if ($svc.Status -ne 'Running') {
    Start-Service -Name $svc.Name
}

# Configure Mixed-Mode Authentication (LoginMode = 2) and static TCP port 1433
$regInst = (Get-ItemProperty 'HKLM:\SOFTWARE\Microsoft\Microsoft SQL Server\Instance Names\SQL').PSObject.Properties |
    Where-Object { $_.Name -in @('SQLEXPRESS','MSSQLSERVER') } | Select-Object -First 1
if (-not $regInst) { throw "Could not locate SQL Server instance registry key" }
$instId = $regInst.Value
Write-Host "Configuring TCP 1433 + Mixed Auth for instance $instId..."

Set-ItemProperty -Path "HKLM:\SOFTWARE\Microsoft\Microsoft SQL Server\$instId\MSSQLServer" -Name "LoginMode" -Value 2
$tcpKey = "HKLM:\SOFTWARE\Microsoft\Microsoft SQL Server\$instId\MSSQLServer\SuperSocketNetLib\Tcp"
Set-ItemProperty -Path $tcpKey -Name "Enabled" -Value 1
$ipAll = "$tcpKey\IPAll"
Set-ItemProperty -Path $ipAll -Name "TcpDynamicPorts" -Value ""
Set-ItemProperty -Path $ipAll -Name "TcpPort" -Value "1433"

Restart-Service -Name $svc.Name -Force

# Wait for TCP 127.0.0.1:1433
$ready = $false
for ($i = 0; $i -lt 30; $i++) {
    $t = Test-NetConnection -ComputerName 127.0.0.1 -Port 1433 -WarningAction SilentlyContinue
    if ($t.TcpTestSucceeded) { $ready = $true; break }
    Start-Sleep -Seconds 2
}
if (-not $ready) { throw "SQL Server did not open TCP 127.0.0.1:1433 within 60s" }

# Ensure sqlcmd.exe is on PATH
if (-not (Get-Command sqlcmd -ErrorAction SilentlyContinue)) {
    $sqlcmdExe = Get-ChildItem -Path "C:\Program Files\Microsoft SQL Server" -Filter "sqlcmd.exe" -Recurse -ErrorAction SilentlyContinue | Select-Object -First 1
    if (-not $sqlcmdExe) {
        Write-Host "Installing sqlcmd via Chocolatey..."
        choco install sqlserver-cmdlineutils -y --no-progress | Out-Null
        $sqlcmdExe = Get-ChildItem -Path "C:\Program Files\Microsoft SQL Server" -Filter "sqlcmd.exe" -Recurse -ErrorAction SilentlyContinue | Select-Object -First 1
    }
    if (-not $sqlcmdExe) { throw "sqlcmd.exe not found after installation attempt" }
    $env:PATH = "$($sqlcmdExe.DirectoryName);$env:PATH"
}

# Enable sa login with our password (handles both preinstalled & freshly installed instances)
& sqlcmd -S "127.0.0.1,1433" -E -C -b -Q "ALTER LOGIN [sa] ENABLE; ALTER LOGIN [sa] WITH PASSWORD = N'$SqlPass', CHECK_POLICY = OFF;"
if ($LASTEXITCODE -ne 0) { throw "Failed to configure sa login on 127.0.0.1,1433" }
& sqlcmd -S "127.0.0.1,1433" -U sa -P "$SqlPass" -C -b -Q "SET NOCOUNT ON; SELECT 'SQL_1433_READY', @@SERVERNAME, SERVERPROPERTY('ProductVersion');"
if ($LASTEXITCODE -ne 0) { throw "sa authentication check failed on 127.0.0.1,1433" }

# Stage binaries from BinDir
$stageSrv = Join-Path $WorkDir "stage\servers"
$stageSmc = Join-Path $WorkDir "stage\smc"
$stagePlug = Join-Path $stageSmc "SMPlugins"
New-Item -ItemType Directory -Force -Path $stageSrv,$stagePlug | Out-Null

$serverFiles = @(
    'CertificationServer.exe', 'GlobalManager.exe', 'MachineManager.exe',
    'DownloadServer.exe', 'GatewayServer.exe', 'FarmManager.exe',
    'ServerFrameworkRes.dll'
)
foreach ($f in $serverFiles) {
    $src = Join-Path $BinDir $f
    if (-not (Test-Path $src)) { throw "Missing built server binary: $src" }
    Copy-Item $src $stageSrv -Force
}

$smcFiles = @('smc.exe', 'CommonGuiControl.dll', 'VerData.dll', 'MailSender.dll')
foreach ($f in $smcFiles) {
    $src = Join-Path $BinDir $f
    if (-not (Test-Path $src)) { throw "Missing built SMC binary: $src" }
    Copy-Item $src $stageSmc -Force
}
Copy-Item (Join-Path $BinDir "SMPlugins\*.dll") $stagePlug -Force

# Execute full live SQL Server + Windows Server Farm + Native Win32 SMC integration smoke test
$smokePy = Join-Path $RepoRoot "tests\ci\windows_farm_smoke_test.py"
& python -u $smokePy `
    --servers-dir $stageSrv `
    --smc-dir $stageSmc `
    --work-dir (Join-Path $WorkDir "run") `
    --sql-server "127.0.0.1,1433" `
    --sql-user "sa" `
    --sql-pass $SqlPass

if ($LASTEXITCODE -ne 0) {
    throw "windows_farm_smoke_test.py failed with exit code $LASTEXITCODE"
}

if (-not [string]::IsNullOrWhiteSpace($StampFile)) {
    $stampDir = Split-Path -Parent $StampFile
    if (-not [string]::IsNullOrWhiteSpace($stampDir)) {
        New-Item -ItemType Directory -Force -Path $stampDir | Out-Null
    }
    $summaryJson = Join-Path $WorkDir "run\reports\integration_summary.json"
    if (Test-Path $summaryJson) {
        Copy-Item $summaryJson $StampFile -Force
    } else {
        "PASSED" | Out-File -FilePath $StampFile -Encoding utf8
    }
}

Write-Host "=== [BLK-01 & BLK-03] ALL LIVE SQL SERVER + WINDOWS FARM + NATIVE SMC CHECKS PASSED ==="
