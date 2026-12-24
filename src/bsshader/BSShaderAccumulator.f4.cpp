// Functions of bsshader/BSShaderAccumulator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <string.h>

// @f4 0x14282cc00
namespace ns_BSShaderAccumulator_ctor {
// src: PC_PDB_2019 0x14282cc00

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            if (apObject) apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class NiColorA {
public:
    NiColorA(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f, float fA = 0.0f) : r(fR), g(fG), b(fB), a(fA) {}

    float r;
    float g;
    float b;
    float a;
};

class NiPoint3A : public NiPoint3 {
public:
    NiPoint3A& operator=(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; return *this; }

    float w;
};

extern NiPoint3 NiPoint3_ZERO_2;

class BSLight : public NiRefObject {
};

class ShadowSceneNode;

class NiAlphaAccumulator {
public:
    NiAlphaAccumulator();
    virtual ~NiAlphaAccumulator();

    unsigned char pad08[0x58 - 8];
};

enum BATCHRENDERER_CREATION_MODE {};

class BSBatchRenderer {
public:
    BSBatchRenderer(unsigned int auiMode);

    void* pFirst;
    unsigned char pad[0x548 - 0xd0];
};

namespace BSShaderManager {
    enum etRenderMode {};
}

struct SunOcclusionTest {
    SunOcclusionTest() { Reset(); }
    void Reset() { pQuery = 0; bActive = false; pGeometry = 0; uiPixels = 0; }

    void* pQuery;        // 0x0
    void* pGeometry;     // 0x8
    unsigned int uiPixels;   // 0x10
    bool bActive;        // 0x14
};

class BSShaderAccumulator : public NiAlphaAccumulator {
public:
    BSShaderAccumulator(BATCHRENDERER_CREATION_MODE aeBatchRendererCreationType);
    virtual ~BSShaderAccumulator();

    unsigned int uiSunPixelCount;                 // 0x58
    bool bWaitingForSunQueury;                    // 0x5c
    float fPercentSunOccludedStored;              // 0x60
    SunOcclusionTest pSunTests[3];                // 0x68
    bool b1stPerson;                              // 0xb0
    bool bZPrePass;                               // 0xb1
    NiColorA kSilhouetteColor;                    // 0xb4
    bool bRenderDecals;                           // 0xc4
    BSBatchRenderer BatchRenderer;                // 0xc8
    unsigned int uicurrentPass;                   // 0x548
    unsigned int icurrentBucket;                  // 0x54c
    bool bcurrentActiveA;                         // 0x550
    ShadowSceneNode* pActiveShadowSceneNode;      // 0x558
    BSShaderManager::etRenderMode eRenderMode;    // 0x560
    NiPointer<BSLight> spShadowLight;             // 0x568
    NiPoint3A kEyePosition;                       // 0x570
    unsigned int uiDepthPassIndex;                // 0x580
};

BSShaderAccumulator::BSShaderAccumulator(BATCHRENDERER_CREATION_MODE aeBatchRendererCreationType)
    : BatchRenderer(aeBatchRendererCreationType), uicurrentPass(0), icurrentBucket(0), bcurrentActiveA(false),
      pActiveShadowSceneNode(0), uiDepthPassIndex(0)
{
    MemoryContextScope kContext(0x1e);
    b1stPerson = false;
    bZPrePass = false;
    bWaitingForSunQueury = false;
    uiSunPixelCount = 0;
    fPercentSunOccludedStored = 1.0f;
    pSunTests[0].Reset();
    pSunTests[1].Reset();
    pSunTests[2].Reset();
    eRenderMode = (BSShaderManager::etRenderMode)0;
    spShadowLight = 0;
    bRenderDecals = true;
    kSilhouetteColor.r = 0.3f;
    kSilhouetteColor.g = 0.3f;
    kSilhouetteColor.b = 0.3f;
    kSilhouetteColor.a = 1.0f;
    kEyePosition = NiPoint3_ZERO_2;
}
}   // namespace ns_BSShaderAccumulator_ctor

// @f4 0x14282ebb0
namespace ns_BSShaderAccumulator_DoSunOcclusionQueury {
class BSBatchRenderer;
class BSGeometry;
class BSRenderPass;
class BSShaderAccumulator;
class NiCamera;
namespace BSGraphics {
class OcclusionQuery;
class Renderer;
class State;
}
namespace BSGraphics {
class Renderer {
public:
    BSGraphics::OcclusionQuery * CreateOcclusionQuery();
};
class State {
public:
    void SetCameraData(NiCamera const *, bool, float, float);
};
}
class BSBatchRenderer {
public:
    static bool RenderPassImmediately(BSRenderPass *, unsigned int, bool);
    static void EndPass();
};
class BSShaderAccumulator {
public:
    void DoSunOcclusionQueury(BSGeometry * apSunGeometry, unsigned int aiTestNumber, NiCamera * apCamera);
};

extern uint8_t BSGraphics_gRenderer;
extern uint8_t BSGraphics_gState;
extern uint8_t * BSSkyShader_pInstance;
extern __declspec(thread) uint32_t etMemContextS_2;

uint8_t BSGraphics_Renderer_BeginOcclusionQuery(uint8_t *, uint8_t *);
uint8_t BSGraphics_Renderer_EndOcclusionQuery(uint8_t *, uint8_t *);

uint8_t BSRenderPass_ctor_BSShader_BSShaderProperty_BSGeometry_u_int_u_char_BSLight(uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint32_t, uint8_t, uint8_t * *);
void BSRenderPass_dtor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x14282ebb0
void BSShaderAccumulator::DoSunOcclusionQueury(BSGeometry * apSunGeometry, unsigned int aiTestNumber, NiCamera * apCamera)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apSunGeometry;
    uint8_t * a3 = (uint8_t *)apCamera;
    uint8_t *v3;
    uint64_t v4;
    uint8_t s88[96];

