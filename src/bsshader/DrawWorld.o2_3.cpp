// Functions of bsshader/DrawWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <DirectXMath.h>

// @f4 0x142850310
namespace ns_DrawWorld_DoSunShadowLightAccumulate {
extern bool DrawWorld_bShadows;
bool CullingJob_QBatchEnabled();

// True only when the base check passes and the global switch is on.
bool DrawWorld_DoSunShadowLightAccumulate()
{
    return CullingJob_QBatchEnabled() && DrawWorld_bShadows;
}
}   // namespace ns_DrawWorld_DoSunShadowLightAccumulate

// @f4 0x142850340
namespace ns_DrawWorld_AccumulateSunShadowLightImpl {
extern bool DrawWorld_bShadows;
extern void* BSShaderManager_St[];
extern char DrawWorld_kCullingGroup[];
bool CullingJob_QBatchEnabled();
void BSShadowDirectionalLight_AccumulateFromLists(void* target, void* data);

// When CullingJob_QBatchEnabled holds and the flag at 0x1438c938c is set, runs BSShadowDirectionalLight_AccumulateFromLists on the manager's +0x208 member.
void DrawWorld_AccumulateSunShadowLightImpl()
{
    if (CullingJob_QBatchEnabled() && DrawWorld_bShadows) {
        BSShadowDirectionalLight_AccumulateFromLists(*reinterpret_cast<void**>(static_cast<char*>(BSShaderManager_St[0]) + 0x208), DrawWorld_kCullingGroup);
    }
}
}   // namespace ns_DrawWorld_AccumulateSunShadowLightImpl

// @f4 0x142850380
namespace ns_DrawWorld_AccumulateSunShadowLight {
uint64_t CullingJob_QBatchEnabled();
uint64_t BSShadowDirectionalLight_AccumulateFromLists(uint64_t, uint64_t);
class DispatchInterface_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint8_t DrawWorld_bShadows;
extern uint64_t BSShaderManager_St;
extern unsigned char DrawWorld_kCullingGroup[];
extern uint64_t DrawWorld_pVisCamera;

void DrawWorld_AccumulateSunShadowLight()
{
    const uint64_t callResult1 = CullingJob_QBatchEnabled();
    if (static_cast<uint8_t>(callResult1) == 0) {
        const uint64_t callResult2 = CullingJob_QBatchEnabled();
        if (static_cast<uint8_t>(callResult2) == 0) {
            return;
        }
        const uint8_t value3 = DrawWorld_bShadows;
        if (value3 == 0) {
            return;
        }
        const uint64_t value4 = BSShaderManager_St;
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0x208);
        BSShadowDirectionalLight_AccumulateFromLists(value5, reinterpret_cast<uintptr_t>(DrawWorld_kCullingGroup));
        return;
    }
    const uint8_t value2 = DrawWorld_bShadows;
    if (value2 == 0) {
        const uint64_t callResult2 = CullingJob_QBatchEnabled();
        if (static_cast<uint8_t>(callResult2) == 0) {
            return;
        }
        const uint8_t value4 = DrawWorld_bShadows;
        if (value4 == 0) {
            return;
        }
        const uint64_t value5 = BSShaderManager_St;
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + 0x208);
        BSShadowDirectionalLight_AccumulateFromLists(value6, reinterpret_cast<uintptr_t>(DrawWorld_kCullingGroup));
        return;
    }
    const uint64_t value3 = BSShaderManager_St;
    const uint64_t value4 = DrawWorld_pVisCamera;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3 + 0x208);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_2e*>(value5)->Invoke(value4);
    const uint64_t callResult3 = CullingJob_QBatchEnabled();
    if (static_cast<uint8_t>(callResult3) == 0) {
        return;
    }
    const uint8_t value9 = DrawWorld_bShadows;
    if (value9 == 0) {
        return;
    }
    const uint64_t value10 = BSShaderManager_St;
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(value10 + 0x208);
    BSShadowDirectionalLight_AccumulateFromLists(value11, reinterpret_cast<uintptr_t>(DrawWorld_kCullingGroup));
    return;
}
}   // namespace ns_DrawWorld_AccumulateSunShadowLight

// @f4 0x1428503f0
namespace ns_DrawWorld_MainRenderSetup {
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class NiFrustum;

// src: PC_PDB_2019 (class name)
struct NiRect {
    NiRect(float l, float r, float t, float b) : left(l), right(r), top(t), bottom(b) {}

