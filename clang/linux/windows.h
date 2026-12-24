// Native Linux: Microsoft's <windows.h>; see platform.h.
#pragma once
#include <string.h>
#include "intrin.h"
#define NOWINBASEINTERLOCK   // the intrinsics do it
#define _WINSOCKAPI_   // the C library has its own select() and timeval
#include "platform.h"
#ifdef __cplusplus
struct IUnknown;
#endif
#include_next <windows.h>
#include "platform.h"
