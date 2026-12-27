#pragma once

#include <stddef.h>           // offsetof
#include "SSnmpObjectId.h"
#include "SSnmpValue.h"

#pragma pack(push, 4)
struct SSnmpVarBind
{
    SSnmpObjectId name;      // +0x00
    SSnmpValue    value;     // +0x08
};
#pragma pack(pop)