    MemoryContextScope ctx0(0x5a);
    if ((self[0x5c] != (uint8_t)0x0) || (3 <= aiTestNumber)) {
        return;
    }
    v4 = (uint64_t)aiTestNumber;
    if (self[v4 * 0x18 + 0x7c] != (uint8_t)0x0) {
        return;
    }
    v3 = *(uint8_t **)(self + v4 * 0x18 + 0x68);
    if (v3 == (uint8_t *)0x0) {
        v3 = ((uint8_t *)(((BSGraphics::Renderer *)((uint8_t *)&BSGraphics_gRenderer))->CreateOcclusionQuery()));
        *(uint8_t **)(self + v4 * 0x18 + 0x68) = v3;
    }
    if (v3 == (uint8_t *)0x0) {
        *(bool *)(self + v4 * 0x18 + 0x7c) = false;
        *(uint32_t *)(self + v4 * 0x18 + 0x78) = 0;
        *(uint32_t *)(self + v4 * 0x18 + 0x70) = 0;
        return;
    }
    BSGraphics_Renderer_BeginOcclusionQuery(&BSGraphics_gRenderer,v3);
    ((BSGraphics::State *)((uint8_t *)&BSGraphics_gState))->SetCameraData((NiCamera const *)(a3), false, 0.0f, 1.0f);
    BSRenderPass_ctor_BSShader_BSShaderProperty_BSGeometry_u_int_u_char_BSLight(s88,BSSkyShader_pInstance,*(uint8_t **)(a1 + 0x138),a1,0,'\0', (uint8_t **)0x0);
    BSBatchRenderer::RenderPassImmediately((BSRenderPass *)(s88), 0, false);
    BSBatchRenderer::EndPass();
    BSGraphics_Renderer_EndOcclusionQuery(&BSGraphics_gRenderer,v3);
    *(uint32_t *)(self + v4 * 0x18 + 0x78) = 0;
    self[v4 * 0x18 + 0x7c] = (uint8_t)0x1;
    BSRenderPass_dtor(s88);
}
}   // namespace ns_BSShaderAccumulator_DoSunOcclusionQueury

// @f4 0x14282f480
namespace ns_BSShaderAccumulator_RenderStencilAboveWater {
class BSShader;
class BSShaderProperty;
class BSGeometry;
class BSLight;

class BSRenderPass
{
public:
    BSRenderPass(BSShader* apShader, BSShaderProperty* apProperty, BSGeometry* apGeometry, unsigned int auiPassEnum,
                 unsigned char aucLODMode, BSLight** appLights);
    ~BSRenderPass();

    char pad00[0x48];
    uint32_t uiPassEnum;    // 0x48
    char pad4c[0x14];
};

namespace BSGraphics {
enum SetRenderTargetMode { SRTM_DEFAULT };
class RenderTargetManager
{
public:
    void SetCurrentDepthStencilTarget(int aiTarget, SetRenderTargetMode aeMode, int aiIndex, bool abCopy);
};
}

class BSBatchRenderer
{
public:
    static bool RenderPassImmediately(BSRenderPass* apPass, unsigned int auiPassEnum, bool abAlphaTest);
    static void EndPass();
};

struct ShaderManagerLike
{
    char pad[0x40];
    BSGeometry* pGeometry;
};

struct RenderStateLike
{
    uint32_t dirtyFlags;
    char pad[0xa4];
    uint32_t mode;
};

struct RenderContextLike
{
    char pad[0x1b70];
    RenderStateLike state;
};

extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern ShaderManagerLike* ImageSpaceManager_pInstance;
extern BSShader* BSUtilityShader_pInstance;
extern __declspec(thread) RenderContextLike* BSGraphics_pCurContext;
extern RenderContextLike* BSGraphics_pDefaultContext;

class BSShaderAccumulator
{
public:
    void RenderStencilAboveWater();
};

// src: PC_PDB_2019 0x14282f480
void BSShaderAccumulator::RenderStencilAboveWater()
{
    BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(1, (BSGraphics::SetRenderTargetMode)2, 0, false);
    BSRenderPass temppass(BSUtilityShader_pInstance, 0, ImageSpaceManager_pInstance->pGeometry, 0x1202, 0, 0);
    BSBatchRenderer::RenderPassImmediately(&temppass, temppass.uiPassEnum, false);
    BSBatchRenderer::EndPass();
    RenderStateLike& s = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
    if (s.mode != 3) {
        s.dirtyFlags |= 4;
        s.mode = 3;
    }
}
}   // namespace ns_BSShaderAccumulator_RenderStencilAboveWater
