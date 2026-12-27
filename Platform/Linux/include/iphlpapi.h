#pragma once

// The addresses of the machine's network interfaces (Win32Net.cpp).
#include <winsock2.h>

#define MIB_IF_TYPE_ETHERNET            6
#define MAX_ADAPTER_ADDRESS_LENGTH      8
typedef struct { char String[16]; } IP_ADDRESS_STRING;
typedef struct _IP_ADDR_STRING
{
    struct _IP_ADDR_STRING* Next;
    IP_ADDRESS_STRING IpAddress, IpMask;
    DWORD Context;
} IP_ADDR_STRING;
typedef struct _IP_ADAPTER_INFO
{
    struct _IP_ADAPTER_INFO* Next;
    char AdapterName[260];
    UINT AddressLength;
    BYTE Address[MAX_ADAPTER_ADDRESS_LENGTH];
    UINT Type;
    IP_ADDR_STRING IpAddressList;       // one address: an interface with more has more entries
} IP_ADAPTER_INFO;
typedef struct { DWORD dwAddr, dwIndex, dwMask, dwBCastAddr, dwReasmSize; WORD unused1, wType; } MIB_IPADDRROW;
typedef struct { DWORD dwNumEntries; MIB_IPADDRROW table[1]; } MIB_IPADDRTABLE;
DWORD GetAdaptersInfo(IP_ADAPTER_INFO* pInfo, ULONG* pulSize);
DWORD GetIpAddrTable(MIB_IPADDRTABLE* pTable, ULONG* pulSize, BOOL bOrder);
