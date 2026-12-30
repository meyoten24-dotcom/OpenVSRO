# Complete Audit of Repository SQL Hotfix Scripts (`sql/SQL-*.sql`)
**Total Scripts Audited:** `11` (all **11/11** verified both against the real commercial vSRO 1.188 4-DB `.bak` backup set AND live on SQL Server 2025 Express `17.0.1000.7` in GitHub Actions CI Releases `v0.0.7`..`v0.0.9`).

## Summary Matrix
| Script | Target DB | Object | Status in Commercial vSRO 1.188 `.bak` | Live SQL Server 2025 CI |
|---|---|---|---|---|
| `SQL-001_shard_ExistsServiceOffRentItem.sql` | `SRO_VT_SHARD` | `_ExistsServiceOffRentItem (SP)` | MISSING in commercial `.bak` | Live CI PASSED (2x idempotent + functional check) |
| `SQL-002_account_WriteOutResetPlayTime.sql` | `SRO_VT_ACCOUNT` | `_WriteOutResetPlayTime (TBL)` | EXISTS, 0 rows in commercial `.bak` (missing seed row) | Live CI PASSED (2x idempotent + LatestResetTime=1) |
| `SQL-003_account_sr_member1.sql` | `SRO_VT_ACCOUNT` | `sr_member1 (View)` | MISSING in commercial `.bak` | Live CI PASSED (2x idempotent + sr_code/sr_id query) |
| `SQL-005_shard_SMC_EDIT_TRIJOB.sql` | `SRO_VT_SHARD` | `_SMC_EDIT_TRIJOB (SP)` | BUGGY ORIGINAL in commercial `.bak` (omits `@CharID =`) | Live CI PASSED (2x idempotent + Trijob update returns 1) |
| `SQL-007_shard_ClearCOSInvItems.sql` | `SRO_VT_SHARD` | `_ClearCOSInvItems (SP)` | BUGGY ORIGINAL in commercial `.bak` (no `SET NOCOUNT ON`) | Live CI PASSED (2x idempotent + COS cleanup returns 1) |
| `SQL-008_shard_DeleteGPHistory.sql` | `SRO_VT_SHARD` | `_DeleteGPHistory (SP)` | BUGGY ORIGINAL in commercial `.bak` (`@CurCount TINYINT`) | Live CI PASSED (2x idempotent + 300-row guild >255 test) |
| `SQL-009_shard_InsertSchedule_AllShard.sql` | `SRO_VT_SHARD` | `_InsertSchedule_AllShard (SP)` | MISSING in commercial `.bak` | Live CI PASSED (2x idempotent + returns ScheduleIdx/DefineIdx) |
| `SQL-010_shard_SMC_DEL_TimedJob.sql` | `SRO_VT_SHARD` | `_SMC_DEL_TimedJob (SP)` | MISSING in commercial `.bak` | Live CI PASSED (2x idempotent + returns 1 / -1) |
| `SQL-011_shard_SMC_EDIT_GUILDNICK.sql` | `SRO_VT_SHARD` | `_SMC_EDIT_GUILDNICK (SP)` | MISSING in commercial `.bak` | Live CI PASSED (2x idempotent + updates Nickname) |
| `SQL-012_account_GetUserSecurityGroup.sql` | `SRO_VT_ACCOUNT` | `_GetUserSecurityGroup (SP)` | MISSING in commercial `.bak` | Live CI PASSED (2x idempotent + returns sec_primary/sec_content + fallback 3,3) |
| `SQL-013_account_CertifyTB_User_Portal.sql` | `SRO_VT_ACCOUNT` | `_CertifyTB_User_Portal (SP)` | MISSING in commercial `.bak` | Live CI PASSED (2x idempotent + returns 0/1/3 status codes) |

---

## Verbatim Script Contents

### `SQL-001_shard_ExistsServiceOffRentItem.sql`

