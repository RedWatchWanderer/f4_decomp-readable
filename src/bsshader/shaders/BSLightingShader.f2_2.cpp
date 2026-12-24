// Functions of bsshader/shaders/BSLightingShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiTransform.h"

// @f4 0x14289dd10
namespace ns_BSLightingShader_SetupGeometry {
namespace DirectX {
struct XMMATRIX {
    __m128 r[4];
};
struct XMFLOAT4X4 {
    float m[4][4];
};
} // namespace DirectX
using DirectX::XMMATRIX;
using DirectX::XMFLOAT4X4;

struct Float4x3 {
    __m128 r[3];
};
static __forceinline XMMATRIX XMLoadFloat4x4(const XMFLOAT4X4 *source) {
    XMMATRIX m;
    m.r[0] = _mm_loadu_ps(source->m[0]);
    m.r[1] = _mm_loadu_ps(source->m[1]);
    m.r[2] = _mm_loadu_ps(source->m[2]);
    m.r[3] = _mm_loadu_ps(source->m[3]);
    return m;
}
static __forceinline void StoreTransposed(Float4x3 &dest, const XMMATRIX &m) {
    __m128 t1 = _mm_shuffle_ps(m.r[0], m.r[1], 0x44);
    __m128 t3 = _mm_shuffle_ps(m.r[0], m.r[1], 0xee);
    __m128 t2 = _mm_shuffle_ps(m.r[2], m.r[3], 0x44);
    __m128 t4 = _mm_shuffle_ps(m.r[2], m.r[3], 0xee);
    XMMATRIX result;
    result.r[0] = _mm_shuffle_ps(t1, t2, 0x88);
    result.r[1] = _mm_shuffle_ps(t1, t2, 0xdd);
    result.r[2] = _mm_shuffle_ps(t3, t4, 0x88);
    result.r[3] = _mm_shuffle_ps(t3, t4, 0xdd);
    dest.r[0] = result.r[0];
    dest.r[1] = result.r[1];
    dest.r[2] = result.r[2];
}

class BSMultiIndexTriShape;
class BSGeometry;
struct BSGeometryVtbl {
    void *methods[64];
    BSMultiIndexTriShape *(*AsMultiIndexTriShape)(BSGeometry *);
};
struct NiAlphaProperty {
    char propertyData[0x2a];
    unsigned char alphaTestRef;
};
class BSGeometry {
public:
    BSGeometryVtbl *vtbl;
    char objectData[0x68];
    NiTransform world;
    char boundData[0x80];
    NiAlphaProperty *alphaProperty;
    BSMultiIndexTriShape *AsMultiIndexTriShape() { return vtbl->AsMultiIndexTriShape(this); }
};
class BSMultiIndexTriShape : public BSGeometry {
public:
    char shapeData[0x17c - 0x140];
    XMFLOAT4X4 projection;
};
struct BSFadeNode {
    char nodeData[0x13c];
    float currentFade;
    char fadeData[0x1a0 - 0x140];
    float currentDecalFade;
};
struct BSLightingShaderMaterial {
    char materialData[0x88];
    float specularPower;
    float subsurfaceRolloff;
    char lightingData[0x170 - 0x90];
    float landOffsetX, landOffsetY;
};
class BSLightingShaderProperty {
public:
    char propertyData[0x28];
    float alpha;
    int lastRenderPassState;
    unsigned __int64 flags;
    char passData[0x10];
    BSFadeNode *fadeNode;
    char effectData[8];
    BSLightingShaderMaterial *material;
    char lightingData[0xd4 - 0x60];
    unsigned int forcedDarkness;
    bool GetFlag(unsigned bit) const { return (flags & (1ui64 << bit)) > 0; }
};
class BSRenderPass {
public:
    char linkAndShader[0x10];
    BSLightingShaderProperty *property;
    BSGeometry *geometry;
    char passData[0x4c - 0x20];
    unsigned char accumulationHint;
    unsigned char extraParam;
    unsigned char lodMode;
    bool IsSingleLevel() const { return (lodMode & 0x80u) > 0; }
    unsigned char passPad;
    unsigned char numLights;
};
struct ShaderLayout {
    char shaderData[0x58];
    unsigned char slots[0x28];
};
namespace BSGraphics {
class VertexShader : public ShaderLayout {};
class PixelShader : public ShaderLayout {};
enum ConstantGroupLevel { PerGeometry = 2 };
class ConstantGroup {
public:
    void *buffer;
    float *data;
};
void CheckCurrentThread();
} // namespace BSGraphics
using BSGraphics::ConstantGroup;

struct RendererState {
    unsigned dirty;
    char shaderState[0xa4];
    unsigned alphaBlendWrite;
    unsigned stencilMode;
    unsigned stencilPad;
    unsigned stencilRef;
    unsigned rasterPad;
    unsigned depthBias;
    char resourceState[0x630 - 0xc0];
    void *vertexConstants;
    void *otherBuffers[2];
    void *pixelConstants;
};
namespace BSGraphics {
class Context {
public:
    ConstantGroup &GetConstantBuffer(VertexShader *, ConstantGroupLevel);
    ConstantGroup &GetConstantBuffer(PixelShader *, ConstantGroupLevel);
    char deviceData[0x1b70];
    RendererState state;
};
} // namespace BSGraphics
struct MappedResource {
    void *data;
    unsigned rowPitch, depthPitch;
};
struct Device;
typedef void (*BindBuffers)(Device *, unsigned, unsigned, void *const *);
struct DeviceMethods {
    void *baseMethods[7];
    BindBuffers VSSetConstantBuffers;
    void *drawMethods[6];
    long (*Map)(Device *, void *, unsigned, unsigned, unsigned, MappedResource *);
    void (*Unmap)(Device *, void *, unsigned);
    BindBuffers PSSetConstantBuffers;
};
struct Device {
    DeviceMethods *methods;
};

extern BSGraphics::Context *BSGraphics_pDefaultContext;
extern __declspec(thread) BSGraphics::Context *BSGraphics_pCurContext;
extern __declspec(thread) Device *BSGraphics_pContext;
extern BSGraphics::VertexShader *BSShader_pCurrentVertexShader;
extern BSGraphics::PixelShader *BSShader_pCurrentPixelShader;
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp_2[4];
extern Float4x3 BSGraphics_Renderer_GetShaderConstantPointer_tmp;

class BSUtilities {
public:
    static void GetInverseWorldMatrix(const NiTransform &aWorld, bool abSkinned, XMMATRIX &aOut);
};
namespace BSLightingShaderPixelConstants {
unsigned int GetSize(unsigned int auiIndex, unsigned int auiTechnique);
}
namespace {
void GenerateProjectionMatrix(const NiTransform &aObjectWorldTrans, XMMATRIX &arOutProjection, bool abModelSpace);
}

static inline RendererState &CurrentState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}
static inline void MapGroup(ConstantGroup *group) {
    if (group->buffer) {
        MappedResource mapped;
        BSGraphics_pContext->methods->Map(BSGraphics_pContext, group->buffer, 0, 4, 0, &mapped);
        group->data = static_cast<float *>(mapped.data);
    }
}
static __forceinline float *PixelParam(ConstantGroup *group, unsigned index) {
    unsigned char slot = BSShader_pCurrentPixelShader->slots[index];
    return slot != 255 ? group->data + slot : BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
}
static __forceinline Float4x3 &VertexMatrixParam(ConstantGroup *group, unsigned index) {
    unsigned char slot = BSShader_pCurrentVertexShader->slots[index];
    return slot != 255 ? *reinterpret_cast<Float4x3 *>(group->data + slot) : BSGraphics_Renderer_GetShaderConstantPointer_tmp;
}

