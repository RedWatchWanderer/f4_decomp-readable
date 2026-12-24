// Functions of gamebryo/corelibs/nimain/BSTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142aef2c0
namespace ns_init_BSTriShape_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSTriShape_ms_RTTI;
extern TypeInfo BSGeometry_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSTriShape type by name.  src: STRING "BSTriShape"
void init_BSTriShape_ms_RTTI()
{
    NiRTTI_ctor(&BSTriShape_ms_RTTI, "BSTriShape", &BSGeometry_ms_RTTI);
}
}   // namespace ns_init_BSTriShape_ms_RTTI
