// Functions of bsshader/ImageSpaceEffectTemporalAA in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/ImageSpaceEffect.h"
#include "types/ImageSpaceEffectParam.h"
#include "types/MemoryManager.h"
#include "enums/BSGraphics.h"

// @f4 0x1428735d0  bsshader/ImageSpaceEffectTemporalAA.cpp:33
namespace ns_ImageSpaceEffectTemporalAA_ctor {
struct ImageSpaceEffectTemporalAA
{
	void** pVtable;
	unsigned char bIsActive;
	char pad09[0xa7];
	unsigned int PreviousInvTexSizeX;
	unsigned int PreviousInvTexSizeY;
	unsigned int PreviousDynamicWidthRatio;
	unsigned int PreviousDynamicHeightRatio;
};
extern void* ImageSpaceEffectTemporalAA_vftable[];
void ImageSpaceEffect_ctor(ImageSpaceEffectTemporalAA* apThis);

ImageSpaceEffectTemporalAA* ImageSpaceEffectTemporalAA_ctor(ImageSpaceEffectTemporalAA* apThis)
{
	ImageSpaceEffect_ctor(apThis);
	apThis->pVtable = ImageSpaceEffectTemporalAA_vftable;
	apThis->PreviousInvTexSizeX = 0x3dcccccd;
	apThis->PreviousInvTexSizeY = 0x3dcccccd;
	apThis->PreviousDynamicWidthRatio = 0x3f800000;
	apThis->PreviousDynamicHeightRatio = 0x3f800000;
	apThis->bIsActive = 1;
	return apThis;
}
}   // namespace ns_ImageSpaceEffectTemporalAA_ctor

// @f4 0x142873630  bsshader/ImageSpaceEffectTemporalAA.cpp:39

template <class T>
struct EffectPassArray {
    void* vtable;
    T** data;
    unsigned short capacity, extent, occupied, growBy;

    void setAt(unsigned short index, T* value) {
        if (index >= extent) {
            extent = index + 1;
            if (value) ++occupied;
        } else if (data[index]) {
            if (!value) --occupied;
        } else if (value) {
            ++occupied;
        }
        data[index] = value;
    }

};

struct ImageSpaceEffectTemporalAA;
extern void ImageSpaceEffect_dtor(ImageSpaceEffectTemporalAA*);

struct ImageSpaceEffectTemporalAA {
    virtual ~ImageSpaceEffectTemporalAA();
    bool bIsActive;
    bool bParamsChanged;
    EffectPassArray<ImageSpaceEffect> pEffectList;
    EffectPassArray<ImageSpaceEffectParam> pEffectParamList;
};

// src: RTTI. Each owned pass releases its parameter block before the base effect is destroyed.
ImageSpaceEffectTemporalAA::~ImageSpaceEffectTemporalAA() {
    if (pEffectParamList.data[0]) {
        delete pEffectParamList.data[0];
        pEffectParamList.setAt(0, 0);
    }
    if (pEffectParamList.data[1]) {
        delete pEffectParamList.data[1];
        pEffectParamList.setAt(1, 0);
    }
    if (pEffectParamList.data[6]) {
        delete pEffectParamList.data[6];
        pEffectParamList.setAt(6, 0);
    }
    if (pEffectParamList.data[7]) {
        delete pEffectParamList.data[7];
        pEffectParamList.setAt(7, 0);
    }
    if (pEffectParamList.data[2]) {
        delete pEffectParamList.data[2];
        pEffectParamList.setAt(2, 0);
    }
    if (pEffectParamList.data[3]) {
        delete pEffectParamList.data[3];
        pEffectParamList.setAt(3, 0);
    }
    if (pEffectParamList.data[4]) {
        delete pEffectParamList.data[4];
        pEffectParamList.setAt(4, 0);
    }
    if (pEffectParamList.data[5]) {
        delete pEffectParamList.data[5];
        pEffectParamList.setAt(5, 0);
    }
    ImageSpaceEffect_dtor(this);
}

// @f4 0x142873880  bsshader/ImageSpaceEffectTemporalAA.cpp:91
namespace ns_ImageSpaceEffectTemporalAA_Setup {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int* state);
void* MemoryManager_Allocate(MemoryManager*, size_t size, unsigned alignment, bool aligned);

