// Functions of bsshader/ImageSpaceEffectHDRCS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>
#include "BSTArray.h"
#include "shared/Member40_Object.h"
#include "shared/ImageSpaceEffectParam.h"
#include "types/MemoryManager.h"
#include "types/BSTriShape.h"
#include "types/ImageSpaceTexture.h"
#include "types/ImageSpaceEffectHDRCS.h"

// @f4 0x1428d3790  bsshader/ImageSpaceEffectHDRCS.cpp:39
namespace ns_ImageSpaceEffectHDRCS_ctor {
struct ImageSpaceEffectHDRCS;

struct ImageSpaceEffectHDRCS
{
	void** pVtable;
	unsigned char bIsActive;
	char pad09[0x37];
	Member40_Object k40;
};

extern unsigned char bHDRinCS_uValue_str;
extern void* ImageSpaceEffectHDRCS_vftable[];
void ImageSpaceEffect_ctor();
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(void*, unsigned int);

ImageSpaceEffectHDRCS* ImageSpaceEffectHDRCS_ctor(ImageSpaceEffectHDRCS* apThis)
{
	ImageSpaceEffect_ctor();
	apThis->pVtable = ImageSpaceEffectHDRCS_vftable;
	NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&apThis->k40, 3);
	apThis->bIsActive = (unsigned char)bHDRinCS_uValue_str;
	return apThis;
}
}   // namespace ns_ImageSpaceEffectHDRCS_ctor

// @f4 0x1428d37d0  bsshader/ImageSpaceEffectHDRCS.cpp:45
namespace ns_ImageSpaceEffectHDRCS_dtor {
// Gamebryo NiTArray (src: Gamebryo SDK layout): sizes are 16-bit.
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    void SetAt(uint32_t index, const T& element)
    {
        if (index >= m_usSize)
        {
            m_usSize = (uint16_t)(index + 1);
            if (element != T(0))
                ++m_usESize;
        }
        else if (element != T(0))
        {
            if (m_pBase[index] == T(0))
                ++m_usESize;
        }
        else if (m_pBase[index] != T(0))
        {
            --m_usESize;
        }
        m_pBase[index] = element;
    }

    T* m_pBase;            // 0x08
    uint16_t m_usMaxSize;   // 0x10
    uint16_t m_usSize;      // 0x12
    uint16_t m_usESize;  // 0x14
    uint16_t m_usGrowBy;    // 0x16
};

class ImageSpaceTexture
{
public:
    virtual ~ImageSpaceTexture();
};

class ImageSpaceEffect_dtor_
{
public:
    virtual ~ImageSpaceEffect_dtor_();

    char pad08[0x28 - 0x8];
    NiTArray<ImageSpaceTexture*> textures;          // 0x28
};

// src: RTTI (class name)
class ImageSpaceEffectHDRCS : public ImageSpaceEffect_dtor_
{
public:
    virtual ~ImageSpaceEffectHDRCS() throw();
};

ImageSpaceEffectHDRCS::~ImageSpaceEffectHDRCS() throw()
{
    for (uint32_t i = 0; i < 9; ++i)
    {
        if (textures.m_pBase[i])
        {
            delete textures.m_pBase[i];
            textures.SetAt(i, 0);
        }
    }
}
}   // namespace ns_ImageSpaceEffectHDRCS_dtor

// @f4 0x1428d3880  bsshader/ImageSpaceEffectHDRCS.cpp:57
namespace ns_ImageSpaceEffectHDRCS_Setup {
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
    char effectState[0xa0];
    bool enabled;
    char textureState[0x2f];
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
struct RenderTargets {
    const void* dispatch;
    void** m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};
struct ImageSpaceEffectHDRCS {
    char effectState[0x30];
    PassArray passes;
    RenderTargets pTextures;
};

ShaderPass* ImageSpaceShaderParam_ctor(void* storage);
void ImageSpaceShaderParam_SetBlurClearMode(ShaderPass*);
void ImageSpaceShaderParam_ResizeConstantGroup(ShaderPass*, unsigned textures, unsigned targets);
void ImageSpaceShaderParam_SetPixelConstant_3(ShaderPass*, unsigned slot, const float* constants, unsigned size);
void ImageSpaceEffect_SetEffectCount(ImageSpaceEffectHDRCS*, unsigned passCount);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(RenderTargets*, unsigned count);
void ImageSpaceEffect_SetEffect(ImageSpaceEffectHDRCS*, unsigned index, ImageSpaceEffect& shader, ShaderPass* pass, unsigned flags);
extern const float fDownSample1024[];

static inline ShaderPass* NewShaderPass() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x90, 0, false);
    return storage ? ImageSpaceShaderParam_ctor(storage) : 0;
}

