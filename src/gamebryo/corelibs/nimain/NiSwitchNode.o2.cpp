// Functions of gamebryo/corelibs/nimain/NiSwitchNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142aeedb0
namespace ns_init_NiSwitchNode_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiSwitchNode_ms_RTTI;
extern TypeInfo NiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSwitchNode type by name.  src: STRING "NiSwitchNode"
void init_NiSwitchNode_ms_RTTI()
{
    NiRTTI_ctor(&NiSwitchNode_ms_RTTI, "NiSwitchNode", &NiNode_ms_RTTI);
}
}   // namespace ns_init_NiSwitchNode_ms_RTTI
