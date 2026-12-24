// Functions of bsshader/DrawWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <string.h>
#include <xmmintrin.h>

// @f4 0x14284f1d0
namespace ns_DrawWorld_DoUmbraQuery {
class NiCamera
{
public:
    unsigned char cameraState[0x174];
    float farPlane;
};

class NiDirectionalLight
{
public:
    unsigned char lightState[0x170];
    NiPoint3 worldDirection;
};

class BSShadowDirectionalLight
{
public:
    unsigned char shadowLightState[0xb8];
    NiDirectionalLight* light;
};

class ShadowSceneNode
{
public:
    unsigned char sceneState[0x208];
    BSShadowDirectionalLight* sunLight;
};

template <class T, class Allocator> class BSTArray;
struct BSTObjectArenaScrapAlloc;
template <class T, class Allocator, int BlockSize> class BSTObjectArena;

typedef BSTArray<unsigned int, BSTArrayHeapAllocator> VisibilityIDs;

namespace BSPreCulledObjects
{
    struct ObjectRecord;
    typedef BSTObjectArena<ObjectRecord, BSTObjectArenaScrapAlloc, 512> VisibilityObjects;

    bool QEnabled();
    VisibilityIDs& QPreCulledShadowIDs();
    VisibilityObjects* QPreCulledObjects();
    VisibilityIDs& QPreCulledRainIDs();
    VisibilityObjects* QPreCulledShadowObjects();
}

BSPreCulledObjects::VisibilityObjects* BSPreCulledObjects_QPreCulledRainObjects();
VisibilityIDs& BSPreCulledObjects_QPreCulledRainIDs();

namespace BSPrecomputedVisibility
{
    class MultiCellVisibilityData
    {
    public:
        bool DoQuery(NiCamera* camera, VisibilityIDs& ids, BSPreCulledObjects::VisibilityObjects* objects,
                     bool queryShadows, const NiPoint3& shadowPosition, float farPlane,
                     VisibilityIDs& rainIDs, BSPreCulledObjects::VisibilityObjects* shadowObjects,
                     bool queryRain, const NiPoint3& rainPosition, float rainDistance,
                     VisibilityIDs& thirdQueryIDs, BSPreCulledObjects::VisibilityObjects* thirdQueryObjects);
    };
}

extern NiCamera* DrawWorld_pVisCamera;
extern float BSShadowLight_fDirShadowDistance;
extern ShadowSceneNode* DrawWorld_pShadowSceneNode;
extern BSPrecomputedVisibility::MultiCellVisibilityData* BSTSingletonSDMBase_pinstanceS_31;
extern bool DrawWorld_bShadows;
extern bool DrawWorld_bRainOcclusion;
extern NiPoint3 DrawWorld_kRainDirection;
extern float DrawWorld_fRainDistance;

namespace DrawWorld
{
    // src: PC_PDB_2019 0x14284f1d0
    void DoUmbraQuery()
    {
        if (!BSPreCulledObjects::QEnabled())
            return;

        float cameraDistance = DrawWorld_pVisCamera->farPlane;
        const float visibilityDistance = BSShadowLight_fDirShadowDistance;
        if (cameraDistance >= visibilityDistance)
            cameraDistance = visibilityDistance;
        float farPlane = 10000.0f;
        if (!(cameraDistance > farPlane))
            farPlane = cameraDistance;
        NiDirectionalLight* sun = DrawWorld_pShadowSceneNode->sunLight->light;
        BSPrecomputedVisibility::MultiCellVisibilityData* visibility = BSTSingletonSDMBase_pinstanceS_31;
        visibility->DoQuery(DrawWorld_pVisCamera, BSPreCulledObjects::QPreCulledShadowIDs(),
                            BSPreCulledObjects::QPreCulledObjects(), DrawWorld_bShadows,
                            sun->worldDirection, farPlane, BSPreCulledObjects::QPreCulledRainIDs(),
                            BSPreCulledObjects::QPreCulledShadowObjects(), DrawWorld_bRainOcclusion,
                            DrawWorld_kRainDirection, DrawWorld_fRainDistance, BSPreCulledObjects_QPreCulledRainIDs(), BSPreCulledObjects_QPreCulledRainObjects());
    }
}
}   // namespace ns_DrawWorld_DoUmbraQuery