void ImageSpaceEffectHDRCS_Setup(ImageSpaceEffectHDRCS* effect, ImageSpaceManager* apManager)
{
    ImageSpaceEffect_SetEffectCount(effect, 9);
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&effect->pTextures, 3);
    {
        ShaderPass* pass = NewShaderPass();
        ImageSpaceShaderParam_SetBlurClearMode(pass);
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[102]);
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        ImageSpaceShaderParam_SetPixelConstant_3(pass, 2, fDownSample1024, 64);
        shader->enabled = false;
        ImageSpaceEffect_SetEffect(effect, 4, *shader, pass, 0);
        effect->passes.SetAt(4, pass);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageSpaceShaderParam_SetBlurClearMode(pass);
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[110]);
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        shader->enabled = false;
        ImageSpaceEffect_SetEffect(effect, 5, *shader, pass, 0);
        effect->passes.SetAt(5, pass);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageSpaceShaderParam_SetBlurClearMode(pass);
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[111]);
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        shader->enabled = false;
        ImageSpaceEffect_SetEffect(effect, 6, *shader, pass, 0);
        effect->passes.SetAt(6, pass);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageSpaceShaderParam_SetBlurClearMode(pass);
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[113]);
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        shader->enabled = false;
        ImageSpaceEffect_SetEffect(effect, 8, *shader, pass, 0);
        effect->passes.SetAt(8, pass);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[99]);
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        shader->enabled = true;
        ImageSpaceEffect_SetEffect(effect, 2, *shader, pass, 0);
        effect->passes.SetAt(2, pass);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[100]);
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        shader->enabled = true;
        ImageSpaceEffect_SetEffect(effect, 3, *shader, pass, 0);
        effect->passes.SetAt(3, pass);
    }
}
}   // namespace ns_ImageSpaceEffectHDRCS_Setup

// @f4 0x1428d4a80  bsshader/ImageSpaceEffectHDRCS.cpp:432

extern unsigned char ImageSpaceEffectHDRCS_spAdaptedLight[];
extern int32_t ImageSpaceEffectHDRCS_spAdaptedLight_iRenderTarget;
extern uint8_t ImageSpaceEffectHDRCS_bClearAdaptedLight;

void ImageSpaceTexture_ClearTexture(void*);

void ImageSpaceEffectHDRCS::ClearAdaptedLight()
{
    if (ImageSpaceEffectHDRCS_spAdaptedLight_iRenderTarget >= 0) {
        ImageSpaceTexture_ClearTexture(ImageSpaceEffectHDRCS_spAdaptedLight);
    }
    ImageSpaceEffectHDRCS_bClearAdaptedLight = 0;
}


