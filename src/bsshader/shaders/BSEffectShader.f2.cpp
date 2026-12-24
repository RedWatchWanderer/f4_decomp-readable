// Functions of bsshader/shaders/BSEffectShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x1428855a0
#pragma push_macro("WITH_STATE")
namespace ns_BSEffectShader_SetupTechnique {
// Sets up one effect-shader pass from a technique value: picks the shaders, fills the
// pass constants (screen scale, a few optional vectors and arrays), sets blend and sampler
// state for the technique and uploads the constant buffers.

struct EffectPass {
    uint8_t unk00[0x118];
    uint32_t technique;
};

struct PixelLayout {
    uint8_t unk00[0x69];
    uint8_t screenSlot;
    uint8_t unk6A[4];
    uint8_t flagSlot;
    uint8_t vectorSlot;
    uint8_t arraySlot;
    uint8_t arrayExtraSlot;
};

struct VertexLayout {
    uint8_t unk00[0x74];
    uint8_t scaleSlot;
};

struct ConstantGroup {
    void* buffer;
    float* data;
};

struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

struct ScreenInfo {
    uint8_t unk000[0x170];
    float x;
    float y;
};

struct Device;
struct DeviceOps {
    void* methods0[7];
    void (*vertexBuffer)(Device* device, uint32_t slot, uint32_t count, ConstantGroup* group);
    void* methods1[7];
    void (*unmap)(Device* device, void* buffer, uint32_t flags);
    void (*pixelBuffer)(Device* device, uint32_t slot, uint32_t count, ConstantGroup* group);
};
struct Device {
    DeviceOps* ops;
};

struct RenderState {
    uint32_t dirty;
    uint8_t unk04[0x10];
    uint32_t texturesDirty;
    uint32_t samplersDirty;
    uint8_t unk1C[0xe];
    uint8_t flagA;
    uint8_t unk2B[0x7d];
    uint32_t depthMode;
    uint8_t unkAC[0x18];
    uint32_t modeC4;
    uint8_t unkC8[8];
    uint32_t rasterMode;
    uint8_t unkD4[0x28c];
    uint32_t addressMode[16];
    uint32_t filterMode[16];
    void* textures[16];
    uint8_t unk460[0x1c0];
    void* vertexBuffers[3];
    void* pixelBuffers[3];

