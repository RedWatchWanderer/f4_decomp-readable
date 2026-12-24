// Functions of gamebryo/corelibs/nimain/NiStringExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142aeeee0
namespace ns_init_NiStringExtraData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiStringExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiStringExtraData type by name.  src: STRING "NiStringExtraData"
void init_NiStringExtraData_ms_RTTI()
{
    NiRTTI_ctor(&NiStringExtraData_ms_RTTI, "NiStringExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_NiStringExtraData_ms_RTTI