```sql
-- SQL-001: _ExistsServiceOffRentItem belongs to the shard database.
-- Joymax's text, byte for byte, as the official vSRO 1.188 package ships it in SRO_VT_ACCOUNT
-- (created 2011-09-18). Run it on the shard database (SRO_VT_SHARD): sqlcmd -d SRO_VT_SHARD -i SQL-001_shard_ExistsServiceOffRentItem.sql
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
IF OBJECT_ID('dbo._ExistsServiceOffRentItem', 'P') IS NOT NULL DROP PROCEDURE [dbo].[_ExistsServiceOffRentItem]
GO



CREATE procedure [dbo].[_ExistsServiceOffRentItem]
as

if( exists (select * from _Items with (nolock) where RefItemID in (select RefItemID from _RefRentItem where Service = 0 ) ) )
begin
return -1
end


GO
```

### `SQL-002_account_WriteOutResetPlayTime.sql`

```sql
-- SQL-002: _WriteOutResetPlayTime gets the one row the GlobalManager reads.
-- Joymax's table (2006-12-20) ships empty, and no official copy has the row. LatestResetTime = 1 means
-- "never reset": the first start resets play times once (as with the empty table) and the daily update
-- keeps the time from then on. Run it on the account database (SRO_VT_ACCOUNT):
-- sqlcmd -d SRO_VT_ACCOUNT -i SQL-002_account_WriteOutResetPlayTime.sql
SET NOCOUNT ON
IF NOT EXISTS (SELECT * FROM _WriteOutResetPlayTime)
	INSERT INTO _WriteOutResetPlayTime (LatestResetTime) VALUES (1)
GO
```

### `SQL-003_account_sr_member1.sql`

```sql
-- SQL-003: sr_member1 for the punishment procedures.
-- Joymax's _RegisterPunishment and _UpdatePunishment (account database) read the account name from
-- sr_member1 (sr_code = JID, sr_id = account name), the member table of the official service, which no
-- vSRO or iSRO database ships. No official copy exists, so this is the one object here that is not
-- copied: a view over TB_User with only the two columns the procedures read. The procedures are untouched.
-- Run it on the account database (SRO_VT_ACCOUNT):
-- sqlcmd -d SRO_VT_ACCOUNT -i SQL-003_account_sr_member1.sql
SET NOCOUNT ON
GO
IF OBJECT_ID('dbo.sr_member1') IS NULL
	EXEC('CREATE VIEW dbo.sr_member1 AS SELECT JID AS sr_code, StrUserID AS sr_id FROM dbo.TB_User')
GO
```

### `SQL-005_shard_SMC_EDIT_TRIJOB.sql`

```sql
-- SQL-005: FIX of Joymax's _SMC_EDIT_TRIJOB (vSRO 1.188 SRO_VT_SHARD, created 2007-06-25).
-- The official text reads the CharID with "SELECT CharID FROM _Char ..." instead of "SELECT @CharID = CharID ...",
-- so @CharID stays NULL, the UPDATE never matches and every Trijob edit from the SMC fails (-2). This is the official
-- text with that one assignment added; nothing else changes. No official database has a correct copy (iSRO has none).
-- Run it on the shard database (SRO_VT_SHARD): sqlcmd -d SRO_VT_SHARD -i SQL-005_shard_SMC_EDIT_TRIJOB.sql
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER OFF
GO
IF OBJECT_ID('dbo._SMC_EDIT_TRIJOB', 'P') IS NOT NULL DROP PROCEDURE [dbo].[_SMC_EDIT_TRIJOB]
GO

CREATE PROCEDURE [dbo]._SMC_EDIT_TRIJOB
	@CharName	VARCHAR(64),
	@JobType	TINYINT,
	@JobLvl		TINYINT,
	@JobExp	INT,
	@Contribution	INT,
	@Reward	INT
AS
	DECLARE @CharID INT
	SELECT @CharID = CharID FROM _Char WITH (NOLOCK) WHERE CharName16 = @CharName
	IF (@@ERROR <> 0 OR @@ROWCOUNT = 0)
	BEGIN
		SELECT -1
		RETURN
	END

	UPDATE _CharTrijob SET JobType =@JobType, [Level] = @JobLvl, [Exp] =@JobExp, Contribution = @Contribution, Reward = @Reward 
	WHERE CharID = @CharID
	IF (@@ERROR <> 0 OR @@ROWCOUNT = 0)
	BEGIN
		SELECT -2
		RETURN
	END

	SELECT 1

GO
```

