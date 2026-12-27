#pragma once
#include <windows.h>
// Per thread: what turns a fault into a C++ exception (Fault.cpp). NULL: a BSFault is thrown.
typedef void (*_se_translator_function)(unsigned int nCode, EXCEPTION_POINTERS* pInfo);
_se_translator_function _set_se_translator(_se_translator_function pfn);
