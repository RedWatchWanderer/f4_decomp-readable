// Functions of bscore/BSCoreUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x141b16930
namespace ns_BSCoreUtils_StackTrace_SetCaptureDepth {
extern unsigned int BSCoreUtils_StackTrace_uiFramesS;

// src: reasoned; stores the value, capped at 64. Name unknown.
void BSCoreUtils_StackTrace_SetCaptureDepth(unsigned int value)
{
    BSCoreUtils_StackTrace_uiFramesS = value < 0x40 ? value : 0x40;
}
}   // namespace ns_BSCoreUtils_StackTrace_SetCaptureDepth
