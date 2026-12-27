#pragma once

#include <windows.h>

// What a fault throws in a thread without a translator (_set_se_translator).
struct BSFault
{
    DWORD dwCode;       // EXCEPTION_ACCESS_VIOLATION, ...
    void* pCode;        // the instruction
    void* pData;        // the address it used
};

// The signal stack of the calling thread. The threads of CreateThread and _beginthreadex have it.
void BSFaultInitThread();