class BSShader {
public:
    virtual void SetupGeometry(BSRenderPass *apCurrentPass);
    char shaderData[0x110];
};
class BSLightingShader : public BSShader {
public:
    unsigned int uiCurrentDecl;
    unsigned int uiCurrentTechniqueID;
protected:
    enum Space { ModelSpace, WorldSpace };
    static void GeometrySetupConstantWorld(ConstantGroup *apPerGeometryVS, const NiTransform &aWorld);
    static void GeometrySetupConstantLandBlendParams(
        ConstantGroup *apPerGeometryVS, const NiPoint3 &aTranslate, float afOffsetX, float afOffsetY);
    static void GeometrySetupConstantTreeParams(
        ConstantGroup *apPerGeometryVS, BSLightingShaderProperty *apProperty);
    static void GeometrySetupConstantWorldViewProj(ConstantGroup *apPerGeometryVS, const NiTransform &aWorld);
    static void GeometrySetupConstantDirectionalLight(
        ConstantGroup *apPerGeometryPS, BSRenderPass *apPass, XMMATRIX &aInvworld, Space aeSpace);
    static void GeometrySetupConstantEmit(ConstantGroup *apPerGeometryPS, BSLightingShaderProperty *apProperty);
    static void GeometrySetupConstantPointLights(
        ConstantGroup *apPerGeometryPS, BSRenderPass *apPass, XMMATRIX &aInvworld, int aiNumPointLights,
        int aiNumShadowPointLights, float afWorldScale, Space aeSpace);
    static void GeometrySetupConstantProjectedUVData(
        ConstantGroup *apPerGeometryPS, BSMultiIndexTriShape *apTriShape, BSLightingShaderProperty *apProperty);
    static void GeometrySetupConstantEyePosition(
        ConstantGroup *apPerGeometryVS, XMMATRIX &aInvworld, Space aeSpace);
public:
    virtual void SetupGeometry(BSRenderPass *apCurrentPass);
};