    void SetFlagA(uint8_t value)
    {
        if (value != flagA) {
            dirty |= 0x20;
            flagA = value;
        }
    }
    void SetModeC4(uint32_t mode)
    {
        if (modeC4 != mode) {
            dirty |= 8;
            modeC4 = mode;
        }
    }
    void SetRasterModeB(uint32_t mode)
    {
        if (rasterMode != mode) {
            rasterMode = mode;
            dirty |= 0x10;
        }
    }
    void SetAddressMode(uint32_t slot, uint32_t mode)
    {
        if (addressMode[slot] != mode) {
            samplersDirty |= 1u << slot;
            addressMode[slot] = mode;
        }
    }
    void SetFilterMode(uint32_t slot, uint32_t mode)
    {
        if (filterMode[slot] != mode) {
            samplersDirty |= 1u << slot;
            filterMode[slot] = mode;
        }
    }
    void ClearTexture(uint32_t slot)
    {
        if (textures[slot] != 0) {
            texturesDirty |= 1u << slot;
            textures[slot] = 0;
        }
    }
};

struct Renderer {
    uint8_t context[0x1b70];
    RenderState state;
};

extern __declspec(thread) Renderer* BSGraphics_pCurContext;
extern __declspec(thread) Device* BSGraphics_pContext;
extern Renderer* BSGraphics_pDefaultContext;
extern VertexLayout* BSShader_pCurrentVertexShader;
extern PixelLayout* BSShader_pCurrentPixelShader;
extern ScreenInfo* BSShaderManager_spCamera;
extern __declspec(align(16)) Vec4 BSShaderManager_St_MaskRectParams_r;
extern float BSShaderManager_St_pUIMaskRectsA_0_r[];
extern float BSShaderManager_St_pUIMaskRectColorsA_0_r[];
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp_2[4];
extern char BSShaderManager_St_bMenuScreenPremultAlpha;
extern char BSShaderManager_St_bMenuScreenPostAA;
extern float BSShaderManager_St_fMenuScreenAlpha;
extern float BSShaderManager_St_fPipboyScreenEmitIntensity;
extern float BSShaderManager_St_fCameraNear;
extern float BSShaderManager_St_fCameraFar;
extern uint32_t BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiWidth;
extern uint32_t BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiHeight;
extern char BSGraphics_gRenderer;
extern char BSGraphics_gRenderTargetManager;

uint32_t BSEffectShaderMacros_GetVertexShaderID(uint32_t technique);
uint32_t BSEffectShaderMacros_GetPixelShaderID(uint32_t technique);
bool BSShader_BeginTechnique(void* pass, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
ConstantGroup* BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_VertexShader_BSGraphics_ConstantGroupLevel(void* owner, VertexLayout* layout, uint32_t index);
ConstantGroup* BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_PixelShader_BSGraphics_ConstantGroupLevel(void* owner, PixelLayout* layout, uint32_t index);
void BSGraphics_Renderer_RasterStateSetScissorRect_float_float_float_float(void* owner, float x, float y, float z, float w);
void BSGraphics_RenderTargetManager_SetTextureDepth_u_int_int_BSGraphics_TextureAddressMode(void* target, uint32_t a, uint32_t b, uint32_t c);
void BSGraphics_CheckCurrentThread();

#define WITH_STATE(call) { RenderState* st; if (BSGraphics_pCurContext) st = &BSGraphics_pCurContext->state; else st = &BSGraphics_pDefaultContext->state; st->call; }

bool BSEffectShader_SetupTechnique(EffectPass* pass, uint32_t technique)
{
    uint32_t vertexShader = BSEffectShaderMacros_GetVertexShaderID(technique);
    uint32_t pixelShader = BSEffectShaderMacros_GetPixelShaderID(technique);
    uint32_t wantsVector = technique & 0x8000000;
    if (wantsVector > 0 && BSShaderManager_St_MaskRectParams_r.x == 0.0f)
        return false;
    bool ready = BSShader_BeginTechnique(pass, vertexShader, 0, 0, pixelShader);
    if (ready) {
        pass->technique = technique;
        ConstantGroup* vertexGroup = BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_VertexShader_BSGraphics_ConstantGroupLevel(&BSGraphics_gRenderer, BSShader_pCurrentVertexShader, 0);
        ConstantGroup* pixelGroup = BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_PixelShader_BSGraphics_ConstantGroupLevel(&BSGraphics_gRenderer, BSShader_pCurrentPixelShader, 0);
        uint8_t flag = !((pass->technique >> 29) & 1);
        WITH_STATE(SetFlagA(flag))
        if (BSShader_pCurrentVertexShader->scaleSlot != 0xff) {
            float w = (float)BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiWidth;
            float h = (float)BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiHeight;
            float* c = vertexGroup->data + BSShader_pCurrentVertexShader->scaleSlot;
            c[0] = 1.0f;
            c[1] = w / h;
        }
        if (wantsVector) {
            float* vec = BSShader_pCurrentPixelShader->vectorSlot != 0xff ? pixelGroup->data + BSShader_pCurrentPixelShader->vectorSlot : BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
            *(Vec4*)vec = BSShaderManager_St_MaskRectParams_r;
            uint32_t count = (uint32_t)BSShaderManager_St_MaskRectParams_r.x;
            uint32_t bytes = count << 4;
            float* arr = BSShader_pCurrentPixelShader->arraySlot != 0xff ? pixelGroup->data + BSShader_pCurrentPixelShader->arraySlot : BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
            memcpy_s(arr, bytes, BSShaderManager_St_pUIMaskRectsA_0_r, bytes);
            if (count == 1) {
                BSGraphics_Renderer_RasterStateSetScissorRect_float_float_float_float(&BSGraphics_gRenderer, fabsf(arr[0]), arr[1], arr[2], arr[3]);
                WITH_STATE(SetModeC4(1))
            }
            if (BSShader_pCurrentPixelShader->arrayExtraSlot != 0xff)
                memcpy_s(pixelGroup->data + BSShader_pCurrentPixelShader->arrayExtraSlot, bytes, BSShaderManager_St_pUIMaskRectColorsA_0_r, bytes);
        }
        if (technique & 0x100000) {
            float* t = BSShader_pCurrentPixelShader->flagSlot != 0xff ? pixelGroup->data + BSShader_pCurrentPixelShader->flagSlot : BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
            t[0] = BSShaderManager_St_bMenuScreenPremultAlpha ? 1.0f : 0.0f;
            t[1] = BSShaderManager_St_bMenuScreenPostAA ? 1.0f : 0.0f;
            t[2] = BSShaderManager_St_fMenuScreenAlpha;
            t[3] = BSShaderManager_St_fPipboyScreenEmitIntensity;
        }
        if (technique & 0x1000) {
            float* __restrict t = BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
            if (BSShader_pCurrentPixelShader->screenSlot != 0xff)
                t = pixelGroup->data + BSShader_pCurrentPixelShader->screenSlot;
            float y = BSShaderManager_spCamera->y;
            float x = BSShaderManager_spCamera->x;
            float d = y - x;
            t[1] = x;
            BSShaderManager_St_fCameraNear = x;
            t[2] = d;
            BSShaderManager_St_fCameraFar = y;
            BSGraphics_RenderTargetManager_SetTextureDepth_u_int_int_BSGraphics_TextureAddressMode(&BSGraphics_gRenderTargetManager, 3, 1, 0);
            RenderState* st;
            if (BSGraphics_pCurContext)
                st = &BSGraphics_pCurContext->state;
            else
                st = &BSGraphics_pDefaultContext->state;
            st->SetAddressMode(3, 0);
            st->SetFilterMode(3, 0);
        }
        uint32_t current = pass->technique;
        if (current & 4)
            WITH_STATE(SetFilterMode(0, 3))
        else if (!(current & 0x1000))
            WITH_STATE(ClearTexture(0))
        if (technique & 0x10000000)
            WITH_STATE(SetRasterModeB(1))
        else if (technique & 0x40000000)
            WITH_STATE(SetRasterModeB(2))
        BSGraphics_CheckCurrentThread();
        if (vertexGroup->buffer)
            BSGraphics_pContext->ops->unmap(BSGraphics_pContext, vertexGroup->buffer, 0);
        if (pixelGroup->buffer)
            BSGraphics_pContext->ops->unmap(BSGraphics_pContext, pixelGroup->buffer, 0);
        BSGraphics_CheckCurrentThread();
        RenderState* state = BSGraphics_pCurContext ? &BSGraphics_pCurContext->state : &BSGraphics_pDefaultContext->state;
        if (pixelGroup->buffer != state->pixelBuffers[0]) {
            BSGraphics_pContext->ops->pixelBuffer(BSGraphics_pContext, 0, 1, pixelGroup);
            state->pixelBuffers[0] = pixelGroup->buffer;
        }
        BSGraphics_CheckCurrentThread();
        state = BSGraphics_pCurContext ? &BSGraphics_pCurContext->state : &BSGraphics_pDefaultContext->state;
        if (vertexGroup->buffer != state->vertexBuffers[0]) {
            BSGraphics_pContext->ops->vertexBuffer(BSGraphics_pContext, 0, 1, vertexGroup);
            state->vertexBuffers[0] = vertexGroup->buffer;
        }
    }
    return ready;
}
}   // namespace ns_BSEffectShader_SetupTechnique
#pragma pop_macro("WITH_STATE")

// @f4 0x142885b20
namespace ns_BSEffectShader_SetupMaterial {
// BSEffectShader, virtual function slot 4: sets the textures, sampler states and shader
// constants of one effect material before it is drawn.

struct ImageResource;
struct TextureView;
struct GpuBuffer;
struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

struct TextureBinding {
    TextureView* view;