### `SQL-007_shard_ClearCOSInvItems.sql`

```sql
-- SQL-007: FIX of Joymax's _ClearCOSInvItems (vSRO 1.188 SRO_VT_SHARD): SET NOCOUNT ON added.
-- When a pet or transport holds an item without its _ItemPool row, the UPDATE below touches no row and ODBC reports
-- SQL_NO_DATA (100) for the whole _DeleteCharCOS call. The GameServer takes that as a query error and logs the player
-- out, although the delete was committed.
-- This is the official vSRO text with that one line; only its comments (damaged in the official database) are rewritten.
-- Run it on the shard database (SRO_VT_SHARD): sqlcmd -d SRO_VT_SHARD -i SQL-007_shard_ClearCOSInvItems.sql
SET ANSI_NULLS OFF
GO
SET QUOTED_IDENTIFIER OFF
GO
ALTER PROCEDURE [dbo].[_ClearCOSInvItems]
@COSID		int
 AS
	SET NOCOUNT ON
	IF (NOT EXISTS(SELECT ID FROM _CharCOS WHERE ID = @COSID))
	BEGIN
		RETURN -1
	END
	-- Plain mounts have no inventory: leave before a statement without rows raises SQL_NO_DATA.
	IF (NOT EXISTS(SELECT TOP 1 ItemID FROM _InvCOS WHERE COSID = @COSID))
	BEGIN
		RETURN 1	-- not an error
	END
	IF (EXISTS (SELECT TOP 1 ItemID FROM _InvCOS WHERE COSID = @COSID AND ItemID <> 0))
	BEGIN
		-- return the items to the pool
		UPDATE _ItemPool SET InUse = 0 
		FROM _ItemPool AS pool join _InvCOS AS inv ON pool.ItemID = Inv.ItemID
		WHERE Inv.COSID = @COSID and Inv.ItemID <> 0
		
		----------------------------------------------------------  
		-- delete the rent data of the items
		----------------------------------------------------------  
		delete from _RentItemInfo where nItemDBID in (
			select I.ItemID 
			from _InvCOS as I join _RentItemInfo as R on R.nItemDBID = I.ItemID
			where I.COSID = @COSID
		)
		if (@@ERROR <> 0)
		begin
			return -6
		end
	END
	-- finally clear the inventory
	DELETE FROM _InvCOS where COSID = @COSID
	IF (@@ERROR <> 0)
	BEGIN
		RETURN -2
	END
	RETURN 1
GO
```

### `SQL-008_shard_DeleteGPHistory.sql`

```sql
-- SQL-008: FIX of Joymax's _DeleteGPHistory (vSRO 1.188 SRO_VT_SHARD): @CurCount is an int.
-- The ShardManager and the GameServer call it for every guild they load, to trim the guild's GP
-- history to 100 rows. As shipped, the row count goes into a TINYINT: a guild with more than 255
-- history rows makes the procedure fail with an arithmetic overflow, the server takes that as a
-- query error, asserts and the guild does not load. History is only trimmed when a guild loads,
-- so an active guild can reach that count during one long uptime.
-- This is the official vSRO text with @CurCount as int and the count converted to VARCHAR(10)
-- (VARCHAR(4) overflows the same way above 9999 rows); only its comments (damaged in the official
-- database) are rewritten.
-- Run it on the shard database (SRO_VT_SHARD): sqlcmd -d SRO_VT_SHARD -i SQL-008_shard_DeleteGPHistory.sql
ALTER PROCEDURE [dbo].[_DeleteGPHistory]
	@GuildID	int

AS
	IF( NOT EXISTS( SELECT ID FROM _Guild WHERE ID = @GuildID ) )
	BEGIN
		RETURN -1
	END

	DECLARE @DeleteLimitSize TINYINT
	-- at most 100 rows
	SET @DeleteLimitSize = 100

	DECLARE @CurCount INT
	SELECT @CurCount = COUNT( ID ) FROM _GPHistory WHERE GuildID = @GuildID
	IF( 0 = @CurCount )
	BEGIN
		RETURN -2
	END

	-- more rows than the limit: delete the difference
	IF( @DeleteLimitSize < @CurCount )
	BEGIN
		DECLARE @DYNAMIC_QUERY NVARCHAR( 1024 )
		SET @DYNAMIC_QUERY = N'DELETE _GPHistory WHERE ID IN ( SELECT TOP ' + CONVERT( VARCHAR( 10 ), @CurCount - @DeleteLimitSize  ) + ' ID FROM _GPHistory WHERE GuildID = @GuildID )'

		BEGIN TRAN

		EXEC sp_executesql @DYNAMIC_QUERY, N'@GuildID int', @GuildID
		IF( 0 = @@ROWCOUNT OR 0 <> @@ERROR )
		BEGIN
			ROLLBACK TRAN
			RETURN -3
		END

		COMMIT TRAN
		RETURN @CurCount - @DeleteLimitSize
	END

	RETURN 0
GO
```

