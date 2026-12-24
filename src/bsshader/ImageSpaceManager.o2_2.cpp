// Functions of bsshader/ImageSpaceManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <d3d11.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142801030
namespace ns_BSImagespaceShaderTemporalAA_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderTemporalAA_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderTemporalAA_scalar_deleting_dtor

// @f4 0x142801090
namespace ns_BSImagespaceShaderTemporalAAPipboy_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderTemporalAAPipboy_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderTemporalAAPipboy_scalar_deleting_dtor

// @f4 0x1428010f0
namespace ns_BSImagespaceShaderTemporalAAPowerArmorPipboy_scalar_deleting_dtor {
struct MemoryManager;
class BSImagespaceShaderTemporalAAPowerArmorPipboy;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);
void BSImagespaceShader_dtor(BSImagespaceShaderTemporalAAPowerArmorPipboy* shader);

BSImagespaceShaderTemporalAAPowerArmorPipboy* BSImagespaceShaderTemporalAAPowerArmorPipboy_scalar_deleting_dtor(
    BSImagespaceShaderTemporalAAPowerArmorPipboy* shader, uint32_t deleteFlags)
{
    BSImagespaceShader_dtor(shader);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, shader, false);
    }
    return shader;
}
}   // namespace ns_BSImagespaceShaderTemporalAAPowerArmorPipboy_scalar_deleting_dtor

// @f4 0x142801150
namespace ns_BSImagespaceShaderTextureMask_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderTextureMask_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderTextureMask_scalar_deleting_dtor

// @f4 0x1428011b0
namespace ns_BSImagespaceShaderUpsampleDynamicResolution_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderUpsampleDynamicResolution_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderUpsampleDynamicResolution_scalar_deleting_dtor

// @f4 0x142801210
namespace ns_BSImagespaceShaderVLSApplication_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, int32_t alignment);

struct BSImagespaceShaderVLSApplication;
void BSImagespaceShader_dtor(BSImagespaceShaderVLSApplication* application);

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Scalar deleting destructor: destroys the application and frees it when bit 0 of the flags is set.
BSImagespaceShaderVLSApplication* BSImagespaceShaderVLSApplication_scalar_deleting_dtor(BSImagespaceShaderVLSApplication* application, uint32_t flags)
{
    BSImagespaceShader_dtor(application);
    if (flags & 1)
    {
        FreeMemory(application);
    }
    return application;
}
}   // namespace ns_BSImagespaceShaderVLSApplication_scalar_deleting_dtor

// @f4 0x142801270
namespace ns_BSImagespaceShaderVLSComposite_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderVLSComposite_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderVLSComposite_scalar_deleting_dtor

// @f4 0x1428012d0
namespace ns_BSImagespaceShaderVLSScatterAccum_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderVLSScatterAccum_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderVLSScatterAccum_scalar_deleting_dtor

// @f4 0x142801330
namespace ns_BSImagespaceShaderVLSSliceCoord_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderVLSSliceCoord_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderVLSSliceCoord_scalar_deleting_dtor

// @f4 0x142801390
namespace ns_BSImagespaceShaderVLSSliceInterp_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderVLSSliceInterp_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderVLSSliceInterp_scalar_deleting_dtor

// @f4 0x1428013f0
namespace ns_BSImagespaceShaderVLSSliceScatterInterp_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderVLSSliceScatterInterp_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderVLSSliceScatterInterp_scalar_deleting_dtor

// @f4 0x142801450
namespace ns_BSImagespaceShaderVLSSliceScatterRay_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderVLSSliceScatterRay_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderVLSSliceScatterRay_scalar_deleting_dtor

// @f4 0x1428014b0
namespace ns_BSImagespaceShaderVLSSliceStencil_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderVLSSliceStencil_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderVLSSliceStencil_scalar_deleting_dtor

// @f4 0x142801510
namespace ns_BSImagespaceShaderVLSSpotLight_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderVLSSpotLight_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderVLSSpotLight_scalar_deleting_dtor

// @f4 0x142801570
namespace ns_BSImagespaceShaderVatsTarget_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderVatsTarget_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderVatsTarget_scalar_deleting_dtor

// @f4 0x1428015d0
namespace ns_BSImagespaceShaderVatsTargetDebug_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderVatsTargetDebug_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderVatsTargetDebug_scalar_deleting_dtor

// @f4 0x142801630
namespace ns_BSImagespaceShaderWaterBlendHeightmaps_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderWaterBlendHeightmaps_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderWaterBlendHeightmaps_scalar_deleting_dtor