// @f4 0x14284fc50
namespace ns_lambda_3fba9338_operator_call {
struct ListNode
{
    uint8_t pad00[0xb0];
    uint8_t links;
    uint8_t padB1[0x108 - 0xb1];
    uint64_t flags;

    bool IsRemoved() const { return (flags & 1) != 0; }
    bool IsPrimary() const { return !((flags >> 40) & 1); }
};

struct NodeList;
extern NodeList DrawWorld_kCullingGroup;
extern NodeList DrawWorld_kNonShadowCullingGroup;

void BSCullingGroup_Add(NodeList* list, ListNode* node, void* links, int position);

struct NodeVisitor
{
    const bool* skipSecondary;

    int lambda_3fba9338_operator_call(ListNode* node);
};

// Queue a live node on the primary list when flag bit 40 is clear, otherwise on the secondary list
// unless the visitor skips those.
int NodeVisitor::lambda_3fba9338_operator_call(ListNode* node)
{
    if (node && !node->IsRemoved())
    {
        if (node->IsPrimary())
            BSCullingGroup_Add(&DrawWorld_kCullingGroup, node, &node->links, 0);
        else if (!*skipSecondary)
            BSCullingGroup_Add(&DrawWorld_kNonShadowCullingGroup, node, &node->links, 0);
    }
    return 1;
}
}   // namespace ns_lambda_3fba9338_operator_call

