// Functions of bsshader/ImageSpaceEffectTemporalAA in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1428735d0
namespace ns_ImageSpaceEffectTemporalAA_ctor {
struct Object
{
	void** pVtable;
	unsigned char u8;
	char pad09[0xa7];
	unsigned int ub0;
	unsigned int ub4;
	unsigned int ub8;
	unsigned int ubc;
};
extern void* ImageSpaceEffectTemporalAA_vftable[];
void ImageSpaceEffect_ctor(Object* apThis);

Object* ImageSpaceEffectTemporalAA_ctor(Object* apThis)
{
	ImageSpaceEffect_ctor(apThis);
	apThis->pVtable = ImageSpaceEffectTemporalAA_vftable;
	apThis->ub0 = 0x3dcccccd;
	apThis->ub4 = 0x3dcccccd;
	apThis->ub8 = 0x3f800000;
	apThis->ubc = 0x3f800000;
	apThis->u8 = 1;
	return apThis;
}
}   // namespace ns_ImageSpaceEffectTemporalAA_ctor

// @f4 0x142873630
namespace ns_ImageSpaceEffectTemporalAA_dtor {
struct ImageSpaceEffectParam {
    virtual ~ImageSpaceEffectParam();
};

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

struct ImageSpaceEffect;
struct ImageSpaceEffectTemporalAA;
extern void ImageSpaceEffect_dtor(ImageSpaceEffectTemporalAA*);

struct ImageSpaceEffectTemporalAA {
    virtual ~ImageSpaceEffectTemporalAA();
    bool isActive;
    bool paramsChanged;
    EffectPassArray<ImageSpaceEffect> effectList;
    EffectPassArray<ImageSpaceEffectParam> effectParamList;
};

// src: RTTI. Each owned pass releases its parameter block before the base effect is destroyed.
ImageSpaceEffectTemporalAA::~ImageSpaceEffectTemporalAA() {
    if (effectParamList.data[0]) {
        delete effectParamList.data[0];
        effectParamList.setAt(0, 0);
    }
    if (effectParamList.data[1]) {
        delete effectParamList.data[1];
        effectParamList.setAt(1, 0);
    }
    if (effectParamList.data[6]) {
        delete effectParamList.data[6];
        effectParamList.setAt(6, 0);
    }
    if (effectParamList.data[7]) {
        delete effectParamList.data[7];
        effectParamList.setAt(7, 0);
    }
    if (effectParamList.data[2]) {
        delete effectParamList.data[2];
        effectParamList.setAt(2, 0);
    }
    if (effectParamList.data[3]) {
        delete effectParamList.data[3];
        effectParamList.setAt(3, 0);
    }
    if (effectParamList.data[4]) {
        delete effectParamList.data[4];
        effectParamList.setAt(4, 0);
    }
    if (effectParamList.data[5]) {
        delete effectParamList.data[5];
        effectParamList.setAt(5, 0);
    }
    ImageSpaceEffect_dtor(this);
}
}   // namespace ns_ImageSpaceEffectTemporalAA_dtor

// @f4 0x142873880
namespace ns_ImageSpaceEffectTemporalAA_Setup {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int* state);
void* MemoryManager_Allocate(MemoryManager*, size_t size, unsigned alignment, bool aligned);

