// Functions of gamebryo/corelibs/nimain/NiBooleanExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142aefe50
namespace ns_init_NiBooleanExtraData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBooleanExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBooleanExtraData type by name.  src: STRING "NiBooleanExtraData"
void init_NiBooleanExtraData_ms_RTTI()
{
    NiRTTI_ctor(&NiBooleanExtraData_ms_RTTI, "NiBooleanExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_NiBooleanExtraData_ms_RTTI
