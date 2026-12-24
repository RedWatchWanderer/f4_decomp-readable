// Functions of gamebryo/corelibs/nimain/NiParticlesData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142aeff70
namespace ns_init_NiParticlesData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiParticlesData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiParticlesData type by name.  src: STRING "NiParticlesData"
void init_NiParticlesData_ms_RTTI()
{
    NiRTTI_ctor(&NiParticlesData_ms_RTTI, "NiParticlesData", &NiObject_ms_RTTI);
}
}   // namespace ns_init_NiParticlesData_ms_RTTI
