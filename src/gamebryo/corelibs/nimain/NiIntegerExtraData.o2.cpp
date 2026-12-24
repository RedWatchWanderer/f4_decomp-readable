// Functions of gamebryo/corelibs/nimain/NiIntegerExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142aef220
namespace ns_init_NiIntegerExtraData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiIntegerExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiIntegerExtraData type by name.  src: STRING "NiIntegerExtraData"
void init_NiIntegerExtraData_ms_RTTI()
{
    NiRTTI_ctor(&NiIntegerExtraData_ms_RTTI, "NiIntegerExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_NiIntegerExtraData_ms_RTTI