// @f4 0x142801690
namespace ns_BSImagespaceShaderWaterDisplacementClearSimulation_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderWaterDisplacementClearSimulation_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderWaterDisplacementClearSimulation_scalar_deleting_dtor

// @f4 0x1428016f0
namespace ns_BSImagespaceShaderWaterDisplacementNormals_scalar_deleting_dtor {
struct ImagespaceShader;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSImagespaceShader_dtor(ImagespaceShader* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, uint32_t options);

ImagespaceShader* BSImagespaceShaderWaterDisplacementNormals_scalar_deleting_dtor(ImagespaceShader* object, uint32_t deleteFlags)
{
    BSImagespaceShader_dtor(object);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSImagespaceShaderWaterDisplacementNormals_scalar_deleting_dtor

// @f4 0x142801750
namespace ns_BSImagespaceShaderWaterDisplacementRainRipple_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderWaterDisplacementRainRipple_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderWaterDisplacementRainRipple_scalar_deleting_dtor

// @f4 0x1428017b0
namespace ns_BSImagespaceShaderWaterDisplacementTexOffset_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderWaterDisplacementTexOffset_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderWaterDisplacementTexOffset_scalar_deleting_dtor

// @f4 0x142801810
namespace ns_BSImagespaceShaderWaterDisplacementWadingRipple_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderWaterDisplacementWadingRipple_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderWaterDisplacementWadingRipple_scalar_deleting_dtor

// @f4 0x142801870
namespace ns_BSImagespaceShaderWaterRainHeightmap_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderWaterRainHeightmap_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderWaterRainHeightmap_scalar_deleting_dtor

// @f4 0x1428018d0
namespace ns_BSImagespaceShaderWaterSmoothHeightmap_scalar_deleting_dtor {
struct MemoryManager;
struct ImagespaceShader;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSImagespaceShader_dtor(ImagespaceShader* shader);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

ImagespaceShader* BSImagespaceShaderWaterSmoothHeightmap_scalar_deleting_dtor(ImagespaceShader* shader, uint32_t destructionFlags)
{
    BSImagespaceShader_dtor(shader);
    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, shader, false);
    }
    return shader;
}
}   // namespace ns_BSImagespaceShaderWaterSmoothHeightmap_scalar_deleting_dtor

// @f4 0x142801930
namespace ns_BSImagespaceShaderWaterWadingHeightmap_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderWaterWadingHeightmap_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderWaterWadingHeightmap_scalar_deleting_dtor

// @f4 0x142801990
namespace ns_ImageSpaceLUTData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void ImageSpaceLUTData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ImageSpaceLUTData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceLUTData_dtor(apArg1, apArg2);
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
}   // namespace ns_ImageSpaceLUTData_scalar_deleting_dtor