// @f4 0x1428d4ab0  bsshader/ImageSpaceEffectHDRCS.cpp:442
namespace ns_ImageSpaceEffectHDRCS_UpdateParams {
class ImageSpaceManager;
struct EffectDesc;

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

class ImageSpaceEffectHDRCS : public ImageSpaceEffect {
public:
    virtual bool UpdateParams(ImageSpaceEffectParam*);
};

struct ImageSpaceData {
    float eyeAdaptSpeed, bloomBlurRadius, bloomThreshold, bloomScale;
    float receiveBloomThreshold, white, sunlightScale, skyScale, eyeAdaptStrength;
};
struct CinematicSettings { float saturation, brightness, contrast; };
struct ImageSpaceModData { float amount, r, g, b; };
class ImageSpaceManager {
public:
    uint8_t managerState[0x80];
    ImageSpaceData hdr;
    CinematicSettings cinematic;
    ImageSpaceModData tint;
    float depthOfField[6];
    ImageSpaceModData fade;
};
struct ImageSpaceTextureState {
    uint8_t state[0x10];
    int iRenderTarget;
};

extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern bool ImageSpaceEffectHDRCS_bEditor, ImageSpaceEffectHDRCS_bClearAdaptedLight;
extern ImageSpaceTextureState ImageSpaceEffectHDRCS_spAdaptedLight;
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio, BSShaderManager_St_fTimerValues_1;
void ImageSpaceTexture_ClearTexture(ImageSpaceTextureState*);
void ImageSpaceShaderParam_SetPixelConstant_2(ImageSpaceEffectParam*, int index, float x, float y, float z, float w);
void ImageSpaceShaderParam_SetBlurClearMode(ImageSpaceEffectParam*);

// src: ImageSpaceEffectHDRCS RTTI, UpdateParams virtual slot and CommonLibF4 image-space settings.
bool ImageSpaceEffectHDRCS::UpdateParams(ImageSpaceEffectParam*)
{
    if (ImageSpaceEffectHDRCS_bEditor) {
        if (ImageSpaceEffectHDRCS_spAdaptedLight.iRenderTarget >= 0)
            ImageSpaceTexture_ClearTexture(&ImageSpaceEffectHDRCS_spAdaptedLight);
        ImageSpaceEffectHDRCS_bClearAdaptedLight = false;
    }

    const ImageSpaceManager& settings = *ImageSpaceManager_pInstance;
    float fsaturation = settings.cinematic.saturation;
    float fbrightness = settings.cinematic.brightness;
    float fcontrast = settings.cinematic.contrast;
    float ftinta = settings.tint.amount;
    float ftintr = settings.tint.r, ftintg = settings.tint.g, ftintb = settings.tint.b;
    float ffadea = settings.fade.amount;
    float fadeRed = settings.fade.r, fadeGreen = settings.fade.g, ffadeb = settings.fade.b;

    float fTonemapE = settings.hdr.bloomBlurRadius;
    float fautoexposuremax = settings.hdr.receiveBloomThreshold;
    float fautoexposuremin = settings.hdr.white;
    float fmiddlegray = settings.hdr.eyeAdaptStrength;
    if (fTonemapE > 1.0f)
        fTonemapE = 0.02f;
    ImageSpaceEffectParam* pass;
    if (ffadea > 0.0f) {
        pass = effectParamList.data[3];
        ImageSpaceShaderParam_SetPixelConstant_2(pass, 4, fadeRed, fadeGreen, ffadeb, ffadea);
    } else {
        pass = effectParamList.data[2];
    }
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 0, fautoexposuremax, fautoexposuremin, fmiddlegray, fTonemapE);
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 1, fsaturation, 0.0f, fcontrast, fbrightness);
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 2, ftintr, ftintg, ftintb, ftinta);
    ImageSpaceShaderParam_SetPixelConstant_2(pass, 3, BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio, 1.0f / BSGraphics_gRenderTargetManager_fDynamicWidthRatio, 1.0f / BSGraphics_gRenderTargetManager_fDynamicHeightRatio);

    ImageSpaceEffectParam* adapt = effectParamList.data[8];
    float timer = BSShaderManager_St_fTimerValues_1;
    ImageSpaceShaderParam_SetBlurClearMode(adapt);
    float fadaptspeed = 1.0f - powf(1.0f - ImageSpaceManager_pInstance->hdr.eyeAdaptSpeed * 0.01f, timer * 30.0f);
    ImageSpaceShaderParam_SetPixelConstant_2(adapt, 1, 0.0f, 0.0f, fadaptspeed, fadaptspeed);
    return true;
}
}   // namespace ns_ImageSpaceEffectHDRCS_UpdateParams

// @f4 0x1428d4d70
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectHDRCS_dtor(void*, int);

void* ImageSpaceEffectHDRCS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectHDRCS_dtor(apArg1, apArg2);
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

// @f4 0x1428d4dd0  bsshader/ImageSpaceEffectHDRCS.h:57
namespace ns_ImageSpaceEffectHDRCS_Shutdown {
extern unsigned char ImageSpaceEffectHDRCS_spAdaptedLight[];
extern int32_t ImageSpaceEffectHDRCS_spAdaptedLight_iRenderTarget;
extern uint8_t ImageSpaceEffectHDRCS_bClearAdaptedLight;

void ImageSpaceTexture_ClearTexture(void*);

void ImageSpaceEffectHDRCS_Shutdown()
{
    if (ImageSpaceEffectHDRCS_spAdaptedLight_iRenderTarget >= 0) {
        ImageSpaceTexture_ClearTexture(ImageSpaceEffectHDRCS_spAdaptedLight);
    }
    ImageSpaceEffectHDRCS_bClearAdaptedLight = 0;
}
}   // namespace ns_ImageSpaceEffectHDRCS_Shutdown

// @f4 0x142b50040  bsshader/ImageSpaceEffectHDRCS.cpp:23
void atexit_atonexit(void (*)());
void atexit_ImageSpaceEffectHDRCS_spAdaptedLight();

void init_ImageSpaceEffectHDRCS_spAdaptedLight()
{
    atexit_atonexit(atexit_ImageSpaceEffectHDRCS_spAdaptedLight);
}

// @f4 0x142c0ba70
namespace ns_atexit_ImageSpaceEffectHDRCS_spAdaptedLight {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'ImageSpaceEffectHDRCS::spAdaptedLight'

extern char ImageSpaceEffectHDRCS_spAdaptedLight;
void ImageSpaceTexture_dtor(void *object);

void atexit_ImageSpaceEffectHDRCS_spAdaptedLight() { ImageSpaceTexture_dtor(&ImageSpaceEffectHDRCS_spAdaptedLight); }
}   // namespace ns_atexit_ImageSpaceEffectHDRCS_spAdaptedLight
