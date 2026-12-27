#pragma once
#include <windows.h>
#define STRSAFE_E_INSUFFICIENT_BUFFER   ((HRESULT)0x8007007A)
#define STRSAFE_E_INVALID_PARAMETER     ((HRESULT)0x80070057)
#define STRSAFE_MAX_CCH                 2147483647
HRESULT StringCchCopyA(char* pszDst, size_t cch, const char* pszSrc);
HRESULT StringCchCopyNA(char* pszDst, size_t cch, const char* pszSrc, size_t cchToCopy);
HRESULT StringCchCatA(char* pszDst, size_t cch, const char* pszSrc);
HRESULT StringCchCatNA(char* pszDst, size_t cch, const char* pszSrc, size_t cchToAppend);
HRESULT StringCchLengthA(const char* psz, size_t cchMax, size_t* pcch);
HRESULT StringCchVPrintfA(char* pszDst, size_t cch, const char* pszFormat, va_list args);
HRESULT StringCchPrintfA(char* pszDst, size_t cch, const char* pszFormat, ...);
HRESULT StringCchCopyW(wchar_t* pszDst, size_t cch, const wchar_t* pszSrc);
HRESULT StringCchLengthW(const wchar_t* psz, size_t cchMax, size_t* pcch);
#define StringCbCopyA       StringCchCopyA
#define StringCbCatA        StringCchCatA
#define StringCbPrintfA     StringCchPrintfA
#define StringCbVPrintfA    StringCchVPrintfA