// @f4 0x1428019f0
namespace ns_BSTArray_char_BSTArrayHeapAllocator_Add_ImageSpaceManager {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(char* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t CharPtrArray::Add(char* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(char*));
    if (index != (uint32_t)-1) {
        new (&static_cast<char**>(data)[index]) char*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_char_BSTArrayHeapAllocator_Add_ImageSpaceManager

// @f4 0x142801a70
namespace ns_BSGraphics_Renderer_ApplyConstantGroupPS {
// src: PC_PDB_2019 0x142801a70

// Private stand-ins until include/ has the types.

namespace BSGraphics
{
// src: PDB 1.10.155 (enumerators)
enum ConstantGroupLevel
{
    CONSTANT_GROUP_LEVEL_TECHNIQUE = 0,
    CONSTANT_GROUP_LEVEL_MATERIAL = 1,
    CONSTANT_GROUP_LEVEL_GEOMETRY = 2,
    CONSTANT_GROUP_LEVEL_COUNT = 3
};

// src: PDB 1.10.155 (member)
class ConstantGroup
{
public:
    ID3D11Buffer* pBuffer;
    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (member, size 0x910)
struct RendererShadowState
{
    uint8_t unknown000[0x638];
    ID3D11Buffer* pPixelConstantBuffer[3];
    uint8_t unknown650[0x2C0];
};

// src: PDB 1.10.155 (member)
class Context
{
public:
    uint8_t unknown0000[0x1B70];
    RendererShadowState ShadowState;
    uint8_t unknown2480[0xB70];
};

// src: PDB 1.10.155 (CheckCurrentThread)
void CheckCurrentThread();
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;  // BSGraphics::pCurContext (src: PDB 1.10.155)
extern BSGraphics::Context* BSGraphics_pDefaultContext;                     // BSGraphics::pDefaultContext (src: PDB 1.10.155)
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;  // this thread's device context

namespace BSGraphics
{
// The renderer state of this thread's context, else of the default context.
inline RendererShadowState& GetRendererShadowState()
{
    Context* pcontext = BSGraphics_pCurContext;
    return pcontext ? pcontext->ShadowState : BSGraphics_pDefaultContext->ShadowState;
}

// src: PDB 1.10.155 (ApplyConstantGroupPS and its parameters)
class Renderer
{
public:
    void ApplyConstantGroupPS(ConstantGroup* apConstantGroup, ConstantGroupLevel aeLevel);
};

void Renderer::ApplyConstantGroupPS(ConstantGroup* apConstantGroup, ConstantGroupLevel aeLevel)
{
    CheckCurrentThread();
    RendererShadowState& rState = GetRendererShadowState();
    if (aeLevel >= CONSTANT_GROUP_LEVEL_COUNT || apConstantGroup->pBuffer != rState.pPixelConstantBuffer[aeLevel])
    {
        BSGraphics_pContext->PSSetConstantBuffers(aeLevel, 1, &apConstantGroup->pBuffer);
        if (aeLevel < CONSTANT_GROUP_LEVEL_COUNT)
            rState.pPixelConstantBuffer[aeLevel] = apConstantGroup->pBuffer;
    }
}
}
}   // namespace ns_BSGraphics_Renderer_ApplyConstantGroupPS

// @f4 0x142801b10
namespace ns_BSGraphics_Renderer_ApplyConstantGroupVSPS {
// src: PC_PDB_2019 0x142801b10
// void BSGraphics::Renderer::ApplyConstantGroupVSPS(ConstantGroup*, ConstantGroup*, ConstantGroupLevel)
// (BSShader/ImageSpaceManager.cpp): binds the vertex and pixel shader constant buffers of a group level on the
// thread's device context, skipping a stage whose buffer the shadow state already holds.

struct ID3D11Buffer;

// src: Direct3D 11 SDK (ID3D11DeviceContext, vtable order up to PSSetConstantBuffers; arguments of the
// methods not used here are left out)
struct ID3D11DeviceContext
{
    virtual long __stdcall QueryInterface() = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual void __stdcall GetDevice() = 0;
    virtual long __stdcall GetPrivateData() = 0;
    virtual long __stdcall SetPrivateData() = 0;
    virtual long __stdcall SetPrivateDataInterface() = 0;
    virtual void __stdcall VSSetConstantBuffers(unsigned int StartSlot, unsigned int NumBuffers,
        ID3D11Buffer* const* ppConstantBuffers) = 0;
    virtual void __stdcall PSSetShaderResources() = 0;
    virtual void __stdcall PSSetShader() = 0;
    virtual void __stdcall PSSetSamplers() = 0;
    virtual void __stdcall VSSetShader() = 0;
    virtual void __stdcall DrawIndexed() = 0;
    virtual void __stdcall Draw() = 0;
    virtual long __stdcall Map() = 0;
    virtual void __stdcall Unmap() = 0;
    virtual void __stdcall PSSetConstantBuffers(unsigned int StartSlot, unsigned int NumBuffers,
        ID3D11Buffer* const* ppConstantBuffers) = 0;
};

namespace BSGraphics {

// src: PC_PDB_2019 (BSGraphics::ConstantGroup, 24 bytes)
class ConstantGroup
{
public:
    ID3D11Buffer* pBuffer;         // 00
    float* pData;                  // 08
    bool DataIsCpuWorkBuffer;      // 10
};

enum ConstantGroupLevel
{
};

// Renderer state as last set (layout reduced to what this needs).
struct RendererShadowState
{
    char unk000[0x620];
    ID3D11Buffer* VSConstantBuffers[3];   // 620
    ID3D11Buffer* PSConstantBuffers[3];   // 638
};

// The renderer context; the shadow state sits at +0x1b70.
struct Context
{
    char unk0000[0x1b70];
    RendererShadowState ShadowState;   // 1b70
};

void CheckCurrentThread();

}   // namespace BSGraphics

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;   // the thread's current renderer context
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;   // the thread's device context
extern BSGraphics::Context* BSGraphics_pDefaultContext;                       // the default renderer context

namespace BSGraphics {

inline RendererShadowState* GetCurrentShadowState()
{
    Context* context = BSGraphics_pCurContext;
    if (context)
        return &context->ShadowState;
    return &BSGraphics_pDefaultContext->ShadowState;
}

// src: PC_PDB_2019 (BSGraphics::Renderer)
class Renderer
{
public:
    void ApplyConstantGroupVSPS(ConstantGroup* apConstantGroupVS, ConstantGroup* apConstantGroupPS,
        ConstantGroupLevel aeLevel);
};

void Renderer::ApplyConstantGroupVSPS(ConstantGroup* apConstantGroupVS, ConstantGroup* apConstantGroupPS,
    ConstantGroupLevel aeLevel)
{
    CheckCurrentThread();
    RendererShadowState* pState = GetCurrentShadowState();
    if (aeLevel >= 3 || apConstantGroupVS->pBuffer != pState->VSConstantBuffers[aeLevel])
    {
        BSGraphics_pContext->VSSetConstantBuffers(aeLevel, 1, &apConstantGroupVS->pBuffer);
        if (aeLevel < 3)
            pState->VSConstantBuffers[aeLevel] = apConstantGroupVS->pBuffer;
    }
    if (aeLevel >= 3 || apConstantGroupPS->pBuffer != pState->PSConstantBuffers[aeLevel])
    {
        BSGraphics_pContext->PSSetConstantBuffers(aeLevel, 1, &apConstantGroupPS->pBuffer);
        if (aeLevel < 3)
            pState->PSConstantBuffers[aeLevel] = apConstantGroupPS->pBuffer;
    }
}

}   // namespace BSGraphics
}   // namespace ns_BSGraphics_Renderer_ApplyConstantGroupVSPS

// @f4 0x142801c50
namespace ns_ImageSpaceEffect_BorrowTextures {
class BSImagespaceShaderVatsTargetDebug;

void ImageSpaceEffect_BorrowTextures(BSImagespaceShaderVatsTargetDebug*)
{
}
}   // namespace ns_ImageSpaceEffect_BorrowTextures

// @f4 0x142801c60
namespace ns_BSGraphics_Renderer_ClearTextureStencil {
struct RenderState {
    uint32_t flags;             // 0x00
    char pad04[0x10];
    uint32_t dirty;             // 0x14
    char pad18[0x11];
    uint8_t clean;              // 0x29
    char pad2a[0x3e0 - 0x2a];
    void* values[32];           // 0x3e0
};

struct Context {
    char pad[0x1b70];
    RenderState state;
};

extern __declspec(thread) Context* BSGraphics_pCurContext;
extern Context* BSGraphics_pDefaultContext;

void BSGraphics_Renderer_ClearTextureStencil(void* unused, uint32_t index)
{
    RenderState& s = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
    if (s.values[index] != 0) {
        s.values[index] = 0;
        s.clean = 0;
        s.dirty |= 1 << index;
        s.flags |= 1;
    }
}
}   // namespace ns_BSGraphics_Renderer_ClearTextureStencil

// @f4 0x142801cd0
namespace ns_BSImagespaceShaderCopy_CopyRenderTarget {
// src: PC_PDB_2019 0x142801cd0 (declaration types; members are read and written at byte offsets)

extern __declspec(thread) uint8_t BSGraphics_pCurContext[];
extern uint64_t BSGraphics_pDefaultContext;
extern uint64_t ImageSpaceManager_pInstance;
extern uint8_t BSGraphics_gRenderTargetManager[];
extern uint8_t BSGraphics_gRenderer[];
bool BSBatchRenderer_BeginPass(uint32_t, uint8_t*);
void BSGraphics_Renderer_DrawTriShape_BSGraphics_TriShape_u_int_u_int(uint8_t*, uint8_t*, uint32_t, uint32_t);
void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(uint8_t*, int32_t, int32_t, int32_t);
void BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions(uint8_t*);
void BSGraphics_RenderTargetManager_SetTextureRenderTarget_u_int_int_bool(uint8_t*, uint32_t, int32_t, bool);
void BSBatchRenderer_EndPass();
void BSShader_EndTechnique(uint8_t*);

void BSImagespaceShaderCopy_CopyRenderTarget(uint8_t* self, int32_t a1, int32_t a2)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(BSGraphics_gRenderTargetManager, 0, a1, 3);
    BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions(BSGraphics_gRenderTargetManager);
    BSBatchRenderer_BeginPass(0, self);
    BSGraphics_RenderTargetManager_SetTextureRenderTarget_u_int_int_bool(BSGraphics_gRenderTargetManager, 0, a2, false);
    BSGraphics_Renderer_DrawTriShape_BSGraphics_TriShape_u_int_u_int(BSGraphics_gRenderer, (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)ImageSpaceManager_pInstance + 0x28) + 0x148), 0, *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)ImageSpaceManager_pInstance + 0x28) + 0x160));
    if ((*(uint64_t*)(BSGraphics_pCurContext) != (uint64_t)0)) {
        v0 = (*(uint64_t*)(BSGraphics_pCurContext) + (uint64_t)0x1b70);
    } else {
        v0 = (BSGraphics_pDefaultContext + (uint64_t)0x1b70);
    }
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x3e0) != (uint64_t)0)) {
        *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x14) = (*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x14) | 1);
        *(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x3e0) = (uint64_t)0;
    }
    if ((*(uint64_t*)(BSGraphics_pCurContext) != (uint64_t)0)) {
        v1 = (*(uint64_t*)(BSGraphics_pCurContext) + (uint64_t)0x1b70);
    } else {
        v1 = (BSGraphics_pDefaultContext + (uint64_t)0x1b70);
    }
    if ((*(uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xd0) != 1)) {
        *(uint32_t*)((uint8_t*)(uint8_t*)v1) = (*(uint32_t*)((uint8_t*)(uint8_t*)v1) | 0x10);
        *(uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xd0) = 1;
    }
    if ((*(uint64_t*)(BSGraphics_pCurContext) != (uint64_t)0)) {
        v2 = (*(uint64_t*)(BSGraphics_pCurContext) + (uint64_t)0x1b70);
    } else {
        v2 = (BSGraphics_pDefaultContext + (uint64_t)0x1b70);
    }
    if ((*(uint32_t*)((uint8_t*)(uint8_t*)v2 + 0xa8) != 3)) {
        *(uint32_t*)((uint8_t*)(uint8_t*)v2) = (*(uint32_t*)((uint8_t*)(uint8_t*)v2) | 4);
        *(uint32_t*)((uint8_t*)(uint8_t*)v2 + 0xa8) = 3;
    }
    BSShader_EndTechnique(self);
    BSBatchRenderer_EndPass();
}
}   // namespace ns_BSImagespaceShaderCopy_CopyRenderTarget

