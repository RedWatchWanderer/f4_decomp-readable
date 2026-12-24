// Functions of gamebryo/corelibs/nimain/NiColorExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142aefee0
namespace ns_init_NiColorExtraData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiColorExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiColorExtraData type by name.  src: STRING "NiColorExtraData"
void init_NiColorExtraData_ms_RTTI()
{
    NiRTTI_ctor(&NiColorExtraData_ms_RTTI, "NiColorExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_NiColorExtraData_ms_RTTI