    uint8_t GetFormat()
    {
        const size_t formatOffset = 0x3c;
        return RenderField<uint8_t>(this, formatOffset);
    }
};

// A texture of a material: the renderer's binding sits at +0x38.
struct MaterialTexture {
    TextureBinding* GetBinding()
    {
        const size_t bindingOffset = 0x38;
        return RenderField<TextureBinding*>(this, bindingOffset);
    }
};

struct TextureStage {
    void BindTexture(uint32_t slot, TextureBinding* binding, TextureView* view)
    {
        const size_t viewOffset = 0x3e0;
        const size_t formatOffset = 0x460;
        const size_t dirtyViewsOffset = 0x14;
        const size_t dirtySamplersOffset = 0x18;
        TextureView*& currentView = RenderField<TextureView*>(this, viewOffset + slot * sizeof(view));
        const uint32_t slotMask = 1u << slot;
        if (currentView != view) {
            RenderField<uint32_t>(this, dirtyViewsOffset) |= slotMask;
            currentView = view;
            if (binding) {
                const uint32_t format = binding->GetFormat();
                uint32_t& currentFormat = RenderField<uint32_t>(this, formatOffset + slot * sizeof(format));
                if (currentFormat != format) {
                    currentFormat = format;
                    RenderField<uint32_t>(this, dirtySamplersOffset) |= slotMask;
                }
            }
        }
    }

