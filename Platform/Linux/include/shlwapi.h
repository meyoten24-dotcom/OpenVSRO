#pragma once
#include <windows.h>
#define URL_ESCAPE_SEGMENT_ONLY 0x2000
HRESULT UrlEscapeA(LPCSTR psz, LPSTR pszOut, DWORD* pcch, DWORD dwFlags);      // Win32Inet.cpp
