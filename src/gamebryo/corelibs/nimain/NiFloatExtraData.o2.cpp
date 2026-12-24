// Functions of gamebryo/corelibs/nimain/NiFloatExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142aeff00
namespace ns_init_NiFloatExtraData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiFloatExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatExtraData type by name.  src: STRING "NiFloatExtraData"
void init_NiFloatExtraData_ms_RTTI()
{
    NiRTTI_ctor(&NiFloatExtraData_ms_RTTI, "NiFloatExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_NiFloatExtraData_ms_RTTI