// @f4 0x14284fcb0
namespace ns_DrawWorld_Move1stPersonToOrigin {
struct Point3 {
  float x, y, z;
};
struct Transform {
  __m128 rotation[3];
  Point3 position;
  float scale;
};
struct ViewFrustum {
  float left, right, top, bottom, nearPlane, farPlane;
  bool orthographic;
};
struct Viewport {
  float left, right, top, bottom;
};
struct Camera {
  void *vtable;
  unsigned refCount;
  const char *name;
  void *controllers;
  void *extraData;
  void *parent;
  Transform local, world;
  Point3 boundCenter;
  float boundRadius;
  Transform previous;
  void *collision;
  unsigned long long flags, userData;
  float fade;
  unsigned char lodState[4];
  float worldToCamera[4][4];
  ViewFrustum frustum;
  float minNear, maxRatio;
  Viewport port;
};
struct SceneObject;
struct VisitState {};
extern Camera *DrawWorld_pCamera;
extern Camera *DrawWorld_sp1stPersonCamera;
extern SceneObject *DrawWorld_p1stPerson;
struct ObjectList {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  SceneObject **items() const {
    return static_cast<SceneObject **>(storage.data);
  }
  struct Iterator {
    SceneObject **entry;
    Iterator(SceneObject **first) : entry(first) {}
    bool operator!=(const Iterator &other) const {
      return entry != other.entry;
    }
    Iterator &operator++() {
      ++entry;
      return *this;
    }
    SceneObject *operator*() const { return *entry; }
  };
  Iterator begin() const {
    SceneObject **first = items();
    if (!this->count.size)
      first = 0;
    return first;
  }
  Iterator end() const {
    return this->count.size ? items() + this->count.size : 0;
  }
};
extern ObjectList DrawWorld_Additional1stPersonGeom;
struct RenderState {
  Point3 &viewPosition() {
    return *reinterpret_cast<Point3 *>(reinterpret_cast<char *>(this) + 0x30c);
  }
};
extern RenderState *BSShaderManager_St;
struct CameraState {
  Point3 &viewPosition() {
    return *reinterpret_cast<Point3 *>(reinterpret_cast<char *>(this) + 0x570);
  }
};
extern CameraState *DrawWorld_spDraw1stPersonAccum;
extern Point3 DrawWorld_k1stPersonCameraLocation;
extern float BSSceneGraph_fNear1stPersonDistance_uValue_str, DrawWorld_fAdjustedWorldFOV, DrawWorld_fAdjusted1stPersonFOV, DrawWorld_fNearDistance,
    DrawWorld_fFarDistance;
extern bool DrawWorld_bUpdateFOV;
extern void BSShaderUtil_SetCameraFOV_NiCamera_float_float_float(Camera *, float, float, float);
extern void BSShaderManager_SetFOV(float);
extern int BSVisit_TraverseScenegraphGeometries_lambda_f68f0bc2(SceneObject *, const VisitState &);
extern int BSVisit_TraverseScenegraphGeometries_lambda_e46435fb(SceneObject *, const VisitState &);
extern void NiCamera_SetViewFrustum(Camera *, const ViewFrustum &);

void DrawWorld_Move1stPersonToOrigin() {
  Camera *camera = DrawWorld_pCamera;
  float fov = DrawWorld_fAdjusted1stPersonFOV;
  if (DrawWorld_bUpdateFOV) {
    BSShaderUtil_SetCameraFOV_NiCamera_float_float_float(camera, fov, DrawWorld_fFarDistance, DrawWorld_fNearDistance);
    BSShaderManager_SetFOV(fov);
  }
  BSVisit_TraverseScenegraphGeometries_lambda_f68f0bc2(DrawWorld_p1stPerson, VisitState());
  ViewFrustum frustum = camera->frustum;
  frustum.nearPlane = BSSceneGraph_fNear1stPersonDistance_uValue_str;
  DrawWorld_sp1stPersonCamera->maxRatio = frustum.farPlane / frustum.nearPlane;
  NiCamera_SetViewFrustum(DrawWorld_sp1stPersonCamera, frustum);
  DrawWorld_sp1stPersonCamera->port = camera->port;
  Transform world = camera->world;
  Point3 &position = DrawWorld_sp1stPersonCamera->world.position;
  position.x = DrawWorld_k1stPersonCameraLocation.x;
  position.y = DrawWorld_k1stPersonCameraLocation.y;
  position.z = DrawWorld_k1stPersonCameraLocation.z;
  Camera *target = DrawWorld_sp1stPersonCamera;
  for (unsigned row = 0; row < 3; ++row) {
    const __m128 &source = world.rotation[row];
    __m128 &dest = target->world.rotation[row];
    dest.m128_f32[0] = source.m128_f32[0];
    dest.m128_f32[1] = source.m128_f32[1];
    dest.m128_f32[2] = source.m128_f32[2];
    dest.m128_f32[3] = source.m128_f32[3];
  }
  fov = DrawWorld_fAdjustedWorldFOV;
  if (DrawWorld_bUpdateFOV) {
    BSShaderUtil_SetCameraFOV_NiCamera_float_float_float(DrawWorld_pCamera, fov, DrawWorld_fFarDistance, DrawWorld_fNearDistance);
    BSShaderManager_SetFOV(fov);
  }
  {
    const Point3 &eye = DrawWorld_sp1stPersonCamera->world.position;
    Point3 &output = BSShaderManager_St->viewPosition();
    memcpy(&output, &eye, sizeof(output));
  }
  {
    const Point3 &eye = DrawWorld_sp1stPersonCamera->world.position;
    Point3 &output = DrawWorld_spDraw1stPersonAccum->viewPosition();
    memcpy(&output, &eye, sizeof(output));
  }
  for (auto obj : DrawWorld_Additional1stPersonGeom)
    BSVisit_TraverseScenegraphGeometries_lambda_e46435fb(obj, VisitState());
}
}   // namespace ns_DrawWorld_Move1stPersonToOrigin

// @f4 0x142851180
namespace ns_DrawWorld_ClearMotionBlur {
// mov byte ptr [rip -> DrawWorld_bClearMotionBlurTexture], 1. // src: reasoned name

extern "C" { extern unsigned char DrawWorld_bClearMotionBlurTexture; }
void DrawWorld_ClearMotionBlur(void* self, void* a2, void* a3, void* a4)
{
    DrawWorld_bClearMotionBlurTexture = 1;
}
}   // namespace ns_DrawWorld_ClearMotionBlur

