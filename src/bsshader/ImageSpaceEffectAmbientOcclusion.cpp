// Functions of bsshader/ImageSpaceEffectAmbientOcclusion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x142869ef0
namespace ns_ImageSpaceEffectAmbientOcclusion_ctor {
// Stand-in for ImageSpaceEffect (src: RTTI); its constructor is ImageSpaceEffect_ctor.
class ImageSpaceEffect_ctor_
{
public:
    ImageSpaceEffect_ctor_();
    virtual ~ImageSpaceEffect_ctor_();

    bool isActive;          // 0x08
};

// src: RTTI (class name)
class ImageSpaceEffectAmbientOcclusion : public ImageSpaceEffect_ctor_
{
public:
    ImageSpaceEffectAmbientOcclusion();
    virtual ~ImageSpaceEffectAmbientOcclusion();
};

// Starts inactive.
ImageSpaceEffectAmbientOcclusion::ImageSpaceEffectAmbientOcclusion()
{
    isActive = false;
}
}   // namespace ns_ImageSpaceEffectAmbientOcclusion_ctor

// @f4 0x142869f20
namespace ns_ImageSpaceEffectAmbientOcclusion_dtor {
// An object held in an image space effect's array, deleted through its virtual destructor.  src: reasoned
class ImageSpaceEffectItem {
public:
    virtual ~ImageSpaceEffectItem();
};

// NiTArray<ImageSpaceEffectItem*> (Gamebryo array: base, max size, size, used size, grow-by).  src: reasoned (layout)
struct ImageSpaceEffectItemArray {
    void SetAt(uint16_t index, ImageSpaceEffectItem* element)
    {
        if (index >= m_usSize) {
            m_usSize = index + 1;
            if (element) ++m_usESize;
        } else if (element) {
            if (!m_pBase[index]) ++m_usESize;
        } else if (m_pBase[index]) {
            --m_usESize;
        }
        m_pBase[index] = element;
    }

