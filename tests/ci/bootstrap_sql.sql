-- OpenVSRO CI Integration Schema Bootstrap (SRO_CERTIFICATION, SRO_VT_ACCOUNT, SRO_VT_SHARD, SRO_VT_SHARDLOG)
-- Exact packed CDBQuery column widths derived directly from OpenVSRO C++ wire structs:
--   - CertificationServer/CertDB.cpp (g_anCertTableRowSize)
--   - ServerFramework/CertData.h (CERT_DATA_GROUP, CERT_DATA_SETTING, CERT_DATA_GROUP_IP)
--   - ServerFramework/ModuleVersion.h (MODULE_VERSION, MODULE_VERSION_FILE)
--   - GlobalManager/ServiceManagerAccount.cpp (SM_CERTIFY_ROW, SM_USER_RECORD)
--   - GlobalManager/ServiceManagerJobs.cpp (_SMCLog, _Notice, _ModuleVersion*, _QueryUser, _GetSMLog)
--   - GlobalManager/PunishmentMgr.h (PUNISHMENT_ROW)
--   - GlobalManager/ContentUser.cpp (FRANCHISE_IP_ROW)
--   - GatewayServer/ArticleManager.h (ARTICLE), ShardConditionManager.cpp (_ShardService), PrivilegedIPManager (_PrivilegedIP)
--   - sql/SQL-001..SQL-013 target tables & stub procedures (for ALTER PROCEDURE compatibility)
--
-- Parameterized with sqlcmd variables:
--   $(PUBLIC_IP)   : IPv4 address detected on the Windows runner (matches Net_GetPublicIPv4Address)
--   $(ODBC_DRIVER) : 64-bit ODBC driver name (e.g. ODBC Driver 17 for SQL Server or SQL Server)
--   $(SQL_SERVER)  : SQL Server endpoint (e.g. 127.0.0.1,1433)
--   $(SQL_USER)    : SQL login (e.g. sa)
--   $(SQL_PASS)    : SQL password

SET NOCOUNT ON;
GO

IF DB_ID(N'SRO_CERTIFICATION') IS NULL CREATE DATABASE [SRO_CERTIFICATION];
IF DB_ID(N'SRO_VT_ACCOUNT')    IS NULL CREATE DATABASE [SRO_VT_ACCOUNT];
IF DB_ID(N'SRO_VT_SHARD')      IS NULL CREATE DATABASE [SRO_VT_SHARD];
IF DB_ID(N'SRO_VT_SHARDLOG')   IS NULL CREATE DATABASE [SRO_VT_SHARDLOG];
GO

-- =============================================================================
-- 1. SRO_CERTIFICATION (9 architecture tables — CertDB.cpp)
-- =============================================================================
USE [SRO_CERTIFICATION];
GO

IF OBJECT_ID('dbo.ServerCord', 'U')    IS NOT NULL DROP TABLE dbo.ServerCord;
IF OBJECT_ID('dbo.ServerBody', 'U')    IS NOT NULL DROP TABLE dbo.ServerBody;
IF OBJECT_ID('dbo.ServerMachine', 'U') IS NOT NULL DROP TABLE dbo.ServerMachine;
IF OBJECT_ID('dbo.Shard', 'U')         IS NOT NULL DROP TABLE dbo.Shard;
IF OBJECT_ID('dbo.FarmContent', 'U')   IS NOT NULL DROP TABLE dbo.FarmContent;
IF OBJECT_ID('dbo.Farm', 'U')          IS NOT NULL DROP TABLE dbo.Farm;
IF OBJECT_ID('dbo.Division', 'U')      IS NOT NULL DROP TABLE dbo.Division;
IF OBJECT_ID('dbo.Content', 'U')       IS NOT NULL DROP TABLE dbo.Content;
IF OBJECT_ID('dbo.Module', 'U')        IS NOT NULL DROP TABLE dbo.Module;
GO

-- Module: BYTE(1) + char[64] = 65
CREATE TABLE dbo.Module (
    ID   TINYINT     NOT NULL PRIMARY KEY,
    Name VARCHAR(64) NOT NULL
);

-- Content: BYTE(1) + char[64] = 65
CREATE TABLE dbo.Content (
    ID   TINYINT     NOT NULL PRIMARY KEY,
    Name VARCHAR(64) NOT NULL
);

-- Division: BYTE(1) + char[32] + char[256] = 289
CREATE TABLE dbo.Division (
    ID       TINYINT      NOT NULL PRIMARY KEY,
    Name     VARCHAR(32)  NOT NULL,
    DBConfig VARCHAR(256) NOT NULL
);

-- Farm: BYTE(1) + BYTE(1) + char[32] + char[256] = 290
CREATE TABLE dbo.Farm (
    ID         TINYINT      NOT NULL PRIMARY KEY,
    DivisionID TINYINT      NOT NULL,
    Name       VARCHAR(32)  NOT NULL,
    DBConfig   VARCHAR(256) NOT NULL
);

-- FarmContent: BYTE(1) + BYTE(1) = 2
CREATE TABLE dbo.FarmContent (
    FarmID    TINYINT NOT NULL,
    ContentID TINYINT NOT NULL,
    CONSTRAINT PK_FarmContent PRIMARY KEY (FarmID, ContentID)
);