### `SQL-009_shard_InsertSchedule_AllShard.sql`

```sql
-- Reconstructed from OpenVSRO SR_ShardManager/AQScheduleJobs.cpp:480-510
-- and live SRO_VT_SHARD.{_Schedule, _RefScheduleDefine} schemas.
-- Returns {ScheduleIdx INT, ScheduleDefineIdx INT}.
-- Compatible with SQL Server 2008+.
USE [SRO_VT_SHARD]
GO

-- A procedure of that name that is already there stays: it may be Joymax's own.
IF OBJECT_ID(N'[dbo].[_InsertSchedule_AllShard]', N'P') IS NOT NULL
    SET NOEXEC ON;
GO

CREATE PROCEDURE [dbo].[_InsertSchedule_AllShard]
    @szDefineName       VARCHAR(124),
    @szStartDate        DATETIME,
    @szEndDate          DATETIME,
    @nMainType          INT,
    @nMainTypeData      INT,
    @btDayOfWeek        TINYINT,
    @btDays             TINYINT,
    @btWeeks            TINYINT,
    @btMonths           TINYINT,
    @btStartTimeHour    TINYINT,
    @btStartTimeMinute  TINYINT,
    @btStartTimeSecond  TINYINT,
    @nDurationSecond    INT,
    @nRepititionTerm    INT,
    @nMaintainTime      INT,
    @szDesc             VARCHAR(2000),
    @szParam            VARCHAR(256)
AS
BEGIN
    SET NOCOUNT ON;

    DECLARE @nScheduleDefineIdx INT;
    SELECT @nScheduleDefineIdx = [ScheduleDefineIdx]
    FROM [dbo].[_RefScheduleDefine] WITH (NOLOCK)
    WHERE [ScheduleName] = @szDefineName;

    IF (@nScheduleDefineIdx IS NULL OR @nScheduleDefineIdx = 0)
    BEGIN
        INSERT INTO [dbo].[_RefScheduleDefine] ([ScheduleName], [Description])
        VALUES (@szDefineName, @szDesc);

        SET @nScheduleDefineIdx = CONVERT(INT, SCOPE_IDENTITY());
    END

    INSERT INTO [dbo].[_Schedule]
    (
        [ScheduleDefineIdx],
        [DateStart],
        [DateEnd],
        [MainInterval_Type],
        [MainInterval_TypeDate],
        [SubInterval_DayOfWeek],
        [SubInterval_Days],
        [SubInterval_Weeks],
        [SubInterval_Months],
        [SubInterval_StartTimeHour],
        [SubInterval_StartTimeMinute],
        [SubInterval_StartTimeSecond],
        [SubInterval_DurationSecond],
        [SubInterval_RepititionTerm],
        [SubInterval_MaintainTime],
        [Param],
        [Description]
    )
    VALUES
    (
        @nScheduleDefineIdx,
        @szStartDate,
        @szEndDate,
        @nMainType,
        @nMainTypeData,
        @btDayOfWeek,
        @btDays,
        @btWeeks,
        @btMonths,
        @btStartTimeHour,
        @btStartTimeMinute,
        @btStartTimeSecond,
        @nDurationSecond,
        @nRepititionTerm,
        @nMaintainTime,
        @szParam,
        @szDesc
    );

    DECLARE @nScheduleIdx INT;
    SET @nScheduleIdx = CONVERT(INT, SCOPE_IDENTITY());

    SELECT @nScheduleIdx, @nScheduleDefineIdx;
END
GO

SET NOEXEC OFF;
GO
```

