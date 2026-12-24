// Functions of bsshader/shaders/BSImagespaceShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <d3d11.h>
#include <type_traits>
#include "NiRefObject.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x1428c8290
namespace ns_BSImagespaceShader_dtor {
extern uint8_t BSImagespaceShader_vftable_NiRefObject[];
extern uint8_t BSImagespaceShader_vftable_BSReloadShaderI[];
extern uint8_t BSImagespaceShader_vftable[];
extern void BSTArrayBase_dtor(uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void BSTArrayHeapAllocator_dtor(uint64_t);
extern void BSShader_dtor(uint64_t);
extern void BSShader_DeleteShaders(void);
extern void ImageSpaceEffect_dtor(uint64_t);

void BSImagespaceShader_dtor(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(BSImagespaceShader_vftable_NiRefObject);
  argument1[2] = reinterpret_cast<uint64_t>(BSImagespaceShader_vftable_BSReloadShaderI);
  argument1[0x23] = reinterpret_cast<uint64_t>(BSImagespaceShader_vftable);
  BSShader_DeleteShaders();
  if (argument1[0x45] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1 + 0x45));
    *(uint32_t *)(argument1 + 0x47) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 0x47));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1 + 0x45));
  if (argument1[0x42] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1 + 0x42));
    *(uint32_t *)(argument1 + 0x44) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 0x44));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1 + 0x42));
  if (argument1[0x3f] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1 + 0x3f));
    *(uint32_t *)(argument1 + 0x41) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 0x41));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1 + 0x3f));
  if (argument1[0x3c] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1 + 0x3c));
    *(uint32_t *)(argument1 + 0x3e) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 0x3e));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1 + 0x3c));
  ImageSpaceEffect_dtor((uint64_t)(argument1 + 0x23));
  BSShader_dtor((uint64_t)(argument1));
  return;
}
}   // namespace ns_BSImagespaceShader_dtor

// @f4 0x1428c83d0
namespace ns_BSImagespaceShader_SetupTechnique {
// Sets up an image-space shader's technique: when the technique begins, the renderer state takes the image-space
// alpha-blend write mode (marking it dirty, bit 0x10, when it changes) and depth testing is switched off (dirty bit 4
// when it was on).
// Paired with the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0); Fallout 4's body differs and is
// written from the game's code.


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (namespace, type, member and enumerator names)
namespace BSGraphics
{
    enum AlphaBlendWriteMode
    {
        ALPHA_BLEND_WRITE_MODE_DISABLED = 0,
        ALPHA_BLEND_WRITE_MODE_RGB = 1,
        ALPHA_BLEND_WRITE_MODE_RGBA = 2
    };

    enum DepthStencilDepthMode
    {
        DEPTH_STENCIL_DEPTH_MODE_DISABLED = 0,
        DEPTH_STENCIL_DEPTH_MODE_TEST = 1,
        DEPTH_STENCIL_DEPTH_MODE_WRITE = 2,
        DEPTH_STENCIL_DEPTH_MODE_TEST_WRITE = 3
    };

    struct RendererShadowState
    {
        int uiDirty;                                    // 000
        uint8_t unknown004[0xA4];
        DepthStencilDepthMode eDepthStencilDepthMode;   // 0A8
        uint8_t unknown0AC[0x24];
        AlphaBlendWriteMode eAlphaBlendWriteMode;       // 0D0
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
extern BSGraphics::AlphaBlendWriteMode BSImagespaceShader_kAlphaBlendWriteMode;          // BSImagespaceShader::kAlphaBlendWriteMode (src: PDB 1.10.155)

namespace BSGraphics
{
    // The renderer state of this thread's context, else of the default context.
    // src: PDB 1.10.155 (function name)
    inline RendererShadowState& GetRendererShadowState()
    {
        Context* context = BSGraphics_pCurContext;
        return context ? context->ShadowState : BSGraphics_pDefaultContext->ShadowState;
    }
}

// src: RTTI (BSShader)
class BSShader
{
public:
    // BSShader::BeginTechnique (src: PDB 1.10.155)
    bool BeginTechnique(uint32_t vertexShader, uint32_t hullShader, uint32_t domainShader, uint32_t pixelShader);
};

// src: RTTI (BSImagespaceShader)
class BSImagespaceShader : public BSShader
{
public:
    bool SetupTechnique(uint32_t);
};

// src: PDB 1.10.155 (function name)
bool BSImagespaceShader::SetupTechnique(uint32_t)
{
    bool ready = BeginTechnique(0, 0, 0, 0);
    if (ready) {
        BSGraphics::RendererShadowState& blendState = BSGraphics::GetRendererShadowState();
        BSGraphics::AlphaBlendWriteMode writeMode = BSImagespaceShader_kAlphaBlendWriteMode;
        if (blendState.eAlphaBlendWriteMode != writeMode) {
            blendState.uiDirty |= 0x10;
            blendState.eAlphaBlendWriteMode = writeMode;
        }
        BSGraphics::RendererShadowState& depthState = BSGraphics::GetRendererShadowState();
        if (depthState.eDepthStencilDepthMode != BSGraphics::DEPTH_STENCIL_DEPTH_MODE_DISABLED) {
            depthState.uiDirty |= 4;
            depthState.eDepthStencilDepthMode = BSGraphics::DEPTH_STENCIL_DEPTH_MODE_DISABLED;
        }
    }
    return ready;
}
}   // namespace ns_BSImagespaceShader_SetupTechnique

// @f4 0x1428c8490
namespace ns_BSImagespaceShader_RestoreTechnique {
struct DebugShaderState {
    uint32_t dirtyFlags;
    char unknown0[0xa4];
    uint32_t renderMode;
    char unknown1[0x24];
    uint32_t samplerMode;

    void SetSamplerMode(uint32_t mode)
    {
        if (samplerMode != mode) {
            dirtyFlags |= 0x10;
            samplerMode = mode;
        }
    }

    void SetRenderMode(uint32_t mode)
    {
        if (renderMode != mode) {
            dirtyFlags |= 4;
            renderMode = mode;
        }
    }
};

struct DebugShaderContext {
    char unknown[0x1b70];
    DebugShaderState state;
};

extern __declspec(thread) DebugShaderContext* BSGraphics_pCurContext;
extern DebugShaderContext* BSGraphics_pDefaultContext;

struct BSImagespaceShaderVatsTargetDebug {
    void BSImagespaceShader_RestoreTechnique();
};

void BSShader_EndTechnique(BSImagespaceShaderVatsTargetDebug* shader);

void BSImagespaceShaderVatsTargetDebug::BSImagespaceShader_RestoreTechnique()
{
    DebugShaderContext* context = BSGraphics_pCurContext;
    DebugShaderState& samplerState = context ? context->state : BSGraphics_pDefaultContext->state;
    samplerState.SetSamplerMode(1);

    context = BSGraphics_pCurContext;
    DebugShaderState& renderState = context ? context->state : BSGraphics_pDefaultContext->state;
    renderState.SetRenderMode(3);

    BSShader_EndTechnique(this);
}
}   // namespace ns_BSImagespaceShader_RestoreTechnique

// @f4 0x1428c8520
namespace ns_BSImagespaceShader_SetupGeometry {
struct GpuBuffer;
struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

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

struct ImageResource;
struct ShaderResource;

struct BSImagespaceShader {
    void SetupGeometry(uint32_t technique);
};

struct RenderTargetInfo {
    uint32_t width;
    uint32_t height;
    uint8_t rest[24];
};

struct RendererState {
    RenderTargetInfo targets[1];
};

struct Float4 {
    float x;
    float y;
    float z;
    float w;
};

struct ShaderConstantStore {
    Float4* GetVertexConstants()
    {
        return RenderField<Float4*>(this, 0x30);
    }

    Float4* GetPixelConstants()
    {
        return RenderField<Float4*>(this, 0x40);
    }
};

struct ShaderBufferLayout {
    uint8_t GetParameterIndex(uint32_t parameter) const
    {
        const size_t parameterOffset = 0x58;
        return *(reinterpret_cast<const uint8_t*>(this) + parameterOffset + parameter);
    }

    uint8_t GetVertexParameterIndex(uint32_t parameter) const
    {
        const size_t parameterOffset = 0x68;
        return *(reinterpret_cast<const uint8_t*>(this) + parameterOffset + parameter);
    }
};

struct ShaderBufferSlot {
    GpuBuffer* buffer;
    float* constants;
};

struct MappedResource {
    void* data;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

struct GraphicsDevice {
    const void* methods;