-- Shard: WORD(2) + BYTE(1) + BYTE(1) + char[32] + char[256] + char[256] + WORD(2) + WORD(2) = 552
CREATE TABLE dbo.Shard (
    ID             SMALLINT     NOT NULL PRIMARY KEY,
    FarmID         TINYINT      NOT NULL,
    ContentID      TINYINT      NOT NULL,
    Name           VARCHAR(32)  NOT NULL,
    DBConfig       VARCHAR(256) NOT NULL,
    LogDBConfig    VARCHAR(256) NOT NULL,
    MaxUser        SMALLINT     NOT NULL,
    ShardManagerID SMALLINT     NOT NULL
);

-- ServerMachine: DWORD(4) + BYTE(1) + char[32] + char[16] + char[16] = 69
CREATE TABLE dbo.ServerMachine (
    ID         INT         NOT NULL PRIMARY KEY,
    DivisionID TINYINT     NOT NULL,
    Name       VARCHAR(32) NOT NULL,
    PublicIP   VARCHAR(16) NOT NULL,
    PrivateIP  VARCHAR(16) NOT NULL
);

-- ServerBody: WORD(2) + BYTE(1) + BYTE(1) + WORD(2) + DWORD(4) + BYTE(1) + BYTE(1) + WORD(2) + WORD(2) = 16
CREATE TABLE dbo.ServerBody (
    ID          SMALLINT NOT NULL PRIMARY KEY,
    DivisionID  TINYINT  NOT NULL,
    FarmID      TINYINT  NOT NULL,
    ShardID     SMALLINT NOT NULL,
    MachineID   INT      NOT NULL,
    ModuleID    TINYINT  NOT NULL,
    ModuleType  TINYINT  NOT NULL,
    CertifierID SMALLINT NOT NULL,
    BindPort    SMALLINT NOT NULL
);

-- ServerCord: DWORD(4) + WORD(2) + WORD(2) + BYTE(1) = 9
CREATE TABLE dbo.ServerCord (
    ID       INT      NOT NULL PRIMARY KEY,
    ChildID  SMALLINT NOT NULL,
    ParentID SMALLINT NOT NULL,
    BindType TINYINT  NOT NULL
);
GO

DECLARE @AccConn   VARCHAR(256) = 'DRIVER={$(ODBC_DRIVER)};SERVER=$(SQL_SERVER);DATABASE=SRO_VT_ACCOUNT;UID=$(SQL_USER);PWD=$(SQL_PASS);';
DECLARE @ShardConn VARCHAR(256) = 'DRIVER={$(ODBC_DRIVER)};SERVER=$(SQL_SERVER);DATABASE=SRO_VT_SHARD;UID=$(SQL_USER);PWD=$(SQL_PASS);';
DECLARE @LogConn   VARCHAR(256) = 'DRIVER={$(ODBC_DRIVER)};SERVER=$(SQL_SERVER);DATABASE=SRO_VT_SHARDLOG;UID=$(SQL_USER);PWD=$(SQL_PASS);';

INSERT INTO dbo.Module (ID, Name) VALUES
    (1,  'Certification'),
    (2,  'GlobalManager'),
    (3,  'DownloadServer'),
    (4,  'GatewayServer'),
    (5,  'FarmManager'),
    (6,  'AgentServer'),
    (7,  'SR_ShardManager'),
    (8,  'SR_GameServer'),
    (9,  'MachineManager'),
    (10, 'ServiceManager');

INSERT INTO dbo.Content (ID, Name) VALUES
    (22, 'Silkroad_Vietnam_Official');

INSERT INTO dbo.Division (ID, Name, DBConfig) VALUES
    (22, 'DIV01', @AccConn);

INSERT INTO dbo.Farm (ID, DivisionID, Name, DBConfig) VALUES
    (1, 22, 'FARM01', @AccConn);

INSERT INTO dbo.FarmContent (FarmID, ContentID) VALUES
    (1, 22);

INSERT INTO dbo.Shard (ID, FarmID, ContentID, Name, DBConfig, LogDBConfig, MaxUser, ShardManagerID) VALUES
    (64, 1, 22, 'OpenVSRO_CI', @ShardConn, @LogConn, 1000, 7);

INSERT INTO dbo.ServerMachine (ID, DivisionID, Name, PublicIP, PrivateIP) VALUES
    (1, 22, 'CI-WIN-01', '$(PUBLIC_IP)', '$(PUBLIC_IP)');

