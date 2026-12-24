// Functions of bsshader/shaders/BSSkyShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14287abf0
namespace ns_BSSkyShader_ctor {
struct NiColorA
{
    float r;
    float g;
    float b;
    float a;
};

class BSSkyShader;

extern const void* BSSkyShader_vftable[];
extern const void* BSSkyShader_vftable_2[];
extern NiColorA NiColorA_BLACK;
extern NiColorA BSSkyShader_pSkyColor;
extern NiColorA BSSkyShader_pSkyColor_1_r;
extern NiColorA BSSkyShader_pSkyColor_2_r;
extern BSSkyShader* BSSkyShader_pInstance;

class BSSkyShader
{
public:
    const void* const* vtable;
    uint64_t unk08;
    const void* const* vtable10;
    uint32_t unk18;

    BSSkyShader* BSSkyShader_ctor();
    void BSShader_ctor(const char* name);
};

// Builds the sky shader on top of the base shader and resets the shared colours.
BSSkyShader* BSSkyShader::BSSkyShader_ctor()
{
    BSShader_ctor("Sky");
    unk18 = 7;
    vtable = BSSkyShader_vftable;
    vtable10 = BSSkyShader_vftable_2;
    BSSkyShader_pSkyColor = NiColorA_BLACK;
    BSSkyShader_pSkyColor_1_r = NiColorA_BLACK;
    BSSkyShader_pSkyColor_2_r = NiColorA_BLACK;
    BSSkyShader_pInstance = this;
    return this;
}
}   // namespace ns_BSSkyShader_ctor

// @f4 0x14287acd0
namespace ns_BSSkyShader_RestoreTechnique {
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
    uint32_t& ModeC0() { return RenderField<uint32_t>(this, 0xc0); }
    uint32_t& ModeC8() { return RenderField<uint32_t>(this, 0xc8); }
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

struct BSSkyShader {
    void RestoreTechnique(uint32_t technique);
};

void BSShader_EndTechnique(BSSkyShader* shader);

void BSSkyShader::RestoreTechnique(uint32_t technique)
{
    {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.ModeC8() != 0) {
            state.Dirty() |= 0x10;
            state.ModeC8() = 0;
        }
    }
    StateOf(BSGraphics_pCurContext).SetDepthMode(1);
    {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.BlendMode() != 3) {
            state.Dirty() |= 4;
            state.BlendMode() = 3;
        }
    }
    {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.ModeC0() != 0) {
            state.Dirty() |= 8;
            state.ModeC0() = 0;
        }
    }
    BSShader_EndTechnique(this);
}
}   // namespace ns_BSSkyShader_RestoreTechnique

// @f4 0x14287add0
namespace ns_BSSkyShader_SetupTechnique {
struct SlotMask {
    unsigned value;
    void set(unsigned slot) { value |= 1u << slot; }
};
struct SkyRenderState {
    unsigned dirty;
    unsigned otherDirtyFlags[4];
    SlotMask viewsDirty, samplersDirty;
    unsigned char fixedState[0xa8 - 0x1c];
    unsigned depthMode, stencilMode, stencilState, stencilReference, rasterState, cullMode;
    unsigned depthBias, rasterOptions, blendMode, blendOptions, writeMode;
    unsigned char pipelineState[0x360 - 0xd4];
    unsigned addressMode[16], filterMode[16];
    void* views[16];
    unsigned minimumLod[16];
};
struct SkyRenderer {
    unsigned char contextData[0x1b70];
    SkyRenderState state;
};
struct SkyResource {
    void* view;
    unsigned char descriptor[0x34];
    unsigned char minimumLod;
};
struct SkyTexture {
    unsigned char textureInfo[0x38];
    SkyResource* resource;
};
extern SkyTexture* BSGraphics_gState_pDefaultTextureWhiteNoiseMapSmall_m_pObject;
extern SkyRenderer* BSGraphics_pDefaultContext;
extern __declspec(thread) SkyRenderer* BSGraphics_pCurContext;

inline SkyRenderState& currentState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

inline void setDepthMode(unsigned mode) {
    SkyRenderState& state = currentState();
    if (state.depthMode != mode) {
        state.dirty |= 4;
        state.depthMode = mode;
    }
}

inline void setDepthBias(unsigned mode) {
    SkyRenderState& state = currentState();
    if (state.depthBias != mode) {
        state.dirty |= 8;
        state.depthBias = mode;
    }
}

inline void setBlendMode(unsigned mode) {
    SkyRenderState& state = currentState();
    if (state.blendMode != mode) {
        state.blendMode = mode;
        state.dirty |= 16;
    }
}

inline void setWriteMode(unsigned mode) {
    SkyRenderState& state = currentState();
    if (state.writeMode != mode) {
        state.writeMode = mode;
        state.dirty |= 16;
    }
}

struct BSSkyShader {
    unsigned char shaderData[0x118];
    unsigned technique;
    bool SetupTechnique(unsigned mode);
};
unsigned BSSkyShaderMacros_GetVertexShaderID(unsigned);
unsigned BSSkyShaderMacros_GetPixelShaderID(unsigned);
bool BSShader_BeginTechnique(BSSkyShader*, unsigned, unsigned, unsigned, unsigned);

// src: RTTI BSSkyShader, shader setup in virtual slot 2.
bool BSSkyShader::SetupTechnique(unsigned mode) {
    unsigned vertex = BSSkyShaderMacros_GetVertexShaderID(mode);
    unsigned pixel = BSSkyShaderMacros_GetPixelShaderID(mode);
    bool success = BSShader_BeginTechnique(this, vertex, 0, 0, pixel);
    if (success) {
        technique = mode;
        setDepthMode(1);
        switch (mode) {
        case 0:
            setWriteMode(0);
            break;
        case 8:
            setDepthMode(0);
            setBlendMode(2);
            break;
        case 2:
            setWriteMode(0);
            setDepthMode(3);
            setDepthBias(5);
            break;
        case 3:
            setBlendMode(2);
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            setBlendMode(1);
            setDepthBias(4);
            break;
        case 1:
            setBlendMode(0);
            break;
        }
        SkyResource* resource = BSGraphics_gState_pDefaultTextureWhiteNoiseMapSmall_m_pObject ? BSGraphics_gState_pDefaultTextureWhiteNoiseMapSmall_m_pObject->resource : 0;
        void* view = resource ? resource->view : 0;
        SkyRenderState& textureState = currentState();
        if (textureState.views[2] != view) {
            textureState.viewsDirty.set(2);
            textureState.views[2] = view;
            if (resource && textureState.minimumLod[2] != resource->minimumLod) {
                textureState.minimumLod[2] = resource->minimumLod;
                textureState.samplersDirty.set(2);
            }
        }
        SkyRenderState& sampler = currentState();
        if (sampler.addressMode[2] != 3) {
            sampler.samplersDirty.set(2);
            sampler.addressMode[2] = 3;
        }
        if (sampler.filterMode[2] != 0) {
            sampler.samplersDirty.set(2);
            sampler.filterMode[2] = 0;
        }
    }
    return success;
}
}   // namespace ns_BSSkyShader_SetupTechnique

// @f4 0x142b4deb0
namespace ns_init_BSSkyShader_pSkyColor {
struct GlobalBlock {
  float f[12];
};

extern GlobalBlock BSSkyShader_pSkyColor;

void init_BSSkyShader_pSkyColor(void)
{
  BSSkyShader_pSkyColor.f[0] = 0.0f;
  BSSkyShader_pSkyColor.f[1] = 0.0f;
  BSSkyShader_pSkyColor.f[2] = 0.0f;
  BSSkyShader_pSkyColor.f[3] = 0.0f;
  BSSkyShader_pSkyColor.f[4] = 0.0f;
  BSSkyShader_pSkyColor.f[5] = 0.0f;
  BSSkyShader_pSkyColor.f[6] = 0.0f;
  BSSkyShader_pSkyColor.f[7] = 0.0f;
  BSSkyShader_pSkyColor.f[8] = 0.0f;
  BSSkyShader_pSkyColor.f[9] = 0.0f;
  BSSkyShader_pSkyColor.f[10] = 0.0f;
  BSSkyShader_pSkyColor.f[11] = 0.0f;
}
}   // namespace ns_init_BSSkyShader_pSkyColor
