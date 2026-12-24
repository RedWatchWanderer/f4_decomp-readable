// Functions of gamebryo/corelibs/nimain/NiTriBasedGeom in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142aefaf0
namespace ns_init_NiTriBasedGeom_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTriBasedGeom_ms_RTTI;
extern TypeInfo NiGeometry_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTriBasedGeom type by name.  src: STRING "NiTriBasedGeom"
void init_NiTriBasedGeom_ms_RTTI()
{
    NiRTTI_ctor(&NiTriBasedGeom_ms_RTTI, "NiTriBasedGeom", &NiGeometry_ms_RTTI);
}
}   // namespace ns_init_NiTriBasedGeom_ms_RTTI