    void SetAddressMode(uint32_t slot, uint32_t mode)
    {
        const size_t addressModesOffset = 0x360;
        const size_t dirtySamplersOffset = 0x18;
        uint32_t& current = RenderField<uint32_t>(this, addressModesOffset + slot * sizeof(mode));
        if (current != mode) {
            RenderField<uint32_t>(this, dirtySamplersOffset) |= 1u << slot;
            current = mode;
        }
    }

    void SetFilterMode(uint32_t slot, uint32_t mode)
    {
        const size_t filterModesOffset = 0x3a0;
        const size_t dirtySamplersOffset = 0x18;
        uint32_t& current = RenderField<uint32_t>(this, filterModesOffset + slot * sizeof(mode));
        if (current != mode) {
            RenderField<uint32_t>(this, dirtySamplersOffset) |= 1u << slot;
            current = mode;
        }
    }

    uint32_t& FilterMode(uint32_t slot)
    {
        const size_t filterModesOffset = 0x3a0;
        return RenderField<uint32_t>(this, filterModesOffset + slot * sizeof(uint32_t));
    }

    uint32_t& DirtySamplers()
    {
        const size_t dirtySamplersOffset = 0x18;
        return RenderField<uint32_t>(this, dirtySamplersOffset);
    }

    GpuBuffer*& GetVertexConstantBuffer(uint32_t slot)
    {
        const size_t buffersOffset = 0x620;
        return RenderField<GpuBuffer*>(this, buffersOffset + slot * sizeof(GpuBuffer*));
    }

    GpuBuffer*& GetPixelConstantBuffer(uint32_t slot)
    {
        const size_t buffersOffset = 0x638;
        return RenderField<GpuBuffer*>(this, buffersOffset + slot * sizeof(GpuBuffer*));
    }
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

static inline TextureStage& GetTextureStage()
{
    const size_t textureStageOffset = 0x1b70;
    RenderContext* current = BSGraphics_pCurContext;
    if (current)
        return RenderField<TextureStage>(current, textureStageOffset);
    return RenderField<TextureStage>(BSGraphics_pDefaultContext, textureStageOffset);
}

struct ShaderBufferLayout {
    uint8_t GetParameterIndex(uint32_t parameter) const
    {
        const size_t parameterOffset = 0x58;
        return *(reinterpret_cast<const uint8_t*>(this) + parameterOffset + parameter);
    }
};

struct ShaderBufferSlot {
    GpuBuffer* buffer;
    float* constants;

    float* GetParameter(uint8_t index, float* fallback)
    {
        return index != UINT8_MAX ? constants + index : fallback;
    }

    void SetParameter(uint8_t index, float* fallback, const float& value)
    {
        *GetParameter(index, fallback) = value;
    }
};

struct GraphicsDevice {
    const void* methods;

    void Unmap(GpuBuffer* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t);
        static_cast<const Method*>(methods)[15](this, buffer, 0);
    }

    void BindVertexConstantBuffer(uint32_t slot, GpuBuffer* const* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, uint32_t, uint32_t, GpuBuffer* const*);
        static_cast<const Method*>(methods)[7](this, slot, 1, buffer);
    }

    void BindPixelConstantBuffer(uint32_t slot, GpuBuffer* const* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, uint32_t, uint32_t, GpuBuffer* const*);
        static_cast<const Method*>(methods)[16](this, slot, 1, buffer);
    }
};

extern __declspec(thread) GraphicsDevice* BSGraphics_pContext;

struct Float2 {
    float x;
    float y;
};

struct Float4 {
    float x;
    float y;
    float z;
    float w;
};

