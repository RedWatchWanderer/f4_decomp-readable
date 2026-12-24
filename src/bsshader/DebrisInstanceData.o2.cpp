// Functions of bsshader/DebrisInstanceData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>

// @f4 0x142b502b0
namespace ns_init_NVFlex_DebrisInstanceDataOwner_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NVFlex_DebrisInstanceDataOwner_ms_RTTI;
extern TypeInfo BSGeometry_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the DebrisInstanceDataOwner type by name.  src: STRING "DebrisInstanceDataOwner"
void init_NVFlex_DebrisInstanceDataOwner_ms_RTTI()
{
    NiRTTI_ctor(&NVFlex_DebrisInstanceDataOwner_ms_RTTI, "DebrisInstanceDataOwner", &BSGeometry_ms_RTTI);
}
}   // namespace ns_init_NVFlex_DebrisInstanceDataOwner_ms_RTTI
