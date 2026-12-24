// Functions of gamebryo/corelibs/nimain/BSFlattenedBoneTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142aeeb50
namespace ns_init_BSFlattenedBoneTree_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSFlattenedBoneTree_ms_RTTI;
extern TypeInfo NiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSFlattenedBoneTree type by name.  src: STRING "BSFlattenedBoneTree"
void init_BSFlattenedBoneTree_ms_RTTI()
{
    NiRTTI_ctor(&BSFlattenedBoneTree_ms_RTTI, "BSFlattenedBoneTree", &NiNode_ms_RTTI);
}
}   // namespace ns_init_BSFlattenedBoneTree_ms_RTTI