-- Standard vSRO body IDs matching tests/service_manager.py:
--   1=Certification(15882, DivisionID=0 — root certifier sits outside divisions so
--     CertArch_OnCertificationRequest sets bCertData=0 instead of dereferencing GlobalManager's
--     uninitialized security-description lists!),
--   2=GlobalManager(15880), 3=MachineManager(15883),
--   4=GatewayServer(15779), 5=DownloadServer(15881), 6=FarmManager(15884)
--   (Shard/Agent/Game bodies 7,8,9 registered in architecture for topology & shard controls)
INSERT INTO dbo.ServerBody (ID, DivisionID, FarmID, ShardID, MachineID, ModuleID, ModuleType, CertifierID, BindPort) VALUES
    (1,  0, 0,  0, 1, 1, 0, 0, 15882),
    (2, 22, 0,  0, 1, 2, 0, 1, 15880),
    (3, 22, 0,  0, 1, 9, 0, 2, 15883),
    (4, 22, 0,  0, 1, 4, 0, 2, 15779),
    (5, 22, 0,  0, 1, 3, 0, 2, 15881),
    (6, 22, 1,  0, 1, 5, 0, 2, 15884),
    (7, 22, 1, 64, 1, 7, 0, 6, 15885),
    (8, 22, 1, 64, 1, 6, 0, 6, 15886),
    (9, 22, 1, 64, 1, 8, 0, 6, 15887);

-- ChildID connects to ParentID (BindType 0 = PublicIP)
INSERT INTO dbo.ServerCord (ID, ChildID, ParentID, BindType) VALUES
    (1, 2, 1, 0),  -- GlobalManager  -> Certification
    (2, 3, 2, 0),  -- MachineManager -> GlobalManager
    (3, 4, 2, 0),  -- GatewayServer  -> GlobalManager
    (4, 5, 2, 0),  -- DownloadServer -> GlobalManager
    (5, 6, 2, 0),  -- FarmManager    -> GlobalManager
    (6, 4, 6, 0),  -- GatewayServer  -> FarmManager
    (7, 7, 6, 0),  -- ShardManager   -> FarmManager
    (8, 8, 6, 0),  -- AgentServer    -> FarmManager
    (9, 9, 6, 0);  -- GameServer     -> FarmManager
GO

-- =============================================================================
-- 2. SRO_VT_ACCOUNT (GlobalManager, GatewayServer, CertificationServer billing, SMC)
-- =============================================================================
USE [SRO_VT_ACCOUNT];
GO

-- Security descriptions: CERT_DATA_SETTING (DWORD + char[64] + char[256] = 324)
IF OBJECT_ID('dbo._SecurityDescriptionGroupAssign', 'U') IS NOT NULL DROP TABLE dbo._SecurityDescriptionGroupAssign;
IF OBJECT_ID('dbo._SecurityDescriptionGroup', 'U')       IS NOT NULL DROP TABLE dbo._SecurityDescriptionGroup;
IF OBJECT_ID('dbo._SecurityDescription', 'U')            IS NOT NULL DROP TABLE dbo._SecurityDescription;
IF OBJECT_ID('dbo._PrivilegedIP', 'U')                   IS NOT NULL DROP TABLE dbo._PrivilegedIP;
IF OBJECT_ID('dbo._ShardService', 'U')                   IS NOT NULL DROP TABLE dbo._ShardService;
IF OBJECT_ID('dbo._Shard', 'U')                          IS NOT NULL DROP TABLE dbo._Shard;
IF OBJECT_ID('dbo._ModuleVersionFile', 'U')              IS NOT NULL DROP TABLE dbo._ModuleVersionFile;
IF OBJECT_ID('dbo._ModuleVersion', 'U')                  IS NOT NULL DROP TABLE dbo._ModuleVersion;
IF OBJECT_ID('dbo._Notice', 'U')                         IS NOT NULL DROP TABLE dbo._Notice;
IF OBJECT_ID('dbo._SMCLog', 'U')                         IS NOT NULL DROP TABLE dbo._SMCLog;
IF OBJECT_ID('dbo._WriteOutResetPlayTime', 'U')          IS NOT NULL DROP TABLE dbo._WriteOutResetPlayTime;
IF OBJECT_ID('dbo.SK_gamebang_ip', 'U')                  IS NOT NULL DROP TABLE dbo.SK_gamebang_ip;
IF OBJECT_ID('dbo.SK_Silk', 'U')                         IS NOT NULL DROP TABLE dbo.SK_Silk;
IF OBJECT_ID('dbo.SK_SilkChange_BY_Web', 'U')            IS NOT NULL DROP TABLE dbo.SK_SilkChange_BY_Web;
IF OBJECT_ID('dbo._Punishment', 'U')                     IS NOT NULL DROP TABLE dbo._Punishment;
IF OBJECT_ID('dbo._BlockedUser', 'U')                    IS NOT NULL DROP TABLE dbo._BlockedUser;
IF OBJECT_ID('dbo._User', 'U')                           IS NOT NULL DROP TABLE dbo._User;
IF OBJECT_ID('dbo.sr_member1', 'V')                      IS NOT NULL DROP VIEW  dbo.sr_member1;
IF OBJECT_ID('dbo.TB_User', 'U')                         IS NOT NULL DROP TABLE dbo.TB_User;
GO

CREATE TABLE dbo._SecurityDescription (
    nID    INT IDENTITY(1,1) NOT NULL PRIMARY KEY,
    szName VARCHAR(64)       NOT NULL,
    szDesc VARCHAR(256)      NOT NULL
);

-- CERT_DATA_GROUP: BYTE(1) + char[32] + char[256] = 289
CREATE TABLE dbo._SecurityDescriptionGroup (
    nID    TINYINT IDENTITY(1,1) NOT NULL PRIMARY KEY,
    szName VARCHAR(32)           NOT NULL,
    szDesc VARCHAR(256)          NOT NULL
);