    const void* const* vtable;
    ImageSpaceEffectItem** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// ImageSpaceEffectAmbientOcclusion over its ImageSpaceEffect base.  src: RTTI
struct ImageSpaceEffectAmbientOcclusion_Object {
    const void* const* vtable;
    uint8_t base[0x20];
    ImageSpaceEffectItemArray items;
};

// vtable of ImageSpaceEffectAmbientOcclusion (src: RTTI)
extern const void* const ImageSpaceEffectAmbientOcclusion_vftable[];
// ImageSpaceEffect destructor
void ImageSpaceEffect_dtor(void* effect);

// src: RTTI (ImageSpaceEffectAmbientOcclusion vtable): its destructor
void DestroyImageSpaceEffectAmbientOcclusion(ImageSpaceEffectAmbientOcclusion_Object* effect)
{
    effect->vtable = ImageSpaceEffectAmbientOcclusion_vftable;
    if (ImageSpaceEffectItem* item = effect->items.m_pBase[0]) {
        delete item;
        effect->items.SetAt(0, nullptr);
    }
    ImageSpaceEffect_dtor(effect);
}
}   // namespace ns_ImageSpaceEffectAmbientOcclusion_dtor

// @f4 0x142869f90
namespace ns_ImageSpaceEffectAmbientOcclusion_Setup {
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

void ComputeKernel(float radius);
void ImageSpaceEffect_SetEffectInputs_ImageSpaceEffect_2(ImageEffect*, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
void ImageSpaceEffect_SetEffectInputs_ImageSpaceEffect(ImageEffect*, unsigned, unsigned, unsigned, unsigned, unsigned);
extern float fAOLightingStrength_uValue_str, fAORadius_uValue_str, fAOBlurSigma_uValue_str;
extern float ImageSpaceEffectAmbientOcclusion_fLightingStrength, ImageSpaceEffectAmbientOcclusion_fRadius, ImageSpaceEffectAmbientOcclusion_fBlurSigma;

void ImageSpaceEffectAmbientOcclusion_Setup(ImageEffect* effect, ImageManager* manager) {
    ComputeKernel(fAOBlurSigma_uValue_str);
    ImageSpaceEffectAmbientOcclusion_fLightingStrength = fAOLightingStrength_uValue_str;
    ImageSpaceEffectAmbientOcclusion_fRadius = fAORadius_uValue_str;
    ImageSpaceEffectAmbientOcclusion_fBlurSigma = fAOBlurSigma_uValue_str;
    ImageSpaceEffect_SetEffectCount(effect, 4);
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&effect->targets, 7);
    {
        ImageSpaceEffect_SetTexture(effect, 3, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[3];
        ImageSpaceTexture_SetTextureRenderTarget(target, 38);
        ImageSpaceTexture_SetClampMode(target, 0);
        ImageSpaceTexture_SetFilterMode(target, 1);
    }
    {
        ImageSpaceEffect_SetTexture(effect, 4, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[4];
        ImageSpaceTexture_SetTextureRenderTarget(target, 37);
        ImageSpaceTexture_SetClampMode(target, 0);
        ImageSpaceTexture_SetFilterMode(target, 1);
    }
    {
        ImageSpaceEffect_SetTexture(effect, 5, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[5];
        ImageSpaceTexture_SetTextureRenderTarget(target, 62);
        ImageSpaceTexture_SetClampMode(target, 0);
        ImageSpaceTexture_SetFilterMode(target, 1);
    }
    {
        ImageSpaceEffect_SetTexture(effect, 2, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[2];
        ImageSpaceTexture_SetTextureDepthBuffer(target, 1);
        ImageSpaceTexture_SetClampMode(target, 0);
    }
    {
        ImageSpaceEffect_SetTexture(effect, 6, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[6];
        ImageSpaceTexture_SetTextureRenderTarget(target, 27);
        ImageSpaceTexture_SetClampMode(target, 0);
    }
    ImageShader* shader;
    ShaderPass* pass;
    pass = NewShaderPass();
    shader = static_cast<ImageShader*>(manager->effects[165]);
    shader->enabled = true;
    ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
    effect->passes.SetAt(0, pass);
    ImageSpaceEffect_SetEffectInputs_ImageSpaceEffect_2(effect, 0, 1, 2, 6, 0, 0, 0);
    ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int(effect, 0, *shader, pass, 3);
    shader = static_cast<ImageShader*>(manager->effects[72]);
    shader->enabled = true;
    pass = NewShaderPass();
    ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
    effect->passes.SetAt(1, pass);
    ImageSpaceEffect_SetEffectInputs_ImageSpaceEffect(effect, 1, 3, 2, 0, 0);
    ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int(effect, 1, *shader, pass, 4);
    shader = static_cast<ImageShader*>(manager->effects[166]);
    shader->enabled = true;
    pass = NewShaderPass();
    ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
    effect->passes.SetAt(2, pass);
    ImageSpaceEffect_SetEffectInputs_ImageSpaceEffect_2(effect, 2, 4, 2, 6, 0, 0, 0);
    ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int(effect, 2, *shader, pass, 5);
    pass = NewShaderPass();
    ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
    effect->passes.SetAt(3, pass);
    ImageSpaceEffect_SetEffectInputs_ImageSpaceEffect_2(effect, 3, 5, 2, 6, 0, 0, 0);
    ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int(effect, 3, *shader, pass, 0);
}
}   // namespace ns_ImageSpaceEffectAmbientOcclusion_Setup

// @f4 0x14286a720
namespace ns_ImageSpaceEffectAmbientOcclusion_UpdateParams {
struct Camera {
    char transformAndFrustum[0x170];
    float nearPlane, farPlane;
};
struct TargetInfo {
    uint32_t width, height;
    uint32_t renderProperties[6];
};
struct TextureBinding;
struct ConstantBuffer;
struct ImageSpaceFilter {
    char effectState[0x30];
    ConstantBuffer** passes;
    void* resources;
    void* renderTargets;
    TextureBinding** textures;
};
extern Camera* BSShaderManager_spCamera;
extern bool ImageSpaceEffectAmbientOcclusion_bBlurEnabled;
extern TargetInfo BSGraphics_gRenderTargetManager[];
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
extern uint32_t BSGraphics_gRenderTargetManager_pRenderTargetDataA_38_uiWidth, BSGraphics_gRenderTargetManager_pRenderTargetDataA_38_uiHeight;
extern float ImageSpaceEffectAmbientOcclusion_fRadius;
extern uint32_t BlurKernel_iSize;
extern const float* BlurKernel;
void ImageSpaceTexture_SetFilterMode(TextureBinding* texture, uint32_t mode);
int32_t ImageSpaceTexture_GetRenderTarget(TextureBinding* texture);
void ImageSpaceShaderParam_SetPixelConstant_int_float_float_float_float(ConstantBuffer* constants, uint32_t slot, float x, float y, float z, float w);
void ImageSpaceShaderParam_SetPixelConstant_int_float_int(ConstantBuffer* constants, uint32_t slot, const float* data, uint32_t size);

bool ImageSpaceEffectAmbientOcclusion_UpdateParams(ImageSpaceFilter* effect) {
    const float nearPlane = BSShaderManager_spCamera->nearPlane;
    const float farPlane = BSShaderManager_spCamera->farPlane;
    const float depthRange = farPlane - nearPlane;
    const float depthProduct = farPlane * nearPlane;
    ImageSpaceTexture_SetFilterMode(effect->textures[3], ImageSpaceEffectAmbientOcclusion_bBlurEnabled ? 1 : 0);
    ImageSpaceTexture_SetFilterMode(effect->textures[4], ImageSpaceEffectAmbientOcclusion_bBlurEnabled ? 1 : 0);
    ImageSpaceTexture_SetFilterMode(effect->textures[5], ImageSpaceEffectAmbientOcclusion_bBlurEnabled ? 1 : 0);
    ImageSpaceShaderParam_SetPixelConstant_int_float_float_float_float(effect->passes[0], 1, -100000000.0f, nearPlane, depthRange, depthProduct);

    ConstantBuffer* pass = effect->passes[0];
    const int32_t targetIndex = ImageSpaceTexture_GetRenderTarget(effect->textures[0]);
    const float width = static_cast<float>(static_cast<uint32_t>(BSGraphics_gRenderTargetManager[targetIndex].width * BSGraphics_gRenderTargetManager_fDynamicWidthRatio));
    const float height = static_cast<float>(static_cast<uint32_t>(BSGraphics_gRenderTargetManager[targetIndex].height * BSGraphics_gRenderTargetManager_fDynamicHeightRatio));
    const float texelWidth = 1.0f / width, texelHeight = 1.0f / height;
    ImageSpaceShaderParam_SetPixelConstant_int_float_float_float_float(pass, 0, texelWidth, texelHeight, width, height);
    ImageSpaceShaderParam_SetPixelConstant_int_float_float_float_float(pass, 2, ImageSpaceEffectAmbientOcclusion_fRadius, 0, 0, 0);
    const float inverseWidth = 1.0f / BSGraphics_gRenderTargetManager_pRenderTargetDataA_38_uiWidth;
    const float inverseHeight = 1.0f / BSGraphics_gRenderTargetManager_pRenderTargetDataA_38_uiHeight;
    float unitWeight = 1.0f;
    pass = effect->passes[2];
    ImageSpaceShaderParam_SetPixelConstant_int_float_float_float_float(pass, 0, texelWidth, texelHeight, inverseWidth, inverseHeight);
    ImageSpaceShaderParam_SetPixelConstant_int_float_float_float_float(pass, 1, -100000000.0f, nearPlane, depthRange, depthProduct);
    ImageSpaceShaderParam_SetPixelConstant_int_float_float_float_float(pass, 2, 1, 0, 0, 0);
    ImageSpaceShaderParam_SetPixelConstant_int_float_float_float_float(pass, 3, static_cast<float>(BlurKernel_iSize), 0, 0, 0);
    ImageSpaceShaderParam_SetPixelConstant_int_float_int(pass, 4, BlurKernel, BlurKernel_iSize * sizeof(float));
    if (ImageSpaceEffectAmbientOcclusion_bBlurEnabled) {
        ImageSpaceShaderParam_SetPixelConstant_int_float_float_float_float(pass, 3, static_cast<float>(BlurKernel_iSize), 0, 0, 0);
        ImageSpaceShaderParam_SetPixelConstant_int_float_int(pass, 4, BlurKernel, BlurKernel_iSize * sizeof(float));
    } else {
        ImageSpaceShaderParam_SetPixelConstant_int_float_float_float_float(pass, 3, 1, 0, 0, 0);
        ImageSpaceShaderParam_SetPixelConstant_int_float_int(pass, 4, &unitWeight, sizeof(unitWeight));
    }
    pass = effect->passes[3];
    ImageSpaceShaderParam_SetPixelConstant_int_float_float_float_float(pass, 0, texelWidth, texelHeight, inverseWidth, inverseHeight);
    ImageSpaceShaderParam_SetPixelConstant_int_float_float_float_float(pass, 1, -100000000.0f, nearPlane, depthRange, depthProduct);
    ImageSpaceShaderParam_SetPixelConstant_int_float_float_float_float(pass, 2, 0, 1, 0, 0);
    if (ImageSpaceEffectAmbientOcclusion_bBlurEnabled) {
        ImageSpaceShaderParam_SetPixelConstant_int_float_float_float_float(pass, 3, static_cast<float>(BlurKernel_iSize), 0, 0, 0);
        ImageSpaceShaderParam_SetPixelConstant_int_float_int(pass, 4, BlurKernel, BlurKernel_iSize * sizeof(float));
    } else {
        ImageSpaceShaderParam_SetPixelConstant_int_float_float_float_float(pass, 3, 1, 0, 0, 0);
        ImageSpaceShaderParam_SetPixelConstant_int_float_int(pass, 4, &unitWeight, sizeof(unitWeight));
    }
    return true;
}
}   // namespace ns_ImageSpaceEffectAmbientOcclusion_UpdateParams

// @f4 0x14286ab50
namespace ns_ImageSpaceEffectAmbientOcclusion_SetBlurSigma {
extern "C" bool ComputeKernel();
extern "C" float ImageSpaceEffectAmbientOcclusion_fBlurSigma;

extern "C" bool ImageSpaceEffectAmbientOcclusion_SetBlurSigma(float value)
{
    float saved = ImageSpaceEffectAmbientOcclusion_fBlurSigma;
    ImageSpaceEffectAmbientOcclusion_fBlurSigma = value;
    if (!ComputeKernel()) {
        ImageSpaceEffectAmbientOcclusion_fBlurSigma = saved;
        return false;
    }
    return true;
}
}   // namespace ns_ImageSpaceEffectAmbientOcclusion_SetBlurSigma

// @f4 0x14286aee0
namespace ns_lambda_8799afb7_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_23;

void BSResource_Streamer_RescheduleEntry_TES_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_8799afb7_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_TES_2((char*)BSTSingletonSDMBase_pinstanceS_23 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_8799afb7_operator_call

// @f4 0x14286af70
namespace ns_lambda_d3cb5cbc_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_d3cb5cbc_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_d3cb5cbc_operator_call

// @f4 0x14286af90
namespace ns_lambda_d3cb5cbc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_d3cb5cbc_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, apArg);
	return true;
}
}   // namespace ns_lambda_d3cb5cbc_helper_func_cdecl

// @f4 0x14286afc0
namespace ns_ImageSpaceEffectAmbientOcclusion_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectAmbientOcclusion_dtor(void*, int);

void* ImageSpaceEffectAmbientOcclusion_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectAmbientOcclusion_dtor(apArg1, apArg2);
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
}   // namespace ns_ImageSpaceEffectAmbientOcclusion_scalar_deleting_dtor

// @f4 0x142b4d010
namespace ns_init_BlurKernel {
extern unsigned char BlurKernel[];
extern unsigned char BlurKernel_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BlurKernel();

void init_BlurKernel()
{
    BSTArrayHeapAllocator_ctor(BlurKernel);
    BSTArrayBase_ctor(BlurKernel_iSize);
    atexit_atonexit(atexit_BlurKernel);
}
}   // namespace ns_init_BlurKernel

// @f4 0x142c0a2c0
namespace ns_atexit_BlurKernel {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BlurKernel;
void BSTArray_float_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BlurKernel()
{
    if (BlurKernel.heap.data) {
        BSTArray_float_BSTArrayHeapAllocator_DestructItems(&BlurKernel, 0, BlurKernel.base.size);
        BlurKernel.heap.Deallocate();
        BlurKernel.base.size = 0;
    }
    BSTArrayBase_dtor(&BlurKernel.base);
    BSTArrayHeapAllocator_dtor(&BlurKernel.heap);
}
}   // namespace ns_atexit_BlurKernel
