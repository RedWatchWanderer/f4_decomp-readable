// Functions of bsshader/ImageSpaceEffectScalableAmbientObscurance in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/ImageSpaceEffect.h"
#include "shared/ImageSpaceEffectParam.h"
#include "types/MemoryManager.h"
#include "enums/BSGraphics.h"

// @f4 0x1428719a0  bsshader/ImageSpaceEffectScalableAmbientObscurance.cpp:35
namespace ns_ImageSpaceEffectScalableAmbientObscurance_ctor {
struct ImageSpaceEffectScalableAmbientObscurance
{
	void** pVtable;
	unsigned char bIsActive;
	char pad09[0xa7];
	unsigned int m_CurrentFrame;
	unsigned char EditorMode;
};
extern void* ImageSpaceEffectScalableAmbientObscurance_vftable[];
void ImageSpaceEffect_ctor(ImageSpaceEffectScalableAmbientObscurance* apThis);

ImageSpaceEffectScalableAmbientObscurance* ImageSpaceEffectScalableAmbientObscurance_ctor(ImageSpaceEffectScalableAmbientObscurance* apThis)
{
	ImageSpaceEffect_ctor(apThis);
	apThis->pVtable = ImageSpaceEffectScalableAmbientObscurance_vftable;
	apThis->bIsActive = 0;
	apThis->EditorMode = 0;
	apThis->m_CurrentFrame = 0;
	return apThis;
}
}   // namespace ns_ImageSpaceEffectScalableAmbientObscurance_ctor

