// The ODBC header of the system (unixODBC), with the rules of Windows for connecting and for results.
#pragma once
#include_next <sqlext.h>

SQLRETURN BS_SQLDriverConnect(SQLHDBC hDbc, SQLHWND hWnd, SQLCHAR* pszIn, SQLSMALLINT cbIn, SQLCHAR* pszOut,
                              SQLSMALLINT cbOutMax, SQLSMALLINT* pcbOut, SQLUSMALLINT nCompletion);
#define SQLDriverConnect BS_SQLDriverConnect

SQLRETURN BS_SQLExecDirect(SQLHSTMT hStmt, SQLCHAR* pszSql, SQLINTEGER cbSql);
#define SQLExecDirect BS_SQLExecDirect
