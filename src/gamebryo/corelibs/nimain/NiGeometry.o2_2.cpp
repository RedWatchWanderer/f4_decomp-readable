// Functions of gamebryo/corelibs/nimain/NiGeometry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142aefa60
namespace ns_init_NiGeometry_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiGeometry_ms_RTTI;
extern TypeInfo NiAVObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiGeometry type by name.  src: STRING "NiGeometry"
void init_NiGeometry_ms_RTTI()
{
    NiRTTI_ctor(&NiGeometry_ms_RTTI, "NiGeometry", &NiAVObject_ms_RTTI);
}
}   // namespace ns_init_NiGeometry_ms_RTTI