struct ShaderPass;
struct ShaderBase {
    char shaderState[0x118];
};
struct ImageEffectBase { const void* dispatch; };
struct ImageShader : ShaderBase, ImageEffectBase {
    bool enabled;
    char textureState[0xcf];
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
struct RenderTarget;
struct RenderTargets {
    const void* dispatch;
    RenderTarget** entries;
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


struct RenderTarget {
    bool active;
    void* texture;
    int colorTarget, depthTarget, cubeTarget;
    unsigned filter, addressMode;
    bool external;
    static void* operator new(size_t size) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer,size,0,false);
    }
    RenderTarget() : active(false), texture(0), colorTarget(-1), depthTarget(-1), cubeTarget(-1),
                     filter(0), addressMode(0), external(false) {}
};
void ImageSpaceEffect_SetTexture(ImageEffect*,unsigned,RenderTarget*,unsigned);
void ImageSpaceTexture_SetTextureRenderTarget(RenderTarget*,int);
void ImageSpaceTexture_SetTextureDepthBuffer(RenderTarget*,int);
void ImageSpaceTexture_SetClampMode(RenderTarget*,unsigned);
void ImageSpaceTexture_SetFilterMode(RenderTarget*,unsigned);
extern float fTAASharpness_uValue_str, fTAALowFreq_uValue_str, fTAAHighFreq_uValue_str, fTAAPostSharpen_uValue_str, fTAAPostOverlay_uValue_str, ImageSpaceEffectTemporalAA_SharpnessS, ImageSpaceEffectTemporalAA_LowFreqS, ImageSpaceEffectTemporalAA_HighFreqS, ImageSpaceEffectTemporalAA_PostSharpenS, ImageSpaceEffectTemporalAA_PostOverlayS;
void ImageSpaceEffect_SetEffectInputs_ImageSpaceEffect_4(ImageEffect*, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
void ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int_int(ImageEffect*, unsigned, ImageEffectBase&, ShaderPass*, unsigned, unsigned);

void ImageSpaceEffectTemporalAA_Setup(ImageEffect* effect, ImageManager* manager) {
    ImageSpaceEffectTemporalAA_SharpnessS = fTAASharpness_uValue_str;
    ImageSpaceEffectTemporalAA_LowFreqS = fTAALowFreq_uValue_str;
    ImageSpaceEffectTemporalAA_HighFreqS = fTAAHighFreq_uValue_str;
    ImageSpaceEffectTemporalAA_PostSharpenS = fTAAPostSharpen_uValue_str;
    ImageSpaceEffectTemporalAA_PostOverlayS = fTAAPostOverlay_uValue_str;
    ImageSpaceEffect_SetEffectCount(effect, 8);
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&effect->targets, 7);
    {
        ImageSpaceEffect_SetTexture(effect, 2, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[2];
        ImageSpaceTexture_SetTextureRenderTarget(target, 58);
        ImageSpaceTexture_SetClampMode(target, 0);
    }
    {
        ImageSpaceEffect_SetTexture(effect, 3, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[3];
        ImageSpaceTexture_SetTextureRenderTarget(target, 59);
        ImageSpaceTexture_SetClampMode(target, 0);
    }
    {
        ImageSpaceEffect_SetTexture(effect, 4, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[4];
        ImageSpaceTexture_SetTextureRenderTarget(target, 32);
        ImageSpaceTexture_SetClampMode(target, 0);
    }
    {
        ImageSpaceEffect_SetTexture(effect, 5, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[5];
        ImageSpaceTexture_SetTextureDepthBuffer(target, 1);
        ImageSpaceTexture_SetClampMode(target, 0);
    }
    {
        ImageSpaceEffect_SetTexture(effect, 6, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[6];
        ImageSpaceTexture_SetTextureRenderTarget(target, 30);
        ImageSpaceTexture_SetClampMode(target, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[190]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(0, pass);
        ImageSpaceEffect_SetEffectInputs_ImageSpaceEffect_4(effect, 0, 1, 2, 4, 5, 6, 0, 1, 0, 0, 0);
        ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int_int(effect, 0, *shader, pass, 3, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[191]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(2, pass);
        ImageSpaceEffect_SetEffectInputs_ImageSpaceEffect_4(effect, 2, 1, 2, 4, 5, 6, 0, 1, 0, 0, 0);
        ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int_int(effect, 2, *shader, pass, 3, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[192]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(4, pass);
        ImageSpaceEffect_SetEffectInputs_ImageSpaceEffect_4(effect, 4, 1, 2, 4, 5, 6, 0, 1, 0, 0, 0);
        ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int_int(effect, 4, *shader, pass, 3, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[190]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(1, pass);
        ImageSpaceEffect_SetEffectInputs_ImageSpaceEffect_4(effect, 1, 1, 3, 4, 5, 6, 0, 1, 0, 0, 0);
        ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int_int(effect, 1, *shader, pass, 2, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[191]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(3, pass);
        ImageSpaceEffect_SetEffectInputs_ImageSpaceEffect_4(effect, 3, 1, 3, 4, 5, 6, 0, 1, 0, 0, 0);
        ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int_int(effect, 3, *shader, pass, 2, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[192]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(5, pass);
        ImageSpaceEffect_SetEffectInputs_ImageSpaceEffect_4(effect, 5, 1, 3, 4, 5, 6, 0, 1, 0, 0, 0);
        ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int_int(effect, 5, *shader, pass, 2, 0);
    }
}
}   // namespace ns_ImageSpaceEffectTemporalAA_Setup

// @f4 0x142874910
namespace ns_ImageSpaceEffectTemporalAA_IsActive {
extern int32_t BSGraphics_gState_TaaState;
extern int32_t BSGraphics_gState_TaaDisableCounter;
struct Object {
    char pad00[8];
    bool enabled;  // 08
};

// True in mode 1 with the object enabled and the second global clear.
bool ImageSpaceEffectTemporalAA_IsActive(Object* object)
{
    return BSGraphics_gState_TaaState == 1 && object->enabled && BSGraphics_gState_TaaDisableCounter == 0;
}
}   // namespace ns_ImageSpaceEffectTemporalAA_IsActive

// @f4 0x142874c20
namespace ns_ImageSpaceEffectTemporalAA_scalar_deleting_dtor {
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
}   // namespace ns_ImageSpaceEffectTemporalAA_scalar_deleting_dtor
