#pragma once

#include <windows.h>

// ---------------------------------------------------------------------------------------------
// SNMP records of the adapter enumeration (0xB41CA0..0xB41EF0). inetmib1.dll reads and writes them
// as the records of snmp.h (SnmpVarBindList, SnmpVarBind, AsnAny), which are packed to 4 bytes: the
// same here, else a 64-bit pointer moves the members (checked in SNetSnmpExtension.cpp).
// ---------------------------------------------------------------------------------------------

// The {length, elements} pair of an object identifier (AsnObjectIdentifier).
#pragma pack(push, 4)
struct SSnmpObjectId
{
    UINT  length;            // +0x00
    UINT* ids;               // +0x04
};
#pragma pack(pop)