// @f4 0x142851190
namespace ns_DrawWorld_UpdateMotionBlur {
extern uint8_t DrawWorld_bClearMotionBlurTexture;
extern uint8_t BSGraphics_gRenderTargetManager;
extern uint8_t BSGraphics_gRenderer;
void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(void*,int,int,int);
void BSGraphics_Renderer_Flush(void* target);
void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(void* target);
void BSGraphics_Renderer_SetClearColor(void* target, float xmm1, float xmm2, float xmm3, float stack);
void BSGraphics_Renderer_ClearColor(void* target);

void DrawWorld_UpdateMotionBlur()
{
    if (DrawWorld_bClearMotionBlurTexture == 0)
        return;

    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 0x20, 3);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 5, -1, 3);
    BSGraphics_Renderer_Flush(&BSGraphics_gRenderer);
    BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
    BSGraphics_Renderer_SetClearColor(&BSGraphics_gRenderer, 0.0f, 0.0f, 0.0f, 0.0f);
    BSGraphics_Renderer_ClearColor(&BSGraphics_gRenderer);
    DrawWorld_bClearMotionBlurTexture = 0;
}
}   // namespace ns_DrawWorld_UpdateMotionBlur

// @f4 0x142851220
namespace ns_DrawWorld_NvidiaHBAO {
extern uint8_t BSGraphics_gRenderTargetManager[];
extern uint32_t BSGraphics_RenderTargetManager_GetPlatformTargetFromRenderTarget(void* apMgr, int32_t aiIndex);
extern uint32_t BSGraphics_RenderTargetManager_GetPlatformTargetFromDepthStencilTarget(void* apMgr, int32_t aiIndex);

struct Matrix4 {
    __m128 r0, r1, r2, r3;
};

struct RenderSubContext {
    uint8_t pad00[0x760];
    Matrix4 kProj; // 0x760
};

struct RenderContext {
    uint8_t pad00[0x1B70];
    RenderSubContext kSub; // 0x1B70
};

extern __declspec(thread) void* BSGraphics_pContext;
extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

struct RenderTargetEntry {
    uint8_t pad00[0x10];
    void* pRTV;         // 0x10
    void* pSRV;         // 0x18
    uint8_t pad20[0x10];
};

struct RendererData {
    uint8_t pad00[0xA68];
    RenderTargetEntry kRenderTargets[100]; // 0xA68
    uint8_t pad1D28[0x1DE0 - (0xA68 + 100 * 0x30)];
    struct {
        void* pSRV;
        uint8_t pad08[0x90];
    } kDepthTargets[16]; // 0x1DE0
};

extern RendererData BSGraphics_gRenderer;
extern bool ImageSpaceEffectScalableAmbientObscuranceCS_IsDownscaled;
extern uint8_t NVHBAO_Params[];

struct GFSDK_SSAO_Matrix {
    GFSDK_SSAO_Matrix() {
        memset(Data, 0, sizeof(Data));
    }
    float Data[16];
};

struct GFSDK_SSAO_InputViewport {
    GFSDK_SSAO_InputViewport()
        : Enable(0), TopLeftX(0), TopLeftY(0), Width(0), Height(0), MinDepth(0.0f), MaxDepth(1.0f) {}
    uint32_t Enable;
    uint32_t TopLeftX;
    uint32_t TopLeftY;
    uint32_t Width;
    uint32_t Height;
    float MinDepth;
    float MaxDepth;
};

struct GFSDK_SSAO_InputDepthData_D3D11 {
    GFSDK_SSAO_InputDepthData_D3D11()
        : DepthTextureType(0)
        , ProjectionMatrixLayout(0)
        , MetersToViewSpaceUnits(1.0f)
        , pFullResDepthTextureSRV(0)
    {}
    uint32_t DepthTextureType;            // 0x00
    GFSDK_SSAO_Matrix ProjectionMatrix;   // 0x04
    uint32_t ProjectionMatrixLayout;      // 0x44
    float MetersToViewSpaceUnits;         // 0x48
    GFSDK_SSAO_InputViewport Viewport;    // 0x4C
    void* pFullResDepthTextureSRV;        // 0x68
};

struct GFSDK_SSAO_InputNormalData_D3D11 {
    GFSDK_SSAO_InputNormalData_D3D11()
        : Enable(0)
        , WorldToViewMatrixLayout(0)
        , DecodeScale(1.0f)
        , DecodeBias(0.0f)
        , pFullResNormalTextureSRV(0)
    {}
    uint32_t Enable;                      // 0x00
    GFSDK_SSAO_Matrix WorldToViewMatrix;  // 0x04
    uint32_t WorldToViewMatrixLayout;     // 0x44
    float DecodeScale;                    // 0x48
    float DecodeBias;                     // 0x4C
    void* pFullResNormalTextureSRV;       // 0x50
};

struct GFSDK_SSAO_InputData_D3D11 {
    GFSDK_SSAO_InputDepthData_D3D11 DepthData;   // 0x00
    GFSDK_SSAO_InputNormalData_D3D11 NormalData; // 0x70
};

class GFSDK_SSAO_Context_D3D11 {
public:
    virtual ~GFSDK_SSAO_Context_D3D11();
    virtual int RenderAO(
        void* apDeviceContext,
        const GFSDK_SSAO_InputData_D3D11* apInputData,
        const void* apParameters,
        void* apOutputRTV,
        uint32_t auiRenderMask);
};

extern GFSDK_SSAO_Context_D3D11* NVHBAO_pAOContext;

class DrawWorld {
public:
    static void NvidiaHBAO();
};

void DrawWorld::NvidiaHBAO() {
    uint32_t uiAORT = BSGraphics_RenderTargetManager_GetPlatformTargetFromRenderTarget(BSGraphics_gRenderTargetManager, 0x25);
    uint32_t uiDepthRT = BSGraphics_RenderTargetManager_GetPlatformTargetFromDepthStencilTarget(BSGraphics_gRenderTargetManager, 1);
    uint32_t uiNormalRT = BSGraphics_RenderTargetManager_GetPlatformTargetFromRenderTarget(BSGraphics_gRenderTargetManager, 0x1B);

    RenderContext* pCtx = BSGraphics_pCurContext;
    RenderSubContext* pSub;
    if (pCtx) {
        pSub = &pCtx->kSub;
    } else {
        pSub = &BSGraphics_pDefaultContext->kSub;
    }
    Matrix4 kProj = pSub->kProj;

    GFSDK_SSAO_InputData_D3D11 kInput;
    kInput.NormalData.WorldToViewMatrixLayout = 0;
    kInput.DepthData.DepthTextureType = 0;
    _mm_storeu_ps(&kInput.DepthData.ProjectionMatrix.Data[0], kProj.r0);
    _mm_storeu_ps(&kInput.DepthData.ProjectionMatrix.Data[4], kProj.r1);
    _mm_storeu_ps(&kInput.DepthData.ProjectionMatrix.Data[8], kProj.r2);
    _mm_storeu_ps(&kInput.DepthData.ProjectionMatrix.Data[12], kProj.r3);
    kInput.DepthData.ProjectionMatrixLayout = 0;
    kInput.DepthData.MetersToViewSpaceUnits = 69.99124908447266f;
    kInput.DepthData.pFullResDepthTextureSRV = BSGraphics_gRenderer.kDepthTargets[uiDepthRT].pSRV;

    Matrix4 kId;
    kId.r0 = _mm_set_ps(0.0f, 0.0f, 0.0f, 1.0f);
    kId.r1 = _mm_set_ps(0.0f, 0.0f, 1.0f, 0.0f);
    kId.r2 = _mm_set_ps(0.0f, 1.0f, 0.0f, 0.0f);
    kId.r3 = _mm_set_ps(1.0f, 0.0f, 0.0f, 0.0f);
    memcpy(kInput.NormalData.WorldToViewMatrix.Data, &kId, sizeof(Matrix4));
    kInput.NormalData.DecodeScale = 1.0f;
    kInput.NormalData.DecodeBias = 0.0f;
    kInput.NormalData.Enable = !ImageSpaceEffectScalableAmbientObscuranceCS_IsDownscaled;
    kInput.NormalData.pFullResNormalTextureSRV = BSGraphics_gRenderer.kRenderTargets[uiNormalRT].pSRV;

    NVHBAO_pAOContext->RenderAO(
        BSGraphics_pContext,
        &kInput,
        NVHBAO_Params,
        BSGraphics_gRenderer.kRenderTargets[uiAORT].pRTV,
        3);
}
}   // namespace ns_DrawWorld_NvidiaHBAO

