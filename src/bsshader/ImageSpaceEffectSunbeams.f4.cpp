// Functions of bsshader/ImageSpaceEffectSunbeams in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x142870f10
namespace ns_ImageSpaceEffectSunbeams_Setup {
class MemoryManager;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char*, unsigned*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class ImageSpaceTexture {
public:
    bool bForceAniso;
    void* pTexture;
    int iRenderTarget, iDepthBuffer, iStencilBuffer;
    unsigned iFilterMode, iClampMode;
    bool AcquiredTarget;
    ImageSpaceTexture() : bForceAniso(false), pTexture(0), iRenderTarget(-1), iDepthBuffer(-1), iStencilBuffer(-1), iFilterMode(0), iClampMode(0), AcquiredTarget(false) {}
    static void* operator new(size_t size) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), size, 0, false);
    }
};

class ImageSpaceEffectParam {};
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
    char constantsAndTextures[0x90];
public:
    ImageSpaceShaderParam();
    void ResizeConstantGroup(int aiVSize, int aiPSize);
    static void* operator new(size_t size) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), size, 0, false);
    }
};

template<class T> struct NiTPrimitiveArray {
    virtual ~NiTPrimitiveArray();
    T* data;
    unsigned short capacity, end, count, growBy;
    void SetAt(unsigned short index, T value) {
        if (index >= end) {
            end = index + 1;
            if (value) ++count;
        } else if (value) {
            if (!data[index]) ++count;
        } else if (data[index]) {
            --count;
        }
        data[index] = value;
    }
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    bool bIsActive, bParamsChanged;
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
    NiTPrimitiveArray<ImageSpaceEffectParam*> pEffectParamList;
    NiTPrimitiveArray<ImageSpaceTexture*> pTextures;
    char textureAndOutputState[0x58];
};
class BSShader { public: virtual ~BSShader(); char shaderState[0x110]; };
struct ConstantNames : BSTArrayHeapAllocator, BSTArrayBase {};
class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    char technique[0x18];
    ConstantNames VertexConstantNamesA, PixelConstantNamesA;
};
class ImageSpaceManager {
public:
    int ScissorRect[4];
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
};

extern void ImageSpaceEffect_SetEffectCount(ImageSpaceEffect *self, int aiCount);
extern void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(void *self, unsigned int uiMaxSize);
extern void ImageSpaceEffect_SetTexture(ImageSpaceEffect *self, int aiIndex, class ImageSpaceTexture * apTex, int aiFilterMode);
extern void ImageSpaceTexture_SetTextureDepthBuffer(ImageSpaceTexture *self, int aiDepthBuffer);
extern void ImageSpaceTexture_SetClampMode(ImageSpaceTexture *self, int aiMode);
extern void ImageSpaceTexture_SetTextureRenderTarget(ImageSpaceTexture *self, int aiRenderTarget);
extern void ImageSpaceEffect_SetEffectInputs_int_int_BSGraphics_TextureFilterMode(ImageSpaceEffect *self, int aiEffectIndex, int aiInput1, int aiFilterMode1);
extern void ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int(ImageSpaceEffect *self, int aiEffectIndex, class ImageSpaceEffect * apEffect, class ImageSpaceEffectParam * apParam, int aiOutput);
extern void ImageSpaceEffect_SetEffectInputs_ImageSpaceEffect(ImageSpaceEffect *self, int aiEffectIndex, int aiInput1, int aiInput2, int aiFilterMode1, int aiFilterMode2);
class ImageSpaceEffectSunbeams : public ImageSpaceEffect {
public:
    virtual void Setup(ImageSpaceManager*, ImageSpaceEffectParam*);
};

// src: PC_PDB_2019 0x142870f10
void ImageSpaceEffectSunbeams::Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam*) {
    ImageSpaceEffect_SetEffectCount(this, 2);
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&pTextures, 4);
    ImageSpaceEffect_SetTexture(this, 2, new ImageSpaceTexture, 0);
    ImageSpaceTexture* depth = pTextures.data[2];
    ImageSpaceTexture_SetTextureDepthBuffer(depth, 1);
    ImageSpaceTexture_SetClampMode(depth, 0);
    ImageSpaceEffect_SetTexture(this, 3, new ImageSpaceTexture, 0);
    ImageSpaceTexture* renderTarget = pTextures.data[3];
    ImageSpaceTexture_SetTextureRenderTarget(renderTarget, 19);
    ImageSpaceTexture_SetClampMode(renderTarget, 0);

    ImageSpaceShaderParam* param = new ImageSpaceShaderParam;
    BSImagespaceShader* shader = static_cast<BSImagespaceShader*>(apManager->pEffectList.data[72]);
    shader->bIsActive = true;
    param->ResizeConstantGroup(shader->VertexConstantNamesA.size - 1, shader->PixelConstantNamesA.size);
    pEffectParamList.SetAt(0, param);
    ImageSpaceEffect_SetEffectInputs_int_int_BSGraphics_TextureFilterMode(this, 0, 2, 0);
    ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int(this, 0, shader, param, 3);

    param = new ImageSpaceShaderParam;
    shader = static_cast<BSImagespaceShader*>(apManager->pEffectList.data[194]);
    shader->bIsActive = true;
    param->ResizeConstantGroup(shader->VertexConstantNamesA.size - 1, shader->PixelConstantNamesA.size);
    pEffectParamList.SetAt(1, param);
    ImageSpaceEffect_SetEffectInputs_ImageSpaceEffect(this, 1, 1, 3, 0, 0);
    ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int(this, 1, shader, param, 0);
}
}   // namespace ns_ImageSpaceEffectSunbeams_Setup
