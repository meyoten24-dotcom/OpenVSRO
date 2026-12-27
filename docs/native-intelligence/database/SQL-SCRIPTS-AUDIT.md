## `SQL-001_shard_ExistsServiceOffRentItem.sql`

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

## `SQL-002_account_WriteOutResetPlayTime.sql`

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

## `SQL-003_account_sr_member1.sql`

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

## `SQL-005_shard_SMC_EDIT_TRIJOB.sql`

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

## `SQL-007_shard_ClearCOSInvItems.sql`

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

## `SQL-008_shard_DeleteGPHistory.sql`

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
