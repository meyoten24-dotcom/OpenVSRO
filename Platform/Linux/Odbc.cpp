// ODBC: what the driver manager of Windows does and unixODBC does not.
#include <windows.h>
#include <sqlext.h>
#include <string>
#undef SQLDriverConnect
#undef SQLExecDirect

// With DRIVER and DSN in one connection string the first one counts. unixODBC always takes DSN, and
// the connection strings of the vSRO databases have both.
static std::string FirstOfDriverAndDsn(const std::string& strIn)
{
    std::string strOut;
    bool bDriver = false;
    for (size_t i = 0; i < strIn.size();)
    {
        size_t nEnd = i, nEqual = std::string::npos;
        for (; nEnd < strIn.size() && strIn[nEnd] != ';'; ++nEnd)
        {
            if (strIn[nEnd] != '=' || nEqual != std::string::npos)
                continue;
            nEqual = nEnd;
            if (strIn[nEnd + 1] == '{')     // a value in braces may have a ';'; "}}" is one '}'
            {
                size_t n = nEnd + 2;
                while (n < strIn.size() && (strIn[n] != '}' || strIn[n + 1] == '}'))
                    n += strIn[n] == '}' ? 2 : 1;
                if (n < strIn.size())
                    nEnd = n;
            }
        }
        std::string strKey = strIn.substr(i, nEqual == std::string::npos ? nEnd - i : nEqual - i);
        strKey.erase(0, strKey.find_first_not_of(" \t"));
        strKey.erase(strKey.find_last_not_of(" \t") + 1);
        bDriver |= lstrcmpiA(strKey.c_str(), "DRIVER") == 0;
        if (!bDriver || lstrcmpiA(strKey.c_str(), "DSN") != 0)
            strOut += strIn.substr(i, nEnd - i) + ";";
        i = nEnd + 1;
    }
    return strOut;
}

SQLRETURN BS_SQLDriverConnect(SQLHDBC hDbc, SQLHWND hWnd, SQLCHAR* pszIn, SQLSMALLINT cbIn, SQLCHAR* pszOut,
                              SQLSMALLINT cbOutMax, SQLSMALLINT* pcbOut, SQLUSMALLINT nCompletion)
{
    std::string str = cbIn == SQL_NTS ? std::string((const char*)pszIn)
                                      : std::string((const char*)pszIn, cbIn);
    str = FirstOfDriverAndDsn(str);
    // The driver of Windows turns varchar columns into the ANSI code page; FreeTDS takes a setting.
    if (!strcasestr(str.c_str(), "ClientCharset"))
        str += "ClientCharset=CP" + std::to_string(GetACP()) + ";";
    SQLRETURN nResult = SQLDriverConnect(hDbc, hWnd, (SQLCHAR*)str.c_str(), SQL_NTS, pszOut, cbOutMax,
                                         pcbOut, nCompletion);
    if (!SQL_SUCCEEDED(nResult))
    {
        // The servers only say that there is no connection. A missing driver is the usual reason here.
        SQLCHAR szState[6] = "", szText[512] = "";
        SQLINTEGER nError = 0;
        SQLSMALLINT cbText = 0;
        SQLGetDiagRec(SQL_HANDLE_DBC, hDbc, 1, szState, &nError, szText, sizeof(szText), &cbText);
        fprintf(stderr, "ODBC %s: %s\n", (char*)szState, (char*)szText);
    }
    return nResult;
}

// The result of a statement as the driver of Windows gives it: SQL_NO_DATA when it is an UPDATE or
// DELETE that found no row, SQL_SUCCESS when there is nothing to count (SET NOCOUNT ON, BEGIN TRAN,
// CREATE). FreeTDS answers both the other way round. A procedure whose first statement finds no row
// stays SQL_SUCCESS here: FreeTDS does not report that statement.
SQLRETURN BS_SQLExecDirect(SQLHSTMT hStmt, SQLCHAR* pszSql, SQLINTEGER cbSql)
{
    SQLRETURN nResult = SQLExecDirect(hStmt, pszSql, cbSql);
    if (!SQL_SUCCEEDED(nResult) && nResult != SQL_NO_DATA)
        return nResult;
    SQLSMALLINT nColumns = 0;
    SQLLEN nRows = 0;
    if (!SQL_SUCCEEDED(SQLNumResultCols(hStmt, &nColumns)) || nColumns != 0
        || !SQL_SUCCEEDED(SQLRowCount(hStmt, &nRows)))
        return nResult;
    if (nRows == 0)
        return SQL_NO_DATA;
    return nResult == SQL_NO_DATA ? SQL_SUCCESS : nResult;
}