-- CERT_DATA_GROUP_IP: BYTE(1) + DWORD(4) = 5
CREATE TABLE dbo._SecurityDescriptionGroupAssign (
    nGroupID       TINYINT NOT NULL,
    nDescriptionID INT     NOT NULL,
    CONSTRAINT PK_SecAssign PRIMARY KEY (nGroupID, nDescriptionID)
);

CREATE TABLE dbo._PrivilegedIP (
    IP1 TINYINT NOT NULL, IP2 TINYINT NOT NULL, IP3 TINYINT NOT NULL, IP4 TINYINT NOT NULL,
    IP5 TINYINT NOT NULL, IP6 TINYINT NOT NULL, IP7 TINYINT NOT NULL, IP8 TINYINT NOT NULL
);

-- _ShardService: WORD(2) + BYTE(1) = 3
CREATE TABLE dbo._ShardService (
    ShardID     SMALLINT NOT NULL PRIMARY KEY,
    ServiceType TINYINT  NOT NULL
);

CREATE TABLE dbo._Shard (
    nID               SMALLINT    NOT NULL PRIMARY KEY,
    nFarmID           TINYINT     NOT NULL,
    nContentID        TINYINT     NOT NULL,
    szName            VARCHAR(32) NOT NULL,
    nStatus           TINYINT     NOT NULL DEFAULT(0),
    nCurrentUserRatio TINYINT     NOT NULL DEFAULT(0)
);

-- MODULE_VERSION: DWORD(4) + BYTE(1) + BYTE(1) + BYTE(1) + DWORD(4) + char[64] + char[256] + BYTE(1) = 332
CREATE TABLE dbo._ModuleVersion (
    nID          INT IDENTITY(1,1) NOT NULL PRIMARY KEY,
    nDivisionID  TINYINT           NOT NULL,
    nContentID   TINYINT           NOT NULL,
    nModuleID    TINYINT           NOT NULL,
    nVersion     INT               NOT NULL,
    szVersion    VARCHAR(64)       NOT NULL,
    szDesc       VARCHAR(256)      NOT NULL,
    nValid       TINYINT           NOT NULL
);

-- MODULE_VERSION_FILE: 550 bytes exact
CREATE TABLE dbo._ModuleVersionFile (
    nID             INT IDENTITY(1,1) NOT NULL PRIMARY KEY,
    nVersion        INT               NOT NULL,
    nDivisionID     TINYINT           NOT NULL,
    nContentID      TINYINT           NOT NULL,
    nModuleID       TINYINT           NOT NULL,
    szFilename      VARCHAR(256)      NOT NULL,
    szPath          VARCHAR(256)      NOT NULL,
    nFileSize       INT               NOT NULL,
    nFileType       TINYINT           NOT NULL,
    nFileTypeVersion INT              NOT NULL,
    nToBePacked     TINYINT           NOT NULL,
    timeModified    DATETIME          NOT NULL,
    nValid          TINYINT           NOT NULL
);

-- _Notice: SM_ARTICLE_ROW = DWORD(4) + BYTE(1) + char[80] + char[1024] + TIMESTAMP(16) = 1125
CREATE TABLE dbo._Notice (
    ID        INT IDENTITY(1,1) NOT NULL PRIMARY KEY,
    ContentID TINYINT           NOT NULL,
    Subject   VARCHAR(80)       NOT NULL,
    Article   VARCHAR(1024)     NOT NULL,
    EditDate  DATETIME          NOT NULL DEFAULT(GETDATE())
);

-- _SMCLog: SMLogRow = char[128] + BYTE(1) + char[256] + TIMESTAMP(16) = 401
CREATE TABLE dbo._SMCLog (
    szUserID VARCHAR(128) NOT NULL,
    Catagory TINYINT      NOT NULL,
    szLog    VARCHAR(256) NOT NULL,
    dLogDate DATETIME     NOT NULL DEFAULT(GETDATE())
);

-- _WriteOutResetPlayTime: 4 bytes (DWORD)
CREATE TABLE dbo._WriteOutResetPlayTime (
    LatestResetTime INT NOT NULL
);

-- SK_gamebang_ip: FRANCHISE_IP_ROW = DWORD(4) + SMALLINT(2) = 6
CREATE TABLE dbo.SK_gamebang_ip (
    ip       INT      NOT NULL PRIMARY KEY,
    capacity SMALLINT NOT NULL
);

CREATE TABLE dbo.SK_Silk (
    JID       INT NOT NULL PRIMARY KEY,
    silk_own  INT NOT NULL DEFAULT(0),
    silk_gift INT NOT NULL DEFAULT(0),
    silk_point INT NOT NULL DEFAULT(0)
);

CREATE TABLE dbo.SK_SilkChange_BY_Web (
    ID          INT IDENTITY(1,1) NOT NULL PRIMARY KEY,
    JID         INT     NOT NULL,
    silk_remain INT     NOT NULL,
    silk_offset INT     NOT NULL,
    silk_type   TINYINT NOT NULL,
    reason      TINYINT NOT NULL
);

