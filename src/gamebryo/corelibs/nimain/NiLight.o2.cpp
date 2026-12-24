// Functions of gamebryo/corelibs/nimain/NiLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142aef240
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiLight {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiLight();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiLight()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiLight);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiLight

// @f4 0x142aef250
namespace ns_init_NiLight_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiLight_ms_RTTI;
extern TypeInfo NiAVObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiLight type by name.  src: STRING "NiLight"
void init_NiLight_ms_RTTI()
{
    NiRTTI_ctor(&NiLight_ms_RTTI, "NiLight", &NiAVObject_ms_RTTI);
}
}   // namespace ns_init_NiLight_ms_RTTI
