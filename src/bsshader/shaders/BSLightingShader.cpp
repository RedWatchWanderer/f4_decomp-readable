// Functions of bsshader/shaders/BSLightingShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <math.h>
#include "NiPoint3.h"

// @f4 0x14289ccf0
namespace ns_BSLightingShader_ctor {
extern unsigned char string_3379[];
extern unsigned char BSLightingShader_vftable[];
extern unsigned char BSLightingShader_vftable_2[];
extern unsigned char BSTScatterTableKernel_deadbeef_4[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
extern __int64 BSLightingShader_pInstance;
__int64 MemoryManager_Allocate(__int64, __int64, int, int);
void MemoryManager_UpdateInitState(__int64, __int64);
void BSShader_ctor(__int64, __int64);

__int64 BSLightingShader_ctor(__int64 obj)
{
    unsigned int value;
    unsigned int count;
    unsigned int value2;
    __int64 ptr;
    unsigned int count2;
    __int64 cursor;
    BSShader_ctor(obj, (__int64)string_3379);
    value = 1;
    *(__int64*)obj = (__int64)BSLightingShader_vftable;
    count = 31;
    *(__int64*)((char*)obj + 0x10) = (__int64)BSLightingShader_vftable_2;
    again:
    value2 = count;
    --count;
    if (value2 != 0) {
        value += value;
        if (value < 256) goto again;
    }
    *(int*)((char*)obj + 0x12c) = value;
    *(int*)((char*)obj + 0x130) = value;
    *(__int64*)((char*)obj + 0x138) = (__int64)BSTScatterTableKernel_deadbeef_4;
    *(int*)((char*)obj + 0x134) = value;
    if (*(int*)MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)MemoryManager_Instance_uiinitFence);
    }
    ptr = MemoryManager_Allocate((__int64)MemoryManager_Instance_cbuffer, (__int64)value << 4, 0, 0);
    *(__int64*)((char*)obj + 0x148) = ptr;
    if (ptr != 0) {
        count2 = *(int*)((char*)obj + 0x12c);
        if (count2 != 0) {
            cursor = ptr + 8;
            do {
                *(__int64*)cursor = 0;
                cursor += 16;
                --count2;
            } while (count2 != 0);
        }
    }
    *(int*)((char*)obj + 0x18) = 8;
    *(int*)((char*)obj + 0x150) = 0;
    BSLightingShader_pInstance = obj;
    return obj;
}
}   // namespace ns_BSLightingShader_ctor

// @f4 0x14289cdf0
namespace ns_BSLightingShader_dtor {
struct Object;

struct Member128_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0x110];
	Member128_Object k128;
};

extern unsigned __int64 BSLightingShader_pInstance;
extern void* BSLightingShader_vftable[];
extern void* BSLightingShader_vftable_2[];
void BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(void*);
void BSShader_dtor(Object*);

void BSLightingShader_dtor(Object* apThis)
{
	apThis->pVtable = BSLightingShader_vftable;
	apThis->pVtable10 = BSLightingShader_vftable_2;
	BSLightingShader_pInstance = 0;
	BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(&apThis->k128);
	BSShader_dtor(apThis);
}
}   // namespace ns_BSLightingShader_dtor

// @f4 0x14289ce40
namespace ns_BSLightingShader_RestoreTechnique {
// Shader virtual function slot 3: render state setup for a technique,
// then runs the shared technique setup.

struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

// Render state block of a renderer context; the word at +0 records which states changed.
struct RenderStateBlock {
    uint32_t& Dirty() { return RenderField<uint32_t>(this, 0); }
    uint32_t& DirtyViews() { return RenderField<uint32_t>(this, 0x14); }
    uint8_t& ViewSlotSet() { return RenderField<uint8_t>(this, 0x28); }
    uint8_t& AlphaToCoverage() { return RenderField<uint8_t>(this, 0x2a); }
    uint32_t& StencilMode() { return RenderField<uint32_t>(this, 0xc4); }
    uint32_t& DepthMode() { return RenderField<uint32_t>(this, 0xd0); }
    uint32_t& BlendMode() { return RenderField<uint32_t>(this, 0xa8); }
    void*& View(uint32_t slot) { return RenderField<void*>(this, 0x3e0 + slot * sizeof(void*)); }

    void SetDepthMode(uint32_t mode)
    {
        if (DepthMode() != mode) {
            Dirty() |= 0x10;
            DepthMode() = mode;
        }
    }
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

static inline RenderStateBlock& StateOf(RenderContext* current)
{
    const size_t stateOffset = 0x1b70;
    if (current)
        return RenderField<RenderStateBlock>(current, stateOffset);
    return RenderField<RenderStateBlock>(BSGraphics_pDefaultContext, stateOffset);
}

struct BSLightingShader {
    void RestoreTechnique(uint32_t technique);
};

extern char BSGraphics_gRenderTargetManager[];
void BSGraphics_RenderTargetManager_SetTextureRenderTarget_u_int_int_bool(void* target, int mode, int first, int second);
void BSShader_EndTechnique(BSLightingShader* shader);

void BSLightingShader::RestoreTechnique(uint32_t technique)
{
    BSGraphics_RenderTargetManager_SetTextureRenderTarget_u_int_int_bool(BSGraphics_gRenderTargetManager, 0xe, 0, 0);
    StateOf(BSGraphics_pCurContext).SetDepthMode(1);
    BSShader_EndTechnique(this);
}
}   // namespace ns_BSLightingShader_RestoreTechnique

// @f4 0x14289cec0
#pragma push_macro("WITH_STATE")
namespace ns_BSLightingShader_SetupTechnique {
// Sets up one image-space pass from a technique value: picks the two shaders, binds the
// vertex and pixel constant groups, sets per-technique texture and sampler state and
// uploads the constant buffers.

struct ImageSpacePass {
    uint8_t unk00[0x11c];
    uint32_t technique;
};

struct ShaderLayout {
    uint8_t header[0x74];
    uint8_t extraSlot;
};

struct ConstantGroup {
    void* buffer;
    float* data;
};

struct Texture {
    void* view;
    uint8_t unk08[0x34];
    uint8_t samplerMode;
};

struct TextureHolder {
    uint8_t unk00[0x38];
    Texture* texture;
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
    uint8_t unk1C[0x8c];
    uint32_t depthMode;
    uint8_t unkAC[0x24];
    uint32_t rasterMode;
    uint8_t unkD4[0x28c];
    uint32_t addressMode[16];
    uint32_t filterMode[16];
    void* textures[16];
    uint32_t samplerModes[16];
    uint8_t unk4A0[0x180];
    void* vertexBuffers[3];
    void* pixelBuffers[3];

