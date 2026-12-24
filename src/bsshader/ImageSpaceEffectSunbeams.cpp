// Functions of bsshader/ImageSpaceEffectSunbeams in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include <utility>

// @f4 0x142870e60
namespace ns_ImageSpaceEffectSunbeams_ctor {
struct Object
{
	void** pVtable;
	unsigned char uiValue;
};
extern void* ImageSpaceEffectSunbeams_vftable[];
void ImageSpaceEffect_ctor(Object* apThis);

Object* ImageSpaceEffectSunbeams_ctor(Object* apThis)
{
	ImageSpaceEffect_ctor(apThis);
	apThis->pVtable = ImageSpaceEffectSunbeams_vftable;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace ns_ImageSpaceEffectSunbeams_ctor

// @f4 0x142870e90
namespace ns_ImageSpaceEffectSunbeams_dtor {
struct Object;
struct Type1_30;
class Type2_8;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	Type1_30* p30;
	char pad38[0x2];
	unsigned short u3a;
	unsigned short u3c;
};

struct Type1_30
{
	char pad00[0x8];
	Type2_8* p8;
};

class Type2_8
{

public:
	virtual void V0(unsigned int);
};

extern void* ImageSpaceEffectSunbeams_vftable[];
void ImageSpaceEffect_dtor(Object*);

void ImageSpaceEffectSunbeams_dtor(Object* apThis)
{
	apThis->pVtable = ImageSpaceEffectSunbeams_vftable;
	Type2_8* v0 = apThis->p30->p8;
	if (v0)
	{
	v0->V0(1);
	if (1 >= apThis->u3a)
	{
	apThis->u3a = 2;
	}
	else
	{
	if (apThis->p30->p8)
	{
	apThis->u3c = apThis->u3c + 0xffff;
	}
	}
	apThis->p30->p8 = 0;
	}
	ImageSpaceEffect_dtor(apThis);
}
}   // namespace ns_ImageSpaceEffectSunbeams_dtor

// @f4 0x142871280
namespace ns_ImageSpaceEffectSunbeams_UpdateParams {
class ImageSpaceEffectParam {};
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
    void SetPixelConstant(int aiIndex, float afVal0, float afVal1, float afVal2, float afVal3);
};

class ImageSpaceTexture {
public:
    void SetClampMode(int aeMode);
    int GetStencilBuffer() const;
};

template <class T>
class NiTPrimitiveArray {
public:
    virtual ~NiTPrimitiveArray();
    T* m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    bool bIsActive, bParamsChanged;
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
    NiTPrimitiveArray<ImageSpaceEffectParam*> pEffectParamList;
    NiTPrimitiveArray<ImageSpaceTexture*> pTextures;
};

class ImageSpaceEffectSunbeams : public ImageSpaceEffect {
public:
    virtual bool UpdateParams(ImageSpaceEffectParam*);
};

extern void ImageSpaceTexture_SetFilterMode(ImageSpaceTexture* self, int aiMode);
extern void ImageSpaceShaderParam_SetPixelConstant_2(ImageSpaceShaderParam* self, int aiIndex, float afVal0, float afVal1, float afVal2, float afVal3);
extern int ImageSpaceTexture_GetRenderTarget(const ImageSpaceTexture* self);

struct CameraState {
    char unk000[0x170];
    float fNear;
    float fFar;
};
struct Target {
    unsigned width, height;
    char properties[24];
};
struct NiPoint2 {
    float x, y;
};
struct NiColor {
    float r, g, b;
};

extern CameraState* BSShaderManager_spCamera;
extern const Target BSGraphics_gRenderTargetManager[];
extern const float BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
extern float ImageSpaceEffectSunbeams_fIntensity;
extern NiPoint2 ImageSpaceEffectSunbeams_SunPos;
extern NiColor ImageSpaceEffectSunbeams_GlareColor;

// src: PC_PDB_2019 0x142871280
bool ImageSpaceEffectSunbeams::UpdateParams(ImageSpaceEffectParam*)
{
    ImageSpaceTexture_SetFilterMode(pTextures.m_pBase[1], 1);
    float fNear = BSShaderManager_spCamera->fNear;
    float fFar = BSShaderManager_spCamera->fFar;
    ImageSpaceShaderParam* pparam = static_cast<ImageSpaceShaderParam*>(pEffectParamList.m_pBase[1]);
    ImageSpaceShaderParam_SetPixelConstant_2(pparam, 1, -100000000.0f, fNear, fFar - fNear, fFar * fNear);
    int target = ImageSpaceTexture_GetRenderTarget(pTextures.m_pBase[0]);
    float fWidth = static_cast<float>(static_cast<unsigned>(BSGraphics_gRenderTargetManager[target].width * BSGraphics_gRenderTargetManager_fDynamicWidthRatio));
    float fHeight = static_cast<float>(static_cast<unsigned>(BSGraphics_gRenderTargetManager[target].height * BSGraphics_gRenderTargetManager_fDynamicHeightRatio));
    NiPoint2 kInvSize = { 1.0f / fWidth, 1.0f / fHeight };
    ImageSpaceShaderParam_SetPixelConstant_2(pparam, 0, kInvSize.x, kInvSize.y, fWidth, fHeight);
    ImageSpaceShaderParam_SetPixelConstant_2(pparam, 2, ImageSpaceEffectSunbeams_SunPos.x, ImageSpaceEffectSunbeams_SunPos.y, ImageSpaceEffectSunbeams_fIntensity, 0.0f);
    ImageSpaceShaderParam_SetPixelConstant_2(pparam, 3, ImageSpaceEffectSunbeams_GlareColor.r, ImageSpaceEffectSunbeams_GlareColor.g, ImageSpaceEffectSunbeams_GlareColor.b, 0.0f);
    ImageSpaceTexture_SetFilterMode(pTextures.m_pBase[3], 1);
    return true;
}
}   // namespace ns_ImageSpaceEffectSunbeams_UpdateParams

