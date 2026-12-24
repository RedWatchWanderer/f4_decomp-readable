// Functions of gamebryo/corelibs/nimain/NiDefaultAVObjectPalette in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142aef4a0
namespace ns_init_NiDefaultAVObjectPalette_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiDefaultAVObjectPalette_ms_RTTI;
extern TypeInfo NiAVObjectPalette_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiDefaultAVObjectPalette type by name.  src: STRING "NiDefaultAVObjectPalette"
void init_NiDefaultAVObjectPalette_ms_RTTI()
{
    NiRTTI_ctor(&NiDefaultAVObjectPalette_ms_RTTI, "NiDefaultAVObjectPalette", &NiAVObjectPalette_ms_RTTI);
}
}   // namespace ns_init_NiDefaultAVObjectPalette_ms_RTTI