// @f4 0x142801e40
namespace ns_BSGraphics_Renderer_FlushConstantGroup {
uint64_t BSGraphics_CheckCurrentThread();
class DispatchInterface_66 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_44 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

extern __declspec(thread) uint64_t BSGraphics_pContext;

void BSGraphics_Renderer_FlushConstantGroup(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    BSGraphics_CheckCurrentThread();
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value261 == 0)) {
        const uint64_t value611 = BSGraphics_pContext;
        const uint64_t value651 = *reinterpret_cast<const uint64_t*>(value611);
        reinterpret_cast<DispatchInterface_44*>(value611)->Invoke(value261, 0);
    }
    const uint64_t value711 = *reinterpret_cast<const uint64_t*>(arg3);
    if (!(value711 == 0)) {
        const uint64_t value951 = BSGraphics_pContext;
        const uint64_t value991 = *reinterpret_cast<const uint64_t*>(value951);
        reinterpret_cast<DispatchInterface_66*>(value951)->Invoke(value711, 0);
    }
}
}   // namespace ns_BSGraphics_Renderer_FlushConstantGroup

// @f4 0x142801ed0
namespace ns_BSShader_GetBonesVertexConstant {
class BSImagespaceShaderVatsTargetDebug;

int BSShader_GetBonesVertexConstant(const BSImagespaceShaderVatsTargetDebug*)
{
    return 0;
}
}   // namespace ns_BSShader_GetBonesVertexConstant