    float left;
    float right;
    float top;
    float bottom;
};

// src: PC_PDB_2019 (class name)
class NiCamera {
public:
    void SetViewFrustum(const NiFrustum& frustum);

    uint8_t unk000[0x70];
    NiPoint3 kWorldRow0;          // m_kWorld.m_Rotate, first row
    uint8_t unk07C[0xa0 - 0x7c];
    NiPoint3 kWorldTranslate;     // m_kWorld.m_Translate
    uint8_t unk0AC[0x160 - 0xac];
    uint8_t kViewFrustum[0x184 - 0x160];
    NiRect kPort;
};

namespace BSGraphics {
    enum SetRenderTargetMode {
    };

    // src: PC_PDB_2019 (class name)
    class RenderTargetManager {
    public:
        void SetCurrentRenderTarget(int slot, int target, SetRenderTargetMode mode);
        void SetCurrentDepthStencilTarget(int target, SetRenderTargetMode mode, int slice, bool readOnly);
        void SetCurrentViewportDefault();
    };

    // src: PC_PDB_2019 (class name)
    class State {
    public:
        void CacheCameraData(const NiCamera* camera, bool current);
        void UpdateAllPreviousFrameCameraData();
        void SetCameraData(const NiCamera* camera, bool current, float a, float b);
    };

