// Functions of bsshader/ImageSpaceEffectDepthOfField in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/Texture.h"
#include "shared/ImageSpaceEffectParam.h"
#include "shared/NiTPrimitiveArray.h"
#include "types/ImageSpaceTexture.h"
#include "enums/ImageSpaceEffectDepthOfField_DepthOfFieldMode.h"
#include "MemoryManager.h"

// @f4 0x1428d0890  bsshader/ImageSpaceEffectDepthOfField.cpp:53
namespace ns_ImageSpaceEffectDepthOfField_dtor {
struct ImageSpaceEffectDepthOfField;
struct Object2;
struct ImageSpaceEffectParam;
struct Object4;
struct Object5;
struct Object6;

struct ImageSpaceEffectDepthOfField
{
    void* m0;
    uint8_t pad8[0x28];
    Object2* pEffectParamList_m_pBase;
    uint8_t pad38[0x2];
    unsigned short pEffectParamList_m_usSize;
    unsigned short pEffectParamList_m_usESize;
    uint8_t pad3e[0x72];
    void* mb0;
    void* pEffectOn_m_pBase;
    uint8_t padc0[0x8];
    unsigned char MaskBuffer;
    uint8_t padc9[0x9f];
    unsigned char UseFog;
};

struct Object2
{
    Object5* m0;
    Object4* m8;
    ImageSpaceEffectParam* m10;
    Object6* m18;
};

struct ImageSpaceEffectParam
{
    virtual void vf0(int);
};

struct Object4
{
    virtual void vf0(int);
};

struct Object5
{
    virtual void vf0(int);
};

struct Object6
{
    virtual void vf0(int);
};

extern unsigned char NiTArray_bool_NiTMallocInterface_bool_vftable[];
extern unsigned char ImageSpaceEffectDepthOfField_vftable[];
void NiFree_NiMemoryDefines(void*);
void ImageSpaceTexture_dtor(void*);
void ImageSpaceEffect_dtor(void*);

void ImageSpaceEffectDepthOfField_dtor(ImageSpaceEffectDepthOfField* apArg1)
{
    apArg1->m0 = ImageSpaceEffectDepthOfField_vftable;
    if (apArg1->pEffectParamList_m_pBase->m10 != 0)
    {
        apArg1->pEffectParamList_m_pBase->m10->vf0(1);
        if (((unsigned short)(1 + 1)) >= apArg1->pEffectParamList_m_usSize)
        {
            apArg1->pEffectParamList_m_usSize = 1 + 2;
        }
        else
        {
            if (apArg1->pEffectParamList_m_pBase->m10 != 0)
            {
                apArg1->pEffectParamList_m_usESize += 0xffff;
            }
        }
        apArg1->pEffectParamList_m_pBase->m10 = 0;
    }
    if (apArg1->pEffectParamList_m_pBase->m8 != 0)
    {
        apArg1->pEffectParamList_m_pBase->m8->vf0(1);
        if (1 >= apArg1->pEffectParamList_m_usSize)
        {
            apArg1->pEffectParamList_m_usSize = 1 + 1;
        }
        else
        {
            if (apArg1->pEffectParamList_m_pBase->m8 != 0)
            {
                apArg1->pEffectParamList_m_usESize += 0xffff;
            }
        }
        apArg1->pEffectParamList_m_pBase->m8 = 0;
    }
    if (apArg1->pEffectParamList_m_pBase->m0 != 0)
    {
        apArg1->pEffectParamList_m_pBase->m0->vf0(1);
        if (0 >= apArg1->pEffectParamList_m_usSize)
        {
            apArg1->pEffectParamList_m_usSize = 1;
        }
        else
        {
            if (apArg1->pEffectParamList_m_pBase->m0 != 0)
            {
                apArg1->pEffectParamList_m_usESize += 0xffff;
            }
        }
        apArg1->pEffectParamList_m_pBase->m0 = 0;
    }
    if (apArg1->pEffectParamList_m_pBase->m0 != 0)
    {
        apArg1->pEffectParamList_m_pBase->m0->vf0(1);
        if (0 >= apArg1->pEffectParamList_m_usSize)
        {
            apArg1->pEffectParamList_m_usSize = 1;
        }
        else
        {
            if (apArg1->pEffectParamList_m_pBase->m0 != 0)
            {
                apArg1->pEffectParamList_m_usESize += 0xffff;
            }
        }
        apArg1->pEffectParamList_m_pBase->m0 = 0;
    }
    if (apArg1->pEffectParamList_m_pBase->m18 != 0)
    {
        apArg1->pEffectParamList_m_pBase->m18->vf0(1);
        if (((unsigned short)(1 + 2)) >= apArg1->pEffectParamList_m_usSize)
        {
            apArg1->pEffectParamList_m_usSize = 4;
        }
        else
        {
            if (apArg1->pEffectParamList_m_pBase->m18 != 0)
            {
                apArg1->pEffectParamList_m_usESize += 0xffff;
            }
        }
        apArg1->pEffectParamList_m_pBase->m18 = 0;
    }
    void* cur = &apArg1->UseFog;
    int cur2 = 1 + 1;
    do
    {
        cur = (uint8_t*)cur - 0x28;
        ImageSpaceTexture_dtor(cur);
        --cur2;
    } while ((cur2) >= 0);
    ImageSpaceTexture_dtor(&apArg1->MaskBuffer);
    void* value13 = apArg1->pEffectOn_m_pBase;
    apArg1->mb0 = NiTArray_bool_NiTMallocInterface_bool_vftable;
    NiFree_NiMemoryDefines(value13);
    ImageSpaceEffect_dtor(apArg1);
}
}   // namespace ns_ImageSpaceEffectDepthOfField_dtor