    void SetRasterMode(uint32_t mode)
    {
        if (rasterMode != mode) {
            dirty |= 0x10;
            rasterMode = mode;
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
    void SetAddressModeB(uint32_t slot, uint32_t mode)
    {
        if (addressMode[slot] != mode) {
            addressMode[slot] = mode;
            samplersDirty |= 1u << slot;
        }
    }
    void SetFilterModeB(uint32_t slot, uint32_t mode)
    {
        if (filterMode[slot] != mode) {
            filterMode[slot] = mode;
            samplersDirty |= 1u << slot;
        }
    }
    void SetTexture(uint32_t slot, Texture* texture, void* view)
    {
        if (textures[slot] != view) {
            textures[slot] = view;
            texturesDirty |= 1u << slot;
            if (texture && samplerModes[slot] != texture->samplerMode) {
                samplerModes[slot] = texture->samplerMode;
                samplersDirty |= 1u << slot;
            }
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
extern ShaderLayout* BSShader_pCurrentVertexShader;
extern ShaderLayout* BSShader_pCurrentPixelShader;
extern TextureHolder* BSGraphics_gState_pDefaultHeightMap_m_pObject;
extern TextureHolder* BSGraphics_gState_pDefaultHighFreqNormalMap_m_pObject;
extern char BSShaderManager_bLODLandscapeNoise;
extern uint32_t BSShaderManager_St_uiPipboyScreenTarget;
extern float BSShaderManager_St_MenuScreenBlendParams_r[4];
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp_2[4];
extern char BSGraphics_gRenderer;
extern char BSGraphics_gRenderTargetManager;

bool BSShader_BeginTechnique(void* pass, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
uint32_t BSLightingShaderMacros_GetVertexShaderID(uint32_t technique);
uint32_t BSLightingShaderMacros_GetPixelShaderID(uint32_t technique);
ConstantGroup* BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_VertexShader_BSGraphics_ConstantGroupLevel(void* owner, ShaderLayout* layout, uint32_t index);
ConstantGroup* BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_PixelShader_BSGraphics_ConstantGroupLevel(void* owner, ShaderLayout* layout, uint32_t index);
void BSLightingShader_MaterialSetupTextureFilterAniso(uint32_t mode);
void BSGraphics_Renderer_SetTexture_u_int_BSGraphics_Texture_BSGraphics_TextureAddressMode(void* owner, uint32_t slot, Texture* texture, uint32_t mode);
void BSGraphics_Renderer_SetTextureMode(void* owner, uint32_t slot, uint32_t address, uint32_t filter);
void BSLightingShader_TechniqueSetupConstantHighDetailRange(ConstantGroup* group);
void BSGraphics_RenderTargetManager_SetTextureRenderTarget_u_int_int_bool(void* target, uint32_t slot, uint32_t id, uint32_t flags);
void BSGraphics_CheckCurrentThread();

#define WITH_STATE(call) { RenderState* st; if (BSGraphics_pCurContext) st = &BSGraphics_pCurContext->state; else st = &BSGraphics_pDefaultContext->state; st->call; }

uint32_t BSLightingShader_SetupTechnique(ImageSpacePass* pass, uint32_t requested)
{
    uint32_t technique = requested;
    if ((technique & 0x3f00) == 0x1200 && !BSShaderManager_bLODLandscapeNoise)
        technique = (technique & 0xffffc9ff) | 0x900;
    uint32_t kind = (technique >> 8) & 0x3f;
    uint32_t vertexShader = BSLightingShaderMacros_GetVertexShaderID(technique);
    uint32_t pixelShader = BSLightingShaderMacros_GetPixelShaderID(technique);
    bool ready = BSShader_BeginTechnique(pass, vertexShader, 0, 0, pixelShader);
    if (ready) {
        pass->technique = technique;
        ConstantGroup* vertexGroup = BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_VertexShader_BSGraphics_ConstantGroupLevel(&BSGraphics_gRenderer, BSShader_pCurrentVertexShader, 0);
        ConstantGroup* pixelGroup = BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_PixelShader_BSGraphics_ConstantGroupLevel(&BSGraphics_gRenderer, BSShader_pCurrentPixelShader, 0);
        WITH_STATE(SetFilterMode(0, 3))
        WITH_STATE(SetFilterMode(1, 3))
        WITH_STATE(SetFilterMode(2, 3))
        switch (kind) {
        case 2:
            BSLightingShader_MaterialSetupTextureFilterAniso(6);
            break;
        case 1:
        case 16:
            BSLightingShader_MaterialSetupTextureFilterAniso(4);
            BSLightingShader_MaterialSetupTextureFilterAniso(5);
            break;
        case 3:
        case 7:
            BSLightingShader_MaterialSetupTextureFilterAniso(3);
            break;
        case 4:
            BSLightingShader_MaterialSetupTextureFilterAniso(12);
            break;
        case 14:
            BSGraphics_Renderer_SetTexture_u_int_BSGraphics_Texture_BSGraphics_TextureAddressMode(&BSGraphics_gRenderer, 10, BSGraphics_gState_pDefaultHighFreqNormalMap_m_pObject ? BSGraphics_gState_pDefaultHighFreqNormalMap_m_pObject->texture : 0, 3);
            { RenderState* st; if (BSGraphics_pCurContext) st = &BSGraphics_pCurContext->state; else st = &BSGraphics_pDefaultContext->state; uint32_t* f = &st->filterMode[10]; if (*f != 0) { *f = 0; st->samplersDirty |= 0x400; } }
            break;
        case 8:
        case 19: {
            for (uint32_t slot = 0; slot < 16; ++slot) {
                Texture* t = BSGraphics_gState_pDefaultHeightMap_m_pObject ? BSGraphics_gState_pDefaultHeightMap_m_pObject->texture : 0;
                void* view = t ? t->view : 0;
                WITH_STATE(SetTexture(slot, t, view))
                WITH_STATE(SetAddressModeB(slot, 3))
                WITH_STATE(SetFilterModeB(slot, 3))
            }
            RenderState& state = *(BSGraphics_pCurContext ? &BSGraphics_pCurContext->state : &BSGraphics_pDefaultContext->state);
            state.SetAddressMode(15, 3);
            state.SetFilterMode(15, 1);
            break;
        }
        case 9:
        case 18:
            BSGraphics_Renderer_SetTextureMode(&BSGraphics_gRenderer, 0, 3, 1);
            BSGraphics_Renderer_SetTextureMode(&BSGraphics_gRenderer, 1, 3, 1);
            BSLightingShader_TechniqueSetupConstantHighDetailRange(vertexGroup);
            break;
        }
        if ((technique & 0xa0) && kind != 12) {
            BSGraphics_RenderTargetManager_SetTextureRenderTarget_u_int_int_bool(&BSGraphics_gRenderTargetManager, 12, BSShaderManager_St_uiPipboyScreenTarget, 0);
            uint8_t slot = BSShader_pCurrentPixelShader->extraSlot;
            float* target = slot != 0xff ? pixelGroup->data + slot : BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
            memcpy_s(target, 16, BSShaderManager_St_MenuScreenBlendParams_r, 16);
        }
        BSGraphics_CheckCurrentThread();
        if (vertexGroup->buffer)
            BSGraphics_pContext->ops->unmap(BSGraphics_pContext, vertexGroup->buffer, 0);
        if (pixelGroup->buffer)
            BSGraphics_pContext->ops->unmap(BSGraphics_pContext, pixelGroup->buffer, 0);
        BSGraphics_CheckCurrentThread();
        RenderState& state = *(BSGraphics_pCurContext ? &BSGraphics_pCurContext->state : &BSGraphics_pDefaultContext->state);
        if (vertexGroup->buffer != state.vertexBuffers[0]) {
            BSGraphics_pContext->ops->vertexBuffer(BSGraphics_pContext, 0, 1, vertexGroup);
            state.vertexBuffers[0] = vertexGroup->buffer;
        }
        if (pixelGroup->buffer != state.pixelBuffers[0]) {
            BSGraphics_pContext->ops->pixelBuffer(BSGraphics_pContext, 0, 1, pixelGroup);
            state.pixelBuffers[0] = pixelGroup->buffer;
        }
    }
    WITH_STATE(SetRasterMode(2))
    return ready;
}
}   // namespace ns_BSLightingShader_SetupTechnique
#pragma pop_macro("WITH_STATE")

// @f4 0x14289d410
namespace ns_BSLightingShader_SetupMaterial {
// BSLightingShader, virtual function slot 4: maps the shader constant buffers, sets the
// textures and constants each lighting technique needs for one material, then binds the buffers.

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
};

// What a buffer map hands back (D3D11_MAPPED_SUBRESOURCE).
struct MappedBuffer {
    void* data;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

struct GraphicsDevice {
    const void* methods;

    void Map(GpuBuffer* buffer, uint32_t subresource, uint32_t mapType, uint32_t mapFlags, MappedBuffer* mapped)
    {
        typedef void (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t, uint32_t, uint32_t, MappedBuffer*);
        static_cast<const Method*>(methods)[14](this, buffer, subresource, mapType, mapFlags, mapped);
    }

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

// The lighting material (BSLightingShaderMaterialBase and its technique subclasses).
struct LightingMaterial {
    const void* methods;              // 00
    uint32_t refCount;                // 08
    Float2 texCoordOffset[2];         // 0c
    Float2 texCoordScale[2];          // 1c

    LightingMaterial* GetLinkedMaterial()
    {
        typedef LightingMaterial* (*Method)(LightingMaterial*);
        return static_cast<const Method*>(methods)[9](this);
    }
    MaterialTexture*& GetTexture(size_t offset) { return RenderField<MaterialTexture*>(this, offset); }
    float& GetFloat(size_t offset) { return RenderField<float>(this, offset); }
};

struct BSLightingShader {
    uint32_t GetFlags() { return RenderField<uint32_t>(this, 0x11c); }
    void SetupMaterial(LightingMaterial* material);
};

struct Renderer;
extern Renderer BSGraphics_gRenderer;
extern ShaderBufferLayout* BSShader_pCurrentVertexShader;
extern ShaderBufferLayout* BSShader_pCurrentPixelShader;
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp[4];
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp_2[4];
extern uint32_t BSShaderManager_St_uiTextureTransformCurrentBuffer;
extern MaterialTexture* BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
extern float real_3f800000;
extern float real_400ccccd;
extern bool BSShaderManager_bDoLODTexBlend;
extern uint8_t* BSShaderManager_St;

void BSGraphics_CheckCurrentThread();
ShaderBufferSlot* BSGraphics_Context_GetConstantBuffer_BSGraphics_VertexShader_BSGraphics_ConstantGroupLevel(RenderContext* context, ShaderBufferLayout* layout, int32_t bank);
ShaderBufferSlot* BSGraphics_Context_GetConstantBuffer_BSGraphics_PixelShader_BSGraphics_ConstantGroupLevel(RenderContext* context, ShaderBufferLayout* layout, int32_t bank);
void BSGraphics_Renderer_SetTextureMode(Renderer* renderer, uint32_t slot, uint32_t addressMode, uint32_t filterMode);
void BSLightingShader_MaterialSetupTexture(uint32_t slot, MaterialTexture* texture, LightingMaterial* material, bool srgb);
void BSLightingShader_MaterialSetupVertexConstant_BSGraphics_ConstantGroup_u_int_NiPoint3(ShaderBufferSlot* slot, uint32_t parameter, const float* values);
void BSLightingShader_MaterialSetupMultiTextureLandscapeTextures(LightingMaterial* material);
void BSLightingShader_MaterialSetupConstantSpecular(ShaderBufferSlot* slot, LightingMaterial* material);

static inline void MapSlot(ShaderBufferSlot* slot)
{
    if (slot->buffer) {
        MappedBuffer mapped;
        BSGraphics_pContext->Map(slot->buffer, 0, 4, 0, &mapped);
        slot->constants = static_cast<float*>(mapped.data);
    }
}

static inline MaterialTexture* TextureOrDefault(MaterialTexture* texture)
{
    if (texture)
        return texture;
    return BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
}

static inline void BindTextureOrDefault(uint32_t slot, MaterialTexture* const& texture, LightingMaterial* material)
{
    if (texture)
        BSLightingShader_MaterialSetupTexture(slot, texture, material, false);
    else
        BSLightingShader_MaterialSetupTexture(slot, BSGraphics_gState_pDefaultTextureNormalMap_m_pObject, material, false);
}

static inline void SetPixelFloat2(ShaderBufferSlot* pixel, uint32_t parameter, float x, float y)
{
    float* values = pixel->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(parameter), BSGraphics_Renderer_GetShaderConstantPointer_tmp_2);
    values[0] = x;
    values[1] = y;
}

static inline void SetPixelFloat4(ShaderBufferSlot* pixel, uint32_t parameter, float x, float y, float z, float w)
{
    float* values = pixel->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(parameter), BSGraphics_Renderer_GetShaderConstantPointer_tmp_2);
    values[0] = x;
    values[1] = y;
    values[2] = z;
    values[3] = w;
}

void BSLightingShader::SetupMaterial(LightingMaterial* material)
{
    ShaderBufferLayout* vertexLayout = BSShader_pCurrentVertexShader;
    BSGraphics_CheckCurrentThread();
    ShaderBufferSlot* vertex = BSGraphics_Context_GetConstantBuffer_BSGraphics_VertexShader_BSGraphics_ConstantGroupLevel(BSGraphics_pCurContext, vertexLayout, 1);
    MapSlot(vertex);
    ShaderBufferLayout* pixelLayout = BSShader_pCurrentPixelShader;
    BSGraphics_CheckCurrentThread();
    ShaderBufferSlot* pixel = BSGraphics_Context_GetConstantBuffer_BSGraphics_PixelShader_BSGraphics_ConstantGroupLevel(BSGraphics_pCurContext, pixelLayout, 1);
    MapSlot(pixel);

    bool bindBaseTextures = true;
    switch ((GetFlags() >> 8) & 0x3f) {
    case 2:
        BSLightingShader_MaterialSetupTexture(6, material->GetTexture(0xc0), material, false);
        break;
    case 16:
        BSLightingShader_MaterialSetupTexture(4, material->GetTexture(0xc0), material, true);
        BindTextureOrDefault(5, material->GetTexture(0xc8), material);
        BSLightingShader_MaterialSetupVertexConstant_BSGraphics_ConstantGroup_u_int_NiPoint3(vertex, 10, &material->GetFloat(0xd0));
        BSLightingShader_MaterialSetupVertexConstant_BSGraphics_ConstantGroup_u_int_NiPoint3(vertex, 11, &material->GetFloat(0xdc));
        SetPixelFloat2(pixel, 0x13, material->GetFloat(0xe8), material->GetTexture(0xc8) ? real_3f800000 : 0.0f);
        break;
    case 1:
        if (LightingMaterial* linked = material->GetLinkedMaterial()) {
            BSLightingShader_MaterialSetupTexture(4, linked->GetTexture(0xc0), material, true);
            BindTextureOrDefault(5, linked->GetTexture(0xc8), material);
            SetPixelFloat2(pixel, 0x13, linked->GetFloat(0xd0), linked->GetTexture(0xc8) ? real_3f800000 : 0.0f);
        }
        break;
    case 3:
        BSLightingShader_MaterialSetupTexture(3, material->GetTexture(0xc0), material, false);
        break;
    case 7:
        BSLightingShader_MaterialSetupTexture(3, material->GetTexture(0xc0), material, false);
        SetPixelFloat2(pixel, 0x14, material->GetFloat(0xcc), material->GetFloat(0xc8));
        break;
    case 5: {
        float r = powf(material->GetFloat(0xc0), real_400ccccd);
        float g = powf(material->GetFloat(0xc4), real_400ccccd);
        float b = powf(material->GetFloat(0xc8), real_400ccccd);
        SetPixelFloat4(pixel, 0x15, r, g, b, material->GetFloat(0xcc));
        break;
    }
    case 6: {
        float r = powf(material->GetFloat(0xc0), real_400ccccd);
        float g = powf(material->GetFloat(0xc4), real_400ccccd);
        float b = powf(material->GetFloat(0xc8), real_400ccccd);
        float* values = pixel->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(0x15), BSGraphics_Renderer_GetShaderConstantPointer_tmp_2);
        values[0] = r;
        values[1] = g;
        values[2] = b;
        break;
    }
    case 8:
    case 19:
        SetPixelFloat4(pixel, 0x18, material->GetFloat(0x180), material->GetFloat(0x184),
                       BSShaderManager_bDoLODTexBlend ? real_3f800000 : 0.0f, material->GetFloat(0x188));
        BSLightingShader_MaterialSetupMultiTextureLandscapeTextures(material);
        if (MaterialTexture* texture = material->GetTexture(0x160))
            BSLightingShader_MaterialSetupTexture(15, texture, material, false);
        bindBaseTextures = false;
        break;
    case 9:
    case 18:
        SetPixelFloat4(pixel, 0x18, material->GetFloat(0xe0), material->GetFloat(0xe4),
                       BSShaderManager_bDoLODTexBlend ? real_3f800000 : 0.0f, material->GetFloat(0xe8));
        if ((GetFlags() & 0x3f00) == 0x1200) {
            if (MaterialTexture* texture = material->GetTexture(0xd0))
                BSLightingShader_MaterialSetupTexture(15, texture, material, false);
            BSGraphics_Renderer_SetTextureMode(&BSGraphics_gRenderer, 15, 3, 1);
        }
        break;
    }

    if (GetFlags() & 0x40) {
        *pixel->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(0x15), BSGraphics_Renderer_GetShaderConstantPointer_tmp_2) = material->GetFloat(0xb8);
        MaterialTexture* texture = material->GetTexture(0x68);
        TextureBinding* binding;
        TextureView* view;
        if (texture) {
            binding = texture->GetBinding();
            view = binding ? binding->view : 0;
        } else {
            binding = 0;
            view = 0;
        }
        GetTextureStage().BindTexture(15, binding, view);
        GetTextureStage().SetAddressMode(15, 0);
        TextureStage& stage = GetTextureStage();
        stage.SetAddressMode(15, 0);
        stage.SetFilterMode(15, 1);
    }

    if (BSShader_pCurrentPixelShader->GetParameterIndex(0x16) != UINT8_MAX) {
        uint8_t* lighting = BSShaderManager_St;
        const float ambient = RenderField<float>(lighting, 0x2f8);
        float* first = pixel->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(0x16), BSGraphics_Renderer_GetShaderConstantPointer_tmp_2);
        first[0] = ambient;
        first[1] = 0.0f;
        first[2] = 0.0f;
        first[3] = 0.0f;
        const float ambientScale = RenderField<float>(lighting, 0x2fc);
        float* second = pixel->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(0x17), BSGraphics_Renderer_GetShaderConstantPointer_tmp_2);
        second[0] = ambientScale;
        second[1] = 0.0f;
        second[2] = 0.0f;
        second[3] = 0.0f;
    }

    float* texCoords = vertex->GetParameter(BSShader_pCurrentVertexShader->GetParameterIndex(0x15), BSGraphics_Renderer_GetShaderConstantPointer_tmp);
    texCoords[0] = material->texCoordOffset[BSShaderManager_St_uiTextureTransformCurrentBuffer].x;
    texCoords[1] = material->texCoordOffset[BSShaderManager_St_uiTextureTransformCurrentBuffer].y;
    texCoords[2] = material->texCoordScale[BSShaderManager_St_uiTextureTransformCurrentBuffer].x;
    texCoords[3] = material->texCoordScale[BSShaderManager_St_uiTextureTransformCurrentBuffer].y;
    BSLightingShader_MaterialSetupConstantSpecular(pixel, material);

    float* specular = pixel->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(0x1b), BSGraphics_Renderer_GetShaderConstantPointer_tmp_2);
    specular[0] = material->GetFloat(0xac);
    specular[1] = material->GetFloat(0xb4);
    if (bindBaseTextures) {
        BSLightingShader_MaterialSetupTexture(0, material->GetTexture(0x48), material, false);
        BSLightingShader_MaterialSetupTexture(1, material->GetTexture(0x50), material, false);
        BSLightingShader_MaterialSetupTexture(2, material->GetTexture(0x60), material, false);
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
}   // namespace ns_BSLightingShader_SetupMaterial

// @f4 0x14289dd00
namespace ns_BSLightingShader_RestoreMaterial {
class BSShaderMaterial;

class BSLightingShader {
public:
    virtual void RestoreMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSLightingShader::RestoreMaterial(const BSShaderMaterial* material)
{
}
}   // namespace ns_BSLightingShader_RestoreMaterial

// @f4 0x1428a0040
namespace ns_BSLightingShader_GeometrySetupConstantProjectedUVData {
struct ID3D11Buffer;

class NiPoint4 {
public:
    float x, y, z, w;
};

class NiColorA {
public:
    float r, g, b, a;

