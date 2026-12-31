// Functions of bsshader/shaders/BSParticleShader in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include <xmmintrin.h>
#include "shared/BSShader.h"
#include "enums/BSGraphics.h"

// @f4 0x1428bf180  bsshader/shaders/BSParticleShader.cpp:139
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#define NIPOINT3A_SPECIAL_MEMBERS

struct ConstantGroup {
    void *buffer;
    float *data;
};
struct MappedResource {
    void *data;
    unsigned rowPitch, depthPitch;
};
struct DeviceContext;
typedef void (*BindBuffers)(DeviceContext *, unsigned, unsigned, void *const *);
struct DeviceContextMethods {
    void *baseMethods[7];
    BindBuffers VSSetConstantBuffers;
    void *drawMethods[6];
    long (*Map)(DeviceContext *, void *, unsigned, unsigned, unsigned, MappedResource *);
    void (*Unmap)(DeviceContext *, void *, unsigned);
    BindBuffers PSSetConstantBuffers;
};
struct DeviceContext {
    DeviceContextMethods *methods;
};
struct RendererState {
    unsigned dirty;
    char shaderState[0x10];
    unsigned textureDirty;
    unsigned samplerDirty;
    char rasterState[0xa8 - 0x1c];
    unsigned depthMode;
    unsigned stencilMode;
    unsigned stencilPad;
    unsigned stencilRef;
    unsigned stencilPad2;
    unsigned cullMode;
    char blendPad[0xc8 - 0xc0];
    unsigned blendMode;
    char textures[0x360 - 0xcc];
    unsigned addressMode[16], filterMode[16];
    void *texture[16];
    unsigned textureMode[16];
    void SetTextureMode(unsigned stage, unsigned mode) {
        if (textureMode[stage] != mode) {
            textureMode[stage] = mode;
            samplerDirty |= 1u << stage;
        }
    }
    char resourceState[0x630 - 0x4a0];
    void *vertexConstants;
    void *otherBuffers[2];
    void *pixelConstants;
};
struct RendererData {
    char deviceData[0x1b70];
    RendererState state;
};
struct ShaderLayout {
    unsigned char slots[0x80];
};
struct Texture {
    void *pSRView;
    char textureData[0x3c - 8];
    unsigned char uiMinLOD;
};
class NiTexture {
public:
    char textureInfo[0x38];
    Texture *rendererTexture;
};
struct Float4 {
    float x, y, z, w;
};
namespace DirectX {
struct XMVECTORF32 {
    union {
        float f[4];
        __m128 v;
    };
};
extern const XMVECTORF32 g_XMIdentityR3, g_XMOne;
}
static __forceinline __m128 TransformDirection(__m128 translation, __m128 x, __m128 y,
                                               __m128 z) {
    // Weight the rotation rows by the three translation components.
    translation =
        _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0xaa), z),
                   _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0), x),
                              _mm_mul_ps(_mm_shuffle_ps(translation, translation, 0x55), y)));
    return translation;
}
static __forceinline void InvertTransform(const NiTransform &source, NiTransform &dest) {
    __m128 x = _mm_load_ps(source.m_Rotate.m_pEntry[0].m_pt);
    __m128 y = _mm_load_ps(source.m_Rotate.m_pEntry[1].m_pt);
    __m128 z = _mm_load_ps(source.m_Rotate.m_pEntry[2].m_pt);
    __m128 w = DirectX::g_XMIdentityR3.v;
    const __m128 xy = _mm_shuffle_ps(x, y, 0x44);
    const __m128 xyHigh = _mm_shuffle_ps(x, y, 0xee);
    const __m128 zw = _mm_shuffle_ps(z, w, 0x44);
    __m128 translation = _mm_load_ps(&source.m_Translate.x);
    x = _mm_shuffle_ps(xy, zw, 0x88);
    y = _mm_shuffle_ps(xy, zw, 0xdd);
    const __m128 zwHigh = _mm_shuffle_ps(z, w, 0xee);
    z = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
    __m128 scale =
        _mm_div_ps(DirectX::g_XMOne.v, _mm_shuffle_ps(translation, translation, 0xff));
    translation = _mm_sub_ps(_mm_setzero_ps(), translation);
    __m128 inv = _mm_mul_ps(TransformDirection(translation, x, y, z), scale);
    // Store the reciprocal scale in the W component.
    inv = _mm_shuffle_ps(inv, inv, 0x27);
    inv = _mm_move_ss(inv, scale);
    inv = _mm_shuffle_ps(inv, inv, 0x27);
    _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, x);
    _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, y);
    _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, z);
    _mm_store_ps(&dest.m_Translate.x, inv);
}

static __forceinline __m128 ApplyTransform(const NiTransform &world, __m128 point) {
    const NiPoint4 *rows = world.m_Rotate.m_pEntry;
    __m128 translation = _mm_load_ps(&world.m_Translate.x);
    __m128 rotated = TransformDirection(point, _mm_load_ps(rows[0].m_pt), _mm_load_ps(rows[1].m_pt), _mm_load_ps(rows[2].m_pt));
    return _mm_add_ps(_mm_mul_ps(rotated, _mm_shuffle_ps(translation, translation, 0xff)), translation);
}
struct ParticleEmitter {
    char emitterData[0x18];
    unsigned short type;
};
struct CubeEmitter : ParticleEmitter {
    char particles[0xf10 - 0x1a];
    NiPoint3 cameraOffset;
    char offsetPad[0xf28 - 0xf1c];
    NiPoint3 direction;
    NiPoint3 snowParams;
    char cubePad[0xf58 - 0xf40];
    float density;
    float densityPad;
    float lodCount;
    float velocity;
    NiPoint3 lodOffset[4];
};
struct ParticleProperty {
    char shaderProperty[0x28];
    float alpha;
    char flagPad[4];
    unsigned __int64 flags;
    char propertyData[0x70 - 0x38];
    bool localSpace;
    float velocityX, lifetime, velocityY, lifetimeRange, velocityZ;
    NiPoint3 acceleration1;
    NiPoint3 acceleration2;
    char colorData[0xd8 - 0xa0];
    float scaleAdjust;
    NiPoint3 scales;
    Float4 color1, color2, color3, colorScale;
    NiTexture *base, *gradient;
    char texturePad[0x15c - 0x138];
    unsigned framesX, framesY;
    NiPoint3 windPoint;
    float windRadius;
    char emitterPad[4];
    ParticleEmitter *emitter;
};
struct BSGeometry {
    char sceneAndLocal[0x70];
    NiTransform world;
};
class BSRenderPass {
public:
    char linkAndShader[0x10];
    ParticleProperty *property;
    BSGeometry *geometry;
    char passData[0x4d - 0x20];
    unsigned char lod;
};
struct ShaderManager;

extern ShaderManager BSGraphics_gRenderer;
extern RendererData *BSGraphics_pDefaultContext;
extern __declspec(thread) RendererData *BSGraphics_pCurContext;
extern __declspec(thread) DeviceContext *BSGraphics_pContext;
extern ShaderLayout *BSShader_pCurrentVertexShader, *BSShader_pCurrentPixelShader;
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp[], BSGraphics_Renderer_GetShaderConstantPointer_tmp_2[];
extern int BSShaderManager_St_uiCameraInWaterState;
class BSParticleShader : public BSShader {
public:
    unsigned int uiCurrentTechniqueID;
    virtual void SetupGeometry(BSRenderPass *apCurrentPass);
};

extern void BSGraphics_CheckCurrentThread();
// Both shader types use the same slot layout. The group reference returns as its data address.
extern ConstantGroup *BSGraphics_Context_GetConstantBuffer_VertexShader(RendererData *self, ShaderLayout *apShader, int aeLevel);
extern ConstantGroup *BSGraphics_Context_GetConstantBuffer_PixelShader(RendererData *self, ShaderLayout *apShader, int aeLevel);
extern void BSParticleShader_GeometrySetupConstantWorldViewProj(BSParticleShader *self, unsigned int auiCurrentTechnique, ConstantGroup *apPerGeomVS, const NiTransform &aWorld);
// The texture call takes the renderer singleton and the address mode as an integer.
extern void BSGraphics_Renderer_SetTexture_TextureAddressMode(ShaderManager *self, unsigned int auiStage, Texture *apTexture, int aeMode);

