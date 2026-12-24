// Functions of gamebryo/corelibs/nimain/NiParticleMeshesData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142aeffe0
namespace ns_init_NiParticleMeshesData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiParticleMeshesData_ms_RTTI;
extern TypeInfo NiParticlesData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiParticleMeshesData type by name.  src: STRING "NiParticleMeshesData"
void init_NiParticleMeshesData_ms_RTTI()
{
    NiRTTI_ctor(&NiParticleMeshesData_ms_RTTI, "NiParticleMeshesData", &NiParticlesData_ms_RTTI);
}
}   // namespace ns_init_NiParticleMeshesData_ms_RTTI