// @f4 0x142801ee0
namespace ns_BSGraphics_GetConstantGroup {
// Per-thread graphics state block; .tls + 0xb20 (template VA 0x146a8cb20).
extern __declspec(thread) void* BSGraphics_pCurContext;

namespace BSGraphics {
class PixelShader;
struct ConstantGroup;
enum ConstantGroupLevel : int {
    kLow = 0,
    kMedium = 1,
    kHigh = 2
};
ConstantGroup& GetConstantGroup(PixelShader* apShader, ConstantGroupLevel aeLevel);
}

extern "C" BSGraphics::ConstantGroup& BSGraphics_Context_GetConstantBuffer_BSGraphics_PixelShader_BSGraphics_ConstantGroupLevel(
    void* group, BSGraphics::PixelShader* shader, int level);

// src: PC_PDB_2019 0x142801ee0
BSGraphics::ConstantGroup& BSGraphics::GetConstantGroup(
    PixelShader* apShader, ConstantGroupLevel aeLevel)
{
    return BSGraphics_Context_GetConstantBuffer_BSGraphics_PixelShader_BSGraphics_ConstantGroupLevel(BSGraphics_pCurContext, apShader, (int)aeLevel);
}
}   // namespace ns_BSGraphics_GetConstantGroup

// @f4 0x142801f10
namespace ns_BSLight_GetDynamicPosition {
struct Object {
    char pad00[0x90];
    __m128 value;  // 90
};

// Copies the 16-byte vector at +0x90 out to result.
__m128* BSLight_GetDynamicPosition(Object* object, __m128* result)
{
    *result = object->value;
    return result;
}
}   // namespace ns_BSLight_GetDynamicPosition

