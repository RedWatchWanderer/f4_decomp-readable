// Functions of gamebryo/corelibs/nimain/NiFloatsExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142aeff20
namespace ns_init_NiFloatsExtraData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiFloatsExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatsExtraData type by name.  src: STRING "NiFloatsExtraData"
void init_NiFloatsExtraData_ms_RTTI()
{
    NiRTTI_ctor(&NiFloatsExtraData_ms_RTTI, "NiFloatsExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_NiFloatsExtraData_ms_RTTI