// @f4 0x142871410
namespace ns_ImageSpaceEffectSunbeams_ReturnTextures {
class ImageSpaceEffectSunbeams {
public:
    virtual void ReturnTextures();
};

// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectSunbeams::ReturnTextures()
{
}
}   // namespace ns_ImageSpaceEffectSunbeams_ReturnTextures

// @f4 0x142871420
namespace ns_ImageSpaceEffectSunbeams_lambda_006046ef_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* ImageSpaceEffectSunbeams_lambda_006046ef_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_ImageSpaceEffectSunbeams_lambda_006046ef_ctor

// @f4 0x142871430
namespace ns_ImageSpaceEffectSunbeams_lambda_006046ef_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool ImageSpaceEffectSunbeams_lambda_006046ef_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiTexture((char*)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_ImageSpaceEffectSunbeams_lambda_006046ef_operator_call

// @f4 0x1428714c0
namespace ns_ImageSpaceEffectSunbeams_lambda_a3af64d0_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool ImageSpaceEffectSunbeams_lambda_a3af64d0_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}
}   // namespace ns_ImageSpaceEffectSunbeams_lambda_a3af64d0_operator_call

// @f4 0x1428714e0
namespace ns_ImageSpaceEffectSunbeams_lambda_a3af64d0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool ImageSpaceEffectSunbeams_lambda_a3af64d0_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}
}   // namespace ns_ImageSpaceEffectSunbeams_lambda_a3af64d0_helper_func_cdecl

// @f4 0x142871510
namespace ns_ImageSpaceEffectSunbeams_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectSunbeams_dtor(void*, int);

void* ImageSpaceEffectSunbeams_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectSunbeams_dtor(apArg1, apArg2);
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
}   // namespace ns_ImageSpaceEffectSunbeams_scalar_deleting_dtor

// @f4 0x142871570
namespace ns_ImageSpaceEffectSunbeams_IsActive {
extern bool ImageSpaceEffectSunbeams_bEnabled;
struct Object {
    char pad00[8];
    bool enabled;  // 08
};

// True when both the object's flag and the global flag at 0x146732914 are set.
bool ImageSpaceEffectSunbeams_IsActive(Object* object)
{
    return object->enabled && ImageSpaceEffectSunbeams_bEnabled;
}
}   // namespace ns_ImageSpaceEffectSunbeams_IsActive