CREATE TABLE dbo._Punishment (
    SerialNo    INT IDENTITY(1,1) NOT NULL PRIMARY KEY,
    UserJID     INT               NOT NULL,
    Type        TINYINT           NOT NULL,
    Executor    VARCHAR(128)      NOT NULL,
    Shard       SMALLINT          NOT NULL,
    CharName    VARCHAR(64)       NOT NULL,
    CharInfo    VARCHAR(256)      NOT NULL,
    PosInfo     VARCHAR(64)       NOT NULL,
    Guide       VARCHAR(512)      NOT NULL,
    Description VARCHAR(1024)     NOT NULL,
    RaiseTime   DATETIME          NOT NULL,
    BlockStartTime DATETIME       NOT NULL,
    BlockEndTime   DATETIME       NOT NULL,
    PunishTime     DATETIME       NOT NULL,
    Status      TINYINT           NOT NULL
);

CREATE TABLE dbo._BlockedUser (
    UserJID   INT         NOT NULL,
    UserID    VARCHAR(25) NOT NULL,
    Type      TINYINT     NOT NULL,
    SerialNo  INT         NOT NULL,
    timeBegin DATETIME    NOT NULL,
    timeEnd   DATETIME    NOT NULL
);

CREATE TABLE dbo.TB_User (
    JID             INT IDENTITY(1,1) NOT NULL PRIMARY KEY,
    StrUserID       VARCHAR(25)       NOT NULL UNIQUE,
    password        VARCHAR(50)       NOT NULL,
    Status          TINYINT           NULL DEFAULT(1),
    GMrank          TINYINT           NULL DEFAULT(0),
    Name            NVARCHAR(50)      NULL,
    Email           VARCHAR(50)       NULL,
    sex             CHAR(2)           NULL,
    certificate_num VARCHAR(30)       NULL,
    address         NVARCHAR(100)     NULL,
    postcode        CHAR(6)           NULL,
    phone           VARCHAR(20)       NULL,
    mobile          VARCHAR(20)       NULL,
    regtime         DATETIME          NULL DEFAULT(GETDATE()),
    reg_ip          VARCHAR(25)       NULL,
    Time_log        DATETIME          NULL,
    freetime        INT               NULL,
    sec_primary     TINYINT           NOT NULL DEFAULT(3),
    sec_content     TINYINT           NOT NULL DEFAULT(3),
    AccPlayTime     INT               NOT NULL DEFAULT(0),
    LatestUpdateTime_ToPlayTime INT   NOT NULL DEFAULT(0),
    Play123Time     INT               NOT NULL DEFAULT(0)
);

-- SMC accounts table (matches SM_USER_RECORD: 518 bytes)
CREATE TABLE dbo._User (
    nID           INT IDENTITY(1,1) NOT NULL PRIMARY KEY,
    szUserID      VARCHAR(128)      NOT NULL UNIQUE,
    szPassword    CHAR(32)          NOT NULL,
    szName        VARCHAR(16)       NOT NULL,
    szSSNumber1   CHAR(32)          NOT NULL,
    szSSNumber2   CHAR(32)          NOT NULL,
    szEmail       VARCHAR(128)      NOT NULL,
    szAddress     VARCHAR(128)      NOT NULL,
    nSecurity     TINYINT           NOT NULL,
    nDivisionID   TINYINT           NOT NULL,
    szPhone       VARCHAR(16)       NOT NULL
);
GO

-- Seed Security Descriptions (SMC_Login + all operations + all 16 SMC plugins)
INSERT INTO dbo._SecurityDescriptionGroup (szName, szDesc) VALUES
    ('SuperAdmin', 'Full OpenVSRO CI Operator');

INSERT INTO dbo._SecurityDescription (szName, szDesc) VALUES
    ('SMC_Login',                     'Allow SMC login'),
    ('ServerProcess_All',             'Full server control'),
    ('ServerProcess_Launch_Shutdown', 'Launch/shutdown servers'),
    ('Service_Start_Stop',            'Toggle service state'),
    ('Change Shard ServiceType',      'Change shard service type'),
    ('Change Shard Data',             'Change shard name/max users'),
    ('Refresh Franchise IP',          'Reload franchise IPs'),
    ('ConcurrentUser_BAN',            'Disconnect online users'),
    ('Detail_Statistics',             'Detailed server statistics'),
    ('SMC_Plugin_ServerControl',      'ServerControl plugin'),
    ('SMC_Plugin_Security',           'Security plugin'),
    ('SMC_Plugin_Notice',             'Notice plugin'),
    ('SMC_Plugin_UserControl',        'UserControl plugin'),
    ('SMC_Plugin_UserStatistics',     'UserStatistics plugin'),
    ('SMC_Plugin_ConcurrentUserLog',  'ConcurrentUserLog plugin'),
    ('SMC_Plugin_IPBlock',            'IPBlock plugin'),
    ('SMC_Plugin_CAS',                'CAS plugin'),
    ('SMC_Plugin_SR_Notice',          'SR_Notice plugin'),
    ('SMC_Plugin_SR_Scheduler',       'SR_Scheduler plugin'),
    ('SMC_Plugin_SR_UserLog',         'SR_UserLog plugin'),
    ('SMC_Plugin_SR_UserData',        'SR_UserData plugin'),
    ('SMC_Plugin_SR_UserEdit',        'SR_UserEdit plugin'),
    ('SMC_Plugin_SR_UserPunishment',  'SR_UserPunishment plugin'),
    ('SMC_Plugin_SR_Statistics',      'SR_Statistics plugin'),
    ('SMC_Plugin_ModulePatch',        'ModulePatch plugin');