    void Set(float red, float green, float blue, float alpha)
    {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }

    void SetLinear(const NiColorA& gamma)
    {
        const float red = powf(gamma.r, 2.2f);
        const float green = powf(gamma.g, 2.2f);
        const float blue = powf(gamma.b, 2.2f);
        Set(red, green, blue, gamma.a);
    }
};

extern "C" float BSGraphics_Renderer_GetShaderConstantPointer_tmp_2[16];

namespace BSGraphics {
struct PixelShader {
    unsigned char stateBeforeProjectedUV[0x62];
    enum Constant { ProjectedUVParams, ProjectedUVColor };
    unsigned char projectedUVOffsets[2];
};
}

extern "C" BSGraphics::PixelShader* BSShader_pCurrentPixelShader;

namespace BSGraphics {
class ConstantGroup {
public:
    float* GetPixelConstant(PixelShader::Constant index) const
    {
        const unsigned char offset = BSShader_pCurrentPixelShader->projectedUVOffsets[index];
        return offset != 0xff ? data + offset : BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
    }

private:
    ID3D11Buffer* buffer;
    float* data;
};
}

class BSMultiIndexTriShape {
    friend class BSLightingShader;

    unsigned char geometryState[0x1cc];
    NiPoint4 projectedUVParams;
    float projectedUVColorParameters[2];
};

class BSLightingShaderProperty {
    friend class BSLightingShader;

