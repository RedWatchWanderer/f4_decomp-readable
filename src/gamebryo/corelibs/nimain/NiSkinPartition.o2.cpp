// Functions of gamebryo/corelibs/nimain/NiSkinPartition in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142aefbd0
namespace ns_init_NiSkinPartition_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiSkinPartition_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSkinPartition type by name.  src: STRING "NiSkinPartition"
void init_NiSkinPartition_ms_RTTI()
{
    NiRTTI_ctor(&NiSkinPartition_ms_RTTI, "NiSkinPartition", &NiObject_ms_RTTI);
}
}   // namespace ns_init_NiSkinPartition_ms_RTTI