INSERT INTO dbo._SecurityDescriptionGroupAssign (nGroupID, nDescriptionID)
SELECT 1, nID FROM dbo._SecurityDescription;

-- Seed SMC operator account: id='smc', pw='test' (md5=098f6bcd4621d373cade4e832627b4f6), key='0' (md5=cfcd208495d565ef66e7dff9f98764da)
INSERT INTO dbo._User (szUserID, szPassword, szName, szSSNumber1, szSSNumber2, szEmail, szAddress, nSecurity, nDivisionID, szPhone) VALUES
    ('smc', '098f6bcd4621d373cade4e832627b4f6', 'CIAdmin', 'cfcd208495d565ef66e7dff9f98764da', 'cfcd208495d565ef66e7dff9f98764da', 'ci@openvsro.local', 'CI', 1, 22, '0000');

INSERT INTO dbo.TB_User (StrUserID, password, Status, GMrank, sec_primary, sec_content) VALUES
    ('testuser', '098f6bcd4621d373cade4e832627b4f6', 1, 1, 1, 1);

INSERT INTO dbo.SK_Silk (JID, silk_own, silk_gift, silk_point) VALUES (1, 500, 100, 50);
INSERT INTO dbo._Shard (nID, nFarmID, nContentID, szName, nStatus, nCurrentUserRatio) VALUES (64, 1, 22, 'OpenVSRO_CI', 1, 0);
INSERT INTO dbo._ShardService (ShardID, ServiceType) VALUES (64, 0);
INSERT INTO dbo._ModuleVersion (nDivisionID, nContentID, nModuleID, nVersion, szVersion, szDesc, nValid) VALUES
    (22, 22, 1, 188, '1.188', 'OpenVSRO CI v1.188', 1);
INSERT INTO dbo._Notice (ContentID, Subject, Article, EditDate) VALUES
    (22, 'OpenVSRO CI Welcome', 'Automated Windows Server + SQL Server Integration Verification', GETDATE());
GO

-- Stored procedures required by GlobalManager, GatewayServer, and CertificationServer billing
IF OBJECT_ID('dbo._CertifyUser', 'P') IS NOT NULL DROP PROCEDURE dbo._CertifyUser;
GO
CREATE PROCEDURE dbo._CertifyUser
    @szUserID   VARCHAR(128),
    @szPassword VARCHAR(64),
    @szKey      VARCHAR(64)
AS
BEGIN
    SET NOCOUNT ON;
    DECLARE @nID INT = 0, @nSec TINYINT = 0;
    SELECT @nID = nID, @nSec = nSecurity
    FROM dbo._User WITH (NOLOCK)
    WHERE szUserID = @szUserID AND szPassword = @szPassword AND szSSNumber2 = @szKey;
    SELECT CONVERT(INT, ISNULL(@nID, 0)), CONVERT(TINYINT, ISNULL(@nSec, 0)), CONVERT(TINYINT, 0), CONVERT(TINYINT, 0), CONVERT(TINYINT, 0);
END
GO

IF OBJECT_ID('dbo._QueryActivePunishmet', 'P') IS NOT NULL DROP PROCEDURE dbo._QueryActivePunishmet;
GO
CREATE PROCEDURE dbo._QueryActivePunishmet
AS
BEGIN
    SET NOCOUNT ON;
    SELECT UserJID, Type, BlockStartTime, BlockEndTime
    FROM dbo._Punishment WITH (NOLOCK)
    WHERE Status = 0 AND BlockEndTime > GETDATE();
END
GO

IF OBJECT_ID('dbo._GetArticleData', 'P') IS NOT NULL DROP PROCEDURE dbo._GetArticleData;
GO
CREATE PROCEDURE dbo._GetArticleData
AS
BEGIN
    SET NOCOUNT ON;
    SELECT ContentID, Subject, Article, EditDate
    FROM dbo._Notice WITH (NOLOCK)
    ORDER BY EditDate DESC;
END
GO

IF OBJECT_ID('dbo._AddArticleData', 'P') IS NOT NULL DROP PROCEDURE dbo._AddArticleData;
GO
CREATE PROCEDURE dbo._AddArticleData
    @ContentID TINYINT,
    @Subject   VARCHAR(80),
    @Article   VARCHAR(1024)
AS
BEGIN
    SET NOCOUNT ON;
    INSERT INTO dbo._Notice (ContentID, Subject, Article, EditDate)
    VALUES (@ContentID, @Subject, @Article, GETDATE());
END
GO