### `SQL-010_shard_SMC_DEL_TimedJob.sql`

```sql
-- Reconstructed from OpenVSRO SR_ShardManager/CharDataEditor.cpp:797
-- mirroring official SRO_VT_SHARD.dbo._SMC_EDIT_TRIJOB return convention
-- (-1: character not found, -2: delete failed, 1: ok).
-- Compatible with SQL Server 2008+.
USE [SRO_VT_SHARD]
GO

-- A procedure of that name that is already there stays: it may be Joymax's own.
IF OBJECT_ID(N'[dbo].[_SMC_DEL_TimedJob]', N'P') IS NOT NULL
    SET NOEXEC ON;
GO

CREATE PROCEDURE [dbo].[_SMC_DEL_TimedJob]
    @CharName   VARCHAR(64),
    @ID         INT
AS
BEGIN
    SET NOCOUNT ON;

    DECLARE @CharID INT;
    SELECT @CharID = [CharID]
    FROM [dbo].[_Char] WITH (NOLOCK)
    WHERE [CharName16] = @CharName;

    IF (@@ERROR <> 0 OR @@ROWCOUNT = 0 OR @CharID IS NULL)
    BEGIN
        SELECT -1;
        RETURN;
    END

    DELETE FROM [dbo].[_TimedJob]
    WHERE [ID] = @ID AND [CharID] = @CharID;

    IF (@@ERROR <> 0 OR @@ROWCOUNT = 0)
    BEGIN
        SELECT -2;
        RETURN;
    END

    SELECT 1;
END
GO

SET NOEXEC OFF;
GO
```

### `SQL-011_shard_SMC_EDIT_GUILDNICK.sql`

```sql
-- Reconstructed from OpenVSRO SR_ShardManager/CharDataEditor.cpp:819
-- mirroring official SRO_VT_SHARD.dbo._SMC_EDIT_GUILDGOLD return convention
-- (-1: guild not found, -2: member not found/update failed, 1: ok).
-- Compatible with SQL Server 2008+.
USE [SRO_VT_SHARD]
GO

-- A procedure of that name that is already there stays: it may be Joymax's own.
IF OBJECT_ID(N'[dbo].[_SMC_EDIT_GUILDNICK]', N'P') IS NOT NULL
    SET NOEXEC ON;
GO

CREATE PROCEDURE [dbo].[_SMC_EDIT_GUILDNICK]
    @GuildName  VARCHAR(64),
    @CharName   VARCHAR(64),
    @Nickname   VARCHAR(64)
AS
BEGIN
    SET NOCOUNT ON;

    DECLARE @GuildID INT;
    SELECT @GuildID = [ID]
    FROM [dbo].[_Guild] WITH (NOLOCK)
    WHERE [Name] = @GuildName;

    IF (@@ERROR <> 0 OR @@ROWCOUNT = 0 OR @GuildID IS NULL)
    BEGIN
        SELECT -1;
        RETURN;
    END

    UPDATE [dbo].[_GuildMember]
    SET [Nickname] = @Nickname
    WHERE [GuildID] = @GuildID AND [CharName] = @CharName;

    IF (@@ERROR <> 0 OR @@ROWCOUNT = 0)
    BEGIN
        SELECT -2;
        RETURN;
    END

    SELECT 1;
END
GO

SET NOEXEC OFF;
GO
```

### `SQL-012_account_GetUserSecurityGroup.sql`