    // src: PC_PDB_2019 (class name)
    class Renderer {
    public:
        void Flush();
    };
}

class NiAccumulator;

// src: PC_PDB_2019 (class name)
class BSGeometryListCullingProcess {
public:
    void RegisterCollectedGeometry(NiAccumulator* accumulator) const;
};

// src: PC_PDB_2019 (class name)
class BSThreadStagesManager {
public:
    static void SetThreadStage(unsigned int stage);
};

namespace DrawWorld {
    void Move1stPersonToOrigin();
    void AccumulateSunShadowLight();
    void MainRenderSetup();
}

// The accumulator's layout: only the fields this unit writes.  Reasoned layout.
class BSShaderAccumulator {
public:
    uint8_t unk000[0x10];
    void* pRenderPass;
    uint8_t unk018[0x560 - 0x18];
    int iRenderMode;
};

struct DrawWorldSettings {
    uint8_t unk000[0x227];
    bool bFlag227;
};

extern char BSGraphics_gRenderTargetManager[];     // BSGraphics::RenderTargetManager singleton storage
extern char BSGraphics_gState[];     // BSGraphics::State singleton storage
extern char BSGraphics_gRenderer[];     // BSGraphics::Renderer singleton storage
extern bool BSShaderManager_St_bDeferredRGBEmit;
extern bool DrawWorld_b1stPersonEnable;
extern unsigned int DrawWorld_ui1stPersonThreadStage;
extern bool BSGraphics_gState_bLetterbox;
extern NiCamera* DrawWorld_sp1stPersonCamera;
extern const float real_3f800000;
extern DrawWorldSettings* DrawWorld_pShadowSceneNode;
extern BSShaderAccumulator* DrawWorld_spDrawWorldAccum;
extern BSShaderAccumulator* DrawWorld_spDraw1stPersonAccum;
extern void* DrawWorld_pVisCamera;
extern BSGeometryListCullingProcess* DrawWorld_pDrawWorldGeomListCullProc0;
extern BSGeometryListCullingProcess* DrawWorld_pDrawWorldGeomListCullProc1;
extern bool DrawWorld_b1stPersonInWorld;
extern NiCamera* DrawWorld_pCamera;
extern float DrawWorld_kCurrentWorldLoc;
extern float DrawWorld_kCurrentWorldLoc_y;
extern float DrawWorld_kCurrentWorldLoc_z;
extern float DrawWorld_kCurrentWorldDir;
extern float DrawWorld_kCurrentWorldDir_y;
extern float DrawWorld_kCurrentWorldDir_z;
extern float DrawWorld_kPreviousWorldLoc;
extern float DrawWorld_kPreviousWorldLoc_y;
extern float DrawWorld_kPreviousWorldLoc_z;
extern float DrawWorld_kPreviousWorldDir;
extern float DrawWorld_kPreviousWorldDir_y;
extern float DrawWorld_kPreviousWorldDir_z;
extern float DrawWorld_fFullNear;
extern float DrawWorld_fFullFar;
extern NiCamera* BSShaderManager_spCamera;

// src: PC_PDB_2019 0x1428503f0
void DrawWorld::MainRenderSetup()
{
    BSGraphics::RenderTargetManager* targets = reinterpret_cast<BSGraphics::RenderTargetManager*>(BSGraphics_gRenderTargetManager);
    targets->SetCurrentRenderTarget(0, 0x1a, static_cast<BSGraphics::SetRenderTargetMode>(3));
    targets->SetCurrentRenderTarget(1, 0x1b, static_cast<BSGraphics::SetRenderTargetMode>(3));
    targets->SetCurrentRenderTarget(2, 0x1d, static_cast<BSGraphics::SetRenderTargetMode>(3));
    targets->SetCurrentRenderTarget(3, 0x1e, static_cast<BSGraphics::SetRenderTargetMode>(0));
    if (BSShaderManager_St_bDeferredRGBEmit) {
        targets->SetCurrentRenderTarget(4, 0x1f, static_cast<BSGraphics::SetRenderTargetMode>(3));
    }
    targets->SetCurrentRenderTarget(5, 0x20, static_cast<BSGraphics::SetRenderTargetMode>(3));
    targets->SetCurrentDepthStencilTarget(1, static_cast<BSGraphics::SetRenderTargetMode>(0), 0, true);
    targets->SetCurrentViewportDefault();
    if (DrawWorld_b1stPersonEnable) {
        Move1stPersonToOrigin();
    } else {
        BSThreadStagesManager::SetThreadStage(DrawWorld_ui1stPersonThreadStage);
    }
    if (BSGraphics_gState_bLetterbox) {
        DrawWorld_sp1stPersonCamera->kPort = NiRect(0.0f, real_3f800000, real_3f800000, 0.0f);
    }
    if (DrawWorld_pShadowSceneNode->bFlag227) {
        DrawWorld_spDrawWorldAccum->iRenderMode = 13;
        DrawWorld_spDraw1stPersonAccum->iRenderMode = 13;
    }
    DrawWorld_spDrawWorldAccum->pRenderPass = DrawWorld_pVisCamera;
    DrawWorld_pDrawWorldGeomListCullProc0->RegisterCollectedGeometry(reinterpret_cast<NiAccumulator*>(DrawWorld_spDrawWorldAccum));
    DrawWorld_pDrawWorldGeomListCullProc1->RegisterCollectedGeometry(reinterpret_cast<NiAccumulator*>(DrawWorld_spDrawWorldAccum));
    AccumulateSunShadowLight();
    if (DrawWorld_b1stPersonInWorld) {
        DrawWorld_sp1stPersonCamera->SetViewFrustum(*reinterpret_cast<const NiFrustum*>(DrawWorld_pCamera->kViewFrustum));
    }
    BSGraphics::State* state = reinterpret_cast<BSGraphics::State*>(BSGraphics_gState);
    state->CacheCameraData(DrawWorld_sp1stPersonCamera, true);
    state->CacheCameraData(DrawWorld_pCamera, true);
    state->CacheCameraData(DrawWorld_pCamera, false);
    state->UpdateAllPreviousFrameCameraData();
    NiCamera* camera = DrawWorld_pCamera;
    DrawWorld_kPreviousWorldDir = DrawWorld_kCurrentWorldDir;
    DrawWorld_kPreviousWorldDir_y = DrawWorld_kCurrentWorldDir_y;
    DrawWorld_kPreviousWorldDir_z = DrawWorld_kCurrentWorldDir_z;
    DrawWorld_kPreviousWorldLoc = DrawWorld_kCurrentWorldLoc;
    DrawWorld_kPreviousWorldLoc_y = DrawWorld_kCurrentWorldLoc_y;
    DrawWorld_kPreviousWorldLoc_z = DrawWorld_kCurrentWorldLoc_z;
    NiPoint3 row = camera->kWorldRow0;
    DrawWorld_kCurrentWorldDir = row.x;
    DrawWorld_kCurrentWorldDir_y = row.y;
    DrawWorld_kCurrentWorldDir_z = row.z;
    DrawWorld_kCurrentWorldLoc = camera->kWorldTranslate.x;
    DrawWorld_kCurrentWorldLoc_y = camera->kWorldTranslate.y;
    DrawWorld_kCurrentWorldLoc_z = camera->kWorldTranslate.z;
    state->SetCameraData(camera, true, DrawWorld_fFullNear, DrawWorld_fFullFar);
    BSShaderManager_spCamera = DrawWorld_pCamera;
    reinterpret_cast<BSGraphics::Renderer*>(BSGraphics_gRenderer)->Flush();
}
}   // namespace ns_DrawWorld_MainRenderSetup

// @f4 0x142850700
namespace ns_DrawWorld_OpaqueWireframe {
// Renderer shadow state: the per-thread copy the draw code keeps of what is bound.
struct ShadowState
{
    uint32_t stateFlags;          // 000
    uint32_t unk004;
    uint32_t unk008;
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t textureFlags;        // 014
    uint8_t unk018[0xA8];
    uint32_t depthMode;           // 0C0
    uint8_t unk0C4[0x31C];
    void* textures[16];           // 3E0
};

struct RenderContext
{
    uint8_t unk0000[0x1B70];
    ShadowState state;            // 1B70
};

struct RenderSettings
{
    uint8_t unk000[0x227];
    uint8_t enabled;              // 227
};

struct RenderTarget
{
    uint8_t unk000[0x560];
    uint32_t format;              // 560
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

extern RenderSettings* DrawWorld_pShadowSceneNode;
extern float DrawWorld_f1stPersonNear;
extern float DrawWorld_fFullNear;
extern RenderTarget* DrawWorld_spDrawWorldAccum;
extern RenderTarget* DrawWorld_spDraw1stPersonAccum;
extern void* DrawWorld_sp1stPersonCamera;
extern void* DrawWorld_pCamera;
extern void* DrawWorld_pDrawWorldGeomListCullProc0;
extern void* DrawWorld_pDrawWorldGeomListCullProc1;
extern void* BSShaderManager_spCamera;
extern uint8_t BSShaderManager_St_bDeferredRGBEmit;
extern const float DrawWorld_f1stPersonFar;
extern const float DrawWorld_fFullFar;
extern uint8_t BSGraphics_gState;
extern uint8_t BSGraphics_gRenderTargetManager;
extern uint8_t DrawWorld_k1stPersonCullingGroup;

void BSShaderAccumulator_RenderOpaqueDecals(RenderTarget* target);
void BSShaderAccumulator_RenderBlendedDecals(RenderTarget* target);
void BSShaderAccumulator_ClearGroupPasses(RenderTarget* target, int index, int value);
void BSShaderAccumulator_RenderBatches(RenderTarget* target, int index, bool value, int mask);
void BSShaderAccumulator_ClearActivePasses(RenderTarget* target, bool value);
void BSShaderAccumulator_RenderGeometryGroup(RenderTarget* target, int index, int value);
void BSGraphics_State_SetCameraData(void* owner, void* camera, bool apply, float a, float b);
void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(void* owner, int slot, int mode, int extra);
void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(void* owner, int slot, int mode, int extra, bool flag);
void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(void* owner);
void BSGeometryListCullingProcess_RegisterCollectedGeometry(void* target, RenderTarget* source);
void BSCullingGroup_AccumulatePasses(void* owner, RenderTarget* target);

static inline ShadowState* GetState()
{
    RenderContext* rc = BSGraphics_pCurContext;
    return rc ? &rc->state : &BSGraphics_pDefaultContext->state;
}

static inline void SetDepthMode(uint32_t mode)
{
    ShadowState* s = GetState();
    if (s->depthMode != mode)
    {
        s->stateFlags |= 8;
        s->depthMode = mode;
    }
}

static inline void SetTexture(uint32_t slot, void* texture)
{
    ShadowState* s = GetState();
    if (s->textures[slot] != texture)
    {
        s->textures[slot] = texture;
        s->textureFlags |= 1 << slot;
    }
}

void DrawWorld_OpaqueWireframe()
{
    if (!DrawWorld_pShadowSceneNode->enabled)
        return;

    BSShaderAccumulator_RenderOpaqueDecals(DrawWorld_spDrawWorldAccum);
    SetDepthMode(6);
    BSShaderAccumulator_RenderBatches(DrawWorld_spDrawWorldAccum, 4, false, -1);
    BSShaderAccumulator_RenderGeometryGroup(DrawWorld_spDrawWorldAccum, 9, 0);
    BSShaderAccumulator_ClearGroupPasses(DrawWorld_spDrawWorldAccum, 0, 0);
    BSShaderAccumulator_ClearGroupPasses(DrawWorld_spDrawWorldAccum, 1, 0);
    BSShaderAccumulator_ClearGroupPasses(DrawWorld_spDrawWorldAccum, 8, 0);
    BSShaderAccumulator_RenderBatches(DrawWorld_spDrawWorldAccum, 7, true, -1);
    BSShaderAccumulator_ClearGroupPasses(DrawWorld_spDrawWorldAccum, 0xE, 0);
    BSShaderAccumulator_ClearActivePasses(DrawWorld_spDrawWorldAccum, true);
    for (uint32_t i = 0; i < 16; ++i)
        SetTexture(i, 0);
    BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_sp1stPersonCamera, true, DrawWorld_f1stPersonNear, DrawWorld_f1stPersonFar);
    BSShaderManager_spCamera = DrawWorld_sp1stPersonCamera;

    BSShaderAccumulator_RenderOpaqueDecals(DrawWorld_spDraw1stPersonAccum);
    SetDepthMode(6);
    BSShaderAccumulator_RenderBatches(DrawWorld_spDrawWorldAccum, 4, false, -1);
    BSShaderAccumulator_RenderGeometryGroup(DrawWorld_spDraw1stPersonAccum, 9, 0);
    BSShaderAccumulator_RenderBlendedDecals(DrawWorld_spDraw1stPersonAccum);
    BSShaderAccumulator_ClearGroupPasses(DrawWorld_spDraw1stPersonAccum, 8, 0);
    BSShaderAccumulator_ClearActivePasses(DrawWorld_spDraw1stPersonAccum, true);
    BSShaderAccumulator_ClearGroupPasses(DrawWorld_spDrawWorldAccum, 6, 0);
    BSShaderAccumulator_ClearGroupPasses(DrawWorld_spDrawWorldAccum, 5, 0);
    BSShaderAccumulator_ClearGroupPasses(DrawWorld_spDraw1stPersonAccum, 6, 0);
    BSShaderAccumulator_ClearGroupPasses(DrawWorld_spDraw1stPersonAccum, 5, 0);
    for (uint32_t i = 0; i < 16; ++i)
        SetTexture(i, 0);

    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 0x1A, 0);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 1, 0x1B, 0);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 2, 0x1D, 0);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 3, 0x1E, 0);
    if (BSShaderManager_St_bDeferredRGBEmit)
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 4, 0x1F, 0);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 5, 0x20, 0);
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 1, 3, 0, false);
    BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
    BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_pCamera, true, DrawWorld_fFullNear, DrawWorld_fFullFar);
    BSShaderManager_spCamera = DrawWorld_pCamera;

    DrawWorld_spDrawWorldAccum->format = 0x18;
    BSGeometryListCullingProcess_RegisterCollectedGeometry(DrawWorld_pDrawWorldGeomListCullProc0, DrawWorld_spDrawWorldAccum);
    BSGeometryListCullingProcess_RegisterCollectedGeometry(DrawWorld_pDrawWorldGeomListCullProc1, DrawWorld_spDrawWorldAccum);
    DrawWorld_spDraw1stPersonAccum->format = 0x18;
    BSCullingGroup_AccumulatePasses(&DrawWorld_k1stPersonCullingGroup, DrawWorld_spDraw1stPersonAccum);
}
}   // namespace ns_DrawWorld_OpaqueWireframe

// @f4 0x142850c40
namespace ns_DrawWorld_DeferredPrePassLODAndBlendedDecals {
uint64_t BSShaderAccumulator_RenderOpaqueDecals(uint64_t);
uint64_t BSShaderAccumulator_RenderGeometryGroup(uint64_t, uint32_t, uint32_t);
uint64_t BSDistantObjectInstanceRenderer_QInstance();
uint64_t BSDistantObjectInstanceRenderer_Render(uint64_t);
uint64_t BSShaderAccumulator_RenderBlendedDecals(uint64_t);

extern uint64_t DrawWorld_pCamera;
extern uint64_t DrawWorld_spDrawWorldAccum;
extern uint64_t BSShaderManager_spCamera;

uint64_t DrawWorld_DeferredPrePassLODAndBlendedDecals()
{
    const uint64_t value1 = DrawWorld_pCamera;
    const uint64_t value2 = DrawWorld_spDrawWorldAccum;
    BSShaderManager_spCamera = value1;
    BSShaderAccumulator_RenderOpaqueDecals(value2);
    const uint64_t value5 = DrawWorld_spDrawWorldAccum;
    BSShaderAccumulator_RenderGeometryGroup(value5, 0, 0);
    const uint64_t callResult3 = BSDistantObjectInstanceRenderer_QInstance();
    BSDistantObjectInstanceRenderer_Render(callResult3);
    const uint64_t value9 = DrawWorld_spDrawWorldAccum;
    BSShaderAccumulator_RenderGeometryGroup(value9, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x1), 0);
    const uint64_t value11 = DrawWorld_spDrawWorldAccum;
    return BSShaderAccumulator_RenderBlendedDecals(value11);
}
}   // namespace ns_DrawWorld_DeferredPrePassLODAndBlendedDecals

// @f4 0x142850cb0
namespace ns_DrawWorld_DeferredPrePass {
class NiCamera;

class BSBatchRenderer
{
public:
    static void EndPass();
};

class BSShaderAccumulator
{
public:
    void ResetSunOcclusion();
    void RenderOpaqueDecals();
    void RenderBatches(int renderFlags, bool renderAlpha, int groupMask);
    void RenderBlendedDecals();
    void RenderGeometryGroup(unsigned int group, bool renderAlpha);
};

class BSDistantObjectInstanceRenderer
{
public:
    static BSDistantObjectInstanceRenderer& QInstance();
    void Render();
};

namespace BSGraphics
{
class State
{
public:
    void SetCameraData(const NiCamera* camera, bool useWorldOffset, float widthScale, float heightScale);
};

class Renderer
{
public:
    void DoZPrePass(NiCamera* firstPersonCamera, NiCamera* worldCamera, float firstPersonWidthScale,
        float firstPersonHeightScale, float worldWidthScale, float worldHeightScale);
};

enum RasterStateFillMode
{
    kSolid,
    kWireframe
};

enum ColorWriteMode
{
    kColorWritesOff,
    kColorWritesOn
};

struct RendererShadowState
{
    enum DirtyFlag
    {
        kRasterState = 1 << 3,
        kBlendState = 1 << 4
    };

    unsigned int dirtyFlags;
    char unknownStates[0xb4];
    RasterStateFillMode fillMode;
    int cullMode;
    int depthBiasMode;
    char unknownBlendStates[0xc];
    ColorWriteMode colorWriteMode;
    char unknownCameraStates[0x68c];
    DirectX::XMMATRIX cameraMatrix;
    char otherCameraMatrices[0x100];
    DirectX::XMMATRIX inverseCameraMatrixTranspose;
};

struct RendererContext
{
    char contextData[0x1b70];
    RendererShadowState shadowState;
};

extern __declspec(thread) RendererContext* BSGraphics_pCurContext;
extern RendererContext* BSGraphics_pDefaultContext;

inline RendererShadowState& GetShadowState()
{
    if (BSGraphics_pCurContext)
        return BSGraphics_pCurContext->shadowState;
    return BSGraphics_pDefaultContext->shadowState;
}

inline void SetFillMode(RasterStateFillMode mode)
{
    RendererShadowState& state = GetShadowState();
    if (state.fillMode != mode) {
        state.dirtyFlags |= RendererShadowState::kRasterState;
        state.fillMode = mode;
    }
}

inline void SetColorWriteMode(ColorWriteMode mode)
{
    RendererShadowState& state = GetShadowState();
    if (state.colorWriteMode != mode) {
        state.dirtyFlags |= RendererShadowState::kBlendState;
        state.colorWriteMode = mode;
    }
}

inline void SetDepthBiasMode(int mode)
{
    RendererShadowState& state = GetShadowState();
    if (state.depthBiasMode != mode) {
        state.dirtyFlags |= RendererShadowState::kRasterState;
        state.depthBiasMode = mode;
    }
}
}

namespace DrawWorld
{
struct RenderOptions
{
    char options[0x226];
    bool wireframe;
};

extern const float DrawWorld_f1stPersonFar;
extern const float DrawWorld_fFullFar;
struct RenderProfileMarker;

extern const RenderOptions* DrawWorld_pShadowSceneNode;
extern NiCamera* DrawWorld_sp1stPersonCamera;
extern NiCamera* DrawWorld_pCamera;
extern NiCamera* BSShaderManager_spCamera;
extern float DrawWorld_f1stPersonNear;
extern float DrawWorld_fFullNear;
extern BSGraphics::State BSGraphics_gState;
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSShaderAccumulator* DrawWorld_spDrawWorldAccum;
extern BSShaderAccumulator* DrawWorld_spDraw1stPersonAccum;
extern const RenderProfileMarker BSGraphics_gRenderTargetManager;

void BSGraphics_RenderTargetManager_ResummarizeHTileDepthStencilTarget(const RenderProfileMarker* marker, unsigned int channel);
void BSGraphics_RenderTargetManager_DecompressDepthStencilTarget(const RenderProfileMarker* marker, unsigned int channel);

// src: Shared symbol map.
void DeferredPrePass()
{
    using namespace BSGraphics;

    const int prepassFlags = 4;
    const int allGroups = -1;
    const unsigned int profileChannel = 1;

    if (DrawWorld_pShadowSceneNode->wireframe)
        SetFillMode(kWireframe);
    SetColorWriteMode(kColorWritesOn);

    BSGraphics_gState.SetCameraData(DrawWorld_sp1stPersonCamera, true, DrawWorld_f1stPersonNear, DrawWorld_f1stPersonFar);
    {
        DirectX::XMVECTOR determinant;
        GetShadowState().inverseCameraMatrixTranspose =
            DirectX::XMMatrixTranspose(DirectX::XMMatrixInverse(&determinant, GetShadowState().cameraMatrix));
    }
    BSBatchRenderer::EndPass();

    SetColorWriteMode(kColorWritesOff);
    BSGraphics_gRenderer.DoZPrePass(
        DrawWorld_sp1stPersonCamera, DrawWorld_pCamera, DrawWorld_f1stPersonNear, DrawWorld_f1stPersonFar, DrawWorld_fFullNear, DrawWorld_fFullFar);
    SetColorWriteMode(kColorWritesOn);

    BSGraphics_RenderTargetManager_ResummarizeHTileDepthStencilTarget(&BSGraphics_gRenderTargetManager, profileChannel);
    DrawWorld_spDrawWorldAccum->ResetSunOcclusion();

    BSGraphics_gState.SetCameraData(DrawWorld_sp1stPersonCamera, true, DrawWorld_f1stPersonNear, DrawWorld_f1stPersonFar);
    {
        DirectX::XMVECTOR determinant;
        GetShadowState().inverseCameraMatrixTranspose =
            DirectX::XMMatrixTranspose(DirectX::XMMatrixInverse(&determinant, GetShadowState().cameraMatrix));
    }
    DrawWorld_spDraw1stPersonAccum->RenderOpaqueDecals();
    DrawWorld_spDraw1stPersonAccum->RenderBatches(prepassFlags, false, allGroups);
    DrawWorld_spDraw1stPersonAccum->RenderBlendedDecals();

    BSGraphics_gState.SetCameraData(DrawWorld_pCamera, true, DrawWorld_fFullNear, DrawWorld_fFullFar);
    DrawWorld_spDrawWorldAccum->RenderBatches(prepassFlags, false, allGroups);
    BSShaderManager_spCamera = DrawWorld_pCamera;
    DrawWorld_spDrawWorldAccum->RenderOpaqueDecals();
    DrawWorld_spDrawWorldAccum->RenderGeometryGroup(0, false);
    BSDistantObjectInstanceRenderer::QInstance().Render();
    DrawWorld_spDrawWorldAccum->RenderGeometryGroup(1, false);
    DrawWorld_spDrawWorldAccum->RenderBlendedDecals();
    BSGraphics_RenderTargetManager_DecompressDepthStencilTarget(&BSGraphics_gRenderTargetManager, profileChannel);

    SetFillMode(kSolid);
    SetColorWriteMode(kColorWritesOn);
    SetDepthBiasMode(0);
    BSGraphics_gState.SetCameraData(DrawWorld_pCamera, true, DrawWorld_fFullNear, DrawWorld_fFullFar);
}
}
}   // namespace ns_DrawWorld_DeferredPrePass
