// Functions of bsshader/ImageSpaceEffectVatsTarget in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <math.h>
#include "BSTArray.h"

// @f4 0x142834060
namespace ns_ImageSpaceEffectVatsTarget_ReturnTextures {
class ImageSpaceEffectVatsTarget {
public:
    virtual void ReturnTextures();
};

// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectVatsTarget::ReturnTextures()
{
}
}   // namespace ns_ImageSpaceEffectVatsTarget_ReturnTextures

// @f4 0x142834070
namespace ns_ImageSpaceEffectVatsTarget_SetVatsEffectColor {
extern "C" float powf(float, float);

class NiColor {
public:
    float r, g, b;
};

class ImageSpaceEffectVatsTarget {
public:
    static void SetVatsEffectColor(const NiColor& arColor);
};

extern NiColor ImageSpaceEffectVatsTarget_VatsEffectColor_Linearized;

// src: PC_PDB_2019 0x142834070
void ImageSpaceEffectVatsTarget::SetVatsEffectColor(const NiColor& arColor) {
    const NiColor linear = { powf(arColor.r, 2.2f), powf(arColor.g, 2.2f), powf(arColor.b, 2.2f) };
    ImageSpaceEffectVatsTarget_VatsEffectColor_Linearized = linear;
}
}   // namespace ns_ImageSpaceEffectVatsTarget_SetVatsEffectColor

// @f4 0x1428340f0
namespace ns_ImageSpaceEffectVatsTarget_SetOverrideColor {
extern "C" float powf_2(float x, float y);
extern "C" float ImageSpaceEffectVatsTarget_OverrideColor_Linearized;
extern "C" float ImageSpaceEffectVatsTarget_OverrideColor_Linearized_g;
extern "C" float ImageSpaceEffectVatsTarget_OverrideColor_Linearized_b;
extern "C" uint8_t ImageSpaceEffectVatsTarget_UseOverrideColor;

extern "C" void ImageSpaceEffectVatsTarget_SetOverrideColor(float a, float b, float c)
{
    float p0 = powf_2(a, 2.2f);
    float p1 = powf_2(b, 2.2f);
    float p2 = powf_2(c, 2.2f);
    ImageSpaceEffectVatsTarget_OverrideColor_Linearized = p0;
    ImageSpaceEffectVatsTarget_OverrideColor_Linearized_g = p1;
    ImageSpaceEffectVatsTarget_UseOverrideColor = 1;
    ImageSpaceEffectVatsTarget_OverrideColor_Linearized_b = p2;
}
}   // namespace ns_ImageSpaceEffectVatsTarget_SetOverrideColor

// @f4 0x142834180
namespace ns_ImageSpaceEffectVatsTarget_ClearOverrideColor {
extern uint8_t ImageSpaceEffectVatsTarget_UseOverrideColor;

void ImageSpaceEffectVatsTarget_ClearOverrideColor()
{
    ImageSpaceEffectVatsTarget_UseOverrideColor = 0;
}
}   // namespace ns_ImageSpaceEffectVatsTarget_ClearOverrideColor

// @f4 0x142834190
namespace ns_lambda_fdfb7d9b_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_fdfb7d9b_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_fdfb7d9b_ctor

// @f4 0x1428341a0
namespace ns_lambda_fdfb7d9b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_Streamer_RescheduleEntry_TES_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_fdfb7d9b_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES_2(BSTSingletonSDMBase_pinstanceS_23 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_fdfb7d9b_operator_call

// @f4 0x142834230
namespace ns_lambda_2c0e1d38_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_2c0e1d38_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_2c0e1d38_operator_call

// @f4 0x142834250
namespace ns_lambda_2c0e1d38_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_2c0e1d38_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, apArg);
	return true;
}
}   // namespace ns_lambda_2c0e1d38_helper_func_cdecl

// @f4 0x142834280
namespace ns_ImageSpaceEffectVatsTarget_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectVatsTarget_dtor(void*, int);

void* ImageSpaceEffectVatsTarget_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectVatsTarget_dtor(apArg1, apArg2);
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
}   // namespace ns_ImageSpaceEffectVatsTarget_scalar_deleting_dtor

// @f4 0x1428343b0
namespace ns_ImageSpaceEffect_Shutdown {
class ImageSpaceEffectVatsTarget {
public:
    virtual void Shutdown();
};

// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectVatsTarget::Shutdown()
{
}
}   // namespace ns_ImageSpaceEffect_Shutdown

// @f4 0x142b4bce0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectVatsTarget {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectVatsTarget();

void init_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectVatsTarget()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectVatsTarget);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectVatsTarget

// @f4 0x142c09420
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectVatsTarget {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectVatsTarget()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectVatsTarget
