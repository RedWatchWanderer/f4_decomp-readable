// Functions of bsshader/shaders/BSWaterShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x14288bc50
namespace ns_BSWaterShader_ctor {
extern "C" void BSShader_ctor(void* self, const char* name);
extern "C" void* BSWaterShader_vftable;
extern "C" void* BSWaterShader_vftable_2;
extern "C" void* BSWaterShader_pInstance;

struct BSWaterShader {
    void* vtable;
    uint64_t unk08;
    void* vtable10;
    uint32_t unk18;
};

extern "C" BSWaterShader* BSWaterShader_ctor(BSWaterShader* self)
{
    BSShader_ctor(self, "Water");
    self->vtable = &BSWaterShader_vftable;
    self->unk18 = 0xA;
    self->vtable10 = &BSWaterShader_vftable_2;
    BSWaterShader_pInstance = self;
    return self;
}
}   // namespace ns_BSWaterShader_ctor

// @f4 0x14288bcd0
namespace ns_BSWaterShader_RestoreTechnique {
struct WaterRenderState {
    unsigned dirty, stageMasks[4], vertexViewsDirty;
    char pipelineData[0xa8 - 0x18];
    unsigned depthMode, stencilMode, stencilState, stencilReference;
    unsigned rasterState, cullMode, depthBias, rasterOptions;
    unsigned blendMode, blendOptions, writeMode;
    char textureState[0x3e0 - 0xd4];
    void *vertexViews[16];
};
struct WaterRenderContext {
    char rendererData[0x1b70];
    WaterRenderState state;
};
extern __declspec(thread) WaterRenderContext *BSGraphics_pCurContext;
extern WaterRenderContext *BSGraphics_pDefaultContext;

static inline WaterRenderState &currentState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}
static inline void clearTexture(unsigned slot) {
    WaterRenderState &state = currentState();
    if (state.vertexViews[slot]) {
        state.vertexViewsDirty |= 1u << slot;
        state.vertexViews[slot] = 0;
    }
}
static inline void resetBlend() {
    WaterRenderState &state = currentState();
    if (state.blendMode != 0) {
        state.dirty |= 16;
        state.blendMode = 0;
    }
}
static inline void resetWriteMode() {
    WaterRenderState &state = currentState();
    if (state.writeMode != 1) {
        state.dirty |= 16;
        state.writeMode = 1;
    }
}
static inline unsigned specularLights(unsigned pass) {
    unsigned mode = (pass >> 13) & 15;
    return mode < 8 ? mode : 0;
}
enum WaterPassFlags {
    Reflection = 4, Depth = 16, Va = 128, ScreenSpaceReflection = 512
};

struct BSWaterShader {
    char shaderState[0x114];
    unsigned technique;
    virtual void RestoreTechnique(unsigned pass);
};
extern void BSShader_EndTechnique(BSWaterShader *);

// src: RTTI BSWaterShader, slot 3 of BSShader
void BSWaterShader::RestoreTechnique(unsigned pass) {
    unsigned techniqueMode = (pass >> 13) & 15;
    WaterRenderState &raster = currentState();
    if (raster.cullMode != 1) {
        raster.dirty |= 8;
        raster.cullMode = 1;
    }
    WaterRenderState &stencil = currentState();
    if (stencil.stencilMode != 0 || stencil.stencilReference != 255) {
        stencil.dirty |= 4;
        stencil.stencilMode = 0;
        stencil.stencilReference = 255;
    }
    unsigned specular = specularLights(pass);
    if (specular != 0)
        resetBlend();
    if (techniqueMode == 12) {
        resetWriteMode();
        resetBlend();
    } else if (techniqueMode == 9 || techniqueMode == 10) {
        WaterRenderState &depth = currentState();
        if (depth.depthMode != 3) {
            depth.dirty |= 4;
            depth.depthMode = 3;
        }
    }
    if (technique & Reflection) {
        clearTexture(0);
        clearTexture(3);
        clearTexture(9);
        clearTexture(10);
    } else if (technique & ScreenSpaceReflection) {
        resetBlend();
        resetWriteMode();
    }
    bool clearDepthTexture = !(pass & Reflection) && (pass & ScreenSpaceReflection);
    if (((technique & Depth) && (technique & ~static_cast<unsigned>(Va))) || clearDepthTexture)
        clearTexture(7);
    BSShader_EndTechnique(this);
}
}   // namespace ns_BSWaterShader_RestoreTechnique

// @f4 0x14288c850
namespace ns_BSWaterShader_SetupMaterial {
struct WaterColor {
    float r, g, b, a;

    WaterColor operator*(const WaterColor &other) const {
        WaterColor result = *this;
        result.r *= other.r;
        result.g *= other.g;
        result.b *= other.b;
        result.a *= other.a;
        return result;
    }
};

struct BSShaderMaterial {
    char materialState[0x58];
};
struct BSWaterShaderMaterial : BSShaderMaterial {
    WaterColor shallow, deep, reflection, alternateShallow, refraction, specular;
    WaterColor surface, waveParameters[4], textureParameters[3], depthParameters;
};
struct BSWaterShader {
    char shaderState[0x11c];
    unsigned technique;
    void SetupMaterial(const BSShaderMaterial *material);
};
struct WaterLayout {
    unsigned char shaderData[0x58];
    unsigned char offsets[0x18];
};
struct ConstantGroup {
    void *buffer;
    float *data;
    WaterColor &at(unsigned char offset) {
        return *reinterpret_cast<WaterColor *>(data + offset);
    }
};
struct MappedResource {
    void *data;
    unsigned rowPitch, depthPitch;
};
struct DeviceContext;
typedef void (*BindBuffers)(DeviceContext *, unsigned, unsigned, void *const *);
struct DeviceMethods {
    void *baseMethods[7];
    BindBuffers VSSetConstantBuffers;
    void *drawMethods[6];
    long (*Map)(DeviceContext *, void *, unsigned, unsigned, unsigned, MappedResource *);
    void (*Unmap)(DeviceContext *, void *, unsigned);
    BindBuffers PSSetConstantBuffers;
};
struct DeviceContext {
    DeviceMethods *methods;
};
struct WaterBindings {
    char pipelineState[0x628];
    void *vertex;
    void *otherVertexBuffers[2];
    void *pixel;
};
struct WaterRenderer {
    char rendererData[0x1b70];
    WaterBindings bindings;
};
struct ShaderManager;
extern ShaderManager BSGraphics_gRenderer;
extern WaterRenderer *BSGraphics_pDefaultContext;
extern __declspec(thread) DeviceContext *BSGraphics_pContext;
extern __declspec(thread) WaterRenderer *BSGraphics_pCurContext;
extern WaterLayout *BSShader_pCurrentVertexShader, *BSShader_pCurrentPixelShader;
extern WaterColor BSGraphics_Renderer_GetShaderConstantPointer_tmp_2, BSWaterShaderProperty_WaterColorMult;
extern WaterColor BSWaterShader_HorizonSkyColor, BSWaterShader_LowerSkyColor, BSWaterShader_UpperSkyColor, BSWaterShader_WorldSpaceDeepWaterColor;
extern bool BSWaterShader_bUnderWater;
extern void BSGraphics_CheckCurrentThread();
extern ConstantGroup *BSGraphics_Context_GetConstantBuffer_BSGraphics_VertexShader_BSGraphics_ConstantGroupLevel(WaterRenderer *, WaterLayout *, unsigned);
extern ConstantGroup *BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_PixelShader_BSGraphics_ConstantGroupLevel(ShaderManager *, WaterLayout *, unsigned);
extern void BSGraphics_Renderer_FlushConstantGroup(ShaderManager *, ConstantGroup *, ConstantGroup *);

static inline WaterBindings &currentBindings() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->bindings : BSGraphics_pDefaultContext->bindings;
}
static inline void copyConstant(ConstantGroup &group, unsigned char slot, const WaterColor &value) {
    if (slot != 255)
        group.at(slot) = value;
}