// @f4 0x1428d0eb0  bsshader/ImageSpaceEffectDepthOfField.cpp:133
struct Buffer;
struct Shader { char shaderState[0xa8]; bool enabled; };
template<class T>
struct EffectList {
    T** entries;
    uint16_t capacity, size, occupied, growBy;
    void SetAt(uint16_t index, T* item) {
        if (index >= size) {
            size = index + 1;
            if (item) ++occupied;
        } else if (item) {
            if (!entries[index]) ++occupied;
        } else if (entries[index]) --occupied;
        entries[index] = item;
    }
};
struct Stage {
    char effectState[0x18];
    EffectList<Shader> shaders;
};
struct PassMode { uint32_t flags; bool masked; };
struct ImageEffect {
    char effectState[0x18];
    EffectList<Stage> stages;
    void* passAllocator;
    EffectList<Buffer> passes;
    void* textureAllocator;
    EffectList<Texture> textures;
    char additionalTargets[0x60];
    PassMode* pEffectOn_m_pBase;
};
struct Camera { char frustum[0x170]; float nearPlane, farPlane; };
struct FocusOverride {
    char imageSpaceValues[0x40];
    float strength, distance, range, mode;
};
struct ImageManager {
    char state[0x18];
    Stage** effects;
    char imageData[0x50];
    FocusOverride* overrideParams;
    char postProcessSettings[0x94];
    float strength, distance, range, fade, radius, mode;
};
extern ImageManager* ImageSpaceManager_pInstance;
extern Camera* BSShaderManager_spCamera;
extern uint32_t BSShaderManager_St_uiCameraInWaterState;
extern float fRenderDepthMaxDepth_uValue_str, BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
struct Color { float r, g, b, a; };
extern Color BSWaterShader_kUnderwaterFogColor, BSWaterShaderProperty_WaterColorMult;
extern float BSWaterShader_kUnderwaterFogParams[3];
extern bool ImageSpaceEffectBlur_bForceBlurInComputeShaders;
extern float ImageSpaceEffectBlur_fBlurRadius;
void ImageSpaceShaderParam_SetPixelConstant_2(Buffer* buffer, uint32_t slot, float x, float y, float z, float w);
void ImageSpaceShaderParam_SetBlurClearMode(Buffer* buffer);
void ImageSpaceTexture_GetDimensions(Texture* texture, int32_t* width, int32_t* height);
void ImageSpaceEffect_SetEffect(ImageEffect* effect, uint32_t slot, Stage* stage, Buffer* setup, uint32_t flags);

