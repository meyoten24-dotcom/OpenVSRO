#include "PluginWirePtr.h"

#include "BSLib/WirePtr.h"
#include "Tools/ServiceManager/Framework/ISMPlugin.h"

static DWORD (*s_pfnFromPtr)(const void* p) = NULL;
static void* (*s_pfnToPtr)(DWORD dwHandle) = NULL;

void PluginWirePtr_Init(const sPluginCreateInfo* pInfo)
{
    s_pfnFromPtr = pInfo->pfnWireHandleFromPtr;
    s_pfnToPtr = pInfo->pfnWireHandleToPtr;
}

DWORD BSWireHandle_FromPtr(const void* p)
{
    return s_pfnFromPtr(p);
}

void* BSWireHandle_ToPtr(DWORD dwHandle)
{
    return s_pfnToPtr(dwHandle);
}
