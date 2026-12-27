#pragma once

#include <windows.h>
#include "SSnmpVarBind.h"

// The list handed to SnmpExtensionQuery: the array and its count.
#pragma pack(push, 4)
struct SSnmpVarBindList
{
    SSnmpVarBind* pList;     // +0x00
    UINT          count;     // +0x04
};
#pragma pack(pop)
