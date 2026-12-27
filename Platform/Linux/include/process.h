#pragma once
#include <windows.h>
UINT_PTR _beginthreadex(void* pSecurity, unsigned nStackSize, unsigned (*pfn)(void*), void* pArg,
                        unsigned nFlags, unsigned* pnThreadID);
void _endthreadex(unsigned nCode) __attribute__((noreturn));