struct ShaderPass;
struct ShaderBase {
    char shaderState[0x118];
};
struct ImageSpaceEffect { const void* dispatch; };
struct ImageShader : ShaderBase, ImageSpaceEffect {
    bool enabled;
    char textureState[0xcf];
    unsigned textureCount;
    char targetState[0x14];
    unsigned targetCount;
};
struct ImageSpaceManager {
    char managerState[0x18];
    ImageSpaceEffect** pEffectList_m_pBase;
};
struct PassArray {
    ShaderPass** m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;

    void SetAt(unsigned short index, ShaderPass* pass) {
        if (index >= m_usSize) {
            m_usSize = index + 1;
            if (pass) ++m_usESize;
        } else if (pass) {
            if (!m_pBase[index]) ++m_usESize;
        } else if (m_pBase[index]) {
            --m_usESize;
        }
        m_pBase[index] = pass;
    }
};
struct ImageSpaceTexture;
struct NiTPrimitiveArray_ImageSpaceTexture_ptr {
    const void* dispatch;
    ImageSpaceTexture** m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};
struct ImageSpaceEffectTemporalAA {
    char effectState[0x30];
    PassArray passes;
    NiTPrimitiveArray_ImageSpaceTexture_ptr pTextures;
};

ShaderPass* ImageSpaceShaderParam_ctor(void* storage);
void ImageSpaceShaderParam_ResizeConstantGroup(ShaderPass*, unsigned textures, unsigned targets);

void ImageSpaceEffect_SetEffectCount(ImageSpaceEffectTemporalAA*, unsigned passCount);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(NiTPrimitiveArray_ImageSpaceTexture_ptr*, unsigned count);
void ImageSpaceEffect_SetEffect(ImageSpaceEffectTemporalAA*, unsigned index, ImageSpaceEffect& shader, ShaderPass* pass, unsigned flags);


static inline ShaderPass* NewShaderPass() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x90, 0, false);
    return storage ? ImageSpaceShaderParam_ctor(storage) : 0;
}


