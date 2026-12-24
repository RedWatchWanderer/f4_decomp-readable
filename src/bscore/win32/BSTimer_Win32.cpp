// Functions of bscore/win32/BSTimer_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <stddef.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141b1a0f0
namespace ns_BSTimer_Init {
extern uint64_t BSTimer_uiFrequency;

void BSTimer_Init(uint64_t *argument1,uint32_t argument2)

{

  uint64_t uStackX_8;

  if (BSTimer_uiFrequency == 0) {

    QueryPerformanceFrequency((LARGE_INTEGER*)(&uStackX_8));

    BSTimer_uiFrequency = uStackX_8;

  }

  uStackX_8 = 0;

  QueryPerformanceCounter((LARGE_INTEGER*)(&uStackX_8));

  *argument1 = uStackX_8;

  *(uint32_t *)(argument1 + 7) = 0;

  argument1[1] = 0;

  argument1[2] = 0;

  argument1[3] = 0;

  if (argument2 == 0) {

    uStackX_8 = 0;

    QueryPerformanceCounter((LARGE_INTEGER*)(&uStackX_8));

    argument1[4] = ((uStackX_8 - *argument1) * 1000) / BSTimer_uiFrequency & 0xffffffff;

  }

  else {

    argument1[4] = (uint64_t)argument2;

  }

  *(uint8_t *)((int64_t)argument1 + 0x3c) = 0;

  return;

}
}   // namespace ns_BSTimer_Init

// @f4 0x141b1a1a0
namespace ns_BSTimer_GetHighPrecisionTime {
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(long long* count);

// src: Windows import (QueryPerformanceCounter); the current performance counter (a member form). Name unknown.
long long BSTimer_GetHighPrecisionTime(void* unused)
{
    long long count = 0;
    QueryPerformanceCounter(&count);
    return count;
}
}   // namespace ns_BSTimer_GetHighPrecisionTime
