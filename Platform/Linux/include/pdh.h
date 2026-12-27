#pragma once

// The two performance counters of MachineManager (Win32Pdh.cpp): processor time and committed
// memory of the machine, from /proc.
#include <windows.h>
typedef LONG    PDH_STATUS;
typedef void*   PDH_HQUERY;
typedef void*   PDH_HCOUNTER;
#define PDH_FMT_LARGE   0x400
typedef struct { DWORD CStatus; union { LONG longValue; double doubleValue; LONGLONG largeValue; }; } PDH_FMT_COUNTERVALUE;
typedef struct { DWORD CStatus; FILETIME TimeStamp; LONGLONG FirstValue, SecondValue; DWORD MultiCount; } PDH_RAW_COUNTER;
typedef struct { DWORD dwFormat, count; PDH_FMT_COUNTERVALUE min, max, mean; } PDH_STATISTICS;
PDH_STATUS PdhOpenQueryA(LPCSTR pszSource, DWORD_PTR dwUser, PDH_HQUERY* phQuery);
PDH_STATUS PdhCloseQuery(PDH_HQUERY hQuery);
PDH_STATUS PdhAddCounterA(PDH_HQUERY hQuery, LPCSTR pszPath, DWORD_PTR dwUser, PDH_HCOUNTER* phCounter);
PDH_STATUS PdhCollectQueryData(PDH_HQUERY hQuery);
PDH_STATUS PdhGetFormattedCounterValue(PDH_HCOUNTER hCounter, DWORD dwFormat, LPDWORD pdwType, PDH_FMT_COUNTERVALUE* p);
PDH_STATUS PdhGetRawCounterValue(PDH_HCOUNTER hCounter, LPDWORD pdwType, PDH_RAW_COUNTER* p);
PDH_STATUS PdhComputeCounterStatistics(PDH_HCOUNTER hCounter, DWORD dwFormat, DWORD nFirst, DWORD nCount,
                                       PDH_RAW_COUNTER* pRaw, PDH_STATISTICS* p);