bool ImageSpaceEffectDepthOfField_UpdateParams(ImageEffect* effect, const ImageSpaceEffectParam*) {
    ImageManager* manager = ImageSpaceManager_pInstance;
    const float fnear = BSShaderManager_spCamera->nearPlane;
    const float ffar = BSShaderManager_spCamera->farPlane;
    float fstrength, fdepth, frange;
    uint32_t settings;
    if (BSShaderManager_St_uiCameraInWaterState == 3 && manager->overrideParams) {
        FocusOverride* params = manager->overrideParams;
        fstrength = params->strength; fdepth = params->distance; frange = params->range;
        settings = static_cast<uint32_t>(params->mode);
    } else {
        fdepth = manager->distance; frange = manager->range; fstrength = manager->strength;
        settings = static_cast<uint32_t>(manager->mode);
    }
    const float ffar_near = ffar - fnear;
    const float ffarnear = ffar * fnear;
    const uint32_t emode = settings & 3;
    const float fblurfront = emode > 1 ? 0.0f : 1.0f;
    const float fblurback = (emode == ImageSpaceEffectDepthOfField_DepthOfFieldMode::DOF_FRONT_BACK || emode == ImageSpaceEffectDepthOfField_DepthOfFieldMode::DOF_BACK) ? 1.0f : 0.0f;
    const float fnosky = (settings & 4) > 0 ? 1.0f : 0.0f;
    const float fmindistance = fdepth - frange;
    const float fmaxdistance = frange + fdepth;
    Buffer* pparam = effect->pEffectOn_m_pBase->masked ? effect->passes.entries[4] : effect->passes.entries[2];
    ImageSpaceShaderParam_SetPixelConstant_2(pparam, 0, fdepth - fmindistance, fmaxdistance - fdepth, fdepth, fRenderDepthMaxDepth_uValue_str);
    ImageSpaceShaderParam_SetPixelConstant_2(pparam, 1, fstrength, fblurfront, fblurback, fnosky);
    ImageSpaceShaderParam_SetPixelConstant_2(pparam, 2, -100000000.0f, fnear, ffar_near, ffarnear);
    ImageSpaceShaderParam_SetPixelConstant_2(pparam, 3, BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio, 1.0f / BSGraphics_gRenderTargetManager_fDynamicWidthRatio, 1.0f / BSGraphics_gRenderTargetManager_fDynamicHeightRatio);
    if (effect->pEffectOn_m_pBase->masked) {
        const Color uwfogcolor = {
            BSWaterShaderProperty_WaterColorMult.r * BSWaterShader_kUnderwaterFogColor.r, BSWaterShaderProperty_WaterColorMult.g * BSWaterShader_kUnderwaterFogColor.g,
            BSWaterShaderProperty_WaterColorMult.b * BSWaterShader_kUnderwaterFogColor.b, BSWaterShaderProperty_WaterColorMult.a * BSWaterShader_kUnderwaterFogColor.a
        };
        ImageSpaceShaderParam_SetPixelConstant_2(pparam, 4, uwfogcolor.r, uwfogcolor.g, uwfogcolor.b, uwfogcolor.a);
        ImageSpaceShaderParam_SetPixelConstant_2(pparam, 5, BSWaterShader_kUnderwaterFogParams[0], BSWaterShader_kUnderwaterFogParams[1], BSWaterShader_kUnderwaterFogParams[2], 0);
    }
    int32_t iheight, iwidth;
    ImageSpaceTexture_GetDimensions(effect->textures.entries[1], &iwidth, &iheight);
    const float pixelWidth = static_cast<float>(iwidth);
    const float pixelHeight = static_cast<float>(iheight);
    pparam = effect->passes.entries[0];
    ImageSpaceShaderParam_SetBlurClearMode(pparam);
    ImageSpaceShaderParam_SetPixelConstant_2(pparam, 1, 1.0f / pixelWidth, 1.0f / pixelHeight, 0, 0);
    ImageSpaceShaderParam_SetPixelConstant_2(pparam, 0, BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio, 2.0f / (iwidth * BSGraphics_gRenderTargetManager_fDynamicWidthRatio), 2.0f / (iheight * BSGraphics_gRenderTargetManager_fDynamicHeightRatio));
    uint32_t uiradius = settings >> 3;
    if (!uiradius) uiradius = 3;
    ImageSpaceEffectBlur_fBlurRadius = static_cast<float>(uiradius);
    const uint32_t variant = (ImageSpaceEffectBlur_bForceBlurInComputeShaders ? 47 : 23) - 1 + uiradius;
    ImageSpaceEffect_SetEffect(effect, 1, ImageSpaceManager_pInstance->effects[variant], 0, 2);
    Stage* stage = effect->stages.entries[1];
    for (uint32_t i = 0; i < stage->shaders.size; ++i)
        stage->shaders.entries[i]->enabled = false;
    Stage* composite;
    if (effect->pEffectOn_m_pBase->masked)
        composite = emode == ImageSpaceEffectDepthOfField_DepthOfFieldMode::DOF_BACK ? ImageSpaceManager_pInstance->effects[95] : ImageSpaceManager_pInstance->effects[87];
    else
        composite = emode == ImageSpaceEffectDepthOfField_DepthOfFieldMode::DOF_BACK ? ImageSpaceManager_pInstance->effects[94] : ImageSpaceManager_pInstance->effects[86];
    effect->stages.SetAt(2, composite);
    return true;
}

