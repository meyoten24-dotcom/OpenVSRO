#pragma once

// Included ahead of every source on Linux (the build's -include), before any library header.
#include <windows.h>
#include <strsafe.h>
#ifdef __cplusplus
#include <stdexcept>
#define BS_WIRE_ASSERT(e) static_assert(e, #e)
#endif