// The effect material (BSEffectShaderMaterial).
struct EffectMaterial {
    void* vtable;                     // 00
    uint32_t refCount;                // 08
    Float2 texCoordOffset[2];         // 0c
    Float2 texCoordScale[2];          // 1c
    uint32_t hash;                    // 2c
    uint32_t hashExtra;               // 30
    uint32_t unknown34;               // 34
    Float4 falloff;                   // 38
    Float4 baseColor;                 // 48
    MaterialTexture* textures[5];     // 58: base, grayscale, greyscale palette, environment, environment mask
    float softDepth;                  // 80
    float baseColorScale;             // 84
    MaterialTexture* lightingTextures[5]; // 88
    float environmentScale;           // b0
    uint8_t baseAddressMode;          // b4
    uint8_t alphaReference;           // b5
    uint8_t greyscaleAddressMode;     // b6

    Float2* GetTexCoordOffsets() { return texCoordOffset; }
    Float2* GetTexCoordScales() { return texCoordScale; }
    Float4& GetFalloff() { return falloff; }
    Float4& GetBaseColor() { return baseColor; }
    MaterialTexture*& GetTexture(size_t offset) { return RenderField<MaterialTexture*>(this, offset); }
    const float& GetSoftDepth() { return softDepth; }
    const float& GetBaseColorScale() { return baseColorScale; }
    const float& GetEnvironmentScale() { return environmentScale; }
    uint8_t GetBaseAddressMode() { return baseAddressMode; }
    uint8_t GetAlphaReference() { return alphaReference; }
    uint8_t GetGreyscaleAddressMode() { return greyscaleAddressMode; }
};
struct BSEffectShader {
    uint32_t GetFlags() { return RenderField<uint32_t>(this, 0x118); }
    void SetupMaterial(EffectMaterial* material);
};

struct Renderer;
extern Renderer BSGraphics_gRenderer;
struct ShaderState;
extern ShaderState BSGraphics_gRenderTargetManager;
extern ShaderBufferLayout* BSShader_pCurrentVertexShader;
extern ShaderBufferLayout* BSShader_pCurrentPixelShader;
extern Float4 BSGraphics_Renderer_GetShaderConstantPointer_tmp;
extern Float4 BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
extern uint32_t BSShaderManager_St_uiTextureTransformCurrentBuffer;
extern float BSShaderManager_St_fCameraNear;
extern float BSShaderManager_St_fCameraFar;
extern int32_t BSShaderManager_St_uiPipboyScreenTarget;
extern float real_400ccccd;
extern float real_3b808081;

void BSGraphics_Renderer_SetTexture_u_int_BSGraphics_Texture(Renderer* renderer, uint32_t slot, TextureBinding* binding);
void BSGraphics_Renderer_SetTexture_u_int_BSGraphics_Texture_u_int(Renderer* renderer, uint32_t slot, TextureBinding* binding, uint8_t addressMode);
ShaderBufferSlot* BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_VertexShader_BSGraphics_ConstantGroupLevel(Renderer* renderer, ShaderBufferLayout* layout, int32_t bank);
ShaderBufferSlot* BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_PixelShader_BSGraphics_ConstantGroupLevel(Renderer* renderer, ShaderBufferLayout* layout, int32_t bank);
void BSGraphics_RenderTargetManager_SetTextureDepth_u_int_int(ShaderState* state, uint32_t slot, uint32_t target);
void BSGraphics_RenderTargetManager_SetTextureRenderTarget_u_int_int_bool(ShaderState* state, uint32_t slot, int32_t target, int32_t face);
void BSGraphics_CheckCurrentThread();

static inline TextureBinding* BindingOf(MaterialTexture* texture)
{
    return texture ? texture->GetBinding() : 0;
}