// @f4 0x1428d1350  bsshader/ImageSpaceEffectDepthOfField.cpp:222
namespace ns_ImageSpaceEffectDepthOfField_BorrowTextures {
struct ImageSpaceEffectDepthOfField;
struct Object2;
struct Object3;

struct ImageSpaceEffectDepthOfField
{
    uint8_t pad0[0x48];
    Object2* pTextures_m_pBase;
    uint8_t pad50[0x2];
    uint16_t pTextures_m_usSize;
    uint16_t pTextures_m_usESize;
    uint8_t pad56[0x62];
    Object3* mb8;
    uint8_t padb9[0xf];
    uint8_t mc8;
    uint8_t padc9[0x27];
    uint8_t mf0;
    uint8_t padf1[0x27];
    uint8_t m118;
    uint8_t pad119[0x27];
    uint8_t m140;
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};

struct Object3
{
    uint8_t pad0[0x3];
    uint8_t m3;
};

extern "C" void ImageSpaceTexture_SetTextureRenderTarget(void*, int);
extern "C" void ImageSpaceTexture_SetTextureDepthBuffer(void*, int);

void ImageSpaceEffectDepthOfField_BorrowTextures(ImageSpaceEffectDepthOfField* param)
{
    ImageSpaceEffectDepthOfField* value = param;
    ImageSpaceTexture* tex1 = (ImageSpaceTexture*)((uint8_t*)value + 0xf0);
    ImageSpaceTexture_SetTextureRenderTarget(tex1, 0x46);
    uint16_t index1 = 2;
    uint16_t next1 = (uint16_t)(index1 + 1);
    uint16_t minus1 = (uint16_t)-1;
    if (index1 >= value->pTextures_m_usSize)
    {
        value->pTextures_m_usSize = next1;
        if (tex1 != 0)
        {
            value->pTextures_m_usESize++;
        }
    }
    else
    {
        Object2* obj = value->pTextures_m_pBase;
        if (tex1 != 0)
        {
            if (obj->m10 == 0)
            {
                value->pTextures_m_usESize++;
            }
        }
        else if (obj->m10 != 0)
        {
            value->pTextures_m_usESize = (uint16_t)(value->pTextures_m_usESize + minus1);
        }
    }
    (&value->pTextures_m_pBase->m10)[0] = tex1;
    ImageSpaceTexture* tex2 = (ImageSpaceTexture*)((uint8_t*)value + 0x118);
    ImageSpaceTexture_SetTextureRenderTarget(tex2, 0x44);
    uint16_t index2 = 4;
    if (next1 >= value->pTextures_m_usSize)
    {
        value->pTextures_m_usSize = index2;
        if (tex2 != 0)
        {
            value->pTextures_m_usESize++;
        }
    }
    else
    {
        Object2* obj = value->pTextures_m_pBase;
        if (tex2 != 0)
        {
            if (obj->m18 == 0)
            {
                value->pTextures_m_usESize++;
            }
        }
        else if (obj->m18 != 0)
        {
            value->pTextures_m_usESize = (uint16_t)(value->pTextures_m_usESize + minus1);
        }
    }
    (&value->pTextures_m_pBase->m18)[0] = tex2;
    uint16_t index3 = 5;
    if (value->mb8->m3 != 0)
    {
        ImageSpaceEffectDepthOfField* tex3 = (ImageSpaceEffectDepthOfField*)((uint8_t*)value + 0xc8);
        if (index3 >= value->pTextures_m_usSize)
        {
            value->pTextures_m_usSize = 6;
            if (tex3 != 0)
            {
                value->pTextures_m_usESize++;
            }
        }
        else
        {
            Object2* obj = value->pTextures_m_pBase;
            if (tex3 != 0)
            {
                if (obj->m28 == 0)
                {
                    value->pTextures_m_usESize++;
                }
            }
            else if (obj->m28 != 0)
            {
                value->pTextures_m_usESize = (uint16_t)(value->pTextures_m_usESize + minus1);
            }
        }
        (&value->pTextures_m_pBase->m28)[0] = tex3;
    }
    else
    {
        if (index3 >= value->pTextures_m_usSize)
        {
            value->pTextures_m_usSize = 6;
        }
        else if (value->pTextures_m_pBase->m28 != 0)
        {
            value->pTextures_m_usESize = (uint16_t)(value->pTextures_m_usESize + minus1);
        }
        (&value->pTextures_m_pBase->m28)[0] = 0;
    }
    ImageSpaceTexture* tex4 = (ImageSpaceTexture*)((uint8_t*)value + 0x140);
    ImageSpaceTexture_SetTextureDepthBuffer(tex4, 1);
    if (index2 >= value->pTextures_m_usSize)
    {
        value->pTextures_m_usSize = index3;
        if (tex4 != 0)
        {
            value->pTextures_m_usESize++;
        }
    }
    else
    {
        Object2* obj = value->pTextures_m_pBase;
        if (tex4 != 0)
        {
            if (obj->m20 == 0)
            {
                value->pTextures_m_usESize++;
            }
        }
        else if (obj->m20 != 0)
        {
            value->pTextures_m_usESize = (uint16_t)(value->pTextures_m_usESize + minus1);
        }
    }
    (&value->pTextures_m_pBase->m20)[0] = tex4;
}
}   // namespace ns_ImageSpaceEffectDepthOfField_BorrowTextures