class NiTexture;
struct ImageSpaceTexture {
    bool bForceAniso;
    NiTexture* pTexture;
    int iRenderTarget, iDepthBuffer, iStencilBuffer;
    unsigned iFilterMode, iClampMode;
    bool AcquiredTarget;
    static void* operator new(size_t size) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer,size,0,false);
    }
    ImageSpaceTexture() : bForceAniso(false), pTexture(0), iRenderTarget(-1), iDepthBuffer(-1), iStencilBuffer(-1),
                     iFilterMode(0), iClampMode(0), AcquiredTarget(false) {}
};
void ImageSpaceEffect_SetTexture(ImageSpaceEffectTemporalAA*,unsigned,ImageSpaceTexture*,unsigned);
void ImageSpaceTexture_SetTextureRenderTarget(ImageSpaceTexture*,int);
void ImageSpaceTexture_SetTextureDepthBuffer(ImageSpaceTexture*,int);
void ImageSpaceTexture_SetClampMode(ImageSpaceTexture*,unsigned);
void ImageSpaceTexture_SetFilterMode(ImageSpaceTexture*,unsigned);
extern float fTAASharpness_uValue_str, fTAALowFreq_uValue_str, fTAAHighFreq_uValue_str, fTAAPostSharpen_uValue_str, fTAAPostOverlay_uValue_str, ImageSpaceEffectTemporalAA_SharpnessS, ImageSpaceEffectTemporalAA_LowFreqS, ImageSpaceEffectTemporalAA_HighFreqS, ImageSpaceEffectTemporalAA_PostSharpenS, ImageSpaceEffectTemporalAA_PostOverlayS;
void ImageSpaceEffect_SetEffectInputs_5(ImageSpaceEffectTemporalAA*, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
void ImageSpaceEffect_SetEffect_2(ImageSpaceEffectTemporalAA*, unsigned, ImageSpaceEffect&, ShaderPass*, unsigned, unsigned);

void ImageSpaceEffectTemporalAA_Setup(ImageSpaceEffectTemporalAA* effect, ImageSpaceManager* apManager) {
    ImageSpaceEffectTemporalAA_SharpnessS = fTAASharpness_uValue_str;
    ImageSpaceEffectTemporalAA_LowFreqS = fTAALowFreq_uValue_str;
    ImageSpaceEffectTemporalAA_HighFreqS = fTAAHighFreq_uValue_str;
    ImageSpaceEffectTemporalAA_PostSharpenS = fTAAPostSharpen_uValue_str;
    ImageSpaceEffectTemporalAA_PostOverlayS = fTAAPostOverlay_uValue_str;
    ImageSpaceEffect_SetEffectCount(effect, 8);
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&effect->pTextures, 7);
    {
        ImageSpaceEffect_SetTexture(effect, 2, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* paccumulation1 = effect->pTextures.m_pBase[2];
        ImageSpaceTexture_SetTextureRenderTarget(paccumulation1, 58);
        ImageSpaceTexture_SetClampMode(paccumulation1, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
    }
    {
        ImageSpaceEffect_SetTexture(effect, 3, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* paccumulation2 = effect->pTextures.m_pBase[3];
        ImageSpaceTexture_SetTextureRenderTarget(paccumulation2, 59);
        ImageSpaceTexture_SetClampMode(paccumulation2, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
    }
    {
        ImageSpaceEffect_SetTexture(effect, 4, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* pmotion = effect->pTextures.m_pBase[4];
        ImageSpaceTexture_SetTextureRenderTarget(pmotion, 32);
        ImageSpaceTexture_SetClampMode(pmotion, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
    }
    {
        ImageSpaceEffect_SetTexture(effect, 5, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* pdepth = effect->pTextures.m_pBase[5];
        ImageSpaceTexture_SetTextureDepthBuffer(pdepth, 1);
        ImageSpaceTexture_SetClampMode(pdepth, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
    }
    {
        ImageSpaceEffect_SetTexture(effect, 6, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* pmask = effect->pTextures.m_pBase[6];
        ImageSpaceTexture_SetTextureRenderTarget(pmask, 30);
        ImageSpaceTexture_SetClampMode(pmask, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[190]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(0, pass);
        ImageSpaceEffect_SetEffectInputs_5(effect, 0, 1, 2, 4, 5, 6, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_BILERP, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect_2(effect, 0, *shader, pass, 3, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[191]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(2, pass);
        ImageSpaceEffect_SetEffectInputs_5(effect, 2, 1, 2, 4, 5, 6, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_BILERP, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect_2(effect, 2, *shader, pass, 3, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[192]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(4, pass);
        ImageSpaceEffect_SetEffectInputs_5(effect, 4, 1, 2, 4, 5, 6, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_BILERP, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect_2(effect, 4, *shader, pass, 3, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[190]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(1, pass);
        ImageSpaceEffect_SetEffectInputs_5(effect, 1, 1, 3, 4, 5, 6, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_BILERP, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect_2(effect, 1, *shader, pass, 2, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[191]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(3, pass);
        ImageSpaceEffect_SetEffectInputs_5(effect, 3, 1, 3, 4, 5, 6, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_BILERP, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect_2(effect, 3, *shader, pass, 2, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[192]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(5, pass);
        ImageSpaceEffect_SetEffectInputs_5(effect, 5, 1, 3, 4, 5, 6, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_BILERP, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect_2(effect, 5, *shader, pass, 2, 0);
    }
}
}   // namespace ns_ImageSpaceEffectTemporalAA_Setup

// @f4 0x142874910  bsshader/ImageSpaceEffectTemporalAA.cpp:297
namespace ns_ImageSpaceEffectTemporalAA_IsActive {
extern int32_t BSGraphics_gState_TaaState;
extern int32_t BSGraphics_gState_TaaDisableCounter;
struct ImageSpaceEffectTemporalAA {
    char pad00[8];
    bool bIsActive;  // 08
};

// True in mode 1 with the object enabled and the second global clear.
bool ImageSpaceEffectTemporalAA_IsActive(const ImageSpaceEffectTemporalAA* object)
{
    return BSGraphics_gState_TaaState == 1 && object->bIsActive && BSGraphics_gState_TaaDisableCounter == 0;
}
}   // namespace ns_ImageSpaceEffectTemporalAA_IsActive

// @f4 0x142874c20
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectTemporalAA_dtor(void*, int);

void* ImageSpaceEffectTemporalAA_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectTemporalAA_dtor(apArg1, apArg2);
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