// @f4 0x142801f20
namespace ns_BSImagespaceShaderAlphaBlend_GetImagespaceFXMacros {
struct Pair {
    void* first;
    void* second;
};

// src: reasoned - zero-initialises a two-pointer object and returns it.
Pair* BSImagespaceShaderAlphaBlend_GetImagespaceFXMacros(void* self, Pair* out)
{
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace ns_BSImagespaceShaderAlphaBlend_GetImagespaceFXMacros

// @f4 0x142801f30
namespace ns_BSImagespaceShaderAmbientOcclusion_GetImagespaceFXMacros {
struct Pair {
    void* first;
    void* second;
};

// src: reasoned - zero-initialises a two-pointer object and returns it.
Pair* BSImagespaceShaderAmbientOcclusion_GetImagespaceFXMacros(void* self, Pair* out)
{
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace ns_BSImagespaceShaderAmbientOcclusion_GetImagespaceFXMacros

// @f4 0x142801f40
namespace ns_BSImagespaceShaderAmbientOcclusionBlur_GetImagespaceFXMacros {
struct Pair {
    void* first;
    void* second;
};

// src: reasoned - zero-initialises a two-pointer object and returns it.
Pair* BSImagespaceShaderAmbientOcclusionBlur_GetImagespaceFXMacros(void* self, Pair* out)
{
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace ns_BSImagespaceShaderAmbientOcclusionBlur_GetImagespaceFXMacros

// @f4 0x142801f50
namespace ns_BSImagespaceShaderBlur11_GetImagespaceFXMacros {
struct Descriptor
{
    const char* unknown000;
    unsigned char* unknown008;
    void* unknown010;
    void* unknown018;
};

extern unsigned char string_3392[];

Descriptor* BSImagespaceShaderBlur11_GetImagespaceFXMacros(void* object, Descriptor* descriptor)
{
    descriptor->unknown000 = "TEXTAP";
    descriptor->unknown008 = string_3392;
    descriptor->unknown010 = nullptr;
    descriptor->unknown018 = nullptr;
    return descriptor;
}
}   // namespace ns_BSImagespaceShaderBlur11_GetImagespaceFXMacros

// @f4 0x142801f80
namespace ns_BSImagespaceShaderBlur13_GetImagespaceFXMacros {
struct Table;
extern const Table string_3393;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* BSImagespaceShaderBlur13_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "TEXTAP";
    out->table = &string_3393;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace ns_BSImagespaceShaderBlur13_GetImagespaceFXMacros

// @f4 0x142801fb0
namespace ns_BSImagespaceShaderBlur15_GetImagespaceFXMacros {
struct Table;
extern const Table string_3394;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* BSImagespaceShaderBlur15_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "TEXTAP";
    out->table = &string_3394;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace ns_BSImagespaceShaderBlur15_GetImagespaceFXMacros

// @f4 0x142801fe0
namespace ns_BSImagespaceShaderBlur3_GetImagespaceFXMacros {
struct BSGraphics_ShaderMacro // src: PDB 1.10.155
{
    const char *Name;
    const char *Definition;
};

extern const char string_3388[];  // "TEXTAP"
extern const char string_3387[];  // "3"

// BSImagespaceShaderBlur3::GetImagespaceFXMacros  // src: PDB 1.10.155
BSGraphics_ShaderMacro *BSImagespaceShaderBlur3_GetImagespaceFXMacros(
    void *thisPtr,
    BSGraphics_ShaderMacro *apMacros)
{
    apMacros->Name = string_3388;
    apMacros->Definition = string_3387;
    apMacros[1].Name = nullptr;
    apMacros[1].Definition = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderBlur3_GetImagespaceFXMacros