static inline RendererState &CurrentState() {
    RendererData *data = BSGraphics_pCurContext;
    return data ? data->state : BSGraphics_pDefaultContext->state;
}
static inline RendererState &CurrentState2() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}
static inline float Max(float a, float b) { return a < b ? b : a; }
static inline float Min(float a, float b) { return a > b ? b : a; }
static inline void MapGroup(ConstantGroup *group) {
    if (group->buffer) {
        MappedResource mapped;
        BSGraphics_pContext->methods->Map(BSGraphics_pContext, group->buffer, 0, 4, 0, &mapped);
        group->data = static_cast<float *>(mapped.data);
    }
}
static inline float *VertexSlot(ConstantGroup *group, int index) {
    unsigned char slot = BSShader_pCurrentVertexShader->slots[index];
    return slot != 255 ? group->data + slot : BSGraphics_Renderer_GetShaderConstantPointer_tmp;
}
static inline float *PixelSlot(ConstantGroup *group, int index) {
    unsigned char slot = BSShader_pCurrentPixelShader->slots[index];
    return slot != 255 ? group->data + slot : BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
}
static inline CubeEmitter *AsEmitter(ParticleEmitter *emitter, int type) {
    return emitter && emitter->type == type ? static_cast<CubeEmitter *>(emitter) : 0;
}
static inline void SetDepthMode(unsigned mode) {
    RendererState &state = CurrentState();
    if (state.depthMode != mode) {
        state.dirty |= 4;
        state.depthMode = mode;
    }
}
// src: PC_PDB_2019 0x1428bf180
void BSParticleShader::SetupGeometry(BSRenderPass *apCurrentPass) {
    unsigned uitechniqueID = uiCurrentTechniqueID;
    ParticleProperty *pprop = apCurrentPass->property;
    ShaderLayout *layout = BSShader_pCurrentVertexShader;
    BSGeometry *pgeom = apCurrentPass->geometry;
    BSGraphics_CheckCurrentThread();
    ConstantGroup *vertex = BSGraphics_Context_GetConstantBuffer_VertexShader(BSGraphics_pCurContext, layout, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
    MapGroup(vertex);
    layout = BSShader_pCurrentPixelShader;
    BSGraphics_CheckCurrentThread();
    ConstantGroup *pixel = BSGraphics_Context_GetConstantBuffer_PixelShader(BSGraphics_pCurContext, layout, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
    MapGroup(pixel);
    BSParticleShader_GeometrySetupConstantWorldViewProj(this, uitechniqueID, vertex, pgeom->world);
    CubeEmitter *pcubemitter;
    NiPoint3 *pframevelocity;
    switch (uitechniqueID) {
    case 1: case 2: case 3:
        if (pprop->gradient) {
            BSGraphics_Renderer_SetTexture_TextureAddressMode(&BSGraphics_gRenderer, 1, pprop->gradient->rendererTexture, 0);
            RendererData *data = BSGraphics_pCurContext;
            RendererState &state = data ? data->state : BSGraphics_pDefaultContext->state;
            if (state.filterMode[1] != 1) {
                state.samplerDirty |= 2;
                state.filterMode[1] = 1;
            }
        }
    case 0: {
        float *constants = VertexSlot(vertex, 0x69);
        constants[0] = 0.0f;
        constants[1] = pprop->velocityX;
        constants[2] = pprop->velocityY;
        constants[3] = pprop->velocityZ;
        NiPoint3 *vector = reinterpret_cast<NiPoint3 *>(VertexSlot(vertex, 0x6a));
        vector->x = pprop->scales.x;
        vector->y = pprop->scales.y;
        vector->z = pprop->scales.z;
        Float4 *color = reinterpret_cast<Float4 *>(VertexSlot(vertex, 0x6b));
        color->x = pprop->colorScale.x;
        color->y = pprop->colorScale.y;
        color->z = pprop->colorScale.z;
        color->w = pprop->colorScale.w;
        constants = VertexSlot(vertex, 0x6c);
        if (pprop->localSpace) {
            constants[0] = pgeom->world.m_Translate.x;
            constants[1] = pgeom->world.m_Translate.y;
            constants[2] = pgeom->world.m_Translate.z;
        } else {
            constants[0] = 0.0f;
            constants[1] = 0.0f;
            constants[2] = 0.0f;
        }
        constants[3] = pprop->alpha;
        constants = VertexSlot(vertex, 0x6d);
        constants[0] = 1.0f / (float)pprop->framesX;
        constants[1] = 1.0f / (float)pprop->framesY;
        vector = reinterpret_cast<NiPoint3 *>(VertexSlot(vertex, 0x71));
        vector->x = pprop->acceleration1.x;
        vector->y = pprop->acceleration1.y;
        vector->z = pprop->acceleration1.z;
        vector = reinterpret_cast<NiPoint3 *>(VertexSlot(vertex, 0x72));
        vector->x = pprop->acceleration2.x;
        vector->y = pprop->acceleration2.y;
        vector->z = pprop->acceleration2.z;
        __declspec(align(16)) NiPoint3A windPoint(pprop->windPoint);
        if (!pprop->localSpace) {
            NiTransform geometryWorldInvert;
            geometryWorldInvert.m_fScale = 1.0f;
            InvertTransform(pgeom->world, geometryWorldInvert);
            windPoint = ApplyTransform(geometryWorldInvert, windPoint);
        }
        constants = VertexSlot(vertex, 0x74);
        constants[0] = windPoint.x;
        constants[1] = windPoint.y;
        constants[2] = windPoint.z;
        constants[3] = pprop->windRadius;
        PixelSlot(pixel, 0x58)[0] = pprop->scaleAdjust;
        color = reinterpret_cast<Float4 *>(VertexSlot(vertex, 0x6e));
        color->x = pprop->color1.x;
        color->y = pprop->color1.y;
        color->z = pprop->color1.z;
        color->w = pprop->color1.w;
        color = reinterpret_cast<Float4 *>(VertexSlot(vertex, 0x6f));
        color->x = pprop->color2.x;
        color->y = pprop->color2.y;
        color->z = pprop->color2.z;
        color->w = pprop->color2.w;
        color = reinterpret_cast<Float4 *>(VertexSlot(vertex, 0x70));
        color->x = pprop->color3.x;
        color->y = pprop->color3.y;
        color->z = pprop->color3.z;
        color->w = pprop->color3.w;
        break;
    }
    case 5:
        pcubemitter = AsEmitter(pprop->emitter, 4);
        pframevelocity = reinterpret_cast<NiPoint3 *>(VertexSlot(vertex, 0x71));
        pframevelocity->x = pcubemitter->snowParams.x;
        pframevelocity->y = pcubemitter->snowParams.y;
        pframevelocity->z = pcubemitter->snowParams.z;
        // the snow case joins the rain case after its own emitter cast (the game jumps past the rain cast)
        goto shared;
    case 4: {
        pcubemitter = AsEmitter(pprop->emitter, 3);
    shared:
        float *offset = VertexSlot(vertex, 0x69);
        float *camera = VertexSlot(vertex, 0x6a);
        offset[0] = pcubemitter->direction.x - pcubemitter->cameraOffset.x + pcubemitter->lodOffset[apCurrentPass->lod].x;
        offset[1] = pcubemitter->direction.y - pcubemitter->cameraOffset.y + pcubemitter->lodOffset[apCurrentPass->lod].y;
        offset[2] = pcubemitter->direction.z - pcubemitter->cameraOffset.z + pcubemitter->lodOffset[apCurrentPass->lod].z;
        offset[3] = pcubemitter->density;
        camera[0] = pcubemitter->cameraOffset.x;
        camera[1] = pcubemitter->cameraOffset.y;
        camera[2] = pcubemitter->cameraOffset.z;
        float fade = pcubemitter->lodCount - (float)apCurrentPass->lod;
        camera[3] = Min(Max(fade, 0.0f), 1.0f);
        RendererState &blend = CurrentState2();
        if (blend.blendMode != 2) {
            blend.dirty |= 16;
            blend.blendMode = 2;
        }
        RendererState &cull = CurrentState2();
        if (cull.cullMode != 0) {
            cull.dirty |= 8;
            cull.cullMode = 0;
        }
        VertexSlot(vertex, 0x6b)[0] = pcubemitter->velocity;
        PixelSlot(pixel, 0x58)[0] = 1.0f;
        break;
    }
    }
    {
        NiTexture *texture = pprop->base;
        Texture *rendererTexture = texture ? texture->rendererTexture : 0;
        void *view = rendererTexture ? rendererTexture->pSRView : 0;
        RendererState &state = CurrentState();
        if (state.texture[0] != view) {
            state.textureDirty |= 1;
            state.texture[0] = view;
            if (rendererTexture)
                state.SetTextureMode(0, rendererTexture->uiMinLOD);
        }
    }
    {
        RendererState &state = CurrentState();
        if (state.filterMode[0] != 2) {
            state.samplerDirty |= 1;
            state.filterMode[0] = 2;
        }
    }
    if (!((pprop->flags & 0x80000000ui64) > 0))
        SetDepthMode(0);
    SetDepthMode((pprop->flags & 0x100000000ui64) > 0 ? 3 : 1);
    if (uitechniqueID - 4 <= 1 && BSShaderManager_St_uiCameraInWaterState != 0) {
        RendererState &state = CurrentState();
        if (state.stencilMode != 0x26 || state.stencilRef != 0xff) {
            state.dirty |= 4;
            state.stencilMode = 0x26;
            state.stencilRef = 0xff;
        }
    }
    BSGraphics_CheckCurrentThread();
    if (vertex->buffer)
        BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, vertex->buffer, 0);
    if (pixel->buffer)
        BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, pixel->buffer, 0);
    BSGraphics_CheckCurrentThread();
    RendererState &bindings = CurrentState();
    if (vertex->buffer != bindings.vertexConstants) {
        BSGraphics_pContext->methods->VSSetConstantBuffers(BSGraphics_pContext, 2, 1, &vertex->buffer);
        bindings.vertexConstants = vertex->buffer;
    }
    if (pixel->buffer != bindings.pixelConstants) {
        BSGraphics_pContext->methods->PSSetConstantBuffers(BSGraphics_pContext, 2, 1, &pixel->buffer);
        bindings.pixelConstants = pixel->buffer;
    }
}
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