// @f4 0x1428d1530  bsshader/ImageSpaceEffectDepthOfField.cpp:254


// src: PC_PDB_2019 (ImageSpaceEffect, reduced)
class ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffect();

    bool bIsActive;                                     // 08
    bool bParamsChanged;                                // 09
    void* pEffectList;                                  // 10
    uint64_t uiEffectListCapacity;                      // 18
    uint64_t uiEffectListSize;                          // 20
    void* pParent;                                      // 28
    void* pShaderInfo;                                  // 30
    void* pEffectParamList;                             // 38
    NiTPrimitiveArray<ImageSpaceTexture*> TextureA;     // 40
};

// src: PC_PDB_2019 (ImageSpaceEffectOption)
class ImageSpaceEffectOption : public ImageSpaceEffect
{
};

// src: PC_PDB_2019 0x1428d1530
class ImageSpaceEffectDepthOfField : public ImageSpaceEffectOption
{
public:
    virtual void ReturnTextures();
};

// src: PC_PDB_2019 0x1428d1530
void ImageSpaceEffectDepthOfField::ReturnTextures()
{
    TextureA.SetAt(2, 0);
    TextureA.SetAt(3, 0);
    TextureA.GetAt(4)->ClearTexture();
    TextureA.SetAt(4, 0);
    if (TextureA.GetAt(5))
        TextureA.SetAt(5, 0);
}

// @f4 0x1428d1620
void ImageSpaceEffectDepthOfField_dtor(void*, int);

void* ImageSpaceEffectDepthOfField_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectDepthOfField_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        MemoryManager::Instance().Deallocate(apArg1, false);
    }
    return apArg1;
}