    unsigned char propertyState[0x70];
    NiPoint4 projectedUVParams;
    NiColorA projectedUVColor;
};

class BSLightingShader {
protected:
    static void GeometrySetupConstantProjectedUVData(BSGraphics::ConstantGroup* constants, BSMultiIndexTriShape* geometry,
                                                     BSLightingShaderProperty* property);
};

// src: PC_PDB_2019 0x1428a0040
void BSLightingShader::GeometrySetupConstantProjectedUVData(BSGraphics::ConstantGroup* constants,
                                                           BSMultiIndexTriShape* geometry,
                                                           BSLightingShaderProperty* property)
{
    using BSGraphics::PixelShader;
    float* params = constants->GetPixelConstant(PixelShader::ProjectedUVParams);
    const NiPoint4& point = geometry ? geometry->projectedUVParams : property->projectedUVParams;
    const float scale = 1.0f - point.w;
    params[0] = scale * point.x;
    params[2] = point.z;
    params[3] = scale * point.y + point.w;

    float* color = constants->GetPixelConstant(PixelShader::ProjectedUVColor);
    if (geometry) {
        color[0] = geometry->projectedUVColorParameters[1];
        color[1] = geometry->projectedUVColorParameters[0];
    } else {
        NiColorA converted;
        converted.SetLinear(property->projectedUVColor);
        color[0] = converted.r;
        color[1] = converted.g;
        color[2] = converted.b;
        color[3] = converted.a;
    }
}
}   // namespace ns_BSLightingShader_GeometrySetupConstantProjectedUVData

// @f4 0x1428a0430
namespace ns_BSLightingShader_MaterialSetupVertexConstant_BSGraphics_ConstantGroup_u_int_NiPoint3 {
// src: PC_PDB_2019 0x1428a0430

namespace BSGraphics {
class ConstantGroup {
public:
    void* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};
}

// Owner of the per-constant slot table; the byte array sits at offset 0x68.
struct ConstantSlotMap {
    unsigned char pad_00[0x68];
    unsigned char slots[256];
};

extern ConstantSlotMap* BSShader_pCurrentVertexShader;
// Fallback write target used when a constant has no slot.
extern NiPoint3 BSGraphics_Renderer_GetShaderConstantPointer_tmp;

class BSLightingShader {
public:
    static void MaterialSetupVertexConstant(BSGraphics::ConstantGroup* apGroup, unsigned int uiConstant, NiPoint3 const& xyz);
};

void BSLightingShader::MaterialSetupVertexConstant(BSGraphics::ConstantGroup* apGroup, unsigned int uiConstant, NiPoint3 const& xyz)
{
    float z = xyz.z;
    float y = xyz.y;
    float x = xyz.x;
    unsigned char slot = BSShader_pCurrentVertexShader->slots[uiConstant];
    float* dst;
    if (slot != 0xff) {
        dst = apGroup->pData + slot;
    } else {
        dst = &BSGraphics_Renderer_GetShaderConstantPointer_tmp.x;
    }
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
}
}   // namespace ns_BSLightingShader_MaterialSetupVertexConstant_BSGraphics_ConstantGroup_u_int_NiPoint3

// @f4 0x1428a0490
namespace ns_BSLightingShader_MaterialSetupVertexConstant_BSGraphics_ConstantGroup_u_int_NiColorA {
struct NiColorA {
    __forceinline NiColorA& operator=(const NiColorA& other) {
        r = other.r;
        g = other.g;
        b = other.b;
        a = other.a;
        return *this;
    }

