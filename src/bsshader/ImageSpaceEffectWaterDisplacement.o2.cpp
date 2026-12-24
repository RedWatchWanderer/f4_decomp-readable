// Functions of bsshader/ImageSpaceEffectWaterDisplacement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x14288ee50
namespace ns_ImageSpaceEffectWaterDisplacement_dtor {
// An effect parameter; its deleting destructor lives in virtual slot 0.
// src: PDB 1.10.155
struct ImageSpaceEffectParam {
    virtual void dtr_ImageSpaceEffectParam(int flags) = 0;
};

// Reference-counted shape; slot 1 releases the object when the count reaches zero.
// src: PDB 1.10.155
struct BSTriShape {
    virtual void dtr_BSTriShape() = 0;
    virtual void DeleteThis() = 0;
    volatile long m_uiRefCount;
};

struct EffectParamArray {
    void* vftable;
    ImageSpaceEffectParam** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

struct ImageSpaceEffectWaterDisplacement {
    void* vftable;
    bool bIsActive;
    bool bParamsChanged;
    char pad0[6];
    EffectParamArray pEffectList;
    EffectParamArray pEffectParamList;
    char pad1[0x70];
    BSTriShape* spPartialScreenTriShape;

    ~ImageSpaceEffectWaterDisplacement();  // src: PDB 1.10.155
};

extern "C" unsigned char ImageSpaceEffectWaterDisplacement_vftable[];
extern "C" void ImageSpaceEffect_dtor(void* thisPtr);

ImageSpaceEffectWaterDisplacement::~ImageSpaceEffectWaterDisplacement()
{
    vftable = ImageSpaceEffectWaterDisplacement_vftable;

    for (unsigned int i = 0; i < 9; ++i) {
        ImageSpaceEffectParam* param = pEffectParamList.m_pBase[i];
        if (param != nullptr) {
            param->dtr_ImageSpaceEffectParam(1);
            if (i >= pEffectParamList.m_usSize) {
                pEffectParamList.m_usSize = static_cast<uint16_t>(i + 1);
            } else {
                if (pEffectParamList.m_pBase[i] != nullptr) {
                    --pEffectParamList.m_usESize;
                }
            }
            pEffectParamList.m_pBase[i] = nullptr;
        }
    }

    BSTriShape* shape = spPartialScreenTriShape;
    if (shape != nullptr) {
        uint32_t newRefCount = _InterlockedDecrement(&shape->m_uiRefCount);
        if (newRefCount == 0) {
            shape->DeleteThis();
        }
    }

    ImageSpaceEffect_dtor(this);
}
}   // namespace ns_ImageSpaceEffectWaterDisplacement_dtor

// @f4 0x14288ef10
namespace ns_ImageSpaceEffectWaterDisplacement_Setup {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int* state);
void* MemoryManager_Allocate(MemoryManager*, size_t size, unsigned alignment, bool aligned);

struct ShaderPass { char passState[0xc]; bool useRenderTarget; };
struct ShaderBase {
    char shaderState[0x118];
};
struct ImageEffectBase { const void* dispatch; };
struct ImageShader : ShaderBase, ImageEffectBase {
    char effectState[0xa0];
    bool enabled;
    char textureState[0x2f];
    unsigned textureCount;
    char targetState[0x14];
    unsigned targetCount;
};
struct ImageManager {
    char managerState[0x18];
    ImageEffectBase** effects;
};
struct PassArray {
    ShaderPass** entries;
    unsigned short capacity, size, occupied, growBy;

    void SetAt(unsigned short index, ShaderPass* pass) {
        if (index >= size) {
            size = index + 1;
            if (pass) ++occupied;
        } else if (pass) {
            if (!entries[index]) ++occupied;
        } else if (entries[index]) {
            --occupied;
        }
        entries[index] = pass;
    }
};
struct RenderTargets {
    const void* dispatch;
    void** entries;
    unsigned short capacity, size, occupied, growBy;
};
struct ImageEffect {
    char effectState[0x30];
    PassArray passes;
    RenderTargets targets;
};

ShaderPass* ImageSpaceShaderParam_ctor(void* storage);
void ImageSpaceShaderParam_ResizeConstantGroup(ShaderPass*, unsigned textures, unsigned targets);
void ImageSpaceEffect_SetEffectCount(ImageEffect*, unsigned passCount);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(RenderTargets*, unsigned count);
void ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int(ImageEffect*, unsigned index, ImageEffectBase& shader, ShaderPass* pass, unsigned flags);

static inline ShaderPass* NewShaderPass() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x90, 0, false);
    return storage ? ImageSpaceShaderParam_ctor(storage) : 0;
}

void ImageSpaceEffectWaterDisplacement_Setup(ImageEffect* effect, ImageManager* manager)
{
    ImageSpaceEffect_SetEffectCount(effect, 9);
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&effect->targets, 2);
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[141]);
        shader->enabled = false;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        pass->useRenderTarget = false;
        effect->passes.SetAt(0, pass);
        ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int(effect, 0, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[142]);
        shader->enabled = false;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        pass->useRenderTarget = false;
        effect->passes.SetAt(1, pass);
        ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int(effect, 1, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[143]);
        shader->enabled = false;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(2, pass);
        ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int(effect, 2, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[144]);
        shader->enabled = false;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(3, pass);
        ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int(effect, 3, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[145]);
        shader->enabled = false;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(4, pass);
        ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int(effect, 4, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[146]);
        shader->enabled = false;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(5, pass);
        ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int(effect, 5, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[147]);
        shader->enabled = false;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        pass->useRenderTarget = false;
        effect->passes.SetAt(6, pass);
        ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int(effect, 6, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[148]);
        shader->enabled = false;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        pass->useRenderTarget = false;
        effect->passes.SetAt(7, pass);
        ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int(effect, 7, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[149]);
        shader->enabled = false;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        pass->useRenderTarget = false;
        effect->passes.SetAt(8, pass);
        ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int(effect, 8, *shader, pass, 0);
    }
}
}   // namespace ns_ImageSpaceEffectWaterDisplacement_Setup