IF OBJECT_ID('dbo._DeleteArticleData', 'P') IS NOT NULL DROP PROCEDURE dbo._DeleteArticleData;
GO
CREATE PROCEDURE dbo._DeleteArticleData @ID INT
AS
BEGIN
    SET NOCOUNT ON;
    DELETE FROM dbo._Notice WHERE ID = @ID;
END
GO

IF OBJECT_ID('dbo._UpdateArticleData', 'P') IS NOT NULL DROP PROCEDURE dbo._UpdateArticleData;
GO
CREATE PROCEDURE dbo._UpdateArticleData
    @ID      INT,
    @Subject VARCHAR(80),
    @Article VARCHAR(1024)
AS
BEGIN
    SET NOCOUNT ON;
    UPDATE dbo._Notice SET Subject = @Subject, Article = @Article, EditDate = GETDATE() WHERE ID = @ID;
END
GO

IF OBJECT_ID('dbo._QueryUser', 'P') IS NOT NULL DROP PROCEDURE dbo._QueryUser;
GO
CREATE PROCEDURE dbo._QueryUser @szUserID VARCHAR(128)
AS
BEGIN
    SET NOCOUNT ON;
    SELECT nID, szUserID, szPassword, szName, szSSNumber1, szSSNumber2, szEmail, szAddress, nSecurity, nDivisionID, szPhone
    FROM dbo._User WITH (NOLOCK)
    WHERE @szUserID = '' OR szUserID LIKE '%' + @szUserID + '%';
END
GO

IF OBJECT_ID('dbo._GetSMLog', 'P') IS NOT NULL DROP PROCEDURE dbo._GetSMLog;
GO
CREATE PROCEDURE dbo._GetSMLog
    @Catagory TINYINT,
    @szUserID VARCHAR(128),
    @szBegin  VARCHAR(32),
    @szEnd    VARCHAR(32)
AS
BEGIN
    SET NOCOUNT ON;
    SELECT TOP 100 szUserID, Catagory, szLog, dLogDate
    FROM dbo._SMCLog WITH (NOLOCK)
    WHERE (@Catagory = 0 OR Catagory = @Catagory)
      AND (@szUserID = '' OR szUserID = @szUserID)
    ORDER BY dLogDate DESC;
END
GO

IF OBJECT_ID('dbo._GetSilkDataForGameServer', 'P') IS NOT NULL DROP PROCEDURE dbo._GetSilkDataForGameServer;
GO
CREATE PROCEDURE dbo._GetSilkDataForGameServer
    @JID      INT,
    @SilkOwn  INT OUTPUT,
    @SilkGift INT OUTPUT,
    @Mileage  INT OUTPUT
AS
BEGIN
    SET NOCOUNT ON;
    SET @SilkOwn = 0; SET @SilkGift = 0; SET @Mileage = 0;
    SELECT @SilkOwn = silk_own, @SilkGift = silk_gift, @Mileage = silk_point
    FROM dbo.SK_Silk WITH (NOLOCK) WHERE JID = @JID;
    IF @@ROWCOUNT = 0 RETURN -1;
    RETURN 0;
END
GO

-- =============================================================================
-- 3. SRO_VT_SHARD (Tables & baseline stubs required to apply & verify SQL-001..SQL-011)
-- =============================================================================
USE [SRO_VT_SHARD];
GO

IF OBJECT_ID('dbo._Items', 'U')            IS NOT NULL DROP TABLE dbo._Items;
IF OBJECT_ID('dbo._RefRentItem', 'U')      IS NOT NULL DROP TABLE dbo._RefRentItem;
IF OBJECT_ID('dbo._Char', 'U')             IS NOT NULL DROP TABLE dbo._Char;
IF OBJECT_ID('dbo._CharTrijob', 'U')       IS NOT NULL DROP TABLE dbo._CharTrijob;
IF OBJECT_ID('dbo._CharCOS', 'U')          IS NOT NULL DROP TABLE dbo._CharCOS;
IF OBJECT_ID('dbo._InvCOS', 'U')           IS NOT NULL DROP TABLE dbo._InvCOS;
IF OBJECT_ID('dbo._ItemPool', 'U')         IS NOT NULL DROP TABLE dbo._ItemPool;
IF OBJECT_ID('dbo._RentItemInfo', 'U')     IS NOT NULL DROP TABLE dbo._RentItemInfo;
IF OBJECT_ID('dbo._Guild', 'U')            IS NOT NULL DROP TABLE dbo._Guild;
IF OBJECT_ID('dbo._GuildMember', 'U')      IS NOT NULL DROP TABLE dbo._GuildMember;
IF OBJECT_ID('dbo._GPHistory', 'U')        IS NOT NULL DROP TABLE dbo._GPHistory;
IF OBJECT_ID('dbo._Schedule', 'U')         IS NOT NULL DROP TABLE dbo._Schedule;
IF OBJECT_ID('dbo._RefScheduleDefine', 'U') IS NOT NULL DROP TABLE dbo._RefScheduleDefine;
IF OBJECT_ID('dbo._TimedJob', 'U')         IS NOT NULL DROP TABLE dbo._TimedJob;
GO