// src: RTTI BSWaterShader, slot 4 of BSShader
void BSWaterShader::SetupMaterial(const BSShaderMaterial *material) {
    const BSWaterShaderMaterial &water = *static_cast<const BSWaterShaderMaterial *>(material);
    unsigned mode = (technique >> 13) & 15;
    bool vertexOnly = false;
    bool usePixel = true;
    if ((technique & (1u << 11)) && !(technique & (1u << 12)))
        usePixel = false;
    if (mode == 9 || mode == 10)
        vertexOnly = true;
    WaterLayout *layout = BSShader_pCurrentVertexShader;
    BSGraphics_CheckCurrentThread();
    ConstantGroup &vertex = *BSGraphics_Context_GetConstantBuffer_BSGraphics_VertexShader_BSGraphics_ConstantGroupLevel(BSGraphics_pCurContext, layout, 1);
    if (vertex.buffer) {
        MappedResource mapped;
        BSGraphics_pContext->methods->Map(BSGraphics_pContext, vertex.buffer, 0, 4, 0, &mapped);
        vertex.data = static_cast<float *>(mapped.data);
    }
    ConstantGroup *pixel = 0;
    if (usePixel)
        pixel = BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_PixelShader_BSGraphics_ConstantGroupLevel(&BSGraphics_gRenderer, BSShader_pCurrentPixelShader, 1);
    if (!vertexOnly) {
        if (mode != 12) {
            copyConstant(vertex, BSShader_pCurrentVertexShader->offsets[20], water.textureParameters[0]);
            copyConstant(vertex, BSShader_pCurrentVertexShader->offsets[21], water.textureParameters[1]);
            copyConstant(vertex, BSShader_pCurrentVertexShader->offsets[22], water.textureParameters[2]);
            if (BSShader_pCurrentPixelShader->offsets[5] != 255 && BSShader_pCurrentPixelShader->offsets[6] != 255 && usePixel) {
                unsigned char second = BSShader_pCurrentPixelShader->offsets[5];
                unsigned char third = BSShader_pCurrentPixelShader->offsets[6];
                unsigned char first = BSShader_pCurrentPixelShader->offsets[4];
                WaterColor &lo = first != 255 ? pixel->at(first) : BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
                WaterColor &mid = pixel->at(second);
                WaterColor &hi = pixel->at(third);
                if (technique & 32) {
                    lo = water.reflection * BSWaterShaderProperty_WaterColorMult;
                    mid = water.reflection * BSWaterShaderProperty_WaterColorMult;
                    hi = water.reflection * BSWaterShaderProperty_WaterColorMult;
                } else {
                    lo = BSWaterShader_HorizonSkyColor;
                    mid = BSWaterShader_LowerSkyColor;
                    hi = BSWaterShader_UpperSkyColor;
                }
            }
            unsigned char slot = BSShader_pCurrentPixelShader->offsets[12];
            if (slot != 255 && usePixel)
                pixel->at(slot) = water.surface;
            slot = BSShader_pCurrentPixelShader->offsets[22];
            if (slot != 255 && usePixel)
                pixel->at(slot) = water.depthParameters;
        }
        if (usePixel) {
            copyConstant(*pixel, BSShader_pCurrentPixelShader->offsets[18], water.waveParameters[0]);
            copyConstant(*pixel, BSShader_pCurrentPixelShader->offsets[19], water.waveParameters[1]);
            copyConstant(*pixel, BSShader_pCurrentPixelShader->offsets[20], water.waveParameters[2]);
            copyConstant(*pixel, BSShader_pCurrentPixelShader->offsets[21], water.waveParameters[3]);
            unsigned char slot = BSShader_pCurrentPixelShader->offsets[1];
            if (slot != 255) {
                WaterColor &color = pixel->at(slot);
                if (BSWaterShader_bUnderWater)
                    color = water.alternateShallow * BSWaterShaderProperty_WaterColorMult;
                else
                    color = water.shallow * BSWaterShaderProperty_WaterColorMult;
            }
            slot = BSShader_pCurrentPixelShader->offsets[2];
            if (slot != 255)
                pixel->at(slot) = water.deep * BSWaterShaderProperty_WaterColorMult;
            slot = BSShader_pCurrentPixelShader->offsets[3];
            if (slot != 255)
                pixel->at(slot) = BSWaterShader_WorldSpaceDeepWaterColor * BSWaterShaderProperty_WaterColorMult;
            slot = BSShader_pCurrentPixelShader->offsets[7];
            if (slot != 255)
                pixel->at(slot) = water.refraction * BSWaterShaderProperty_WaterColorMult;
            slot = BSShader_pCurrentPixelShader->offsets[8];
            if (slot != 255)
                pixel->at(slot) = water.specular * BSWaterShaderProperty_WaterColorMult;
        }
    }
    if (usePixel && !vertexOnly) {
        BSGraphics_Renderer_FlushConstantGroup(&BSGraphics_gRenderer, &vertex, pixel);
        BSGraphics_CheckCurrentThread();
        WaterBindings &state = currentBindings();
        if (vertex.buffer != state.vertex) {
            BSGraphics_pContext->methods->VSSetConstantBuffers(BSGraphics_pContext, 1, 1, &vertex.buffer);
            state.vertex = vertex.buffer;
        }
        if (pixel->buffer != state.pixel) {
            BSGraphics_pContext->methods->PSSetConstantBuffers(BSGraphics_pContext, 1, 1, &pixel->buffer);
            state.pixel = pixel->buffer;
        }
    } else {
        BSGraphics_CheckCurrentThread();
        if (vertex.buffer)
            BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, vertex.buffer, 0);
        BSGraphics_CheckCurrentThread();
        WaterBindings &state = currentBindings();
        if (vertex.buffer != state.vertex) {
            BSGraphics_pContext->methods->VSSetConstantBuffers(BSGraphics_pContext, 1, 1, &vertex.buffer);
            state.vertex = vertex.buffer;
        }
    }
}
}   // namespace ns_BSWaterShader_SetupMaterial

// @f4 0x14288d0f0
namespace ns_BSWaterShader_RestoreMaterial {
class BSShaderMaterial;

class BSWaterShader {
public:
    virtual void RestoreMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSWaterShader::RestoreMaterial(const BSShaderMaterial* material)
{
}
}   // namespace ns_BSWaterShader_RestoreMaterial

// @f4 0x142b4e380
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSWaterShader {
// src: reasoned name (thin registration thunk: forwards the address of a
// callback object/function to a registrar)
void atexit_atonexit(void (*callback)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSWaterShader();

void init_BSResource_StreamerTraits_MaxKeyValue_BSWaterShader()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSWaterShader);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSWaterShader

// @f4 0x142c0aeb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSWaterShader {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSWaterShader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSWaterShader
