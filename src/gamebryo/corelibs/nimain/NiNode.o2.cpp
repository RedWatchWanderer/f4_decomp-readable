// Functions of gamebryo/corelibs/nimain/NiNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142aeea10
namespace ns_init_NiNode_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiNode_ms_RTTI;
extern TypeInfo NiAVObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiNode type by name.  src: STRING "NiNode"
void init_NiNode_ms_RTTI()
{
    NiRTTI_ctor(&NiNode_ms_RTTI, "NiNode", &NiAVObject_ms_RTTI);
}
}   // namespace ns_init_NiNode_ms_RTTI
