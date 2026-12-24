// Functions of bsshader/BSLODMultiIndexTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>

// @f4 0x142b502d0
namespace ns_init_BSLODMultiIndexTriShape_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSLODMultiIndexTriShape_ms_RTTI;
extern TypeInfo BSMultiIndexTriShape_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLODMultiIndexTriShape type by name.  src: STRING "BSLODMultiIndexTriShape"
void init_BSLODMultiIndexTriShape_ms_RTTI()
{
    NiRTTI_ctor(&BSLODMultiIndexTriShape_ms_RTTI, "BSLODMultiIndexTriShape", &BSMultiIndexTriShape_ms_RTTI);
}
}   // namespace ns_init_BSLODMultiIndexTriShape_ms_RTTI