    void Map(GpuBuffer* buffer, MappedResource& mapped)
    {
        typedef int32_t (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t, uint32_t, uint32_t, MappedResource*);
        const uint32_t writeDiscard = 4;
        static_cast<const Method*>(methods)[14](this, buffer, 0, writeDiscard, 0, &mapped);
    }

    void Unmap(GpuBuffer* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t);
        static_cast<const Method*>(methods)[15](this, buffer, 0);
    }

    void BindPixelConstantBuffer(uint32_t slot, GpuBuffer* const* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, uint32_t, uint32_t, GpuBuffer* const*);
        static_cast<const Method*>(methods)[16](this, slot, 1, buffer);
    }

    void BindVertexConstantBuffer(uint32_t slot, GpuBuffer* const* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, uint32_t, uint32_t, GpuBuffer* const*);
        static_cast<const Method*>(methods)[7](this, slot, 1, buffer);
    }
};

extern __declspec(thread) GraphicsDevice* BSGraphics_pContext;
extern ShaderBufferLayout* BSShader_pCurrentPixelShader;
extern ShaderBufferLayout* BSShader_pCurrentVertexShader;
extern ShaderConstantStore* pCurrentParam;
extern RendererState BSGraphics_gRenderTargetManager;
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio;
extern float BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
int32_t ImageSpaceTexture_GetRenderTarget(ImageResource* image);
void ImageSpaceTexture_SetToDevice(ImageResource* image, uint32_t slot);
void ImageSpaceTexture_SetVSTextureToDevice(ShaderResource* resource, uint32_t slot);
void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(RendererState* state);
void BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions(RendererState* state);
ShaderBufferSlot* BSGraphics_Context_GetConstantBuffer_VertexShader(RenderContext* context, const ShaderBufferLayout* layout, int32_t bank);

ShaderBufferSlot* BSGraphics_Context_GetConstantBuffer_PixelShader(RenderContext* context, const ShaderBufferLayout* layout, int32_t bank);
void BSGraphics_CheckCurrentThread();

static inline void MapBuffer(ShaderBufferSlot* slot)
{
    if (slot->buffer) {
        MappedResource mapped;
        BSGraphics_pContext->Map(slot->buffer, mapped);
        slot->constants = static_cast<float*>(mapped.data);
    }
}

static inline void StoreConstant(const Float4& value, float* target)
{
    target[0] = value.x;
    target[1] = value.y;
    target[2] = value.z;
    target[3] = value.w;
}

void BSImagespaceShader::SetupGeometry(uint32_t)
{
    ImageResource** images = RenderField<ImageResource**>(this, 0x160);
    RendererState* renderer = &BSGraphics_gRenderTargetManager;
    int32_t targetIndex = ImageSpaceTexture_GetRenderTarget(images[0]);
    float width = static_cast<float>(static_cast<uint32_t>(static_cast<float>(renderer->targets[targetIndex].width) * BSGraphics_gRenderTargetManager_fDynamicWidthRatio));
    if (!(width > 1.0f))
        width = 1.0f;
    float halfTexelX = 0.5f / width;
    float height = static_cast<float>(static_cast<uint32_t>(static_cast<float>(renderer->targets[targetIndex].height) * BSGraphics_gRenderTargetManager_fDynamicHeightRatio));
    if (!(height > 1.0f))
        height = 1.0f;
    float halfTexelY = 0.5f / height;

    ShaderBufferLayout* vertexLayout = BSShader_pCurrentVertexShader;
    BSGraphics_CheckCurrentThread();
    ShaderBufferSlot* vertexSlot = BSGraphics_Context_GetConstantBuffer_VertexShader(BSGraphics_pCurContext, vertexLayout, 2);
    MapBuffer(vertexSlot);
    ShaderBufferLayout* pixelLayout = BSShader_pCurrentPixelShader;
    BSGraphics_CheckCurrentThread();
    ShaderBufferSlot* pixelSlot = BSGraphics_Context_GetConstantBuffer_PixelShader(BSGraphics_pCurContext, pixelLayout, 2);
    MapBuffer(pixelSlot);

    uint8_t index = BSShader_pCurrentVertexShader->GetVertexParameterIndex(0);
    if (index != UINT8_MAX) {
        float* offset = vertexSlot->constants + index;
        offset[0] = 0.0f;
        offset[1] = 0.0f;
        offset[2] = halfTexelX;
        offset[3] = halfTexelY;
    }
    for (uint32_t i = 1; i < RenderField<uint32_t>(this, 0x1f0); ++i) {
        uint8_t vertexIndex = BSShader_pCurrentVertexShader->GetVertexParameterIndex(i);
        if (vertexIndex != UINT8_MAX)
            StoreConstant(pCurrentParam->GetVertexConstants()[static_cast<int32_t>(i) - 1], vertexSlot->constants + vertexIndex);
    }
    for (int32_t i = 0; static_cast<uint32_t>(i) < RenderField<uint32_t>(this, 0x208); ++i) {
        uint8_t pixelIndex = BSShader_pCurrentPixelShader->GetParameterIndex(i);
        if (pixelIndex != UINT8_MAX)
            StoreConstant(pCurrentParam->GetPixelConstants()[i], pixelSlot->constants + pixelIndex);
    }

    BSGraphics_CheckCurrentThread();
    if (vertexSlot->buffer)
        BSGraphics_pContext->Unmap(vertexSlot->buffer);
    if (pixelSlot->buffer)
        BSGraphics_pContext->Unmap(pixelSlot->buffer);

    BSGraphics_CheckCurrentThread();
    const uint32_t constantBufferSlot = 2;
    TextureStage& stage = GetTextureStage();
    GpuBuffer*& vertexBinding = stage.GetVertexConstantBuffer(constantBufferSlot);
    if (vertexSlot->buffer != vertexBinding) {
        BSGraphics_pContext->BindVertexConstantBuffer(constantBufferSlot, &vertexSlot->buffer);
        vertexBinding = vertexSlot->buffer;
    }
    GpuBuffer*& pixelBinding = stage.GetPixelConstantBuffer(constantBufferSlot);
    if (pixelSlot->buffer != pixelBinding) {
        BSGraphics_pContext->BindPixelConstantBuffer(constantBufferSlot, &pixelSlot->buffer);
        pixelBinding = pixelSlot->buffer;
    }

    for (uint32_t i = 0; i < RenderField<uint32_t>(this, 0x220); ++i) {
        ImageResource* image = RenderField<ImageResource**>(this, 0x160)[RenderField<uint32_t>(this, 0x1bc) + i];
        if (image)
            ImageSpaceTexture_SetToDevice(image, i);
    }
    if (RenderField<bool>(this, 0x1c0))
        BSGraphics_RenderTargetManager_SetCurrentViewportDefault(renderer);
    else
        BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions(renderer);
    for (uint32_t i = 0; i < RenderField<uint32_t>(this, 0x238); ++i) {
        ShaderResource* resource = RenderField<ShaderResource**>(this, 0x178)[i];
        if (resource)
            ImageSpaceTexture_SetVSTextureToDevice(resource, i);
    }
}
}   // namespace ns_BSImagespaceShader_SetupGeometry

// @f4 0x1428c8920
namespace ns_BSImagespaceShader_RestoreGeometry {
struct Object {
    char pad00[0x160];
    void** passes;       // 160
    char pad168[0xb8];
    uint32_t count;      // 220
};
void ImageSpaceTexture_ClearFromDevice(void* pass, uint32_t index);

// Runs ImageSpaceTexture_ClearFromDevice on each pass (they start at index 1) that exists.
void BSImagespaceShader_RestoreGeometry(Object* object)
{
    for (uint32_t i = 0; i < object->count; ++i) {
        void* pass = object->passes[i + 1];
        if (pass) {
            ImageSpaceTexture_ClearFromDevice(pass, i);
        }
    }
}
}   // namespace ns_BSImagespaceShader_RestoreGeometry

// @f4 0x1428c8980
namespace ns_BSImagespaceShader_SetupComputeShaderResources {
class ImageSpaceTexture
{
public:
    void SetCSTextureToDevice(unsigned int slot);  // src: PC_PDB_2019 0x1428cdbd0
};

namespace BSGraphics
{
    // src: reasoned names for the compute shader's constant buffer and mapped data.
    class ConstantGroup
    {
    public:
        ID3D11Buffer* buffer;
        float* data;
    };

    class ComputeShader
    {
    public:
        std::aligned_storage<0x68, 8>::type shaderState;
        uint8_t constantOffsets[32];  // src: reasoned name for the constant register lookup.
    };

    enum ConstantGroupLevel
    {
        kGeometry = 2  // src: reasoned name for the per-dispatch constant group.
    };

    class Renderer
    {
    public:
        // src: PC_PDB_2019 0x1428c9120
        ConstantGroup* GetShaderConstantGroup(ComputeShader* shader, ConstantGroupLevel level);
    };

    void CheckCurrentThread();  // src: PC_PDB_2019 0x141d1ebb0
}

struct ImageSpaceConstant
{
    float values[4];  // src: reasoned name for the four components of a shader constant.
};

class ImageSpaceShaderParam
{
public:
    std::aligned_storage<0x40, 8>::type parameterState;
    ImageSpaceConstant* pixelConstants;  // src: reasoned name from the shader parameter setters.
};

extern BSGraphics::ComputeShader* BSShader_pCurrentComputeShader;
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern ImageSpaceShaderParam* pCurrentParam;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

// src: PC_PDB_2019 base and member layouts of BSImagespaceShader.
class BSShader
{
protected:
    bool BeginTechniqueCS(unsigned int technique);  // src: PC_PDB_2019 0x142891fb0

private:
    virtual void ReloadShaders(bool reloadAll);  // src: PC_PDB_2019 0x142891430
    std::aligned_storage<0x110, 8>::type shaderState;
};

class ImageSpaceEffect
{
protected:
    std::aligned_storage<0x48, 8>::type effectState;
    ImageSpaceTexture** textures;
    std::aligned_storage<0x54, 4>::type textureState;
    unsigned int firstTexture;
    std::aligned_storage<0x8, 8>::type effectFlags;
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect
{
public:
    virtual void SetupComputeShaderResources(bool aUpdateConstantBuffers);

private:
    const char* pTechniqueName;
    const char* pFXFilename;
    unsigned int uiVersion;
    unsigned char ucMinTempRegisters;
    struct ConstantNames : BSTArrayHeapAllocator, BSTArrayBase {};
    ConstantNames VertexConstantNamesA;
    ConstantNames PixelConstantNamesA;
    ConstantNames TextureNamesA;
    ConstantNames VSTextureNamesA;
};

// src: PC_PDB_2019 0x1428c8980
void BSImagespaceShader::SetupComputeShaderResources(bool aUpdateConstantBuffers)
{
    BeginTechniqueCS(0);
    if (!BSShader_pCurrentComputeShader)
        return;

    unsigned int textureIndex = 0;
    if (aUpdateConstantBuffers)
    {
        BSGraphics::ConstantGroup* group =
            BSGraphics_gRenderer.GetShaderConstantGroup(BSShader_pCurrentComputeShader, BSGraphics::kGeometry);
        unsigned int index = 0;
        if (index < PixelConstantNamesA.size)
        {
            // Q14: Advance the source byte offset separately from the register index.
            size_t sourceOffset = 0;
            do
            {
                uint8_t offset = BSShader_pCurrentComputeShader->constantOffsets[index];
                if (offset != UINT8_MAX)
                {
                    const uint8_t* constants =
                        reinterpret_cast<const uint8_t*>(pCurrentParam->pixelConstants);
                    float* destination = group->data + offset;
                    const ImageSpaceConstant& source =
                        *reinterpret_cast<const ImageSpaceConstant*>(constants + sourceOffset);
                    destination[0] = source.values[0];
                    destination[1] = source.values[1];
                    destination[2] = source.values[2];
                    destination[3] = source.values[3];
                }

                ++index;
                sourceOffset += sizeof(ImageSpaceConstant);
            } while (index < PixelConstantNamesA.size);
        }

        BSGraphics::CheckCurrentThread();
        if (group->buffer)
            BSGraphics_pContext->Unmap(group->buffer, 0);

        BSGraphics::CheckCurrentThread();
        BSGraphics_pContext->CSSetConstantBuffers(BSGraphics::kGeometry, 1, &group->buffer);
    }

    for (; textureIndex < TextureNamesA.size; ++textureIndex)
    {
        ImageSpaceTexture* texture = textures[firstTexture + textureIndex];
        if (texture)
            texture->SetCSTextureToDevice(textureIndex);
    }
}
}   // namespace ns_BSImagespaceShader_SetupComputeShaderResources

// @f4 0x1428c8b00
namespace ns_BSImagespaceShader_ReloadShaders {
void BSShader_ReloadShaders();

void BSImagespaceShader_ReloadShaders(void)
{
    BSShader_ReloadShaders();
    return;
}
}   // namespace ns_BSImagespaceShader_ReloadShaders

// @f4 0x1428c8b10
namespace ns_BSImagespaceShader_GetTechniqueName {
void BSsprintf_char_uint64(void* buffer, uint32_t size, const char* text);

// Writes "Imagespace" into the buffer.
void BSImagespaceShader_GetTechniqueName(void* unused1, void* unused2, void* buffer, uint32_t size)
{
    BSsprintf_char_uint64(buffer, size, "Imagespace");
}
}   // namespace ns_BSImagespaceShader_GetTechniqueName

// @f4 0x1428c8d90
namespace ns_BSImagespaceShader_Dispatch {
struct RenderView
{
	char unk00[0x0C];
	bool clearTarget;
	char unk0D[0x10 - 0x0D];
	float clearColor[4];
	char unk20[0x80 - 0x20];
	uint32_t width;
	uint32_t height;
};

struct PassObject;

struct PassObjectVtbl
{
	char unk00[0x38];
	void (*Apply)(PassObject* self, uint32_t mode);
};

struct PassObject
{
	PassObjectVtbl* vtbl;
};

struct PassHolder
{
	void* unk00;
	PassObject* pass;
};

struct RenderOwner;

struct RenderOwnerVtbl
{
	char unk00[0x68];
	void (*SetDefaultPass)(RenderOwner* self, bool useDefault);
	void (*Begin)(RenderOwner* self);
	void (*End)(RenderOwner* self);
};

struct RenderOwner
{
	RenderOwnerVtbl* vtbl;
};

struct RenderTargetSet
{
	char unk000[0x48];
	void** targets;
	char unk050[0xA4 - 0x50];
	uint32_t targetCount;
};

extern RenderView* pCurrentParam;
extern RenderView BSImagespaceShader_DefaultParam;
extern bool BSGraphics_gState_bLetterbox;
extern char BSGraphics_gRenderer;
extern char BSGraphics_gRenderTargetManager;
extern void* BSShader_pCurrentComputeShader;
extern const float real_3f800000;

int ImageSpaceTexture_GetRenderTarget(void* target);
void BSGraphics_Renderer_SetClearColor(void* renderer, float r, float g, float b, float a);
void BSGraphics_Renderer_ClearColor(void* renderer);
void BSGraphics_Renderer_RestorePreviousClearColor(void* renderer);
void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(void* state, int slot, int value, int mode);
void BSGraphics_RenderTargetManager_SetCSUnorderedAccessTarget(void* state, uint32_t slot, int value);
void BSGraphics_Renderer_RunComputeShader(void* renderer, void* target, uint32_t width, uint32_t height, int mode);
void BSBatchRenderer_EndPass();

void BSImagespaceShader_Dispatch(RenderTargetSet* self, RenderView* view, void* unused, uint32_t mode, PassHolder* holder)
{
	pCurrentParam = view ? view : &BSImagespaceShader_DefaultParam;
	int target = ImageSpaceTexture_GetRenderTarget(self->targets[0]);
	bool clear = pCurrentParam->clearTarget;
	if (target == 0 && BSGraphics_gState_bLetterbox)
	{
		clear = true;
		BSGraphics_Renderer_SetClearColor(&BSGraphics_gRenderer, 0.0f, 0.0f, 0.0f, real_3f800000);
	}
	else if (pCurrentParam->clearTarget)
	{
		RenderView* current = pCurrentParam;
		BSGraphics_Renderer_SetClearColor(&BSGraphics_gRenderer, current->clearColor[0], current->clearColor[1], current->clearColor[2], current->clearColor[3]);
	}
	if (clear)
	{
		BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, target, 0);
		BSGraphics_Renderer_ClearColor(&BSGraphics_gRenderer);
	}
	BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, -1, 3);

	RenderOwner* owner = (RenderOwner*)((char*)self - 0x118);
	owner->vtbl->Begin(owner);
	PassObject* pass = holder ? holder->pass : 0;
	owner->vtbl->SetDefaultPass(owner, pass == 0);
	if (!BSShader_pCurrentComputeShader)
		return;
	for (uint32_t i = 0; i < self->targetCount; ++i)
		BSGraphics_RenderTargetManager_SetCSUnorderedAccessTarget(&BSGraphics_gRenderTargetManager, i, ImageSpaceTexture_GetRenderTarget(self->targets[i]));
	if (pass)
		pass->vtbl->Apply(pass, mode);
	BSGraphics_Renderer_RunComputeShader(&BSGraphics_gRenderer, BSShader_pCurrentComputeShader, pCurrentParam->width, pCurrentParam->height, 1);
	owner->vtbl->End(owner);
	for (uint32_t i = 0; i < self->targetCount; ++i)
		BSGraphics_RenderTargetManager_SetCSUnorderedAccessTarget(&BSGraphics_gRenderTargetManager, i, -1);
	if (clear || pCurrentParam->clearTarget != clear)
		BSGraphics_Renderer_RestorePreviousClearColor(&BSGraphics_gRenderer);
	pCurrentParam = 0;
	BSBatchRenderer_EndPass();
}
}   // namespace ns_BSImagespaceShader_Dispatch

