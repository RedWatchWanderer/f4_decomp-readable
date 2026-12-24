// Functions of bsshader/shaders/BSUtilityShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1428ba060
namespace ns_BSUtilityShader_ctor {
uint64_t BSShader_ctor(uint64_t, uint64_t);

extern unsigned char string_1319[];
extern unsigned char BSUtilityShader_vftable[];
extern unsigned char BSUtilityShader_vftable_2[];
extern uint64_t BSUtilityShader_pInstance;

uint64_t BSUtilityShader_ctor(uint64_t arg1)
{
    BSShader_ctor(arg1, reinterpret_cast<uintptr_t>(string_1319));
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 1;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(BSUtilityShader_vftable);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(BSUtilityShader_vftable_2);
    BSUtilityShader_pInstance = arg1;
    return arg1;
}
}   // namespace ns_BSUtilityShader_ctor

// @f4 0x1428ba0e0
namespace ns_BSUtilityShader_RestoreTechnique {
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
    uint32_t& StateB0() { return RenderField<uint32_t>(this, 0xb0); }
    uint32_t& StateAc() { return RenderField<uint32_t>(this, 0xac); }
    uint32_t& StateB4() { return RenderField<uint32_t>(this, 0xb4); }
    uint32_t& ModeC0() { return RenderField<uint32_t>(this, 0xc0); }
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

struct BSUtilityShader {
    void RestoreTechnique(uint32_t technique);
};

void BSShader_EndTechnique(BSUtilityShader* shader);

void BSUtilityShader::RestoreTechnique(uint32_t technique)
{
    {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.StateAc() != 0 || state.StateB4() != 0xff) {
            state.Dirty() |= 4;
            state.StateAc() = 0;
            state.StateB4() = 0xff;
        }
    }
    StateOf(BSGraphics_pCurContext).SetDepthMode(1);
    if ((technique & 0x2000) || (technique & 0x4000)) {
        {
            RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
            if (state.ModeC0() != 0) {
                state.Dirty() |= 8;
                state.ModeC0() = 0;
            }
        }
        StateOf(BSGraphics_pCurContext).SetDepthMode(1);
    }
    {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.AlphaToCoverage() != 1) {
            state.Dirty() |= 0x20;
            state.AlphaToCoverage() = 1;
        }
    }
    BSShader_EndTechnique(this);
}
}   // namespace ns_BSUtilityShader_RestoreTechnique

// @f4 0x1428ba800
namespace ns_BSUtilityShader_SetupMaterial {
// BSUtilityShader, virtual function slot 4: maps the shader constant buffers, sets the
// textures and texture coordinate constants of one material, then binds the buffers.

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

// The material drawn by the utility shader.
struct UtilityMaterial {
    const void* methods;              // 00
    uint32_t refCount;                // 08
    Float2 texCoordOffset[2];         // 0c
    Float2 texCoordScale[2];          // 1c