// @f4 0x142851430
namespace ns_DrawWorld_ImagespaceAO {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x228];
    Object3* m228; // +0x228
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual unsigned char vf8();
};

extern Object* ImageSpaceManager_pInstance;
extern unsigned char BSGraphics_gRenderTargetManager[];
void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(void*, int, int, int);
void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(void*, int, int, int, unsigned char);
void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(void*);
void ImageSpaceManager_RenderEffect_ImageSpaceManager(void*, int, int, int, __int64);

namespace DrawWorld
{
// src: PC_PDB_2019 0x142851430
void ImagespaceAO()
{
    if (ImageSpaceManager_pInstance->m18->m228->vf8() != 0)
    {
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(BSGraphics_gRenderTargetManager, 0, -1, 3);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(BSGraphics_gRenderTargetManager, 3 - 2, -1, 3);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(BSGraphics_gRenderTargetManager, 3 - 1, -1, 3);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(BSGraphics_gRenderTargetManager, 3, -1, 3);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(BSGraphics_gRenderTargetManager, 3 + 1, -1, 3);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(BSGraphics_gRenderTargetManager, 3 + 2, -1, 3);
        BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(BSGraphics_gRenderTargetManager, 0, 0 + 3, 0, 0);
        BSGraphics_RenderTargetManager_SetCurrentViewportDefault(BSGraphics_gRenderTargetManager);
        ImageSpaceManager_RenderEffect_ImageSpaceManager(ImageSpaceManager_pInstance, 0x25 + 0x20, 0, 0x25, 0);
    }
}
}
}   // namespace ns_DrawWorld_ImagespaceAO