// @f4 0x1428c8fb0
namespace ns_BSImagespaceShader_Initialize {
extern void* BSImagespaceShader_pLoadStream;
void BSShader_Load(void*, void*);

void BSImagespaceShader_Initialize(void* apArg1)
{
    BSShader_Load(apArg1, BSImagespaceShader_pLoadStream);
}
}   // namespace ns_BSImagespaceShader_Initialize

// @f4 0x1428c8fd0
namespace ns_BSImagespaceShader_Shutdown {
class BSShader {
public:
    virtual ~BSShader();
    char pad[0x110];
protected:
    void DeleteShaders();
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
protected:
    virtual void Shutdown();
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
protected:
    virtual void Shutdown();
};

// src: PC_PDB_2019 0x1428c8fd0
void BSImagespaceShader::Shutdown() {
    DeleteShaders();
}
}   // namespace ns_BSImagespaceShader_Shutdown

// @f4 0x1428c8ff0
namespace ns_BSImagespaceShader_GetImagespaceFXMacros {
struct Obj {
    char m_pad[1];
};
void* BSImagespaceShader_GetImagespaceFXMacros(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace ns_BSImagespaceShader_GetImagespaceFXMacros

// @f4 0x1428c9000
namespace ns_BSGraphics_Renderer_IsShaderConstantUsed_BSGraphics_ComputeShader {
struct Object {
    char pad00[0x68];
    uint8_t slots[1];  // 68
};

// True when the slot byte at +0x68+index is not 0xff.
bool BSGraphics_Renderer_IsShaderConstantUsed_BSGraphics_ComputeShader(void* context, Object* object, uint32_t index)
{
    return object->slots[index] != 0xFF;
}
}   // namespace ns_BSGraphics_Renderer_IsShaderConstantUsed_BSGraphics_ComputeShader

// @f4 0x1428c900c
namespace ns_BSImagespaceShader_vector_deleting_dtor {
// src: RTTI BSReloadShaderI and BSShader
class BSReloadShaderI
{
public:
    virtual void ReloadShaders(bool reload) = 0;
};

// src: reasoned from the shader stages and the size of the BSShader base
template <class Shader>
struct ShaderTable
{
    size_t hashPolicy;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* sentinel;
    void* allocator;
    Shader** entries;
};

namespace BSGraphics
{
    class VertexShader;
    class PixelShader;
    class HullShader;
    class DomainShader;
    class ComputeShader;
}

class BSShader : public NiRefObject, public BSReloadShaderI
{
public:
    virtual ~BSShader();
    virtual void ReloadShaders(bool reload);

    unsigned int shaderType;
    const char* shaderName;
    ShaderTable<BSGraphics::VertexShader> vertexShaders;
    ShaderTable<BSGraphics::PixelShader> pixelShaders;
    ShaderTable<BSGraphics::HullShader> hullShaders;
    ShaderTable<BSGraphics::DomainShader> domainShaders;
    ShaderTable<BSGraphics::ComputeShader> computeShaders;
};

static_assert(sizeof(BSShader) == 0x118, "ImageSpaceEffect base offset");

// src: RTTI ImageSpaceEffect
class ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffect();
};

// src: RTTI BSImagespaceShader
// src: PC_PDB_2019 0x1428c8290
// The ImageSpaceEffect destructor entry forwards to the complete shader.
class BSImagespaceShader : public BSShader, public ImageSpaceEffect
{
public:
    virtual ~BSImagespaceShader();
};

// src: RTTI BSImagespaceShader, ImageSpaceEffect destructor entry
// Only the base adjustment is modeled here. The bases own their cleanup.
BSImagespaceShader::~BSImagespaceShader()
{
}
}   // namespace ns_BSImagespaceShader_vector_deleting_dtor

// @f4 0x1428c9020
namespace ns_BSImagespaceShader_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShader_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShader_scalar_deleting_dtor

// @f4 0x1428c9080
namespace ns_BSGraphics_Renderer_ApplyConstantGroupCS {
class Renderer {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk70();
    virtual void Draw(uint32_t pass, uint32_t count, void* item);  // slot 71
};
extern __declspec(thread) Renderer* BSGraphics_pContext;
void BSGraphics_CheckCurrentThread(void* object, void* item);

// Prepares the item (BSGraphics_CheckCurrentThread), then draws it once on this thread's renderer (slot 71).
void BSGraphics_Renderer_ApplyConstantGroupCS(void* object, void* item, uint32_t pass)
{
    BSGraphics_CheckCurrentThread(object, item);
    BSGraphics_pContext->Draw(pass, 1, item);
}
}   // namespace ns_BSGraphics_Renderer_ApplyConstantGroupCS

// @f4 0x1428c9120
namespace ns_BSGraphics_Renderer_GetShaderConstantGroup_ComputeShader {
struct Result1;
struct Localm18;
class Type;

struct Result1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Localm18
{
	unsigned __int64 u0;
	char pad08[0x8];
};

class Type
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14(unsigned __int64, unsigned int, unsigned int, unsigned int, void*);
};

extern __declspec(thread) unsigned __int64 BSGraphics_pCurContext;
extern __declspec(thread) Type* BSGraphics_pContext;
void BSGraphics_CheckCurrentThread();
Result1* BSGraphics_Context_GetConstantBuffer_ComputeShader(unsigned __int64, unsigned __int64, unsigned int);

Result1* BSGraphics_Renderer_GetShaderConstantGroup_ComputeShader(void*, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	Localm18 kLocalm18;
	BSGraphics_CheckCurrentThread();
	Result1* r1 = BSGraphics_Context_GetConstantBuffer_ComputeShader(BSGraphics_pCurContext, auiArg1, (unsigned int)auiArg2);
	unsigned __int64 v0 = r1->u0;
	if (v0)
	{
	BSGraphics_pContext->V14(v0, 0, 4, 0, &kLocalm18);
	r1->u8 = kLocalm18.u0;
	}
	return r1;
}
}   // namespace ns_BSGraphics_Renderer_GetShaderConstantGroup_ComputeShader

// @f4 0x142b4fc80
namespace ns_init_BSImagespaceShader_DefaultParam {
struct GlobalObject;
extern GlobalObject BSImagespaceShader_DefaultParam;
void ImageSpaceShaderParam_ctor(GlobalObject* object);
void atexit_BSImagespaceShader_DefaultParam();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BSImagespaceShader_DefaultParam()
{
    ImageSpaceShaderParam_ctor(&BSImagespaceShader_DefaultParam);
    return atexit_atonexit(atexit_BSImagespaceShader_DefaultParam);
}
}   // namespace ns_init_BSImagespaceShader_DefaultParam

// @f4 0x142c0b880
namespace ns_atexit_BSImagespaceShader_DefaultParam {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSImagespaceShader_DefaultParam;
void ImageSpaceShaderParam_dtor(void *object);

void atexit_BSImagespaceShader_DefaultParam() { ImageSpaceShaderParam_dtor(&BSImagespaceShader_DefaultParam); }
}   // namespace ns_atexit_BSImagespaceShader_DefaultParam