    float r;
    float g;
    float b;
    float a;
};

struct SlotMap {
    uint8_t unk00[0x68];
    uint8_t slots[0x100];
};

extern SlotMap* BSShader_pCurrentVertexShader;
extern NiColorA BSGraphics_Renderer_GetShaderConstantPointer_tmp;

struct ColorTable {
    void BSLightingShader_MaterialSetupVertexConstant_BSGraphics_ConstantGroup_u_int_NiColorA(uint32_t slot, const NiColorA& color);

    uint64_t unk00;
    float* colors;
};

// Stores color in the table entry mapped to slot.
void ColorTable::BSLightingShader_MaterialSetupVertexConstant_BSGraphics_ConstantGroup_u_int_NiColorA(uint32_t slot, const NiColorA& color) {
    float a = color.a;
    float b = color.b;
    float g = color.g;
    float r = color.r;
    uint8_t index = BSShader_pCurrentVertexShader->slots[slot];
    NiColorA* target = index != 0xff ? reinterpret_cast<NiColorA*>(&colors[index]) : &BSGraphics_Renderer_GetShaderConstantPointer_tmp;
    target->r = r;
    target->g = g;
    target->b = b;
    target->a = a;
}
}   // namespace ns_BSLightingShader_MaterialSetupVertexConstant_BSGraphics_ConstantGroup_u_int_NiColorA

// @f4 0x1428a0500
namespace ns_BSLightingShader_MaterialSetupTexture {
struct Source {
    char pad00[0x3c];
    uint8_t slot;               // 0x3c
};

struct Holder {
    char pad00[0x38];
    Source* source;   // 0x38
};

struct Params {
    char pad00[0x70];
    uint32_t value;             // 0x70
};

struct RenderState {
    char pad00[0x14];
    uint32_t dirtyA;            // 0x14
    uint32_t dirtyB;            // 0x18
    char pad1c[0x360 - 0x1c];
    uint32_t values[32];        // 0x360
    void* pointers[16];         // 0x3e0
    uint32_t slots[16];         // 0x460
};

struct Context {
    char pad[0x1b70];
    RenderState state;
};

extern __declspec(thread) Context* BSGraphics_pCurContext;
extern Context* BSGraphics_pDefaultContext;

void BSLightingShader_MaterialSetupTexture(uint32_t index, Holder* holder, Params* params, bool flag)
{
    uint32_t value = flag ? 0 : params->value;
    Source* source = holder ? holder->source : 0;
    void* pointer = source ? *(void**)source : 0;
    {
        RenderState& s = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
        if (s.pointers[index] != pointer)
        {
            s.pointers[index] = pointer;
            s.dirtyA |= 1 << index;
            if (source && s.slots[index] != source->slot)
            {
                s.slots[index] = source->slot;
                s.dirtyB |= 1 << index;
            }
        }
    }
    {
        RenderState& s = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
        if (s.values[index] != value)
        {
            s.values[index] = value;
            s.dirtyB |= 1 << index;
        }
    }
}
}   // namespace ns_BSLightingShader_MaterialSetupTexture

// @f4 0x1428a05f0
namespace ns_BSLightingShader_MaterialSetupTextureFilterAniso {
struct RenderState {
    char pad00[0x18];
    uint32_t dirty;             // 0x18
    char pad1c[0x3a0 - 0x1c];
    uint32_t values[32];        // 0x3a0
};

struct Context {
    char pad[0x1b70];
    RenderState state;
};

extern __declspec(thread) Context* BSGraphics_pCurContext;
extern Context* BSGraphics_pDefaultContext;

void BSLightingShader_MaterialSetupTextureFilterAniso(uint32_t index)
{
    RenderState& s = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
    if (s.values[index] != 3) {
        s.values[index] = 3;
        s.dirty |= 1 << index;
    }
}
}   // namespace ns_BSLightingShader_MaterialSetupTextureFilterAniso

// @f4 0x1428a0650
namespace ns_BSLightingShader_MaterialSetupMultiTextureLandscapeTextures {
// src: PC_PDB_2019 0x1428a0650 (function name)
// src: PDB 1.10.155 (class, member, parameter, enumerator and helper names, layouts; the bodies of the renderer's
//      inline helpers as brief 021's verified BSDFPrePassShader::SetupMaterial has them)

// Private stand-ins until include/ has the types.

struct ID3D11ShaderResourceView;

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace BSGraphics
{
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T = 0,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T = 1,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T = 2,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T = 3
    };

    enum TextureFilterMode
    {
        TEXTURE_FILTER_MODE_NEAREST = 0
    };

    class Texture
    {
    public:
        ID3D11ShaderResourceView* pSRView;  // 00
        uint8_t unknown008[0x34];
        unsigned char uiMinLOD;             // 3C
    };

    struct RendererShadowState
    {
        void SetTextureDirty(int aiIndex) { uiPSTextureDirty |= 1 << aiIndex; }
        void SetTextureStateDirty(int aiIndex) { uiPSTextureStateDirty |= 1 << aiIndex; }

        uint8_t unknown000[0x14];
        int uiPSTextureDirty;                          // 014
        int uiPSTextureStateDirty;                     // 018
        uint8_t unknown01C[0x344];
        TextureAddressMode ePSTextureAddressMode[16];  // 360
        TextureFilterMode ePSTextureFilterMode[16];    // 3A0
        ID3D11ShaderResourceView* pPSTexture[16];      // 3E0
        unsigned int uiPSTextureMinLodMode[16];        // 460
    };

    class Context
    {
    public:
        uint8_t unknown0000[0x1B70];
        RendererShadowState ShadowState;  // 1B70
    };
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;  // BSGraphics::pCurContext (src: PDB 1.10.155)
extern BSGraphics::Context* BSGraphics_pDefaultContext;                     // BSGraphics::pDefaultContext (src: PDB 1.10.155)

namespace BSGraphics
{
    // The renderer state of this thread's context, else of the default context.
    inline RendererShadowState& GetRendererShadowState()
    {
        Context* pcontext = BSGraphics_pCurContext;
        return pcontext ? pcontext->ShadowState : BSGraphics_pDefaultContext->ShadowState;
    }

    class Renderer
    {
    public:
        void SetTexture(unsigned int auiStage, Texture* apTexture)
        {
            ID3D11ShaderResourceView* pview = apTexture ? apTexture->pSRView : 0;
            RendererShadowState& state = GetRendererShadowState();
            if (state.pPSTexture[auiStage] != pview) {
                state.pPSTexture[auiStage] = pview;
                state.SetTextureDirty(auiStage);
                if (apTexture && state.uiPSTextureMinLodMode[auiStage] != apTexture->uiMinLOD) {
                    state.uiPSTextureMinLodMode[auiStage] = apTexture->uiMinLOD;
                    state.SetTextureStateDirty(auiStage);
                }
            }
        }

        void SetTextureAddressMode(unsigned int auiStage, TextureAddressMode aeAddrMode)
        {
            RendererShadowState& state = GetRendererShadowState();
            if (state.ePSTextureAddressMode[auiStage] != aeAddrMode) {
                state.ePSTextureAddressMode[auiStage] = aeAddrMode;
                state.SetTextureStateDirty(auiStage);
            }
        }

        void SetTexture(unsigned int auiStage, Texture* apTexture, TextureAddressMode aeMode)
        {
            SetTexture(auiStage, apTexture);
            SetTextureAddressMode(auiStage, aeMode);
        }
    };
}

extern BSGraphics::Renderer BSGraphics_gRenderer;  // BSGraphics::gRenderer (src: PDB 1.10.155)

class NiTexture
{
public:
    BSGraphics::Texture* QRendererTexture() const { return pRendererTexture; }