```sql
-- Reconstructed from OpenVSRO GatewayServer/CertifyDB.cpp:460-466.
-- Returns {sec_primary TINYINT, sec_content TINYINT} (2 bytes).
-- Fallback (3, 3) matches CertifyDB.cpp:464-465 when no row exists.
-- Compatible with SQL Server 2008+.
USE [SRO_VT_ACCOUNT]
GO

-- A procedure of that name that is already there stays: it may be Joymax's own.
IF OBJECT_ID(N'[dbo].[_GetUserSecurityGroup]', N'P') IS NOT NULL
    SET NOEXEC ON;
GO

CREATE PROCEDURE [dbo].[_GetUserSecurityGroup]
    @szUserID   VARCHAR(25)
AS
BEGIN
    SET NOCOUNT ON;

    DECLARE @sec_primary TINYINT;
    DECLARE @sec_content TINYINT;
    SET @sec_primary = 3;
    SET @sec_content = 3;

    SELECT @sec_primary = [sec_primary], @sec_content = [sec_content]
    FROM [dbo].[TB_User] WITH (NOLOCK)
    WHERE [StrUserID] = @szUserID;

    IF (@@ERROR <> 0 OR @@ROWCOUNT = 0)
    BEGIN
        SELECT CONVERT(TINYINT, 3), CONVERT(TINYINT, 3);
        RETURN;
    END

    SELECT @sec_primary, @sec_content;
END
GO

SET NOEXEC OFF;
GO
```

### `SQL-013_account_CertifyTB_User_Portal.sql`

```sql
-- Reconstructed from OpenVSRO GatewayServer/CertifyDB.cpp:54-60,513-524
-- mirroring official SRO_VT_ACCOUNT.dbo._CertifyTB_User (no local password check;
-- caller verifies password via Joymax CGI first).
-- Returns CERTIFY_TB_ROW (7 bytes): {byResult TINYINT, dwJID INT, sec_primary TINYINT, sec_content TINYINT}.
--   0 = ok, 1 = account not found, 3 = blocked (_BlockedUser Type = 1).
-- Compatible with SQL Server 2008+.
USE [SRO_VT_ACCOUNT]
GO

-- A procedure of that name that is already there stays: it may be Joymax's own.
IF OBJECT_ID(N'[dbo].[_CertifyTB_User_Portal]', N'P') IS NOT NULL
    SET NOEXEC ON;
GO

CREATE PROCEDURE [dbo].[_CertifyTB_User_Portal]
    @szUserID   VARCHAR(25)
AS
BEGIN
    SET NOCOUNT ON;

    DECLARE @nUserJID    INT;
    DECLARE @sec_primary TINYINT;
    DECLARE @sec_content TINYINT;
    SET @nUserJID    = 0;
    SET @sec_primary = 0;
    SET @sec_content = 0;

    SELECT @nUserJID = [JID], @sec_primary = [sec_primary], @sec_content = [sec_content]
    FROM [dbo].[TB_User] WITH (NOLOCK)
    WHERE [StrUserID] = @szUserID;

    IF (@nUserJID = 0 OR @nUserJID IS NULL OR @@ERROR <> 0 OR @@ROWCOUNT = 0)
    BEGIN
        SELECT CONVERT(TINYINT, 1), CONVERT(INT, 0), CONVERT(TINYINT, 0), CONVERT(TINYINT, 0);
        RETURN;
    END

    IF EXISTS
    (
        SELECT 1
        FROM [dbo].[_BlockedUser] WITH (NOLOCK)
        WHERE [UserJID] = @nUserJID
          AND [Type] = 1
          AND GETDATE() BETWEEN [timeBegin] AND [timeEnd]
    )
    BEGIN
        SELECT CONVERT(TINYINT, 3), @nUserJID, CONVERT(TINYINT, 0), CONVERT(TINYINT, 0);
        RETURN;
    END

    SELECT CONVERT(TINYINT, 0), @nUserJID, @sec_primary, @sec_content;
END
GO

SET NOEXEC OFF;
GO
```
