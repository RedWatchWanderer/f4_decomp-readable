// Functions of gamebryo/corelibs/nimain/NiSkinData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142aefc40
namespace ns_init_NiSkinData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiSkinData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSkinData type by name.  src: STRING "NiSkinData"
void init_NiSkinData_ms_RTTI()
{
    NiRTTI_ctor(&NiSkinData_ms_RTTI, "NiSkinData", &NiObject_ms_RTTI);
}
}   // namespace ns_init_NiSkinData_ms_RTTI