    uint8_t unknown000[0x38];
    BSGraphics::Texture* pRendererTexture;  // 38
};

class BSLightingShaderMaterialBase
{
public:
    NiTexture* QDiffuseTexture() const { return spDiffuseTexture; }
    NiTexture* QNormalTexture() const { return spNormalTexture; }

    uint8_t unknown000[0x48];
    NiPointer<NiTexture> spDiffuseTexture;  // 48
    NiPointer<NiTexture> spNormalTexture;   // 50
    uint8_t unknown058[0x68];
};

class BSLightingShaderMaterialLandscape : public BSLightingShaderMaterialBase
{
public:
    NiTexture* QLandscapeDiffuseTexture(unsigned int auiIndex) const { return spLandscapeDiffuseTexture[auiIndex]; }
    NiTexture* QLandscapeNormalTexture(unsigned int auiIndex) const { return spLandscapeNormalTexture[auiIndex]; }
    NiTexture* QLandscapeLODBlendTexture() const { return spLandscapeLODBlendTexture; }

    uint8_t unknown0C0[0x4C];
    unsigned int uiNumLandscapeTextures;                // 10C
    NiPointer<NiTexture> spLandscapeDiffuseTexture[3];  // 110
    NiPointer<NiTexture> spLandscapeNormalTexture[3];   // 128
    uint8_t unknown140[0x18];
    NiPointer<NiTexture> spLandscapeLODBlendTexture;    // 158
};

class BSShader
{
public:
    static BSGraphics::Texture* QBSGraphicsTexture(NiTexture* apTexture)
    {
        return apTexture ? apTexture->QRendererTexture() : 0;
    }
};

class BSLightingShader : public BSShader
{
protected:
    static void MaterialSetupMultiTextureLandscapeTextures(const BSLightingShaderMaterialLandscape* apShaderMat);
};

// Binds a landscape material's textures: the base diffuse and normal textures, the diffuse and normal texture of
// each blended layer (wrapping), and the LOD blend texture when there is one (clamped).
void BSLightingShader::MaterialSetupMultiTextureLandscapeTextures(const BSLightingShaderMaterialLandscape* apShaderMat)
{
    BSGraphics_gRenderer.SetTexture(0, QBSGraphicsTexture(apShaderMat->QDiffuseTexture()));
    BSGraphics_gRenderer.SetTexture(7, QBSGraphicsTexture(apShaderMat->QNormalTexture()));
    for (unsigned int layer = 0; layer < apShaderMat->uiNumLandscapeTextures; ++layer) {
        BSGraphics_gRenderer.SetTexture(layer + 1, QBSGraphicsTexture(apShaderMat->QLandscapeDiffuseTexture(layer)),
                                 BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
        BSGraphics_gRenderer.SetTexture(layer + 8, QBSGraphicsTexture(apShaderMat->QLandscapeNormalTexture(layer)),
                                 BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
    }
    if (apShaderMat->QLandscapeLODBlendTexture())
        BSGraphics_gRenderer.SetTexture(13, QBSGraphicsTexture(apShaderMat->QLandscapeLODBlendTexture()),
                                 BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
}
}   // namespace ns_BSLightingShader_MaterialSetupMultiTextureLandscapeTextures

// @f4 0x1428a09e0
namespace ns_BSLightingShader_GetBonesVertexConstant {
class BSLightingShader;

unsigned int BSLightingShader_GetBonesVertexConstant(const BSLightingShader*)
{
    return 2u;
}
}   // namespace ns_BSLightingShader_GetBonesVertexConstant

// @f4 0x1428a0ba0
namespace ns_lambda_0b08dc26_operator_call {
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
bool lambda_0b08dc26_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_TES_2((char*)BSTSingletonSDMBase_pinstanceS_23 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_0b08dc26_operator_call

// @f4 0x1428a0c30
namespace ns_lambda_1c0507eb_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_1c0507eb_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_1c0507eb_operator_call

// @f4 0x1428a0c50
namespace ns_lambda_1c0507eb_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_1c0507eb_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, apArg);
	return true;
}
}   // namespace ns_lambda_1c0507eb_helper_func_cdecl

// @f4 0x1428a0c80
namespace ns_BSLightingShader_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// BSLightingShader (src: RTTI)
struct BSLightingShader {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtableBSReloadShaderI;
    char unknown18[0x110];
    char member128[8];
};

// src: RTTI vtable ??_7BSLightingShader@@6B@
extern const void* const BSLightingShader_vftable[];
// src: RTTI vtable ??_7BSLightingShader@@6BBSReloadShaderI@@@
extern const void* const BSLightingShader_vftable_2[];
extern void* BSLightingShader_pInstance;
void BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(void* object);
void BSShader_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSLightingShader vtable)
BSLightingShader* BSLightingShader_ScalarDeletingDestructor(BSLightingShader* object, uint32_t flags)
{
    object->vtable = BSLightingShader_vftable;
    object->vtableBSReloadShaderI = BSLightingShader_vftable_2;
    BSLightingShader_pInstance = 0;
    BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(object->member128);
    BSShader_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSLightingShader_scalar_deleting_dtor