CREATE TABLE dbo._Items (ID64 BIGINT IDENTITY(1,1) PRIMARY KEY, RefItemID INT NOT NULL);
CREATE TABLE dbo._RefRentItem (Service TINYINT NOT NULL, RefItemID INT NOT NULL);
CREATE TABLE dbo._Char (CharID INT IDENTITY(1,1) PRIMARY KEY, CharName16 VARCHAR(64) NOT NULL UNIQUE);
CREATE TABLE dbo._CharTrijob (CharID INT PRIMARY KEY, JobType TINYINT NOT NULL, [Level] TINYINT NOT NULL, [Exp] INT NOT NULL, Contribution INT NOT NULL, Reward INT NOT NULL);
CREATE TABLE dbo._CharCOS (ID INT IDENTITY(1,1) PRIMARY KEY, OwnerCharID INT NOT NULL);
CREATE TABLE dbo._InvCOS (COSID INT NOT NULL, Slot TINYINT NOT NULL, ItemID BIGINT NOT NULL);
CREATE TABLE dbo._ItemPool (ItemID BIGINT PRIMARY KEY, InUse TINYINT NOT NULL);
CREATE TABLE dbo._RentItemInfo (nItemDBID BIGINT PRIMARY KEY);
CREATE TABLE dbo._Guild (ID INT IDENTITY(1,1) PRIMARY KEY, Name VARCHAR(64) NOT NULL UNIQUE);
CREATE TABLE dbo._GuildMember (GuildID INT NOT NULL, CharID INT NOT NULL, CharName VARCHAR(64) NOT NULL, Nickname VARCHAR(64) NULL);
CREATE TABLE dbo._GPHistory (ID INT IDENTITY(1,1) PRIMARY KEY, GuildID INT NOT NULL, UsedTime DATETIME NOT NULL DEFAULT(GETDATE()), CharName VARCHAR(64) NOT NULL, UsedGP INT NOT NULL, Reason TINYINT NOT NULL);
CREATE TABLE dbo._RefScheduleDefine (ScheduleDefineIdx INT IDENTITY(1,1) PRIMARY KEY, ScheduleName VARCHAR(124) NOT NULL, Description VARCHAR(2000) NULL);
CREATE TABLE dbo._Schedule (
    ScheduleIdx INT IDENTITY(1,1) PRIMARY KEY,
    ScheduleDefineIdx INT NOT NULL,
    DateStart DATETIME NOT NULL,
    DateEnd DATETIME NOT NULL,
    MainInterval_Type INT NOT NULL,
    MainInterval_TypeDate INT NOT NULL,
    SubInterval_DayOfWeek TINYINT NOT NULL,
    SubInterval_Days TINYINT NOT NULL,
    SubInterval_Weeks TINYINT NOT NULL,
    SubInterval_Months TINYINT NOT NULL,
    SubInterval_StartTimeHour TINYINT NOT NULL,
    SubInterval_StartTimeMinute TINYINT NOT NULL,
    SubInterval_StartTimeSecond TINYINT NOT NULL,
    SubInterval_DurationSecond INT NOT NULL,
    SubInterval_RepititionTerm INT NOT NULL,
    SubInterval_MaintainTime INT NOT NULL,
    Param VARCHAR(256) NULL,
    Description VARCHAR(2000) NULL
);
CREATE TABLE dbo._TimedJob (ID INT IDENTITY(1,1) PRIMARY KEY, CharID INT NOT NULL, Category TINYINT NOT NULL, JobID INT NOT NULL, TimeToKeep INT NOT NULL);
GO

-- Stub procedures so SQL-007 & SQL-008 (which use ALTER PROCEDURE) apply cleanly
IF OBJECT_ID('dbo._ClearCOSInvItems', 'P') IS NULL EXEC('CREATE PROCEDURE dbo._ClearCOSInvItems @COSID INT AS RETURN 0');
IF OBJECT_ID('dbo._DeleteGPHistory', 'P')  IS NULL EXEC('CREATE PROCEDURE dbo._DeleteGPHistory @GuildID INT AS RETURN 0');
GO

-- Seed minimal shard rows for functional verification of SQL-001..SQL-011
INSERT INTO dbo._Char (CharName16) VALUES ('CI_Hero');
INSERT INTO dbo._CharTrijob (CharID, JobType, [Level], [Exp], Contribution, Reward) VALUES (1, 1, 1, 0, 0, 0);
INSERT INTO dbo._CharCOS (OwnerCharID) VALUES (1);
INSERT INTO dbo._InvCOS (COSID, Slot, ItemID) VALUES (1, 0, 999);
INSERT INTO dbo._Guild (Name) VALUES ('CI_Guild');
INSERT INTO dbo._GuildMember (GuildID, CharID, CharName, Nickname) VALUES (1, 1, 'CI_Hero', 'OldNick');
INSERT INTO dbo._TimedJob (CharID, Category, JobID, TimeToKeep) VALUES (1, 0, 100, 3600);
-- Insert 260 GP history rows (> 255) to verify SQL-008 TINYINT overflow fix!
DECLARE @i INT = 1;
WHILE @i <= 260
BEGIN
    INSERT INTO dbo._GPHistory (GuildID, CharName, UsedGP, Reason) VALUES (1, 'CI_Hero', 1, 0);
    SET @i = @i + 1;
END
GO
