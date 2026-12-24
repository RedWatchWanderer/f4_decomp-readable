// Functions of gamebryo/corelibs/nimain/NiDirectionalLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142aef510
namespace ns_init_NiDirectionalLight_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiDirectionalLight_ms_RTTI;
extern TypeInfo NiLight_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiDirectionalLight type by name.  src: STRING "NiDirectionalLight"
void init_NiDirectionalLight_ms_RTTI()
{
    NiRTTI_ctor(&NiDirectionalLight_ms_RTTI, "NiDirectionalLight", &NiLight_ms_RTTI);
}
}   // namespace ns_init_NiDirectionalLight_ms_RTTI