// @f4 0x142851540
namespace ns_DrawWorld_ImagespaceSAO {
struct RenderPass;

struct RenderPassVtbl
{
	char unk00[0x40];
	bool (*IsEnabled)(RenderPass* self);
};

struct RenderPass
{
	RenderPassVtbl* vtbl;
};

struct RenderContext
{
	char unk000[0x230];
	RenderPass* pass230;
	RenderPass* pass238;
};

struct RenderManager
{
	char unk00[0x18];
	RenderContext* context;
};

extern RenderManager* ImageSpaceManager_pInstance;
extern char BSGraphics_gRenderTargetManager;

void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(void* state, int slot, int value, int mode);
void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(void* state, int a, int b, int c, bool d);
void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(void* state);
void ImageSpaceManager_RenderEffect_ImageSpaceManager(RenderManager* manager, int a, int b, int c, void* d);

void DrawWorld_ImagespaceSAO()
{
	RenderPass* pass = ImageSpaceManager_pInstance->context->pass230;
	if (pass->vtbl->IsEnabled(pass))
	{
		BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, -1, 3);
		BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 1, -1, 3);
		BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 2, -1, 3);
		BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 3, -1, 3);
		BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 4, -1, 3);
		BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 5, -1, 3);
		BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 0, 3, 0, false);
		BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
		ImageSpaceManager_RenderEffect_ImageSpaceManager(ImageSpaceManager_pInstance, 0x46, 0, 0x25, 0);
	}
	pass = ImageSpaceManager_pInstance->context->pass238;
	if (pass->vtbl->IsEnabled(pass))
	{
		BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, -1, 3);
		BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 1, -1, 3);
		BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 2, -1, 3);
		BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 3, -1, 3);
		BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 4, -1, 3);
		BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 5, -1, 3);
		BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 0, 3, 0, false);
		BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
		ImageSpaceManager_RenderEffect_ImageSpaceManager(ImageSpaceManager_pInstance, 0x47, 0, 0x25, 0);
	}
}
}   // namespace ns_DrawWorld_ImagespaceSAO

