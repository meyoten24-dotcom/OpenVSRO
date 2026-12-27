#pragma once

// The list of processes (Win32Process.cpp). A program has its Windows name, with ".exe".
#include <windows.h>
#define TH32CS_SNAPPROCESS 2
#define TH32CS_SNAPALL     15
typedef struct { DWORD dwSize, th32ProcessID, th32ParentProcessID; char szExeFile[MAX_PATH]; } PROCESSENTRY32;
HANDLE CreateToolhelp32Snapshot(DWORD dwFlags, DWORD dwProcessID);
BOOL   Process32First(HANDLE hSnapshot, PROCESSENTRY32* p);
BOOL   Process32Next(HANDLE hSnapshot, PROCESSENTRY32* p);