// src: PC_PDB_2019 0x14289dd10
void BSLightingShader::SetupGeometry(BSRenderPass *apCurrentPass) {
    BSGeometry *pGeometry = apCurrentPass->geometry;
    BSLightingShaderProperty *pProperty = apCurrentPass->property;
    const NiTransform &kWorld = pGeometry->world;
    Space eSpace = static_cast<Space>(!((uiCurrentTechniqueID >> 1) & 1));
    BSGraphics::VertexShader *vertexShader = BSShader_pCurrentVertexShader;
    BSGraphics::CheckCurrentThread();
    ConstantGroup *pPerGeometryVS = &BSGraphics_pCurContext->GetConstantBuffer(vertexShader, BSGraphics::PerGeometry);
    MapGroup(pPerGeometryVS);
    BSGraphics::PixelShader *pixelShader = BSShader_pCurrentPixelShader;
    BSGraphics::CheckCurrentThread();
    ConstantGroup *pPerGeometryPS = &BSGraphics_pCurContext->GetConstantBuffer(pixelShader, BSGraphics::PerGeometry);
    MapGroup(pPerGeometryPS);

    switch ((uiCurrentTechniqueID >> 8) & 0x3f) {
    case 1:
    case 11:
    case 16:
        if (!(uiCurrentTechniqueID & 2))
            GeometrySetupConstantWorld(pPerGeometryVS, pGeometry->world);
        *reinterpret_cast<unsigned int *>(PixelParam(pPerGeometryPS, 6)) = pProperty->forcedDarkness;
        eSpace = ModelSpace;
        break;
    case 8:
    case 19:
        GeometrySetupConstantLandBlendParams(pPerGeometryVS, pGeometry->world.m_Translate, pProperty->material->landOffsetX,
                      pProperty->material->landOffsetY);
        break;
    case 9:
    case 13:
    case 15:
    case 18:
        GeometrySetupConstantWorld(pPerGeometryVS, kWorld);
        break;
    case 12:
        if (!(uiCurrentTechniqueID & 0x20))
            GeometrySetupConstantTreeParams(pPerGeometryVS, pProperty);
        break;
    }

    if (!(uiCurrentTechniqueID & 2))
        GeometrySetupConstantWorldViewProj(pPerGeometryVS, kWorld);

    XMMATRIX d3dInvWorld;
    BSUtilities::GetInverseWorldMatrix(kWorld, false, d3dInvWorld);
    GeometrySetupConstantDirectionalLight(pPerGeometryPS, apCurrentPass, d3dInvWorld, eSpace);

    bool bSingleLevel = apCurrentPass->IsSingleLevel();
    float *pAlpha = PixelParam(pPerGeometryPS, 6);
    pAlpha[2] = pProperty->alpha;
    if (bSingleLevel)
        pAlpha[2] *= pProperty->fadeNode->currentFade;
    pAlpha = PixelParam(pPerGeometryPS, 6);
    float fAlpha = pProperty->alpha;
    if (apCurrentPass->IsSingleLevel())
        fAlpha *= pProperty->fadeNode->currentFade;
    pAlpha[2] = fAlpha;

    GeometrySetupConstantEmit(pPerGeometryPS, pProperty);

    BSLightingShaderMaterial *pMaterial = pProperty->material;
    if (BSShader_pCurrentPixelShader->slots[14] != 255) {
        BSLightingShaderPixelConstants::GetSize(14, 0);
        float *pSpecular = PixelParam(pPerGeometryPS, 14);
        float fPower = pMaterial->specularPower;
        if (fPower > 0.0f || fPower < 1.0f)
            fPower = 1.0f;
        pSpecular[0] = fPower;
        float fRolloff = 0.0f;
        if (pProperty->GetFlag(0))
            fRolloff = pMaterial->subsurfaceRolloff;
        pSpecular[1] = fRolloff;
        pSpecular[2] = fPower;
        pSpecular[3] = 1.0f;
    }

    int iNumLights = apCurrentPass->numLights - 1;
    if (iNumLights > 0) {
        float fWorldScale = kWorld.m_fScale;
        unsigned int uiTechnique = (uiCurrentTechniqueID >> 8) & 0x3f;
        if (uiTechnique == 1 || uiTechnique == 16)
            fWorldScale = 1.0f;
        GeometrySetupConstantPointLights(pPerGeometryPS, apCurrentPass, d3dInvWorld, iNumLights, 0, fWorldScale, eSpace);
    } else {
        PixelParam(pPerGeometryPS, 1)[3] = 0.0f;
    }

    float *pAlphaTest = PixelParam(pPerGeometryPS, 8);
    NiAlphaProperty *pAlphaProperty = apCurrentPass->geometry->alphaProperty;
    if (pAlphaProperty) {
        float fRef = pAlphaProperty->alphaTestRef * 0.003921568859368563f + 0.0039215292781591415f;
        if (pAlphaProperty->alphaTestRef == 4)
            fRef += 0.003921568859368563f;
        *pAlphaTest = fRef;
    } else {
        *pAlphaTest = 0.0f;
    }

    if (uiCurrentTechniqueID & 8) {
        if (pGeometry->AsMultiIndexTriShape()) {
            XMMATRIX kProjection = XMLoadFloat4x4(&static_cast<BSMultiIndexTriShape *>(pGeometry)->projection);
            StoreTransposed(VertexMatrixParam(pPerGeometryVS, 25), kProjection);
            GeometrySetupConstantProjectedUVData(pPerGeometryPS, static_cast<BSMultiIndexTriShape *>(pGeometry), pProperty);
        } else {
            XMMATRIX ktextureProj;
            GenerateProjectionMatrix(kWorld, ktextureProj, ((uiCurrentTechniqueID >> 8) & 0x3f) == 1);
            StoreTransposed(VertexMatrixParam(pPerGeometryVS, 25), ktextureProj);
            GeometrySetupConstantProjectedUVData(pPerGeometryPS, 0, pProperty);
        }
    }

    if (pProperty->GetFlag(36)) {
        RendererState &state = CurrentState();
        if (state.depthBias != 0) {
            state.dirty |= 8;
            state.depthBias = 0;
        }
    }

    GeometrySetupConstantEyePosition(pPerGeometryVS, d3dInvWorld, eSpace);

    if (apCurrentPass->accumulationHint == 10) {
        BSFadeNode *pFadeNode = pProperty->fadeNode;
        float fFade = apCurrentPass->IsSingleLevel() ? pFadeNode->currentFade : pFadeNode->currentDecalFade;
        unsigned int uiRef = static_cast<unsigned char>(static_cast<unsigned int>(fFade * 31.0f));
        RendererState &state = CurrentState();
        if (state.stencilMode != 11 || state.stencilRef != uiRef) {
            state.dirty |= 4;
            state.stencilMode = 11;
            state.stencilRef = uiRef;
        }
    }
    if (!pProperty->GetFlag(32)) {
        RendererState &state = CurrentState();
        if (state.alphaBlendWrite != 1) {
            state.dirty |= 4;
            state.alphaBlendWrite = 1;
        }
    }
    if (!pProperty->GetFlag(31)) {
        RendererState &state = CurrentState();
        if (state.alphaBlendWrite != 0) {
            state.dirty |= 4;
            state.alphaBlendWrite = 0;
        }
    }

    BSGraphics::CheckCurrentThread();
    if (pPerGeometryVS->buffer)
        BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, pPerGeometryVS->buffer, 0);
    if (pPerGeometryPS->buffer)
        BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, pPerGeometryPS->buffer, 0);
    BSGraphics::CheckCurrentThread();
    RendererState &bindings = CurrentState();
    if (pPerGeometryVS->buffer != bindings.vertexConstants) {
        BSGraphics_pContext->methods->VSSetConstantBuffers(BSGraphics_pContext, 2, 1, &pPerGeometryVS->buffer);
        bindings.vertexConstants = pPerGeometryVS->buffer;
    }
    if (pPerGeometryPS->buffer != bindings.pixelConstants) {
        BSGraphics_pContext->methods->PSSetConstantBuffers(BSGraphics_pContext, 2, 1, &pPerGeometryPS->buffer);
        bindings.pixelConstants = pPerGeometryPS->buffer;
    }
}
}   // namespace ns_BSLightingShader_SetupGeometry