// @f4 0x142851760
namespace ns_DrawWorld_DrawPointLight {
struct C { uint8_t unknown0[0x48]; uint32_t f48; };
void BSDFLightShader_SetupPointLightGeometryStencil(void* a, void* b);
void BSBatchRenderer_Draw(C* c);
void BSDFLightShader_SetupPointLightGeometry(void* a, void* b, uint32_t v, bool flag);
// Swaps the pair into the target, applies the update, and releases it.
void DrawWorld_DrawPointLight(void* a, void* b, C* c)
{
    BSDFLightShader_SetupPointLightGeometryStencil(b, a);
    BSBatchRenderer_Draw(c);
    BSDFLightShader_SetupPointLightGeometry(b, a, c->f48, true);
    BSBatchRenderer_Draw(c);
}
}   // namespace ns_DrawWorld_DrawPointLight

// @f4 0x1428517c0
namespace ns_DrawWorld_DrawPointLightNoStencil {
struct Object {
    char pad00[0x48];
    uint32_t id;  // 48
};
void BSDFLightShader_SetupPointLightGeometry(void* b, void* a, uint32_t id);
void BSBatchRenderer_Draw(Object* object);

// Runs BSDFLightShader_SetupPointLightGeometry with the object's id, then BSBatchRenderer_Draw on the object.
void DrawWorld_DrawPointLightNoStencil(void* a, void* b, Object* object)
{
    BSDFLightShader_SetupPointLightGeometry(b, a, object->id);
    BSBatchRenderer_Draw(object);
}
}   // namespace ns_DrawWorld_DrawPointLightNoStencil

// @f4 0x1428517f0
namespace ns_DrawWorld_DecalSortCompare {
namespace BSDeferredDecal
{
    class BSDFDecal
    {
    public:
        char pad00[0x10];
        uint64_t hTextureHandles[10];       // 0x10
        char pad60[0xc4 - 0x60];
        uint16_t uiStencilRef;              // 0xc4
        uint8_t ucSubTex;                   // 0xc6
        uint8_t maxParralaxOcclusionSteps;  // 0xc7
        bool bMultiplicative;               // 0xc8
        bool bUseGBufferNormals;            // 0xc9
        bool bIsFirstInstance;              // 0xca
        bool bIntersectFrustrum;            // 0xcb
    };
}

namespace DrawWorld
{
    int DecalSortCompare(BSDeferredDecal::BSDFDecal* arLeft, BSDeferredDecal::BSDFDecal* arRight);
}

// src: PC_PDB_2019 0x1428517f0
int DrawWorld::DecalSortCompare(BSDeferredDecal::BSDFDecal* arLeft, BSDeferredDecal::BSDFDecal* arRight)
{
    if (arRight->hTextureHandles[4] == 0)
    {
        if (arLeft->hTextureHandles[4] != 0)
            return 1;
    }
    else if (arLeft->hTextureHandles[4] == 0)
    {
        return -1;
    }

    for (uint32_t i = 0; i < 10; ++i)
    {
        if (arRight->hTextureHandles[i] != arLeft->hTextureHandles[i])
            return arRight->hTextureHandles[i] > arLeft->hTextureHandles[i] ? 1 : -1;
    }

    if (arRight->uiStencilRef != arLeft->uiStencilRef)
        return arLeft->uiStencilRef - arRight->uiStencilRef;

    if (arRight->bMultiplicative != arLeft->bMultiplicative)
        return arRight->bMultiplicative ? 1 : -1;
    if (arRight->bUseGBufferNormals != arLeft->bUseGBufferNormals)
        return arRight->bUseGBufferNormals ? 1 : -1;
    if (arRight->bIntersectFrustrum != arLeft->bIntersectFrustrum)
        return arRight->bIntersectFrustrum ? 1 : -1;
    return 0;
}
}   // namespace ns_DrawWorld_DecalSortCompare