// @f4 0x1428719e0  bsshader/ImageSpaceEffectScalableAmbientObscurance.cpp:43
namespace ns_ImageSpaceEffectScalableAmbientObscurance_dtor {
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

struct ImageSpaceEffectScalableAmbientObscurance;
extern void ImageSpaceEffect_dtor(ImageSpaceEffectScalableAmbientObscurance*);

struct ImageSpaceEffectScalableAmbientObscurance {
    virtual ~ImageSpaceEffectScalableAmbientObscurance();
    bool bIsActive;
    bool bParamsChanged;
    EffectPassArray<ImageSpaceEffect> pEffectList;
    EffectPassArray<ImageSpaceEffectParam> pEffectParamList;
};


// src: RTTI. Each owned pass releases its parameter block before the base effect is destroyed.
ImageSpaceEffectScalableAmbientObscurance::~ImageSpaceEffectScalableAmbientObscurance() {
    if (pEffectParamList.data[0]) {
        delete pEffectParamList.data[0];
        pEffectParamList.setAt(0, 0);
    }
    if (pEffectParamList.data[1]) {
        delete pEffectParamList.data[1];
        pEffectParamList.setAt(1, 0);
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
    if (pEffectParamList.data[7]) {
        delete pEffectParamList.data[7];
        pEffectParamList.setAt(7, 0);
    }
    if (pEffectParamList.data[8]) {
        delete pEffectParamList.data[8];
        pEffectParamList.setAt(8, 0);
    }
    if (pEffectParamList.data[9]) {
        delete pEffectParamList.data[9];
        pEffectParamList.setAt(9, 0);
    }
    ImageSpaceEffect_dtor(this);
}
}   // namespace ns_ImageSpaceEffectScalableAmbientObscurance_dtor

// @f4 0x142871c70  bsshader/ImageSpaceEffectScalableAmbientObscurance.cpp:129
namespace ns_ImageSpaceEffectScalableAmbientObscurance_Setup {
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
struct ImageSpaceEffectScalableAmbientObscurance {
    char effectState[0x30];
    PassArray passes;
    NiTPrimitiveArray_ImageSpaceTexture_ptr pTextures;
};

ShaderPass* ImageSpaceShaderParam_ctor(void* storage);
void ImageSpaceShaderParam_ResizeConstantGroup(ShaderPass*, unsigned textures, unsigned targets);

void ImageSpaceEffect_SetEffectCount(ImageSpaceEffectScalableAmbientObscurance*, unsigned passCount);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(NiTPrimitiveArray_ImageSpaceTexture_ptr*, unsigned count);
void ImageSpaceEffect_SetEffect(ImageSpaceEffectScalableAmbientObscurance*, unsigned index, ImageSpaceEffect& shader, ShaderPass* pass, unsigned flags);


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
void ImageSpaceEffect_SetTexture(ImageSpaceEffectScalableAmbientObscurance*,unsigned,ImageSpaceTexture*,unsigned);
void ImageSpaceTexture_SetTextureRenderTarget(ImageSpaceTexture*,int);
void ImageSpaceTexture_SetTextureDepthBuffer(ImageSpaceTexture*,int);
void ImageSpaceTexture_SetClampMode(ImageSpaceTexture*,unsigned);
void ImageSpaceTexture_SetFilterMode(ImageSpaceTexture*,unsigned);
void ImageSpaceEffect_SetEffectInputs(ImageSpaceEffectScalableAmbientObscurance*,unsigned,unsigned,unsigned);
void ImageSpaceEffect_SetEffectInputs_4(ImageSpaceEffectScalableAmbientObscurance*,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned);
extern float fSAOIntensity_uValue_str,fSAORadius_uValue_str,fSAOBias_uValue_str;
extern float ImageSpaceEffectScalableAmbientObscurance_fIntensity,ImageSpaceEffectScalableAmbientObscurance_fRadius,ImageSpaceEffectScalableAmbientObscurance_fBias;
// Configure the render targets and connect the image-processing passes.
void ImageSpaceEffectScalableAmbientObscurance_Setup(ImageSpaceEffectScalableAmbientObscurance* effect, ImageSpaceManager* apManager) {
    ImageSpaceEffectScalableAmbientObscurance_fIntensity = fSAOIntensity_uValue_str;
    ImageSpaceEffectScalableAmbientObscurance_fRadius = fSAORadius_uValue_str;
    ImageSpaceEffectScalableAmbientObscurance_fBias = fSAOBias_uValue_str;
    ImageSpaceEffect_SetEffectCount(effect,10);
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&effect->pTextures,14);
    {
        ImageSpaceEffect_SetTexture(effect,5,new ImageSpaceTexture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* cameraZTexture = effect->pTextures.m_pBase[5];
        ImageSpaceTexture_SetTextureRenderTarget(cameraZTexture,40);
        ImageSpaceTexture_SetClampMode(cameraZTexture,BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        ImageSpaceTexture_SetFilterMode(cameraZTexture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }
    {
        ImageSpaceEffect_SetTexture(effect,6,new ImageSpaceTexture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* cameraZMip0Texture = effect->pTextures.m_pBase[6];
        ImageSpaceTexture_SetTextureRenderTarget(cameraZMip0Texture,41);
        ImageSpaceTexture_SetClampMode(cameraZMip0Texture,BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        ImageSpaceTexture_SetFilterMode(cameraZMip0Texture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }
    {
        ImageSpaceEffect_SetTexture(effect,7,new ImageSpaceTexture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* cameraZMip1Texture = effect->pTextures.m_pBase[7];
        ImageSpaceTexture_SetTextureRenderTarget(cameraZMip1Texture,42);
        ImageSpaceTexture_SetClampMode(cameraZMip1Texture,BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        ImageSpaceTexture_SetFilterMode(cameraZMip1Texture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }
    {
        ImageSpaceEffect_SetTexture(effect,8,new ImageSpaceTexture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* cameraZMip2Texture = effect->pTextures.m_pBase[8];
        ImageSpaceTexture_SetTextureRenderTarget(cameraZMip2Texture,43);
        ImageSpaceTexture_SetClampMode(cameraZMip2Texture,BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        ImageSpaceTexture_SetFilterMode(cameraZMip2Texture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }
    {
        ImageSpaceEffect_SetTexture(effect,9,new ImageSpaceTexture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* cameraZMip3Texture = effect->pTextures.m_pBase[9];
        ImageSpaceTexture_SetTextureRenderTarget(cameraZMip3Texture,44);
        ImageSpaceTexture_SetClampMode(cameraZMip3Texture,BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        ImageSpaceTexture_SetFilterMode(cameraZMip3Texture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }
    {
        ImageSpaceEffect_SetTexture(effect,10,new ImageSpaceTexture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* cameraZMip4Texture = effect->pTextures.m_pBase[10];
        ImageSpaceTexture_SetTextureRenderTarget(cameraZMip4Texture,45);
        ImageSpaceTexture_SetClampMode(cameraZMip4Texture,BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        ImageSpaceTexture_SetFilterMode(cameraZMip4Texture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }
    {
        ImageSpaceEffect_SetTexture(effect,11,new ImageSpaceTexture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* rawAOTexture = effect->pTextures.m_pBase[11];
        ImageSpaceTexture_SetTextureRenderTarget(rawAOTexture,52);
        ImageSpaceTexture_SetClampMode(rawAOTexture,BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        ImageSpaceTexture_SetFilterMode(rawAOTexture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }
    {
        ImageSpaceEffect_SetTexture(effect,12,new ImageSpaceTexture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* rawAO2Texture = effect->pTextures.m_pBase[12];
        ImageSpaceTexture_SetTextureRenderTarget(rawAO2Texture,53);
        ImageSpaceTexture_SetClampMode(rawAO2Texture,BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        ImageSpaceTexture_SetFilterMode(rawAO2Texture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }
    {
        ImageSpaceEffect_SetTexture(effect,13,new ImageSpaceTexture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* tempBlurTexture = effect->pTextures.m_pBase[13];
        ImageSpaceTexture_SetTextureRenderTarget(tempBlurTexture,54);
        ImageSpaceTexture_SetClampMode(tempBlurTexture,BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
        ImageSpaceTexture_SetFilterMode(tempBlurTexture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }
    {
        ImageSpaceEffect_SetTexture(effect,2,new ImageSpaceTexture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* pdepth = effect->pTextures.m_pBase[2];
        ImageSpaceTexture_SetTextureDepthBuffer(pdepth,1);
        ImageSpaceTexture_SetClampMode(pdepth,BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
    }
    {
        ImageSpaceEffect_SetTexture(effect,3,new ImageSpaceTexture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* pnormals = effect->pTextures.m_pBase[3];
        ImageSpaceTexture_SetTextureRenderTarget(pnormals,27);
        ImageSpaceTexture_SetClampMode(pnormals,BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
    }
    {
        ImageSpaceEffect_SetTexture(effect,4,new ImageSpaceTexture,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceTexture* pMotionVectors = effect->pTextures.m_pBase[4];
        ImageSpaceTexture_SetTextureRenderTarget(pMotionVectors,32);
        ImageSpaceTexture_SetClampMode(pMotionVectors,BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[176]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(0,pass);
        ImageSpaceEffect_SetEffectInputs(effect,0,2,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect(effect,0,*shader,pass,5);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[177]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(1,pass);
        ImageSpaceEffect_SetEffectInputs(effect,1,6,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect(effect,1,*shader,pass,7);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[177]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(2,pass);
        ImageSpaceEffect_SetEffectInputs(effect,2,7,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect(effect,2,*shader,pass,8);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[177]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(3,pass);
        ImageSpaceEffect_SetEffectInputs(effect,3,8,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect(effect,3,*shader,pass,9);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[177]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(4,pass);
        ImageSpaceEffect_SetEffectInputs(effect,4,9,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect(effect,4,*shader,pass,10);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[178]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(5,pass);
        ImageSpaceEffect_SetEffectInputs_4(effect,5,5,3,12,4,BSGraphics::TEXTURE_FILTER_MODE_TRILERP,BSGraphics::TEXTURE_FILTER_MODE_NEAREST,BSGraphics::TEXTURE_FILTER_MODE_NEAREST,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect(effect,5,*shader,pass,11);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(6,pass);
        ImageSpaceEffect_SetEffectInputs_4(effect,6,5,3,11,4,BSGraphics::TEXTURE_FILTER_MODE_TRILERP,BSGraphics::TEXTURE_FILTER_MODE_NEAREST,BSGraphics::TEXTURE_FILTER_MODE_NEAREST,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect(effect,6,*shader,pass,12);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[179]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(7,pass);
        ImageSpaceEffect_SetEffectInputs(effect,7,11,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect(effect,7,*shader,pass,13);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[179]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(8,pass);
        ImageSpaceEffect_SetEffectInputs(effect,8,12,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect(effect,8,*shader,pass,13);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[180]);
        shader->enabled = true;
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(9,pass);
        ImageSpaceEffect_SetEffectInputs(effect,9,13,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        ImageSpaceEffect_SetEffect(effect,9,*shader,pass,0);
    }
}
}   // namespace ns_ImageSpaceEffectScalableAmbientObscurance_Setup

// @f4 0x142872da0  bsshader/ImageSpaceEffectScalableAmbientObscurance.cpp:329
namespace ns_ImageSpaceEffectScalableAmbientObscurance_UpdateParams {

class BSTriShape;
class ImageSpaceManager;
struct EffectDesc;
class ImageSpaceTexture;

// src: CommonLibF4 ImageSpaceEffect interface and array layout.
template<class T>
struct EffectArray {
    void* vtable;
    T* data;
    uint16_t capacity, end, size, growBy;
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape*, ImageSpaceEffectParam*);
    virtual void Dispatch(ImageSpaceEffectParam*, bool, uint32_t, EffectDesc*);
    virtual void Setup(ImageSpaceManager*, ImageSpaceEffectParam*);
    virtual void Shutdown();
    virtual void BorrowTextures(ImageSpaceEffectParam*);
    virtual void ReturnTextures();
    virtual void UpdateComputeShaderParam(uint32_t);
    virtual bool IsActive();
    virtual bool UpdateParams(ImageSpaceEffectParam*);

    bool isActive, paramsChanged;
    EffectArray<ImageSpaceEffect*> effectList;
    EffectArray<ImageSpaceEffectParam*> effectParamList;
    EffectArray<ImageSpaceTexture*> textures;
    EffectArray<ImageSpaceTexture*> vsTextures;
    EffectArray<void*> effectInputs;
    EffectArray<int32_t*> effectOutput;
    bool isComputeShader;
    uint32_t nbOutput;
    bool useDynamicResolution;
};

class ImageSpaceEffectScalableAmbientObscurance : public ImageSpaceEffect {
public:
    virtual bool UpdateParams(ImageSpaceEffectParam*);
    uint32_t m_CurrentFrame;
};

struct CameraFrustum {
    float left, right, top, bottom, nearPlane, farPlane;
};
struct SceneCamera {
    uint8_t beforeFrustum[0x160];
    CameraFrustum frustum;
};
extern SceneCamera* BSShaderManager_spCamera;
extern uint32_t BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiWidth, BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiHeight;
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
extern float ImageSpaceEffectScalableAmbientObscurance_fRadius, ImageSpaceEffectScalableAmbientObscurance_fIntensity, ImageSpaceEffectScalableAmbientObscurance_fBias;

void ImageSpaceShaderParam_SetPixelConstant_2(ImageSpaceEffectParam*, int index, float x, float y, float z, float w);
float BSRandom_Float(float minimum, float maximum);

static inline void SetDimensions(ImageSpaceEffectParam* pass, int index, uint32_t width, uint32_t height)
{
    ImageSpaceShaderParam_SetPixelConstant_2(pass, index, float(width), float(height), 1.0f / width, 1.0f / height);
}

// src: ImageSpaceEffectScalableAmbientObscurance RTTI, UpdateParams virtual slot.
// Supply the depth reconstruction, mip dimensions, and projection constants to the AO passes.
bool ImageSpaceEffectScalableAmbientObscurance::UpdateParams(ImageSpaceEffectParam*)
{
    const CameraFrustum& frustum = BSShaderManager_spCamera->frustum;
    const float nearPlane = frustum.nearPlane, ffar = frustum.farPlane;
    const uint32_t width = uint32_t(BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiWidth * BSGraphics_gRenderTargetManager_fDynamicWidthRatio);
    const uint32_t height = uint32_t(BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiHeight * BSGraphics_gRenderTargetManager_fDynamicHeightRatio);
    const uint32_t minifyStep1Width = width >> 1, minifyStep1Height = height >> 1;
    const uint32_t minifyStep2Width = width >> 2, minifyStep2Height = height >> 2;
    const uint32_t minifyStep3Width = width >> 3, minifyStep3Height = height >> 3;
    const uint32_t minifyStep4Width = width >> 4, minifyStep4Height = height >> 4;
    const float xScale = 2.0f / (frustum.right - frustum.left);
    const float yScale = 2.0f / (frustum.top - frustum.bottom);

    ImageSpaceEffectParam* pparam = effectParamList.data[0];
    ImageSpaceShaderParam_SetPixelConstant_2(pparam, 0, ffar * nearPlane, nearPlane - ffar,
                  ffar, 0);
    ImageSpaceShaderParam_SetPixelConstant_2(pparam, 1, float(width), float(height), 0, 0);
    SetDimensions(effectParamList.data[1], 0, minifyStep1Width, minifyStep1Height);
    SetDimensions(effectParamList.data[2], 0, minifyStep2Width, minifyStep2Height);
    SetDimensions(effectParamList.data[3], 0, minifyStep3Width, minifyStep3Height);
    SetDimensions(effectParamList.data[4], 0, minifyStep4Width, minifyStep4Height);

    const float randValue = BSRandom_Float(0, 3.14159265358979323846f);
    pparam = effectParamList.data[5 + (m_CurrentFrame != 0)];
    ImageSpaceShaderParam_SetPixelConstant_2(pparam, 0, -2.0f / (float(width) * xScale), -2.0f / (float(height) * yScale),
                  1.0f / xScale, 1.0f / yScale);
    ImageSpaceShaderParam_SetPixelConstant_2(pparam, 1, randValue, ImageSpaceEffectScalableAmbientObscurance_fRadius, ImageSpaceEffectScalableAmbientObscurance_fBias, ImageSpaceEffectScalableAmbientObscurance_fIntensity);
    SetDimensions(pparam, 2, width, height);
    SetDimensions(effectParamList.data[7 + (m_CurrentFrame != 0)], 0, width, height);
    SetDimensions(effectParamList.data[9], 0, width, height);
    return true;
}
}   // namespace ns_ImageSpaceEffectScalableAmbientObscurance_UpdateParams

// @f4 0x142873190  bsshader/ImageSpaceEffectScalableAmbientObscurance.cpp:406
namespace ns_ImageSpaceEffectScalableAmbientObscurance_IsActive {
extern bool bSAOEnable_uValue_str;
struct ImageSpaceEffectScalableAmbientObscurance {
    char pad00[8];
    bool bIsActive;  // 08
};

// True when both the global flag at 0x1438c9b28 and the object's flag are set.
bool ImageSpaceEffectScalableAmbientObscurance_IsActive(const ImageSpaceEffectScalableAmbientObscurance* object)
{
    return bSAOEnable_uValue_str && object->bIsActive;
}
}   // namespace ns_ImageSpaceEffectScalableAmbientObscurance_IsActive

// @f4 0x142873570
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectScalableAmbientObscurance_dtor(void*, int);

void* ImageSpaceEffectScalableAmbientObscurance_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectScalableAmbientObscurance_dtor(apArg1, apArg2);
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
