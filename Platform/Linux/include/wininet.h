#pragma once

// The part of WinINet the servers use (Win32Inet.cpp): one HTTP request, and an FTP client that
// writes and deletes files. There is no HTTPS: such a URL is an error.
#include <windows.h>
#include <shlwapi.h>
typedef struct INTERNET_OBJECT* HINTERNET;
typedef WORD INTERNET_PORT;
#define INTERNET_OPEN_TYPE_PRECONFIG    0
#define INTERNET_OPEN_TYPE_DIRECT       1
#define INTERNET_SCHEME_FTP             1
#define INTERNET_SERVICE_FTP            1
#define INTERNET_FLAG_RELOAD            0x80000000
#define INTERNET_FLAG_EXISTING_CONNECT  0x20000000
#define INTERNET_FLAG_PASSIVE           0x08000000
#define INTERNET_FLAG_NO_CACHE_WRITE    0x04000000
#define INTERNET_FLAG_SECURE            0x00800000
#define FTP_TRANSFER_TYPE_BINARY        2
#define ERROR_INTERNET_EXTENDED_ERROR           12003
#define ERROR_INTERNET_INVALID_URL              12005
#define ERROR_INTERNET_NAME_NOT_RESOLVED        12007
#define ERROR_INTERNET_INCORRECT_HANDLE_TYPE    12018
#define ERROR_INTERNET_CANNOT_CONNECT           12029
#define ERROR_INTERNET_CONNECTION_ABORTED       12030
#define ERROR_INTERNET_SECURITY_CHANNEL_ERROR   12157
typedef struct
{
    DWORD dwStructSize;
    LPSTR lpszScheme;       DWORD dwSchemeLength;
    int   nScheme;
    LPSTR lpszHostName;     DWORD dwHostNameLength;
    INTERNET_PORT nPort;
    LPSTR lpszUserName;     DWORD dwUserNameLength;
    LPSTR lpszPassword;     DWORD dwPasswordLength;
    LPSTR lpszUrlPath;      DWORD dwUrlPathLength;
    LPSTR lpszExtraInfo;    DWORD dwExtraInfoLength;
} URL_COMPONENTSA;
HINTERNET InternetOpenA(LPCSTR pszAgent, DWORD nType, LPCSTR pszProxy, LPCSTR pszBypass, DWORD dwFlags);
HINTERNET InternetOpenUrlA(HINTERNET hInternet, LPCSTR pszURL, LPCSTR pszHeaders, DWORD cch, DWORD dwFlags, DWORD_PTR dw);
BOOL      InternetQueryDataAvailable(HINTERNET hFile, LPDWORD pdwAvailable, DWORD dwFlags, DWORD_PTR dw);
BOOL      InternetReadFile(HINTERNET hFile, LPVOID pBuffer, DWORD nBytes, LPDWORD pdwRead);
BOOL      InternetWriteFile(HINTERNET hFile, LPCVOID pBuffer, DWORD nBytes, LPDWORD pdwWritten);
BOOL      InternetCloseHandle(HINTERNET h);
BOOL      InternetCrackUrlA(LPCSTR pszURL, DWORD cch, DWORD dwFlags, URL_COMPONENTSA* p);
BOOL      InternetGetLastResponseInfoA(LPDWORD pdwError, LPSTR psz, LPDWORD pcch);
HINTERNET InternetConnectA(HINTERNET hInternet, LPCSTR pszHost, INTERNET_PORT nPort, LPCSTR pszUser, LPCSTR pszPassword,
                           DWORD nService, DWORD dwFlags, DWORD_PTR dw);
BOOL      FtpSetCurrentDirectoryA(HINTERNET hFtp, LPCSTR pszDir);
BOOL      FtpDeleteFileA(HINTERNET hFtp, LPCSTR pszFile);
HINTERNET FtpOpenFileA(HINTERNET hFtp, LPCSTR pszFile, DWORD dwAccess, DWORD dwFlags, DWORD_PTR dw);