    int32_t GetFeature()
    {
        typedef int32_t (*Method)(UtilityMaterial*);
        return static_cast<const Method*>(methods)[6](this);
    }
    MaterialTexture*& GetTexture(size_t offset) { return RenderField<MaterialTexture*>(this, offset); }
    uint32_t GetAddressMode() { return RenderField<uint32_t>(this, 0x70); }
    float GetAlpha() { return RenderField<float>(this, 0x84); }
    float GetFeatureAlpha() { return RenderField<float>(this, 0xb0); }
    uint8_t GetFeatureAddressMode() { return RenderField<uint8_t>(this, 0xb4); }
};

struct BSUtilityShader {
    uint32_t GetFlags() { return RenderField<uint32_t>(this, 0x118); }
    void SetupMaterial(UtilityMaterial* material);
};

struct Renderer;
extern Renderer BSGraphics_gRenderer;
extern ShaderBufferLayout* BSShader_pCurrentVertexShader;
extern ShaderBufferLayout* BSShader_pCurrentPixelShader;
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp[4];
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp_2[4];
extern uint32_t BSShaderManager_St_uiTextureTransformCurrentBuffer;

void BSGraphics_CheckCurrentThread();
ShaderBufferSlot* BSGraphics_Context_GetConstantBuffer_BSGraphics_VertexShader_BSGraphics_ConstantGroupLevel(RenderContext* context, ShaderBufferLayout* layout, int32_t bank);
ShaderBufferSlot* BSGraphics_Context_GetConstantBuffer_BSGraphics_PixelShader_BSGraphics_ConstantGroupLevel(RenderContext* context, ShaderBufferLayout* layout, int32_t bank);
void BSGraphics_Renderer_SetTexture_u_int_BSGraphics_Texture(Renderer* renderer, uint32_t slot, TextureBinding* binding);
void BSGraphics_Renderer_SetTextureMode(Renderer* renderer, uint32_t slot, uint32_t addressMode, uint32_t filterMode);

static inline TextureBinding* BindingOf(MaterialTexture* texture)
{
    return texture ? texture->GetBinding() : 0;
}

static inline void MapSlot(ShaderBufferSlot* slot)
{
    if (slot->buffer) {
        MappedBuffer mapped;
        BSGraphics_pContext->Map(slot->buffer, 0, 4, 0, &mapped);
        slot->constants = static_cast<float*>(mapped.data);
    }
}

void BSUtilityShader::SetupMaterial(UtilityMaterial* material)
{
    ShaderBufferLayout* vertexLayout = BSShader_pCurrentVertexShader;
    BSGraphics_CheckCurrentThread();
    ShaderBufferSlot* vertex = BSGraphics_Context_GetConstantBuffer_BSGraphics_VertexShader_BSGraphics_ConstantGroupLevel(BSGraphics_pCurContext, vertexLayout, 1);
    MapSlot(vertex);
    ShaderBufferLayout* pixelLayout = BSShader_pCurrentPixelShader;
    BSGraphics_CheckCurrentThread();
    ShaderBufferSlot* pixel = BSGraphics_Context_GetConstantBuffer_BSGraphics_PixelShader_BSGraphics_ConstantGroupLevel(BSGraphics_pCurContext, pixelLayout, 1);
    MapSlot(pixel);

    uint32_t flags = GetFlags();
    if ((flags & 2) && (flags & 0x2040280)) {
        float* texCoords = vertex->GetParameter(BSShader_pCurrentVertexShader->GetParameterIndex(0x11), BSGraphics_Renderer_GetShaderConstantPointer_tmp);
        texCoords[0] = material->texCoordOffset[BSShaderManager_St_uiTextureTransformCurrentBuffer].x;
        texCoords[1] = material->texCoordOffset[BSShaderManager_St_uiTextureTransformCurrentBuffer].y;
        texCoords[2] = material->texCoordScale[BSShaderManager_St_uiTextureTransformCurrentBuffer].x;
        texCoords[3] = material->texCoordScale[BSShaderManager_St_uiTextureTransformCurrentBuffer].y;
        if (GetFlags() & 0x2040080) {
            BSGraphics_Renderer_SetTexture_u_int_BSGraphics_Texture(&BSGraphics_gRenderer, 0, BindingOf(material->GetTexture(0x48)));
            BSGraphics_Renderer_SetTextureMode(&BSGraphics_gRenderer, 0, material->GetAddressMode(), 3);
        }
        if (GetFlags() & 0x200) {
            float* alpha = pixel->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(1), BSGraphics_Renderer_GetShaderConstantPointer_tmp_2);
            if (material->GetFeature() == 1) {
                BSGraphics_Renderer_SetTexture_u_int_BSGraphics_Texture(&BSGraphics_gRenderer, 1, BindingOf(material->GetTexture(0x58)));
                BSGraphics_Renderer_SetTextureMode(&BSGraphics_gRenderer, 1, material->GetFeatureAddressMode(), 3);
                *alpha = material->GetFeatureAlpha();
            } else {
                BSGraphics_Renderer_SetTexture_u_int_BSGraphics_Texture(&BSGraphics_gRenderer, 1, BindingOf(material->GetTexture(0x48)));
                BSGraphics_Renderer_SetTextureMode(&BSGraphics_gRenderer, 1, material->GetAddressMode(), 3);
                *alpha = material->GetAlpha();
            }
        }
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
}   // namespace ns_BSUtilityShader_SetupMaterial

// @f4 0x1428bab40
namespace ns_BSUtilityShader_RestoreMaterial {
class BSShaderMaterial;

class BSUtilityShader {
public:
    virtual void RestoreMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSUtilityShader::RestoreMaterial(const BSShaderMaterial* material)
{
}
}   // namespace ns_BSUtilityShader_RestoreMaterial

// @f4 0x142b4f940
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSUtilityShader {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSUtilityShader;

void init_BSResource_StreamerTraits_MaxKeyValue_BSUtilityShader()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSUtilityShader);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSUtilityShader

// @f4 0x142c0b720
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSUtilityShader {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSUtilityShader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSUtilityShader
