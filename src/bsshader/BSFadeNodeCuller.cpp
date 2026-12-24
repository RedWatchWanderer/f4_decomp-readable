// Functions of bsshader/BSFadeNodeCuller in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>

// @f4 0x1428844e0
namespace ns_BSFadeNodeCuller_Process_NiCamera_NiAVObject_NiVisibleArray {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void BSFadeNodeCuller_Process(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace ns_BSFadeNodeCuller_Process_NiCamera_NiAVObject_NiVisibleArray

// @f4 0x142b4e210
namespace ns_init_BSFadeNodeCuller_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSFadeNodeCuller_ms_RTTI;
extern TypeInfo NiCullingProcess_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSFadeNodeCuller type by name.  src: STRING "BSFadeNodeCuller"
void init_BSFadeNodeCuller_ms_RTTI()
{
    NiRTTI_ctor(&BSFadeNodeCuller_ms_RTTI, "BSFadeNodeCuller", &NiCullingProcess_ms_RTTI);
}
}   // namespace ns_init_BSFadeNodeCuller_ms_RTTI
