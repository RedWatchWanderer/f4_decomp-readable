// Functions of gamebryo/corelibs/nimain/NiObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142aee9a0
namespace ns_init_NiObject_ms_RTTI {
extern unsigned char NiObject_ms_RTTI[];
void NiRTTI_ctor(void*, const char*, int);

void init_NiObject_ms_RTTI()
{
    NiRTTI_ctor(NiObject_ms_RTTI, "NiObject", 0);
}
}   // namespace ns_init_NiObject_ms_RTTI

// @f4 0x142aee9c0
namespace ns_init_NiMainSDMObject {
extern unsigned char NiMainSDMObject[];
void NiMainSDM_ctor(void*);

void init_NiMainSDMObject()
{
    NiMainSDM_ctor(NiMainSDMObject);
}
}   // namespace ns_init_NiMainSDMObject
