// Functions of gamebryo/corelibs/nimain/NiFrustumPlanes in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x141bab550
namespace ns_NiFrustumPlanes_Set_NiCamera {
void* NiFrustumPlanes_Set_NiFrustum_NiTransform(void* a, void* first, void* second);

struct Object {
    char unk000[0x70];
    char second[0xf0];  // 70
    char first[8];      // 160
};

// src: reasoned; NiFrustumPlanes_Set_NiFrustum_NiTransform with the object +0x160 and +0x70 parts. Name unknown.
void* NiFrustumPlanes_Set_NiCamera(void* a, Object* object)
{
    return NiFrustumPlanes_Set_NiFrustum_NiTransform(a, object->first, object->second);
}
}   // namespace ns_NiFrustumPlanes_Set_NiCamera
