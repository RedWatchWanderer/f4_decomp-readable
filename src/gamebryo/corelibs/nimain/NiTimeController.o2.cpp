// Functions of gamebryo/corelibs/nimain/NiTimeController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142aeed40
namespace ns_init_NiTimeController_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTimeController_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTimeController type by name.  src: STRING "NiTimeController"
void init_NiTimeController_ms_RTTI()
{
    NiRTTI_ctor(&NiTimeController_ms_RTTI, "NiTimeController", &NiObject_ms_RTTI);
}
}   // namespace ns_init_NiTimeController_ms_RTTI
