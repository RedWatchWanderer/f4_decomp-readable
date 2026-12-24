// Functions of gamebryo/corelibs/nimain/NiTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142aefb60
namespace ns_init_NiTriShape_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTriShape_ms_RTTI;
extern TypeInfo NiTriBasedGeom_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTriShape type by name.  src: STRING "NiTriShape"
void init_NiTriShape_ms_RTTI()
{
    NiRTTI_ctor(&NiTriShape_ms_RTTI, "NiTriShape", &NiTriBasedGeom_ms_RTTI);
}
}   // namespace ns_init_NiTriShape_ms_RTTI
