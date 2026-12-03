/*
	Top-up badge (2026-12-02)

	One column on the account table: which top-up badge the account shows above its
	characters' names. 0 = none, 1 = Top Up 30K, 2 = Top Up 60K, 3 = Top Up 100K.
	No item and no equipment slot is used. A GM sets it in game with
	/topupbadge <character name> <0|1|2|3> (character online), or here in the DB
	(applies the next time the character enters the world).

	Run this BEFORE (or with) the new ServerAgent/ServerField. The servers also work
	without it: the read is a separate query, and if the column is missing everybody
	simply has no badge - logins are not affected.

	Database: the user DB (the one that holds dbo.UserInfo, normally RanUser).
*/

USE [RanUser]
GO

IF COL_LENGTH('dbo.UserInfo', 'UserTopupBadge') IS NULL
	ALTER TABLE dbo.UserInfo ADD UserTopupBadge TINYINT NOT NULL
		CONSTRAINT DF_UserInfo_UserTopupBadge DEFAULT (0)
GO

/*	Examples (account number from dbo.UserInfo.UserNum):
	UPDATE dbo.UserInfo SET UserTopupBadge = 1 WHERE UserNum = 12345	-- Top Up 30K
	UPDATE dbo.UserInfo SET UserTopupBadge = 0 WHERE UserNum = 12345	-- remove
*/
