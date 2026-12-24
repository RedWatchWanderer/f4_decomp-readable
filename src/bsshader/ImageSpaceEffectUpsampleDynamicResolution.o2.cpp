// Functions of bsshader/ImageSpaceEffectUpsampleDynamicResolution in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x1428d9030
namespace ns_ImageSpaceEffectUpsampleDynamicResolution_IsActive {
class ImageSpaceEffectUpsampleDynamicResolution;

bool ImageSpaceEffectUpsampleDynamicResolution_IsActive(const ImageSpaceEffectUpsampleDynamicResolution*)
{
    return false;
}
}   // namespace ns_ImageSpaceEffectUpsampleDynamicResolution_IsActive

// @f4 0x1428d9110
namespace ns_ImageSpaceEffectUpsampleDynamicResolution_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectUpsampleDynamicResolution_dtor(void*, int);

void* ImageSpaceEffectUpsampleDynamicResolution_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectUpsampleDynamicResolution_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_ImageSpaceEffectUpsampleDynamicResolution_scalar_deleting_dtor