void BSEffectShader::SetupMaterial(EffectMaterial* material)
{
    uint32_t flags = GetFlags();
    if (flags & 0x200) {
        if (!(flags & 0x800000)) {
            BSGraphics_Renderer_SetTexture_u_int_BSGraphics_Texture(&BSGraphics_gRenderer, 1, BindingOf(material->GetTexture(0x50)));
            TextureStage& stage = GetTextureStage();
            stage.SetAddressMode(1, 3);
            stage.SetFilterMode(1, 3);
        }
        if (GetFlags() & 0x20000) {
            BSGraphics_Renderer_SetTexture_u_int_BSGraphics_Texture(&BSGraphics_gRenderer, 2, BindingOf(material->GetTexture(0x48)));
            TextureStage& stage = GetTextureStage();
            stage.SetAddressMode(2, 3);
            if (stage.FilterMode(2) != 3) {
                stage.FilterMode(2) = 3;
                stage.DirtySamplers() |= 1u << 2;
            }
        }
        return;
    }

    ShaderBufferSlot* vertex = BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_VertexShader_BSGraphics_ConstantGroupLevel(&BSGraphics_gRenderer, BSShader_pCurrentVertexShader, 1);
    float* vertexFallback = &BSGraphics_Renderer_GetShaderConstantPointer_tmp.x;
    if (GetFlags() & 4) {
        if (MaterialTexture* base = material->GetTexture(0x58)) {
            TextureBinding* binding = base->GetBinding();
            uint32_t mode = material->GetBaseAddressMode();
            GetTextureStage().BindTexture(0, binding, binding ? binding->view : 0);
            GetTextureStage().SetAddressMode(0, mode);
        }
        float* texCoords = vertex->GetParameter(BSShader_pCurrentVertexShader->GetParameterIndex(0x17), vertexFallback);
        texCoords[0] = material->GetTexCoordOffsets()[BSShaderManager_St_uiTextureTransformCurrentBuffer].x;
        texCoords[1] = material->GetTexCoordOffsets()[BSShaderManager_St_uiTextureTransformCurrentBuffer].y;
        texCoords[2] = material->GetTexCoordScales()[BSShaderManager_St_uiTextureTransformCurrentBuffer].x;
        texCoords[3] = material->GetTexCoordScales()[BSShaderManager_St_uiTextureTransformCurrentBuffer].y;
    }
    flags = GetFlags();
    if ((flags & 0x2000) || (flags & 0x4000)) {
        MaterialTexture* greyscale = material->GetTexture(0x60);
        TextureBinding* binding;
        TextureView* view;
        if (greyscale) {
            binding = greyscale->GetBinding();
            view = binding ? binding->view : 0;
        } else {
            binding = 0;
            view = 0;
        }
        GetTextureStage().BindTexture(4, binding, view);
        TextureStage& stage = GetTextureStage();
        stage.SetAddressMode(4, 0);
        stage.SetFilterMode(4, 1);
    }

    ShaderBufferSlot* pixel = BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_PixelShader_BSGraphics_ConstantGroupLevel(&BSGraphics_gRenderer, BSShader_pCurrentPixelShader, 1);
    float* pixelFallback = &BSGraphics_Renderer_GetShaderConstantPointer_tmp_2.x;
    ShaderBufferLayout* pixelLayout = BSShader_pCurrentPixelShader;
    Float4* color = reinterpret_cast<Float4*>(pixel->GetParameter(pixelLayout->GetParameterIndex(0x12), pixelFallback));
    if (GetFlags() & 0x2000) {
        *color = material->GetBaseColor();
        pixel->SetParameter(pixelLayout->GetParameterIndex(0x13), pixelFallback, material->GetBaseColorScale());
        pixelLayout = BSShader_pCurrentPixelShader;
    } else {
        color->x = material->baseColor.x * material->baseColorScale;
        color->y = material->baseColor.y * material->baseColorScale;
        color->z = material->baseColor.z * material->baseColorScale;
        color->w = material->baseColor.w;
    }
    Float4 linear;
    linear.x = powf(color->x, real_400ccccd);
    linear.y = powf(color->y, real_400ccccd);
    linear.z = powf(color->z, real_400ccccd);
    linear.w = color->w;
    *color = linear;
    uint8_t alphaIndex = pixelLayout->GetParameterIndex(0x14);
    if (alphaIndex != UINT8_MAX) {
        float* alphaParams = pixel->constants + alphaIndex;
        alphaParams[0] = fabsf((float)material->GetAlphaReference() * real_3b808081);
        if (GetFlags() & 0x1000) {
            ShaderBufferLayout* vertexLayout = BSShader_pCurrentVertexShader;
            alphaParams[1] = BSShaderManager_St_fCameraNear * BSShaderManager_St_fCameraFar / material->GetSoftDepth();
            vertex->SetParameter(vertexLayout->GetParameterIndex(0x16), vertexFallback, material->GetSoftDepth());
        }
    }
    if (GetFlags() & 0x200010) {
        float* falloff = vertex->GetParameter(BSShader_pCurrentVertexShader->GetParameterIndex(0x15), vertexFallback);
        const Float4& source = material->GetFalloff();
        falloff[0] = source.x;
        falloff[1] = source.y;
        falloff[2] = source.z;
        falloff[3] = source.w;
    }
    if (GetFlags() & 0x80000) {
        BSGraphics_Renderer_SetTexture_u_int_BSGraphics_Texture_u_int(&BSGraphics_gRenderer, 5, BindingOf(material->GetTexture(0x68)), material->GetGreyscaleAddressMode());
        TextureStage& greyscale = GetTextureStage();
        greyscale.SetAddressMode(5, 0);
        greyscale.SetFilterMode(5, 1);
        BSGraphics_Renderer_SetTexture_u_int_BSGraphics_Texture(&BSGraphics_gRenderer, 7, BindingOf(material->GetTexture(0x70)));
        TextureStage& environment = GetTextureStage();
        environment.SetAddressMode(7, 3);
        environment.SetFilterMode(7, 1);
        BSGraphics_Renderer_SetTexture_u_int_BSGraphics_Texture(&BSGraphics_gRenderer, 1, BindingOf(material->GetTexture(0x78)));
        TextureStage& mask = GetTextureStage();
        mask.SetAddressMode(1, 3);
        mask.SetFilterMode(1, 1);
        pixel->SetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(0x15), pixelFallback, material->GetEnvironmentScale());
    }
    if (GetFlags() & 0x1000000) {
        BSGraphics_RenderTargetManager_SetTextureDepth_u_int_int(&BSGraphics_gRenderTargetManager, 8, 8);
        TextureStage& stage = GetTextureStage();
        stage.SetAddressMode(8, 3);
        stage.SetFilterMode(8, 1);
        *pixel->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(0x1a), pixelFallback) = 512.0f;
    }
    if (GetFlags() & 0x400000) {
        BSGraphics_Renderer_SetTexture_u_int_BSGraphics_Texture(&BSGraphics_gRenderer, 7, BindingOf(material->GetTexture(0x70)));
        TextureStage& environment = GetTextureStage();
        environment.SetAddressMode(7, 3);
        environment.SetFilterMode(7, 3);
        BSGraphics_Renderer_SetTexture_u_int_BSGraphics_Texture(&BSGraphics_gRenderer, 1, BindingOf(material->GetTexture(0x78)));
        TextureStage& mask = GetTextureStage();
        mask.SetAddressMode(1, 3);
        mask.SetFilterMode(1, 3);
        pixel->SetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(0x15), pixelFallback, material->GetEnvironmentScale());
    }
    if (GetFlags() & 0x100000) {
        BSGraphics_RenderTargetManager_SetTextureRenderTarget_u_int_int_bool(&BSGraphics_gRenderTargetManager, 6, BSShaderManager_St_uiPipboyScreenTarget, 0);
        TextureStage& stage = GetTextureStage();
        stage.SetAddressMode(6, 0);
        stage.SetFilterMode(6, 3);
    }

    BSGraphics_CheckCurrentThread();
    if (vertex->buffer)
        BSGraphics_pContext->Unmap(vertex->buffer);
    if (pixel->buffer)
        BSGraphics_pContext->Unmap(pixel->buffer);
    BSGraphics_CheckCurrentThread();
    TextureStage& stage = GetTextureStage();
    const uint32_t constantBufferSlot = 1;
    if (vertex->buffer != stage.GetVertexConstantBuffer(constantBufferSlot)) {
        BSGraphics_pContext->BindVertexConstantBuffer(constantBufferSlot, &vertex->buffer);
        stage.GetVertexConstantBuffer(constantBufferSlot) = vertex->buffer;
    }
    if (pixel->buffer != stage.GetPixelConstantBuffer(constantBufferSlot)) {
        BSGraphics_pContext->BindPixelConstantBuffer(constantBufferSlot, &pixel->buffer);
        stage.GetPixelConstantBuffer(constantBufferSlot) = pixel->buffer;
    }
}
}   // namespace ns_BSEffectShader_SetupMaterial
