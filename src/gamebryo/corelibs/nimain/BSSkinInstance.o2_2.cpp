// Functions of gamebryo/corelibs/nimain/BSSkinInstance in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142aef190
namespace ns_init_BSSkin_BoneData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSSkin_BoneData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSSkin::BoneData type by name.  src: STRING "BSSkin::BoneData"
void init_BSSkin_BoneData_ms_RTTI()
{
    NiRTTI_ctor(&BSSkin_BoneData_ms_RTTI, "BSSkin::BoneData", &NiObject_ms_RTTI);
}
}   // namespace ns_init_BSSkin_BoneData_ms_RTTI

// @f4 0x142aef1b0
namespace ns_init_BSSkin_Instance_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSSkin_Instance_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSSkin::Instance type by name.  src: STRING "BSSkin::Instance"
void init_BSSkin_Instance_ms_RTTI()
{
    NiRTTI_ctor(&BSSkin_Instance_ms_RTTI, "BSSkin::Instance", &NiObject_ms_RTTI);
}
}   // namespace ns_init_BSSkin_Instance_ms_RTTI
