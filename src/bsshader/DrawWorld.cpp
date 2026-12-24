// Functions of bsshader/DrawWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "NiMatrix3.h"
#include "NiPoint3A.h"
#include <new>
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x14284d120
namespace ns_lambda_466e87fd_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_466e87fd_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_lambda_466e87fd_ctor

// @f4 0x14284d140
namespace ns_lambda_466e87fd_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

extern "C" bool lambda_466e87fd_operator_call(void** self, void** node)
{
    void* a = *self;
    void* fn = reinterpret_cast<void*>(&BSTSmartPointerPrivate_IfHelperDummy);
    void* r8 = (*reinterpret_cast<void**>(a) == nullptr) ? nullptr : fn;
    void* r9 = (*node == nullptr) ? nullptr : fn;
    if (r9 == r8) {
        void** slot = reinterpret_cast<void**>(self[1]);
        *slot = node;
    }
    void** slot2 = reinterpret_cast<void**>(self[1]);
    return *slot2 == nullptr;
}
}   // namespace ns_lambda_466e87fd_operator_call

// @f4 0x14284d180
namespace ns_NVHBAO_QEnabled {
extern uint8_t NVHBAO_bEnable_uValue_str;
extern void* NVHBAO_pAOContext;

bool NVHBAO_QEnabled()
{
    if (NVHBAO_pAOContext != 0) {
        if (NVHBAO_bEnable_uValue_str != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_NVHBAO_QEnabled

// @f4 0x14284d790
namespace ns_DrawWorld_InitShadowSceneNode {
struct View {
    char pad00[0x558];
    void* target;  // 558
};
extern View* DrawWorld_spDrawWorldAccum;
extern View* DrawWorld_spDraw1stPersonAccum;
extern View* DrawWorld_spScreenSplatterAccum;

// Points the three global views at the target.
void DrawWorld_InitShadowSceneNode(void* target)
{
    DrawWorld_spDrawWorldAccum->target = target;
    DrawWorld_spDraw1stPersonAccum->target = target;
    DrawWorld_spScreenSplatterAccum->target = target;
}
}   // namespace ns_DrawWorld_InitShadowSceneNode

// @f4 0x14284d7d0
namespace ns_DrawWorld_Shutdown {
// src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {
        if (m_pObject != object) {
            T* previous = m_pObject;
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// A render object the draw pass holds; the class is not identified yet.
class Unknown_Object
{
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18(int value);
};

// A render object whose pointer at +0x150 the draw pass clears; the class is not identified yet.
class Unknown_Object2 : public Unknown_Object
{
public:
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    void* unk150;
};

// src: PC_PDB_2019 (class name)
class BSDecalStructuredBufferManager
{
public:
    // src: PC_PDB_2019 0x1428dd8a0
    void InvalidateBuffers();
};

extern NiPointer<NiRefObject> DrawWorld_spDrawWorldAccum;
extern NiPointer<NiRefObject> DrawWorld_spDraw1stPersonAccum;
extern NiPointer<NiRefObject> DrawWorld_spPathingDebugAccum;
extern NiPointer<NiRefObject> DrawWorld_spCombatDebugAccum;
extern NiPointer<NiRefObject> DrawWorld_spLookAtDebugAccum;
extern NiPointer<NiRefObject> DrawWorld_spScreenSplatterAccum;
extern Unknown_Object* DrawWorld_pDrawWorldGeomListCullProc0;
extern Unknown_Object2* DrawWorld_pDrawWorldGeomListCullProc1;
extern NiPointer<NiRefObject> DrawWorld_spUnitBox;
extern NiPointer<NiRefObject> DrawWorld_sp1stPersonCamera;
extern NiPointer<NiRefObject>* DrawWorld_spFocusLight;
extern uint32_t DrawWorld_uiMaxFocusLightCount;
extern BSDecalStructuredBufferManager DrawWorld_decalBufferManager;

// src: PC_PDB_2019 (namespace name)
namespace DrawWorld
{
    void Shutdown();
}

// src: PC_PDB_2019 0x14284d7d0
void DrawWorld::Shutdown()
{
    DrawWorld_spDrawWorldAccum = 0;
    DrawWorld_spDraw1stPersonAccum = 0;
    DrawWorld_spPathingDebugAccum = 0;
    DrawWorld_spCombatDebugAccum = 0;
    DrawWorld_spLookAtDebugAccum = 0;
    DrawWorld_spScreenSplatterAccum = 0;
    DrawWorld_pDrawWorldGeomListCullProc1->unk150 = 0;
    if (DrawWorld_pDrawWorldGeomListCullProc0)
        DrawWorld_pDrawWorldGeomListCullProc0->Unk18(1);
    if (DrawWorld_pDrawWorldGeomListCullProc1)
        DrawWorld_pDrawWorldGeomListCullProc1->Unk18(1);
    DrawWorld_sp1stPersonCamera = 0;
    DrawWorld_spUnitBox = 0;
    for (uint32_t i = 0; i < DrawWorld_uiMaxFocusLightCount; ++i)
        DrawWorld_spFocusLight[i] = 0;
    DrawWorld_spFocusLight = 0;
    DrawWorld_decalBufferManager.InvalidateBuffers();
}
}   // namespace ns_DrawWorld_Shutdown

// @f4 0x14284d980
namespace ns_DrawWorld_SetCameraFOV {
extern unsigned char DrawWorld_bUpdateFOV;
extern unsigned __int64 DrawWorld_pCamera;
extern float DrawWorld_fNearDistance;
extern float DrawWorld_fFarDistance;
void BSShaderUtil_SetCameraFOV_NiCamera_float_float_float(unsigned __int64, float, float, float);
void BSShaderManager_SetFOV(float);

void DrawWorld_SetCameraFOV(float afArg0)
{
	if (DrawWorld_bUpdateFOV)
	{
	BSShaderUtil_SetCameraFOV_NiCamera_float_float_float(DrawWorld_pCamera, afArg0, DrawWorld_fFarDistance, DrawWorld_fNearDistance);
	BSShaderManager_SetFOV(afArg0);
	}
}
}   // namespace ns_DrawWorld_SetCameraFOV

// @f4 0x14284d9d0
namespace ns_DrawWorld_Begin {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 operator-() const {
    NiPoint3 r = {-x, -y, -z};
    return r;
  }
  NiPoint3 &operator=(const NiPoint3 &other) {
    x = other.x;
    y = other.y;
    z = other.z;
    return *this;
  }
};
struct Viewport {
  float left, right, top, bottom;
};
class NiFrustum {
  float bounds[7];
};
class NiCamera {
public:
  char transforms[160];
  NiPoint3 worldTranslate;
  char worldAndProjection[180];
  NiFrustum m_kViewFrustum;
  float m_fMinNearPlaneDist, m_fMaxFarNearRatio;
  Viewport m_kPort;
};
class BSShaderAccumulator {
public:
  char accumulationState[177];
  bool bZPrePass;
  void SetZPrePass(bool value) { bZPrePass = value; }
  void ClearDebugStats();
  char renderState[1214];
  NiPoint3 kEyePosition;
};
class ShadowSceneNode {
public:
  char sceneState[780];
  NiPoint3 kEyePosition;
};
class NiCullingProcess {
public:
  char visibleSet[24];
  NiCamera *m_pkCamera;
};
class NiAVObject {
public:
  char localRotation[96];
  NiPoint3 localTranslate;
};
class NiUpdateData {
public:
  float time;
  NiCamera *camera;
  unsigned long long flags;
  unsigned updateFlags;
  NiUpdateData(float t, NiCamera *c, unsigned long long f)
      : time(t), camera(c), flags(f), updateFlags(0) {}
};

extern char BSGraphics_gRenderTargetManager, BSGraphics_gRenderer, BSGraphics_gState;
extern void *BSTSingletonSDMBase_pinstanceS_31;
extern BSShaderAccumulator *DrawWorld_spDrawWorldAccum, *DrawWorld_spDraw1stPersonAccum, *DrawWorld_spScreenSplatterAccum;
extern SettingT<INISettingCollection> bZPrePass;
extern bool DrawWorld_bUpdateFOV, DrawWorld_bRenderingMenuBG, DrawWorld_b1stPersonInWorld;
extern NiCamera *DrawWorld_pCamera, *DrawWorld_pVisCamera, *ImageSpaceEffectRadialBlur_pWorldCamera;
extern NiCullingProcess *DrawWorld_pDrawWorldGeomListCullProc0, *DrawWorld_pDrawWorldGeomListCullProc1;
extern ShadowSceneNode *BSShaderManager_St, *DrawWorld_pShadowSceneNode;
extern NiAVObject *DrawWorld_pSkyRoot, *DrawWorld_pWeatherRoot;
extern float BSShaderManager_kBackgroundColor, BSShaderManager_kBackgroundColor_g, BSShaderManager_kBackgroundColor_b;
extern Viewport BSShaderManager_kFramebufferViewport;
extern float DrawWorld_fAdjustedWorldFOV, DrawWorld_fFarDistance, DrawWorld_fNearDistance, DrawWorld_fCellAppTime;
extern NiPoint3 NiPoint3_INFINITY_POINT3, ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMin, ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMax;
extern float DrawWorld_f1stPersonFar, DrawWorld_fFullNear;
extern void BSGraphics_RenderTargetManager_SetUseDynamicResolutionViewportAsDefaultViewport(void *self, bool aUseDynamicResolutionViewport);
extern bool BSPreCulledObjects_QEnabled();
extern void BSPreCulledObjects_BeginFrame();
extern void BSPrecomputedVisibility_MultiCellVisibilityData_Update(void *self, bool abImmediate);
extern void BSGraphics_Renderer_SetClearColor(void *self, float r, float g, float b, float a);
extern void NiCullingProcess_SetFrustum(NiCullingProcess *self,
                          class NiFrustum const &kFrustum);
extern void BSShaderManager_UpdateSLIMode();
extern void BSShaderUtil_SetCameraFOV_NiCamera_float_float_float(class NiCamera *apCamera, float afFOV, float afFar,
                          float afNear);
extern void BSShaderManager_SetFOV(float afFOV);
extern void NiAVObject_Update(NiAVObject *self, class NiUpdateData &arData);
extern void BSGraphics_State_UpdateTemporalData(void *self);

extern float powf_2(float, float);
namespace DrawWorld {
// src: PC_PDB_2019 0x14284d9d0
void Begin() {
  BSGraphics_RenderTargetManager_SetUseDynamicResolutionViewportAsDefaultViewport(&BSGraphics_gRenderTargetManager, true);
  if (BSPreCulledObjects_QEnabled())
    BSPreCulledObjects_BeginFrame();
  BSPrecomputedVisibility_MultiCellVisibilityData_Update(BSTSingletonSDMBase_pinstanceS_31, false);
  DrawWorld_spDrawWorldAccum->SetZPrePass(bZPrePass.uValue.b);
  DrawWorld_spDrawWorldAccum->ClearDebugStats();
  DrawWorld_spDraw1stPersonAccum->SetZPrePass(bZPrePass.uValue.b);
  DrawWorld_spDraw1stPersonAccum->ClearDebugStats();
  DrawWorld_spScreenSplatterAccum->ClearDebugStats();
  DrawWorld_pVisCamera = DrawWorld_pCamera;
  float red = powf_2(BSShaderManager_kBackgroundColor, 2.2f);
  float green = powf_2(BSShaderManager_kBackgroundColor_g, 2.2f);
  float blue = powf_2(BSShaderManager_kBackgroundColor_b, 2.2f);
  BSGraphics_Renderer_SetClearColor(&BSGraphics_gRenderer, red, green, blue, 1.0f);
  BSShaderManager_St->kEyePosition = DrawWorld_pVisCamera->worldTranslate;
  DrawWorld_spDrawWorldAccum->kEyePosition = DrawWorld_pVisCamera->worldTranslate;
  DrawWorld_pDrawWorldGeomListCullProc0->m_pkCamera = DrawWorld_pVisCamera;
  NiCullingProcess_SetFrustum(DrawWorld_pDrawWorldGeomListCullProc0, DrawWorld_pVisCamera->m_kViewFrustum);
  DrawWorld_pDrawWorldGeomListCullProc1->m_pkCamera = DrawWorld_pVisCamera;
  NiCullingProcess_SetFrustum(DrawWorld_pDrawWorldGeomListCullProc1, DrawWorld_pVisCamera->m_kViewFrustum);
  DrawWorld_pCamera->m_kPort = BSShaderManager_kFramebufferViewport;
  BSShaderManager_UpdateSLIMode();
  float fov = DrawWorld_fAdjustedWorldFOV;
  if (DrawWorld_bUpdateFOV) {
    BSShaderUtil_SetCameraFOV_NiCamera_float_float_float(DrawWorld_pCamera, fov, DrawWorld_fFarDistance, DrawWorld_fNearDistance);
    BSShaderManager_SetFOV(fov);
  }
  if (DrawWorld_bRenderingMenuBG) {
    Viewport port = {0, 1, 1, 0};
    DrawWorld_pCamera->m_kPort = port;
  }
  DrawWorld_pSkyRoot->localTranslate = DrawWorld_pVisCamera->worldTranslate;
  NiUpdateData SkyUpdateData(0.0f, DrawWorld_pVisCamera, 0);
  NiAVObject_Update(DrawWorld_pSkyRoot, SkyUpdateData);
  DrawWorld_pWeatherRoot->localTranslate = DrawWorld_pVisCamera->worldTranslate;
  NiUpdateData WeatherUpdateData(DrawWorld_fCellAppTime, 0, 1);
  NiAVObject_Update(DrawWorld_pWeatherRoot, WeatherUpdateData);
  ImageSpaceEffectRadialBlur_pWorldCamera = DrawWorld_pVisCamera;
  ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMin = NiPoint3_INFINITY_POINT3;
  ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMax = -NiPoint3_INFINITY_POINT3;
  DrawWorld_pShadowSceneNode = BSShaderManager_St;
  if (DrawWorld_b1stPersonInWorld) {
    DrawWorld_f1stPersonFar = 1.0f;
    DrawWorld_fFullNear = 0.0f;
  } else {
    DrawWorld_f1stPersonFar = 0.01f;
    DrawWorld_fFullNear = 0.01f;
  }
  BSGraphics_State_UpdateTemporalData(&BSGraphics_gState);
}
} // namespace DrawWorld
}   // namespace ns_DrawWorld_Begin

// @f4 0x14284ddd0
namespace ns_DrawWorld_LightUpdate {
class NiAVObject;
class NiNode;
class BSCullingProcess;

struct NiAVObjectVTable {
    void* precedingSlots[45];
    void (*setAppCulled)(NiAVObject*, bool);
};

struct RotationAxis {
    NiPoint3 direction;
    float padding;
};

struct NiTransform {
    RotationAxis rotate[3];
    NiPoint3 translate;
    float scale;
};

class NiAVObject {
public:
    void SetAppCulled(bool culled) { methods->setAppCulled(this, culled); }

    NiAVObjectVTable* methods;
    char pad08[0x20];
    NiNode* parent;
    NiTransform local;
    NiTransform world;
};

class NiNode : public NiAVObject {};
class NiCamera : public NiAVObject {};

class ShadowSceneNode {
public:
    static void ProcessAllQueuedLights(BSCullingProcess*);
    static bool UpdateQueuedObjectLightingStart(NiAVObject*, ShadowSceneNode*, bool, bool);
    void ComputeAverageLightPos(const NiPoint3&, const NiPoint3&);

    char pad000[0x300];
    NiPoint3 lightingOrigin;
};

extern "C" NiAVObject* DrawWorld_p1stPerson;
extern "C" BSCullingProcess* DrawWorld_pDrawWorldGeomListCullProc0;
extern "C" NiCamera* DrawWorld_pCamera;
extern "C" ShadowSceneNode* BSShaderManager_St[];
extern "C" bool DrawWorld_b1stPersonEnable;
extern "C" NiPoint3 NiPoint3_ZERO_2;

// Q14: the component-wise transfers preserve the load and store order.
static inline void CopyPoint(NiPoint3& dest, const NiPoint3& src)
{
    dest.x = src.x;
    dest.y = src.y;
    dest.z = src.z;
}

namespace DrawWorld {
// src: PC_PDB_2019 0x14284ddd0
void LightUpdate()
{
    NiAVObject*& firstPerson = DrawWorld_p1stPerson;
    ShadowSceneNode*& scene = BSShaderManager_St[0];
    NiCamera*& camera = DrawWorld_pCamera;

    firstPerson->SetAppCulled(false);
    ShadowSceneNode::ProcessAllQueuedLights(DrawWorld_pDrawWorldGeomListCullProc0);

    CopyPoint(scene->lightingOrigin, camera->parent->local.translate);
    ShadowSceneNode::UpdateQueuedObjectLightingStart(firstPerson, scene, true, true);
    CopyPoint(scene->lightingOrigin, NiPoint3_ZERO_2);

    {
        NiPoint3 direction;
        CopyPoint(direction, camera->world.rotate[0].direction);
        scene->ComputeAverageLightPos(camera->world.translate, direction);
    }
    firstPerson->SetAppCulled(!DrawWorld_b1stPersonEnable);
}
}
}   // namespace ns_DrawWorld_LightUpdate

// @f4 0x14284dee0
namespace ns_DrawWorld_UpdateWater {
extern bool DrawWorld_bWaterEnable;
extern void* BSShaderManager_St[];
extern void* DrawWorld_pDrawWorldGeomListCullProc0;
extern void (*DrawWorld_UpdateWaterFunc)(void* argument);

// When enabled at 0x1438c938b, runs the callback at 0x146723280 with the manager's +0x225 flag set.
void DrawWorld_UpdateWater()
{
    if (DrawWorld_bWaterEnable) {
        char* manager = static_cast<char*>(BSShaderManager_St[0]);
        char saved = manager[0x225];
        manager[0x225] = 1;
        DrawWorld_UpdateWaterFunc(DrawWorld_pDrawWorldGeomListCullProc0);
        manager[0x225] = saved;
    }
}
}   // namespace ns_DrawWorld_UpdateWater

// @f4 0x14284ef00
namespace ns_lambda_231906de_operator_call {
extern "C" {
    void BSCullingGroup_Add(void* param_rcx, void* param_rdx, void* param_r8, uint32_t param_r9);
}

int32_t lambda_231906de_operator_call(void* param_rcx, void* param_rdx)
{
    void* param_rcx_deref = *(void**)param_rcx;
    void* param_r8_adj = (void*)((uint8_t*)param_rdx + 0xb0);
    uint32_t param_r9_zero = 0;

    BSCullingGroup_Add(param_rcx_deref, param_rdx, param_r8_adj, param_r9_zero);

    return 1;
}
}   // namespace ns_lambda_231906de_operator_call

// @f4 0x14284ef40
namespace ns_lambda_e531183c_operator_call {
extern "C" {
    void BSCullingGroup_Add(void* param_rcx, void* param_rdx, void* param_r8, uint32_t param_r9);
}

int32_t lambda_e531183c_operator_call(void* param_rcx, void* param_rdx)
{
    void* param_rcx_deref = *(void**)param_rcx;
    void* param_r8_adj = (void*)((uint8_t*)param_rdx + 0xb0);
    uint32_t param_r9_zero = 0;

    BSCullingGroup_Add(param_rcx_deref, param_rdx, param_r8_adj, param_r9_zero);

    return 1;
}
}   // namespace ns_lambda_e531183c_operator_call

// @f4 0x14284ef70
namespace ns_DrawWorld_Add1stPersonGeomToCuller {
class NiNode;
class BSGeometry;
class NiCamera;
class NiBound {
public:
  NiPoint3 m_kCenter;
  float m_fRadius;
};
class NiRTTI;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class NiObject : public NiRefObject {
public:
  virtual const NiRTTI *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
};
class NiAVObject : public NiObject {
public:
  char sceneTransforms[0xb0 - 0x10];
  NiBound m_kWorldBound;
  char previousTransformAndCollision[0x108 - 0xc0];
  uint64_t m_uFlags, uiUserData;
  float fFadeAmount;
  unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel,
      ucPreviousMeshLODLevel;
};
class BSGeometry : public NiAVObject {};
template <class T> class NiPointer {
public:
  T *Get() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  T *m_pObject;
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};
template <class T> class NiTObjectArray {
public:
  virtual ~NiTObjectArray();
  T &GetAt(unsigned i) const { return m_pBase[i]; }
  T *m_pBase;
  unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};
class NiNode : public NiAVObject {
public:
  NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
};
class BSCullingGroup {
public:
  void StartAdding(const NiCamera *);
  void Add(NiAVObject *, const NiBound &, unsigned);
  char cullingState[0x160];
  NiCamera *pCamera;
  bool bUseExistingVis, bCallFadeNodeOnVisible, bIgnorePrecull;
};
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  struct Iterator {
    T *entry;
    Iterator(T *first) : entry(first) {}
    bool operator!=(const Iterator &other) const {
      return entry != other.entry;
    }
    Iterator &operator++() {
      ++entry;
      return *this;
    }
    T &operator*() const { return *entry; }
  };
  Iterator begin() const {
    T *first = static_cast<T *>(data);
    if (!size)
      first = 0;
    return first;
  }
  Iterator end() const {
    T *last = 0;
    if (size)
      last = static_cast<T *>(data) + size;
    return last;
  }
  void clear() {
    T *items = static_cast<T *>(data);
    unsigned count = size;
    if (items) {
      for (unsigned i = 0; i < count; ++i)
        items[i].~T();
      size = 0;
    }
  }
};
namespace BSVisit {
enum BSVisitControl { Continue, Stop };
struct DrawWorldGeometryFunctor {

  BSVisitControl operator()(NiAVObject *object) const {
    object->m_uFlags |= 0x800;
    object->m_kWorldBound.m_fRadius = 1.f;
    return Continue;
  }
};
template <class Visitor>
BSVisitControl TraverseScenegraphGeometries(NiAVObject *object,
                                            const Visitor &visitor) {
  BSVisitControl result = Continue;
  if (object) {
    if (BSGeometry *geometry = object->IsGeometry())
      result = visitor(geometry);
    else if (NiNode *node = object->IsNode()) {
      unsigned count = node->m_kChildren.m_usSize;
      for (unsigned i = 0; i < count && result != Stop; ++i)
        result = TraverseScenegraphGeometries(node->m_kChildren.GetAt(i).Get(),
                                              visitor);
    }
  }
  return result;
}
} // namespace BSVisit
extern NiAVObject *DrawWorld_p1stPerson;
extern NiCamera *DrawWorld_sp1stPersonCamera;
extern BSCullingGroup DrawWorld_k1stPersonCullingGroup;
extern BSTArray<NiPointer<NiAVObject>> DrawWorld_Additional1stPersonGeom;
extern void (*DrawWorld_Additional1stPersonFunc)(BSTArray<NiPointer<NiAVObject>> &);
namespace DrawWorld {
void Add1stPersonGeomToCuller();
}
// src: PC_PDB_2019 0x14284ef70
void DrawWorld::Add1stPersonGeomToCuller() {
  NiNode *root = DrawWorld_p1stPerson->IsNode();
  if (root) {
    DrawWorld_k1stPersonCullingGroup.StartAdding(DrawWorld_sp1stPersonCamera);
    DrawWorld_k1stPersonCullingGroup.bCallFadeNodeOnVisible = true;
    unsigned count = root->m_kChildren.m_usSize;
    for (unsigned i = 0; i < count; ++i) {
      NiAVObject *child = root->m_kChildren.GetAt(i).Get();
      if (child)
        DrawWorld_k1stPersonCullingGroup.Add(child, child->m_kWorldBound, 0);
    }
    DrawWorld_Additional1stPersonGeom.clear();
    if (DrawWorld_Additional1stPersonFunc)
      DrawWorld_Additional1stPersonFunc(DrawWorld_Additional1stPersonGeom);
    for (const auto &item : DrawWorld_Additional1stPersonGeom) {
      NiAVObject *object = item.Get();
      object->m_uFlags |= 0x800;
      NiAVObject *subtree = item.Get();
      object->m_kWorldBound.m_fRadius = 1.0f;
      BSVisit::DrawWorldGeometryFunctor visitor = {};
      BSVisit::TraverseScenegraphGeometries(subtree, visitor);
      DrawWorld_k1stPersonCullingGroup.Add(item.Get(), item.Get()->m_kWorldBound, 0);
    }
  }
}
}   // namespace ns_DrawWorld_Add1stPersonGeomToCuller

// @f4 0x142852520
namespace ns_DrawWorld_DecalHasAllRequiredTextures {
void DrawWorld_DecalHasAllRequiredTextures(int64_t argument1)
{
  int64_t *value1;
  uint32_t value2;
  bool value3;
  uint32_t kind;
  uint32_t elementKind;

  value3 = false;
  if (*(int64_t *)(argument1 + 0x10) != 0) {
    kind = *(uint32_t *)(*(int64_t *)(argument1 + 0x10) + 0xc) & 0x70000000;
    value3 = (kind == 0x30000000) || (kind == 0x40000000);
  }
  value2 = 1;
  value1 = (int64_t *)(argument1 + 0x18);
  do {
    if (!value3) {
      return;
    }
    if ((*value1 == 0) ||
        (((elementKind = *(uint32_t *)(*value1 + 0xc) & 0x70000000),
          ((elementKind == 0x30000000) || (elementKind == 0x40000000))))) {
      value3 = true;
    }
    else {
      value3 = false;
    }
    value2 = value2 + 1;
    value1 = value1 + 1;
  } while (value2 < 10);
  return;
}
}   // namespace ns_DrawWorld_DecalHasAllRequiredTextures

// @f4 0x1428527c0
namespace ns_lambda_013b46da_operator_call {
class NiAVObject;
class NiCamera;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class BSMultiBoundShape : public NiRefObject
{
public:
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void vf58();
    virtual void vf60();
    virtual void vf68();
    virtual void vf70();
    virtual void vf78();
    virtual void vf80();
    virtual void vf88();
    virtual void vf90();
    virtual void vf98();
    virtual void vfa0();
    virtual void vfa8();
    virtual void vfb0();
    virtual void vfb8();
    virtual void vfc0();
    virtual void vfc8();
    virtual void vfd0();
    virtual void vfd8();
    virtual void vfe0();
    virtual void vfe8();
    virtual void vff0();
    virtual void vff8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual void vf140();
    virtual void vf148();
    virtual void vf150();
    virtual void vf158();
    virtual void vf160();
    virtual void vf168();
    virtual void vf170();
    virtual void vf178();
    virtual void vf180();
    virtual void vf188();
    virtual bool IntersectsCamera(NiCamera* pCamera);

    enum BSMBCullResult
    {
        BSMB_CULL_UNKNOWN = 0,
        BSMB_CULL_VISIBLE = 1,
    };

    BSMBCullResult kCullResult;
};

class BSMultiBound : public NiRefObject
{
public:
    unsigned int uiBoundFrameCount;
    BSMultiBoundShape* spShape;
};

namespace BSDeferredDecal
{
    class BSDFDecal : public NiRefObject
    {
    public:
        unsigned char hTextureHandles[0x50];
        NiAVObject* spDynamicObject;
        BSMultiBound* pMultibound;
        NiMatrix3 kProjection;
        NiPoint3A kOrigin;
        float fDecalWidth;
        float fDecalHeight;
        float fDecalDepth;
        float fParallaxOcclusionScale;
        float fAlpha;
        unsigned short uiStencilRef;
        unsigned char ucSubTex;
        unsigned char maxParralaxOcclusionSteps;
        bool bMultiplicative;
        bool bUseGBufferNormals;
        bool bIsFirstInstance;
        bool bIntersectFrustrum;
        bool bParallaxOcclusionShadows;
    };
}

namespace DrawWorld
{
    int DecalSortCompare(BSDeferredDecal::BSDFDecal* apLeft, BSDeferredDecal::BSDFDecal* apRight);
}

bool DrawWorld_DecalHasAllRequiredTextures(BSDeferredDecal::BSDFDecal* apDecal);   // DrawWorld::DecalHasAllRequiredTextures

template <class T, class Compare, class Allocator, class Key>
uint32_t FindFirstGreaterThanSorted(const BSTArray<T, Allocator>& kArray, const Key& kKey, Compare& kCompare);

template <class T, class Allocator, class Compare>
__forceinline uint32_t InsertSorted(BSTArray<T, Allocator>& kArray, const T& kKey, T kItem, Compare& kCompare)
{
    uint32_t uiIndex = FindFirstGreaterThanSorted(kArray, kKey, kCompare);
    if (uiIndex == 0xFFFFFFFF)
    {
        uiIndex = kArray.AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(&kArray), kArray.QAllocSize(), sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(kArray.QBuffer()) + uiIndex) T(kItem);
    }
    else if (kArray.InsertUninitialized(BSTArrayAllocatorFunctor<Allocator>(&kArray), kArray.QBuffer(), kArray.QAllocSize(), uiIndex, sizeof(T)))
    {
        new (static_cast<T*>(kArray.QBuffer()) + uiIndex) T(kItem);
    }
    return uiIndex;
}

struct VisibleGeometryTraverser
{
    bool* pVisible;
};

void BSVisit_TraverseScenegraphGeometries_lambda_51361544(NiAVObject* apRoot, VisibleGeometryTraverser& kTraverser);   // BSVisit::TraverseScenegraphGeometries<lambda>

struct DecalVisibilityClosure
{
    NiCamera* pCamera;
    BSTArray<BSDeferredDecal::BSDFDecal*, BSScrapArrayAllocator>* pDecals;
    uint32_t* pVisibleCount;
};

// <lambda_013b46da927b473b7e31c8b1de839da0>::operator() in DrawWorld.cpp
BSContainer::ForEachResult lambda_013b46da_operator_call(DecalVisibilityClosure* apClosure, BSDeferredDecal::BSDFDecal* apDecal)
{
    BSDeferredDecal::BSDFDecal* pDecal = apDecal;
    bool bvisible;
    if (DrawWorld_DecalHasAllRequiredTextures(pDecal))
    {
        bvisible = false;
        if (pDecal->pMultibound)
        {
            bvisible = pDecal->pMultibound->spShape->kCullResult == BSMultiBoundShape::BSMB_CULL_VISIBLE;
        }
        else if (pDecal->spDynamicObject)
        {
            VisibleGeometryTraverser traverser = { &bvisible };
            BSVisit_TraverseScenegraphGeometries_lambda_51361544(pDecal->spDynamicObject, traverser);
        }

        if (bvisible)
        {
            if (pDecal->pMultibound)
                pDecal->bIntersectFrustrum = pDecal->pMultibound->spShape->IntersectsCamera(apClosure->pCamera);

            uint32_t uiIndex = InsertSorted(*apClosure->pDecals, apDecal, pDecal, DrawWorld::DecalSortCompare);

            BSDeferredDecal::BSDFDecal* pPrev;
            if (uiIndex == 0 || (pPrev = static_cast<BSDeferredDecal::BSDFDecal**>(apClosure->pDecals->QBuffer())[uiIndex - 1], DrawWorld::DecalSortCompare(pPrev, pDecal)))
            {
                pDecal->bIsFirstInstance = true;
                ++*apClosure->pVisibleCount;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_lambda_013b46da_operator_call

// @f4 0x1428568b0
namespace ns_DrawWorld_ForwardAlphaImpl {
struct Point3 {
    float x, y, z;

    Point3& operator=(const Point3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct CameraParent {
    uint8_t unknown00[0x60];
    Point3 position;
};

struct Camera {
    uint8_t unknown00[0x28];
    CameraParent* parent;
};

struct RenderPass {
    uint8_t unknown00[0x10];
    Camera* camera;
};

struct RenderTargets;
struct Renderer;
extern RenderTargets BSGraphics_gRenderTargetManager;
extern Renderer BSGraphics_gState;
extern Camera* BSShaderManager_spCamera;
extern Camera* DrawWorld_pCamera;
extern Camera* DrawWorld_sp1stPersonCamera;
extern RenderPass* DrawWorld_spDrawWorldAccum;
extern RenderPass* DrawWorld_spDraw1stPersonAccum;
extern uint32_t BSShaderManager_St_uiCameraInWaterState;
extern Point3 BSShaderManager_St_ForwardLightOffset_x;
extern const Point3 NiPoint3_ZERO_2;
extern float DrawWorld_f1stPersonFar, DrawWorld_fFullFar;
extern float DrawWorld_f1stPersonNear, DrawWorld_fFullNear;

void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(RenderTargets*, uint32_t slot, int target, uint32_t mode);
void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(RenderTargets*, uint32_t buffer, uint32_t mode, uint32_t slice, bool readOnly);
void BSShaderAccumulator_SortAlphaPasses(RenderPass*);
void BSShaderAccumulator_RenderAlphaGeometry(RenderPass*);
void BSGraphics_State_SetCameraData(Renderer*, Camera*, bool useCamera, float horizontalScale, float verticalScale);
void BSShaderAccumulator_RenderGeometryGroup(RenderPass*, uint32_t group, bool enabled);
void BSShaderAccumulator_FinishAccumulating_Standard_PostResolveDepth(RenderPass*);

// src: the renderer binds six color slots, selects a depth buffer, and switches between two pass cameras.
void ConfigureRenderPassCameras()
{
    BSShaderManager_spCamera = DrawWorld_pCamera;
    // Keep target 1 in the first slot and unbind the other five.
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 1, 3);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 1, -1, 3);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 2, -1, 3);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 3, -1, 3);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 4, -1, 3);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 5, -1, 3);
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 1, 3, 0, false);
    BSShaderAccumulator_SortAlphaPasses(DrawWorld_spDrawWorldAccum);
    DrawWorld_spDraw1stPersonAccum->camera = DrawWorld_sp1stPersonCamera;

    if (BSShaderManager_St_uiCameraInWaterState == 3) {
        BSShaderAccumulator_RenderAlphaGeometry(DrawWorld_spDrawWorldAccum);
        BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_sp1stPersonCamera, true, DrawWorld_f1stPersonNear, DrawWorld_f1stPersonFar);
        BSShaderManager_St_ForwardLightOffset_x = DrawWorld_pCamera->parent->position;
        BSShaderAccumulator_RenderAlphaGeometry(DrawWorld_spDraw1stPersonAccum);
        BSShaderManager_St_ForwardLightOffset_x = NiPoint3_ZERO_2;
        BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_pCamera, true, DrawWorld_fFullNear, DrawWorld_fFullFar);
    }
    BSShaderAccumulator_RenderGeometryGroup(DrawWorld_spDrawWorldAccum, 8, false);
    BSShaderAccumulator_FinishAccumulating_Standard_PostResolveDepth(DrawWorld_spDrawWorldAccum);
    if (BSShaderManager_St_uiCameraInWaterState != 3) {
        BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_sp1stPersonCamera, true, DrawWorld_f1stPersonNear, DrawWorld_f1stPersonFar);
        BSShaderManager_St_ForwardLightOffset_x = DrawWorld_pCamera->parent->position;
        BSShaderAccumulator_RenderAlphaGeometry(DrawWorld_spDraw1stPersonAccum);
        BSShaderManager_St_ForwardLightOffset_x = NiPoint3_ZERO_2;
        BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_pCamera, true, DrawWorld_fFullNear, DrawWorld_fFullFar);
    }
}
}   // namespace ns_DrawWorld_ForwardAlphaImpl

// @f4 0x142856b70
namespace ns_DrawWorld_Forward {
// The renderer's cached pipeline state: what is bound, and which parts changed.
struct ShadowState
{
    uint32_t dirtyFlags;           // 0x00
    uint32_t unk04[4];                   // 0x04
    uint32_t textureChangedMask;      // 0x14
    uint8_t unk18[0xb8 - 0x18];
    uint32_t unkb8;                      // 0xb8, depth-stencil group (flag 8)
    uint32_t unkbc;                      // 0xbc
    uint32_t unkc0;                      // 0xc0, depth-stencil group (flag 8)
    uint8_t unkc4[0xd0 - 0xc4];
    uint32_t unkd0;                      // 0xd0, rasterizer group (flag 0x10)
    uint8_t unkd4[0x3e0 - 0xd4];
    void* textures[16];             // 0x3e0
};

// Per-context renderer data; the shadow state sits 0x1b70 bytes in.
struct RenderContext
{
    uint8_t unk0000[0x1b70];
    ShadowState stateBlock;     // 0x1b70
};

// The layer count of a render target's surface.
struct RenderTargetSurface
{
    uint8_t unk00[0x1c];
    int32_t unk1c;                       // 0x1c
};

// The camera a pass renders from; its position sits in the node at 0x28.
struct RenderCameraNode
{
    uint8_t unk00[0x60];
    float x;                             // 0x60
    float y;                             // 0x64
    float z;                             // 0x68
};

struct RenderCamera
{
    uint8_t unk00[0x28];
    RenderCameraNode* node;              // 0x28
};

// A render target the pass draws into.
struct Target
{
    uint8_t unk000[0x498];
    RenderTargetSurface* surface;        // 0x498
    uint8_t unk4a0[0x560 - 0x4a0];
    uint32_t unk560;                     // 0x560
};

// Renderer settings: whether the pass runs.
struct RenderPassSettings
{
    uint8_t unk000[0x226];
    bool unk226;                         // 0x226
    bool enabled;                        // 0x227
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

extern float DrawWorld_f1stPersonNear;
extern float DrawWorld_fFullNear;
extern const float DrawWorld_f1stPersonFar;
extern const float DrawWorld_fFullFar;
extern Target* DrawWorld_spDrawWorldAccum;
extern Target* DrawWorld_spDraw1stPersonAccum;
extern void* DrawWorld_sp1stPersonCamera;
extern RenderCamera* DrawWorld_pCamera;
extern void* BSShaderManager_spCamera;
extern uint8_t BSGraphics_gState;
extern uint8_t BSGraphics_gRenderTargetManager;
extern RenderPassSettings* BSShaderManager_St;
extern float BSShaderManager_St_ForwardLightOffset_x;
extern float BSShaderManager_St_ForwardLightOffset_y;
extern float BSShaderManager_St_ForwardLightOffset_z;
extern const float NiPoint3_ZERO_2;
extern const float NiPoint3_ZERO_y;
extern const float NiPoint3_ZERO_z;
extern void* ImageSpaceManager_pInstance;
extern void (*DrawWorld_LensFlareRenderFn)(RenderCamera* camera);

void BSShaderAccumulator_RenderOpaqueDecals(Target* target);
void BSShaderAccumulator_RenderBlendedDecals(Target* target);
void BSShaderAccumulator_RenderBatches(Target* target, int mode, bool enable, int reference);
void BSShaderAccumulator_RenderGeometryGroup(Target* target, int mode, int value);
void BSShaderAccumulator_ClearGroupPasses(Target* target, int slot, int value);
void BSShaderAccumulator_ClearActivePasses(Target* target, bool enable);
void BSGraphics_State_SetCameraData(void* camera, void* source, bool apply, float near, float far);
void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(void* bindings, int index, int slot, int flags);
void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(void* bindings, int index, int slot, int flags, bool apply);
void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(void* bindings);
void BSGeometryListCullingProcess_RegisterCollectedGeometry(void* pass, Target* target);
void BSCullingGroup_AccumulatePasses(void* accumulator, Target* target);
bool BSShaderAccumulator_QPassesWithinRange(Target* target, int mode, bool enable, int reference);
void BSShaderAccumulator_RenderBatchesInOrder(Target* target, int mode, bool enable);
void DrawWorld_ForwardAlphaImpl();
void ImageSpaceManager_RenderEffect_ImageSpaceManager(void* pool, int size, int count, int flags, void* owner);

static inline ShadowState* GetShadowState()
{
    RenderContext* context = BSGraphics_pCurContext;
    return context != NULL ? &context->stateBlock : &BSGraphics_pDefaultContext->stateBlock;
}

static inline void SetShadowStateC0(uint32_t mode)
{
    ShadowState* state = GetShadowState();
    if (state->unkc0 != mode)
    {
        state->dirtyFlags |= 8;
        state->unkc0 = mode;
    }
}

static inline void SetShadowStateB8(uint32_t mode)
{
    ShadowState* state = GetShadowState();
    if (state->unkb8 != mode)
    {
        state->dirtyFlags |= 8;
        state->unkb8 = mode;
    }
}

static inline void SetShadowStateD0(uint32_t mode)
{
    ShadowState* state = GetShadowState();
    if (state->unkd0 != mode)
    {
        state->dirtyFlags |= 0x10;
        state->unkd0 = mode;
    }
}

// Renders the pass for both targets from the scene camera, then restores
// the shader bindings and the cached depth and rasterizer state.
void DrawWorld_Forward()
{
    SetShadowStateD0(1);
    if (BSShaderManager_St->unk226)
        SetShadowStateB8(1);
    BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_pCamera, true, DrawWorld_fFullNear, DrawWorld_fFullFar);

    if (BSShaderAccumulator_QPassesWithinRange(DrawWorld_spDrawWorldAccum, 0, false, -1) || BSShaderAccumulator_QPassesWithinRange(DrawWorld_spDraw1stPersonAccum, 0, false, -1))
    {
        BSShaderAccumulator_RenderBatches(DrawWorld_spDrawWorldAccum, 0, false, -1);
        BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_sp1stPersonCamera, true, DrawWorld_f1stPersonNear, DrawWorld_f1stPersonFar);
        RenderCameraNode* node = DrawWorld_pCamera->node;
        BSShaderManager_St_ForwardLightOffset_x = node->x;
        BSShaderManager_St_ForwardLightOffset_y = node->y;
        BSShaderManager_St_ForwardLightOffset_z = node->z;
        BSShaderAccumulator_RenderBatches(DrawWorld_spDraw1stPersonAccum, 0, false, -1);
        BSShaderManager_St_ForwardLightOffset_x = NiPoint3_ZERO_2;
        BSShaderManager_St_ForwardLightOffset_y = NiPoint3_ZERO_y;
        BSShaderManager_St_ForwardLightOffset_z = NiPoint3_ZERO_z;
        BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_pCamera, true, DrawWorld_fFullNear, DrawWorld_fFullFar);
    }

    BSShaderAccumulator_RenderGeometryGroup(DrawWorld_spDrawWorldAccum, 8, 0);
    BSShaderAccumulator_RenderBatches(DrawWorld_spDrawWorldAccum, 8, false, -1);
    BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_sp1stPersonCamera, true, DrawWorld_f1stPersonNear, DrawWorld_f1stPersonFar);
    BSShaderAccumulator_RenderGeometryGroup(DrawWorld_spDraw1stPersonAccum, 8, 0);
    BSShaderAccumulator_RenderBatches(DrawWorld_spDraw1stPersonAccum, 8, false, -1);
    BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_pCamera, true, DrawWorld_fFullNear, DrawWorld_fFullFar);

    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 1, 32, 3);
    BSShaderAccumulator_RenderBatchesInOrder(DrawWorld_spDrawWorldAccum, 7, true);
    BSShaderAccumulator_RenderGeometryGroup(DrawWorld_spDrawWorldAccum, 14, 0);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 1, -1, 3);
    DrawWorld_ForwardAlphaImpl();
    DrawWorld_LensFlareRenderFn(DrawWorld_pCamera);

    SetShadowStateB8(0);
    SetShadowStateD0(1);
    SetShadowStateC0(0);

    if (DrawWorld_spDrawWorldAccum->surface->unk1c > 0)
    {
        ImageSpaceManager_RenderEffect_ImageSpaceManager(ImageSpaceManager_pInstance, 0x48, 1, 2, NULL);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 1, 3);
        BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 1, 3, 0, false);
        BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
        BSShaderAccumulator_RenderGeometryGroup(DrawWorld_spDrawWorldAccum, 15, 0);
    }
}
}   // namespace ns_DrawWorld_Forward

// @f4 0x142856fa0
namespace ns_DrawWorld_Refraction {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45(unsigned char);
};

extern Object* DrawWorld_pSunQueryGeom;
extern float DrawWorld_f1stPersonFar;
extern float DrawWorld_fFullFar;
extern float DrawWorld_f1stPersonNear;
extern float DrawWorld_fFullNear;
extern void* DrawWorld_pCamera;
extern void* DrawWorld_sp1stPersonCamera;
extern void* DrawWorld_spDrawWorldAccum;
extern void* DrawWorld_spDraw1stPersonAccum;
int BSShaderAccumulator_GetRefractivePassCount(void*);
void BSShaderAccumulator_RenderNormals(void*, void*, float, float, float, float);
void BSShaderAccumulator_ClearGroupPasses(void*, int, int);
void BSShaderAccumulator_DoSunOcclusionQueury(void*, void*, int, void*);

void DrawWorld_Refraction()
{
    if (BSShaderAccumulator_GetRefractivePassCount(DrawWorld_spDrawWorldAccum) != 0)
    {
        BSShaderAccumulator_RenderNormals(DrawWorld_spDrawWorldAccum, DrawWorld_sp1stPersonCamera, DrawWorld_f1stPersonNear, DrawWorld_f1stPersonFar, DrawWorld_fFullNear, DrawWorld_fFullFar);
    }
    else
    {
        BSShaderAccumulator_ClearGroupPasses(DrawWorld_spDrawWorldAccum, 0 + 6, 0);
        BSShaderAccumulator_ClearGroupPasses(DrawWorld_spDrawWorldAccum, 0 + 5, 0);
    }
    if (BSShaderAccumulator_GetRefractivePassCount(DrawWorld_spDraw1stPersonAccum) != 0)
    {
        BSShaderAccumulator_RenderNormals(DrawWorld_spDraw1stPersonAccum, DrawWorld_sp1stPersonCamera, DrawWorld_f1stPersonNear, DrawWorld_f1stPersonFar, DrawWorld_f1stPersonNear, DrawWorld_f1stPersonFar);
    }
    else
    {
        BSShaderAccumulator_ClearGroupPasses(DrawWorld_spDraw1stPersonAccum, 0 + 6, 0);
        BSShaderAccumulator_ClearGroupPasses(DrawWorld_spDraw1stPersonAccum, 0 + 5, 0);
    }
    if (DrawWorld_pSunQueryGeom != 0)
    {
        DrawWorld_pSunQueryGeom->vf45(0);
        BSShaderAccumulator_DoSunOcclusionQueury(DrawWorld_spDrawWorldAccum, DrawWorld_pSunQueryGeom, 1, DrawWorld_pCamera);
        DrawWorld_pSunQueryGeom->vf45(1);
        return;
    }
}
}   // namespace ns_DrawWorld_Refraction

// @f4 0x1428570d0
namespace ns_DrawWorld_NotifyDoneRendering {
extern uint8_t DrawWorld_b1stPersonEnable;
extern uint32_t DrawWorld_ui1stPersonThreadStage;
extern uint32_t DrawWorld_uiScenegraphThreadStage;
extern uint32_t DrawWorld_CompositeThreadStage;

void BSThreadStagesManager_SetThreadStage(uint32_t);

void DrawWorld_NotifyDoneRendering()
{
    BSThreadStagesManager_SetThreadStage(DrawWorld_CompositeThreadStage);
    BSThreadStagesManager_SetThreadStage(DrawWorld_uiScenegraphThreadStage);
    if (DrawWorld_b1stPersonEnable == 0) {
        BSThreadStagesManager_SetThreadStage(DrawWorld_ui1stPersonThreadStage);
    }
}
}   // namespace ns_DrawWorld_NotifyDoneRendering

// @f4 0x142857300
namespace ns_DrawWorld_InvalidatePreviousFrameCameraData {
// src: PC_PDB_2019 0x142857300
// void DrawWorld::InvalidatePreviousFrameCameraData() (BSShader/DrawWorld.cpp): resets the renderer's previous-frame
// camera data, then makes the previous camera direction and position the current ones and reads the current ones
// from the camera's world transform.

// src: modding community (NiPoint3)
struct NiPoint3
{
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3& operator=(const NiPoint3& arPt)
    {
        x = arPt.x;
        y = arPt.y;
        z = arPt.z;
        return *this;
    }

    float x, y, z;
};

// src: modding community (NiMatrix3: three rows padded to 16 bytes)
struct NiMatrix3
{
    float entry[3][4];
};

// src: modding community (NiTransform)
struct NiTransform
{
    NiMatrix3 m_Rotate;     // 00
    NiPoint3 m_Translate;   // 30
    float m_fScale;         // 3c
};

// src: modding community (NiCamera, reduced to its world transform)
class NiCamera
{
public:
    char unk00[0x70];
    NiTransform m_kWorld;   // 70
};

namespace BSGraphics
{
// src: PC_PDB_2019 (BSGraphics::State)
class State
{
public:
    void UpdateAllPreviousFrameCameraData();
};
}

extern BSGraphics::State BSGraphics_gState;   // the renderer state
extern NiCamera* DrawWorld_pCamera;           // DrawWorld's camera
extern NiPoint3 DrawWorld_kCurrentWorldLoc;            // current camera position
extern NiPoint3 DrawWorld_kCurrentWorldDir;            // current camera direction
extern NiPoint3 DrawWorld_kPreviousWorldLoc;            // previous camera position
extern NiPoint3 DrawWorld_kPreviousWorldDir;            // previous camera direction

// src: PC_PDB_2019 (DrawWorld)
class DrawWorld
{
public:
    static void InvalidatePreviousFrameCameraData();
};

void DrawWorld::InvalidatePreviousFrameCameraData()
{
    BSGraphics_gState.UpdateAllPreviousFrameCameraData();
    if (DrawWorld_pCamera)
    {
        DrawWorld_kPreviousWorldDir = DrawWorld_kCurrentWorldDir;
        DrawWorld_kPreviousWorldLoc = DrawWorld_kCurrentWorldLoc;
        const NiTransform& rWorld = DrawWorld_pCamera->m_kWorld;
        DrawWorld_kCurrentWorldDir = NiPoint3(rWorld.m_Rotate.entry[0][0], rWorld.m_Rotate.entry[0][1], rWorld.m_Rotate.entry[0][2]);
        DrawWorld_kCurrentWorldLoc = rWorld.m_Translate;
    }
}
}   // namespace ns_DrawWorld_InvalidatePreviousFrameCameraData

// @f4 0x1428573f0
namespace ns_DrawWorld_End {
extern bool BSFadeNode_bFadeEnabled;
extern bool BSFadeNode_bDrawFadingEnabled;
extern int32_t BSFadeNode_iFadeEnableCounter;
extern uint8_t BSShaderManager_bSLIMode;
extern void* DrawWorld_spDrawWorldAccum;
extern void* DrawWorld_spDraw1stPersonAccum;
extern void* DrawWorld_spScreenSplatterAccum;

void BSPreCulledObjects_EndFrame();
void BSShaderAccumulator_ClearBloodSplatter(void*);
void BSShaderAccumulator_ClearActivePasses(void*, int);
void ImageSpaceEffectHDR_ClearAdaptedLight();
void BSBatchRenderer_EndPass();

void DrawWorld_End()
{
    BSShaderAccumulator_ClearActivePasses(DrawWorld_spDrawWorldAccum, 0);
    BSShaderAccumulator_ClearActivePasses(DrawWorld_spDraw1stPersonAccum, 0);
    BSShaderAccumulator_ClearBloodSplatter(DrawWorld_spScreenSplatterAccum);
    if (BSShaderManager_bSLIMode != 0) {
        ImageSpaceEffectHDR_ClearAdaptedLight();
    }
    BSBatchRenderer_EndPass();
    if (!BSFadeNode_bFadeEnabled) {
        BSFadeNode_iFadeEnableCounter++;
        if (BSFadeNode_iFadeEnableCounter > 20) {
            BSFadeNode_bFadeEnabled = true;
            BSFadeNode_bDrawFadingEnabled = true;
            BSFadeNode_iFadeEnableCounter = 0;
        }
    }
    BSPreCulledObjects_EndFrame();
}
}   // namespace ns_DrawWorld_End

// @f4 0x142857700
namespace ns_DrawWorld_Render_UI {
void DrawWorld_Imagespace();

void DrawWorld_Render_UI(void)
{
    DrawWorld_Imagespace();
    return;
}
}   // namespace ns_DrawWorld_Render_UI

// @f4 0x142857710
namespace ns_DrawWorld_Render_PostUI {
void DrawWorld_End();

void DrawWorld_Render_PostUI(void)
{
    DrawWorld_End();
    return;
}
}   // namespace ns_DrawWorld_Render_PostUI

// @f4 0x142857720
namespace ns_DrawWorld_QWorldAccum {
// A global singleton pointer.
extern void* DrawWorld_spDrawWorldAccum;

// Returns the singleton stored at DrawWorld_spDrawWorldAccum.
void* DrawWorld_QWorldAccum()
{
    return DrawWorld_spDrawWorldAccum;
}
}   // namespace ns_DrawWorld_QWorldAccum

// @f4 0x142857730
namespace ns_DrawWorld_Q1stPersonAccum {
extern void* DrawWorld_spDraw1stPersonAccum;

void* DrawWorld_Q1stPersonAccum()
{
    return DrawWorld_spDraw1stPersonAccum;
}
}   // namespace ns_DrawWorld_Q1stPersonAccum

// @f4 0x142857740
namespace ns_DrawWorld_QGeometryListCullingProcess {
extern void* DrawWorld_pDrawWorldGeomListCullProc0;

void* DrawWorld_QGeometryListCullingProcess()
{
    return DrawWorld_pDrawWorldGeomListCullProc0;
}
}   // namespace ns_DrawWorld_QGeometryListCullingProcess

// @f4 0x142857750
namespace ns_DrawWorld_Q1stPersonCamera {
extern void* DrawWorld_sp1stPersonCamera;

void* DrawWorld_Q1stPersonCamera()
{
    return DrawWorld_sp1stPersonCamera;
}
}   // namespace ns_DrawWorld_Q1stPersonCamera

// @f4 0x142857760
namespace ns_DrawWorld_Set1stPersonCameraLocation {
extern float DrawWorld_k1stPersonCameraLocation;
extern float DrawWorld_k1stPersonCameraLocation_y;
extern float DrawWorld_k1stPersonCameraLocation_z;

// Stores the three floats into the globals at 0x1467232e0.
void DrawWorld_Set1stPersonCameraLocation(const float* value)
{
    DrawWorld_k1stPersonCameraLocation = value[0];
    DrawWorld_k1stPersonCameraLocation_y = value[1];
    DrawWorld_k1stPersonCameraLocation_z = value[2];
}
}   // namespace ns_DrawWorld_Set1stPersonCameraLocation

// @f4 0x142857790
namespace ns_DrawWorld_SetSkyRoot {
extern void* DrawWorld_pSkyRoot;

void DrawWorld_SetSkyRoot(void* rcx)
{
    DrawWorld_pSkyRoot = rcx;
}
}   // namespace ns_DrawWorld_SetSkyRoot

// @f4 0x1428577a0
namespace ns_DrawWorld_SetWeatherRoot {
extern void* DrawWorld_pWeatherRoot;

void DrawWorld_SetWeatherRoot(void* rcx)
{
    DrawWorld_pWeatherRoot = rcx;
}
}   // namespace ns_DrawWorld_SetWeatherRoot

// @f4 0x1428577b0
namespace ns_DrawWorld_SetSunQueryGeom {
extern void* DrawWorld_pSunQueryGeom;

void DrawWorld_SetSunQueryGeom(void* rcx)
{
    DrawWorld_pSunQueryGeom = rcx;
}
}   // namespace ns_DrawWorld_SetSunQueryGeom

// @f4 0x1428577c0
namespace ns_DrawWorld_SetPathingDebugRoot {
extern void* DrawWorld_pPathingDebugRoot;

void DrawWorld_SetPathingDebugRoot(void* rcx)
{
    DrawWorld_pPathingDebugRoot = rcx;
}
}   // namespace ns_DrawWorld_SetPathingDebugRoot

// @f4 0x1428577d0
namespace ns_DrawWorld_SetPathingDebugZBiasRoot {
extern void* DrawWorld_pPathingDebugZBiasRoot;

void DrawWorld_SetPathingDebugZBiasRoot(void* rcx)
{
    DrawWorld_pPathingDebugZBiasRoot = rcx;
}
}   // namespace ns_DrawWorld_SetPathingDebugZBiasRoot

// @f4 0x1428577e0
namespace ns_DrawWorld_Set1stPerson {
extern void* DrawWorld_p1stPerson;

void DrawWorld_Set1stPerson(void* rcx)
{
    DrawWorld_p1stPerson = rcx;
}
}   // namespace ns_DrawWorld_Set1stPerson

// @f4 0x1428577f0
namespace ns_DrawWorld_SetInterior {
extern void* DrawWorld_pInterior;

void DrawWorld_SetInterior(void* rcx)
{
    DrawWorld_pInterior = rcx;
}
}   // namespace ns_DrawWorld_SetInterior

// @f4 0x142857800
namespace ns_DrawWorld_SetWaterRoot {
extern void* DrawWorld_pWaterRoot;

void DrawWorld_SetWaterRoot(void* rcx)
{
    DrawWorld_pWaterRoot = rcx;
}
}   // namespace ns_DrawWorld_SetWaterRoot

// @f4 0x142857810
namespace ns_DrawWorld_SetCombatDebugRoot {
extern void* DrawWorld_pCombatDebugRoot;

void DrawWorld_SetCombatDebugRoot(void* rcx)
{
    DrawWorld_pCombatDebugRoot = rcx;
}
}   // namespace ns_DrawWorld_SetCombatDebugRoot

// @f4 0x142857820
namespace ns_DrawWorld_SetLookAtDebugRoot {
extern void* DrawWorld_pLookAtDebugRoot;

void DrawWorld_SetLookAtDebugRoot(void* rcx)
{
    DrawWorld_pLookAtDebugRoot = rcx;
}
}   // namespace ns_DrawWorld_SetLookAtDebugRoot

// @f4 0x142857830
namespace ns_DrawWorld_SetTempNodeManager {
extern void* DrawWorld_pTempNodeManager;

void DrawWorld_SetTempNodeManager(void* rcx)
{
    DrawWorld_pTempNodeManager = rcx;
}
}   // namespace ns_DrawWorld_SetTempNodeManager

// @f4 0x142857840
namespace ns_DrawWorld_SetScreenSplatterRoot {
extern void* DrawWorld_pScreenSplatterRoot;

void DrawWorld_SetScreenSplatterRoot(void* rcx)
{
    DrawWorld_pScreenSplatterRoot = rcx;
}
}   // namespace ns_DrawWorld_SetScreenSplatterRoot

// @f4 0x142857850
namespace ns_DrawWorld_SetCamera {
extern void* DrawWorld_pCamera;

void DrawWorld_SetCamera(void* rcx)
{
    DrawWorld_pCamera = rcx;
}
}   // namespace ns_DrawWorld_SetCamera

// @f4 0x142857860
namespace ns_DrawWorld_SetScreenSplatterCamera {
extern void* DrawWorld_pScreenSplatterCamera;

void DrawWorld_SetScreenSplatterCamera(void* rcx)
{
    DrawWorld_pScreenSplatterCamera = rcx;
}
}   // namespace ns_DrawWorld_SetScreenSplatterCamera

// @f4 0x142857870
namespace ns_DrawWorld_SetCullingProcess {
extern void* DrawWorld_pCullingProcess;

void DrawWorld_SetCullingProcess(void* rcx)
{
    DrawWorld_pCullingProcess = rcx;
}
}   // namespace ns_DrawWorld_SetCullingProcess

// @f4 0x142857880
namespace ns_DrawWorld_SetAdjustedWorldFOV {
extern float DrawWorld_fAdjustedWorldFOV;

void DrawWorld_SetAdjustedWorldFOV(float value)
{
    DrawWorld_fAdjustedWorldFOV = value;
}
}   // namespace ns_DrawWorld_SetAdjustedWorldFOV

// @f4 0x142857890
namespace ns_DrawWorld_SetAdjusted1stPersonFOV {
extern float DrawWorld_fAdjusted1stPersonFOV;

void DrawWorld_SetAdjusted1stPersonFOV(float value)
{
    DrawWorld_fAdjusted1stPersonFOV = value;
}
}   // namespace ns_DrawWorld_SetAdjusted1stPersonFOV

// @f4 0x1428578a0
namespace ns_DrawWorld_SetCellAppTime {
extern float DrawWorld_fCellAppTime;

void DrawWorld_SetCellAppTime(float value)
{
    DrawWorld_fCellAppTime = value;
}
}   // namespace ns_DrawWorld_SetCellAppTime

// @f4 0x1428578b0
namespace ns_DrawWorld_SetFarDistance {
extern float DrawWorld_fFarDistance;

void DrawWorld_SetFarDistance(float value)
{
    DrawWorld_fFarDistance = value;
}
}   // namespace ns_DrawWorld_SetFarDistance

// @f4 0x1428578c0
namespace ns_DrawWorld_SetPathingDebugZBias {
extern float DrawWorld_fPathingDebugZBias;

void DrawWorld_SetPathingDebugZBias(float value)
{
    DrawWorld_fPathingDebugZBias = value;
}
}   // namespace ns_DrawWorld_SetPathingDebugZBias

// @f4 0x1428578d0
namespace ns_DrawWorld_SetNearDistance {
extern float DrawWorld_fNearDistance;

void DrawWorld_SetNearDistance(float value)
{
    DrawWorld_fNearDistance = value;
}
}   // namespace ns_DrawWorld_SetNearDistance

// @f4 0x1428578e0
namespace ns_DrawWorld_SetDestination {
// DrawWorld_SetDestination: stores the given 32-bit value in the global DrawWorld_iDestination.
// src: reasoned (name unknown)
extern uint32_t DrawWorld_iDestination;

void DrawWorld_SetDestination(uint32_t a_value)
{
    DrawWorld_iDestination = a_value;
}
}   // namespace ns_DrawWorld_SetDestination

// @f4 0x1428578f0
namespace ns_DrawWorld_Set1stPersonThreadStage {
// DrawWorld_Set1stPersonThreadStage: stores the given 32-bit value in the global DrawWorld_ui1stPersonThreadStage.
// src: reasoned (name unknown)
extern uint32_t DrawWorld_ui1stPersonThreadStage;

void DrawWorld_Set1stPersonThreadStage(uint32_t a_value)
{
    DrawWorld_ui1stPersonThreadStage = a_value;
}
}   // namespace ns_DrawWorld_Set1stPersonThreadStage

// @f4 0x142857900
namespace ns_DrawWorld_SetScenegraphThreadStage {
// DrawWorld_SetScenegraphThreadStage: stores the given 32-bit value in the global DrawWorld_uiScenegraphThreadStage.
// src: reasoned (name unknown)
extern uint32_t DrawWorld_uiScenegraphThreadStage;

void DrawWorld_SetScenegraphThreadStage(uint32_t a_value)
{
    DrawWorld_uiScenegraphThreadStage = a_value;
}
}   // namespace ns_DrawWorld_SetScenegraphThreadStage

// @f4 0x142857910
namespace ns_DrawWorld_SetCompositeThreadStage {
// DrawWorld_SetCompositeThreadStage: stores the given 32-bit value in the global DrawWorld_CompositeThreadStage.
// src: reasoned (name unknown)
extern uint32_t DrawWorld_CompositeThreadStage;

void DrawWorld_SetCompositeThreadStage(uint32_t a_value)
{
    DrawWorld_CompositeThreadStage = a_value;
}
}   // namespace ns_DrawWorld_SetCompositeThreadStage

// @f4 0x142857920
namespace ns_DrawWorld_Set1stPersonEnable {
extern bool DrawWorld_b1stPersonEnable;

void DrawWorld_Set1stPersonEnable(bool value)
{
    DrawWorld_b1stPersonEnable = value;
}
}   // namespace ns_DrawWorld_Set1stPersonEnable

// @f4 0x142857930
namespace ns_DrawWorld_Set1stPersonInWorld {
// mov byte ptr [rip -> DrawWorld_b1stPersonInWorld], cl. // src: reasoned name

extern "C" { extern unsigned char DrawWorld_b1stPersonInWorld; }

void DrawWorld_Set1stPersonInWorld(char v)
{
    DrawWorld_b1stPersonInWorld = v;
}
}   // namespace ns_DrawWorld_Set1stPersonInWorld

// @f4 0x142857940
namespace ns_DrawWorld_SetUpdateCameraFOV {
// mov byte ptr [rip -> DrawWorld_bUpdateFOV], cl. // src: reasoned name

extern "C" { extern unsigned char DrawWorld_bUpdateFOV; }

void DrawWorld_SetUpdateCameraFOV(char v)
{
    DrawWorld_bUpdateFOV = v;
}
}   // namespace ns_DrawWorld_SetUpdateCameraFOV

// @f4 0x142857950
namespace ns_DrawWorld_SetRenderingMenuBG {
// mov byte ptr [rip -> DrawWorld_bRenderingMenuBG], cl. // src: reasoned name

extern "C" { extern unsigned char DrawWorld_bRenderingMenuBG; }

void DrawWorld_SetRenderingMenuBG(char v)
{
    DrawWorld_bRenderingMenuBG = v;
}
}   // namespace ns_DrawWorld_SetRenderingMenuBG

// @f4 0x142857960
namespace ns_DrawWorld_SetWaterEnable {
// mov byte ptr [rip -> DrawWorld_bWaterEnable], cl. // src: reasoned name

extern "C" { extern unsigned char DrawWorld_bWaterEnable; }

void DrawWorld_SetWaterEnable(char v)
{
    DrawWorld_bWaterEnable = v;
}
}   // namespace ns_DrawWorld_SetWaterEnable

// @f4 0x142857970
namespace ns_DrawWorld_SetFixedWorld {
// mov byte ptr [rip -> DrawWorld_bFixedWorld], cl. // src: reasoned name

extern "C" { extern unsigned char DrawWorld_bFixedWorld; }

void DrawWorld_SetFixedWorld(char v)
{
    DrawWorld_bFixedWorld = v;
}
}   // namespace ns_DrawWorld_SetFixedWorld

// @f4 0x142857980
namespace ns_DrawWorld_SetShadows {
// mov byte ptr [rip -> DrawWorld_bShadows], cl. // src: reasoned name

extern "C" { extern unsigned char DrawWorld_bShadows; }

void DrawWorld_SetShadows(char v)
{
    DrawWorld_bShadows = v;
}
}   // namespace ns_DrawWorld_SetShadows

// @f4 0x142857990
namespace ns_DrawWorld_SetScreenSplatter {
// mov byte ptr [rip -> DrawWorld_bScreenSplatter], cl. // src: reasoned name

extern "C" { extern unsigned char DrawWorld_bScreenSplatter; }

void DrawWorld_SetScreenSplatter(char v)
{
    DrawWorld_bScreenSplatter = v;
}
}   // namespace ns_DrawWorld_SetScreenSplatter

// @f4 0x1428579a0
namespace ns_DrawWorld_SetUpdateWaterFunc {
extern void* DrawWorld_UpdateWaterFunc;

void DrawWorld_SetUpdateWaterFunc(void* rcx)
{
    DrawWorld_UpdateWaterFunc = rcx;
}
}   // namespace ns_DrawWorld_SetUpdateWaterFunc

// @f4 0x1428579b0
namespace ns_DrawWorld_SetLandscapeCullFunc {
extern void* DrawWorld_LandscapeCullFunc;

void DrawWorld_SetLandscapeCullFunc(void* rcx)
{
    DrawWorld_LandscapeCullFunc = rcx;
}
}   // namespace ns_DrawWorld_SetLandscapeCullFunc

// @f4 0x1428579c0
namespace ns_DrawWorld_SetVATSEffectRenderFunc {
extern void* DrawWorld_VATSEffectRenderFunc;

void DrawWorld_SetVATSEffectRenderFunc(void* rcx)
{
    DrawWorld_VATSEffectRenderFunc = rcx;
}
}   // namespace ns_DrawWorld_SetVATSEffectRenderFunc

// @f4 0x1428579d0
namespace ns_DrawWorld_SetInterface3DRenderFunc {
extern void* DrawWorld_Interface3DRenderFn;

void DrawWorld_SetInterface3DRenderFunc(void* rcx)
{
    DrawWorld_Interface3DRenderFn = rcx;
}
}   // namespace ns_DrawWorld_SetInterface3DRenderFunc

// @f4 0x1428579e0
namespace ns_DrawWorld_SetInterface3DPostAARenderFunc {
extern void* DrawWorld_Interface3DPostAARenderFn;

void DrawWorld_SetInterface3DPostAARenderFunc(void* rcx)
{
    DrawWorld_Interface3DPostAARenderFn = rcx;
}
}   // namespace ns_DrawWorld_SetInterface3DPostAARenderFunc

// @f4 0x1428579f0
namespace ns_DrawWorld_SetCompanionLocalMapRenderFunc {
extern void* DrawWorld_CompanionLocalMapRenderFn;

void DrawWorld_SetCompanionLocalMapRenderFunc(void* rcx)
{
    DrawWorld_CompanionLocalMapRenderFn = rcx;
}
}   // namespace ns_DrawWorld_SetCompanionLocalMapRenderFunc

// @f4 0x142857a00
namespace ns_DrawWorld_SetAdditional1stPersonFunc {
extern void* DrawWorld_Additional1stPersonFunc;

void DrawWorld_SetAdditional1stPersonFunc(void* rcx)
{
    DrawWorld_Additional1stPersonFunc = rcx;
}
}   // namespace ns_DrawWorld_SetAdditional1stPersonFunc

// @f4 0x142857a10
namespace ns_DrawWorld_SetLensFlareRenderFunc {
extern void* DrawWorld_LensFlareRenderFn;

void DrawWorld_SetLensFlareRenderFunc(void* rcx)
{
    DrawWorld_LensFlareRenderFn = rcx;
}
}   // namespace ns_DrawWorld_SetLensFlareRenderFunc

// @f4 0x142857a20
namespace ns_DrawWorld_SetOcclusionMapRenderFunc {
extern void* DrawWorld_OcclusionMapRenderFn;

void DrawWorld_SetOcclusionMapRenderFunc(void* rcx)
{
    DrawWorld_OcclusionMapRenderFn = rcx;
}
}   // namespace ns_DrawWorld_SetOcclusionMapRenderFunc

// @f4 0x142857a30
namespace ns_DrawWorld_SetRainOcclusion {
// mov byte ptr [rip -> DrawWorld_bRainOcclusion], cl. // src: reasoned name

extern "C" { extern unsigned char DrawWorld_bRainOcclusion; }

void DrawWorld_SetRainOcclusion(char v)
{
    DrawWorld_bRainOcclusion = v;
}
}   // namespace ns_DrawWorld_SetRainOcclusion

// @f4 0x142857a40
namespace ns_DrawWorld_SetRainDirection {
extern float DrawWorld_kRainDirection;
extern float DrawWorld_kRainDirection_y;
extern float DrawWorld_kRainDirection_z;

// Stores the three floats into the globals at 0x146723340.
void DrawWorld_SetRainDirection(const float* value)
{
    DrawWorld_kRainDirection = value[0];
    DrawWorld_kRainDirection_y = value[1];
    DrawWorld_kRainDirection_z = value[2];
}
}   // namespace ns_DrawWorld_SetRainDirection

// @f4 0x142857a70
namespace ns_DrawWorld_SetRainDistance {
extern float DrawWorld_fRainDistance;

// Stores the float in the global at 0x1467231d4.
void DrawWorld_SetRainDistance(const float* value)
{
    DrawWorld_fRainDistance = *value;
}
}   // namespace ns_DrawWorld_SetRainDistance

// @f4 0x142857a90
namespace ns_DrawWorld_SetGodraySettings {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);
extern "C" void* DrawWorld_kGodrayMediumSettings;
extern "C" void* DrawWorld_kGodrayPostSettings;

extern "C" int DrawWorld_SetGodraySettings(void* src, void* src2)
{
    memcpy_s(&DrawWorld_kGodrayMediumSettings, 0x2C, src, 0x2C);
    return memcpy_s(&DrawWorld_kGodrayPostSettings, 4, src2, 4);
}
}   // namespace ns_DrawWorld_SetGodraySettings

// @f4 0x142857ae0
namespace ns_DrawWorld_SetSunShadowFocusTarget {
struct Tex { char pad[0x108]; unsigned long long flags; };
struct Slot { char pad[0x208]; Tex* bound; };
extern Slot** DrawWorld_spFocusLight;
extern unsigned int DrawWorld_uiMaxFocusLightCount;
extern unsigned int DrawWorld_uiMaxFocusLightCountDialogue;
extern unsigned int DrawWorld_uiCurrentFocusLightCount;
bool DrawWorld_SetSunShadowFocusTarget(Tex* tex, bool alt) {
    if (DrawWorld_uiCurrentFocusLightCount < (alt ? DrawWorld_uiMaxFocusLightCountDialogue : DrawWorld_uiMaxFocusLightCount)) {
        Slot** slots = DrawWorld_spFocusLight;
        unsigned int i;
        for (i = 0; i < DrawWorld_uiCurrentFocusLightCount; ++i) {
            if (slots[i]->bound == tex) goto done;
        }
        {
            unsigned int idx = DrawWorld_uiCurrentFocusLightCount++;
            Slot* s = slots[idx];
            Tex* old = s->bound;
            if (old && old != tex) old->flags &= 0xfffffeffffffffffULL;
            s->bound = tex;
            if (tex) tex->flags |= 0x10000000000ULL;
        }
    }
done:
    return DrawWorld_uiCurrentFocusLightCount < (alt ? DrawWorld_uiMaxFocusLightCountDialogue : DrawWorld_uiMaxFocusLightCount);
}
}   // namespace ns_DrawWorld_SetSunShadowFocusTarget

// @f4 0x142857bc0
namespace ns_DrawWorld_ClearSunShadowFocusTargets {
extern void** DrawWorld_spFocusLight;
extern uint32_t DrawWorld_uiCurrentFocusLightCount;

struct Object
{
    uint8_t unk000[0x108];
    uint64_t flags;
    uint8_t unk110[0x208 - 0x110];
    void* linked;
};

void DrawWorld_ClearSunShadowFocusTargets()
{
    for (uint32_t i = 0; i < DrawWorld_uiCurrentFocusLightCount; ++i)
    {
        Object* object = (Object*)DrawWorld_spFocusLight[i];
        void* linked = object->linked;
        if (linked != 0)
            *(uint64_t*)((uint8_t*)linked + 0x108) &= 0xfffffeffffffffffULL;
        object->linked = 0;
    }
    DrawWorld_uiCurrentFocusLightCount = 0;
}
}   // namespace ns_DrawWorld_ClearSunShadowFocusTargets

// @f4 0x142857c20
namespace ns_DrawWorld_SetDoTiledLighting {
// mov byte ptr [rip -> DrawWorld_bTiledLighting], cl. // src: reasoned name

extern "C" { extern unsigned char DrawWorld_bTiledLighting; }

void DrawWorld_SetDoTiledLighting(char v)
{
    DrawWorld_bTiledLighting = v;
}
}   // namespace ns_DrawWorld_SetDoTiledLighting

// @f4 0x142857c30
namespace ns_DrawWorld_QTiledLighting {
extern uint8_t DrawWorld_bTiledLighting;

uint32_t DrawWorld_QTiledLighting()
{
    return DrawWorld_bTiledLighting;
}
}   // namespace ns_DrawWorld_QTiledLighting

// @f4 0x142857c40
namespace ns_DrawWorld_SetAnyActorsVisible {
// mov byte ptr [rip -> DrawWorld_AnyActorsVisible], cl. // src: reasoned name

extern "C" { extern unsigned char DrawWorld_AnyActorsVisible; }

void DrawWorld_SetAnyActorsVisible(char v)
{
    DrawWorld_AnyActorsVisible = v;
}
}   // namespace ns_DrawWorld_SetAnyActorsVisible

// @f4 0x142857c50
namespace ns_lambda_50bb07ff_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_50bb07ff_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_50bb07ff_ctor

// @f4 0x142857c60
namespace ns_lambda_50bb07ff_operator_call {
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
bool lambda_50bb07ff_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_TES_2((char*)BSTSingletonSDMBase_pinstanceS_23 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_50bb07ff_operator_call

// @f4 0x142857ce0
namespace ns_lambda_e293999b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e293999b_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_e293999b_operator_call

// @f4 0x142857d70
namespace ns_lambda_dfbd2151_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_dfbd2151_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_dfbd2151_operator_call

// @f4 0x142857d90
namespace ns_lambda_dfbd2151_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_dfbd2151_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, apArg);
	return true;
}
}   // namespace ns_lambda_dfbd2151_helper_func_cdecl

// @f4 0x142857de0
namespace ns_lambda_7404c88b_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_4;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_7404c88b_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_4;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_7404c88b_operator_call

// @f4 0x142857e30
namespace ns_lambda_7404c88b_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7404c88b_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_7404c88b_helper_func_cdecl

// @f4 0x142857ec0
namespace ns_FindFirstGreaterThanSorted_DrawWorld {
class BSDeferredDecal { public: class BSDFDecal; };
class BSScrapArrayAllocator
{
public:
    void* m_scrapHeap;
    void* data;
    unsigned int capacity;
};
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int i) const { return static_cast<const T*>(this->data)[i]; }
};
template<class T, class Compare, class Allocator, class Value>
unsigned int FindFirstGreaterThanSorted(const BSTArray<T, Allocator>&, const Value&, Compare&);
// src: PC_PDB_2019 0x142857ec0
template<>
unsigned int FindFirstGreaterThanSorted<BSDeferredDecal::BSDFDecal*, int(BSDeferredDecal::BSDFDecal*, BSDeferredDecal::BSDFDecal*), BSScrapArrayAllocator, BSDeferredDecal::BSDFDecal*>(const BSTArray<BSDeferredDecal::BSDFDecal*, BSScrapArrayAllocator>& arArray, BSDeferredDecal::BSDFDecal* const& arValue, int(&arFunctor)(BSDeferredDecal::BSDFDecal*, BSDeferredDecal::BSDFDecal*))
{
    unsigned int end = arArray.size;
    if (end)
    {
        unsigned int start = 0;
        --end;
        while (start != end)
        {
            unsigned int middle = start + ((end - start) >> 1);
            if (arFunctor(arValue, arArray[middle]) < 0)
            {
                if (middle <= start)
                    break;
                end = middle - 1;
            }
            else
                start = middle + 1;
        }
        if (arFunctor(arValue, arArray[start]) < 0)
            return start;
        if (start == arArray.size - 1)
            return ~0u;
        return start + 1;
}
    return ~0u;
}
}   // namespace ns_FindFirstGreaterThanSorted_DrawWorld

// @f4 0x142857f70
namespace ns_BSTArray_ForEach_lambda_013b46da {
struct Item;
struct Context;

uint32_t lambda_013b46da_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_lambda_013b46da(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_013b46da_operator_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_013b46da

// @f4 0x142857fe0
namespace ns_NiNode_ForEachChild_lambda_231906de {
namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

// src: PC_PDB_2019 (NiBound)
class NiBound
{
public:
    float fCenter[3];
    float fRadius;
};

// src: PC_PDB_2019 (NiAVObject, reduced)
class NiAVObject
{
public:
    const NiBound& GetWorldBound() const { return kWorldBound; }

    char cUnknown000[0xb0];
    NiBound kWorldBound;    // b0
};

// src: PC_PDB_2019 (BSCullingGroup, reduced)
class BSCullingGroup
{
public:
    void Add(NiAVObject* apObject, const NiBound& arBound, unsigned int auiFlags);
};

// src: PC_PDB_2019 (NiPointer<T>, reduced)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (NiTObjectArray<T>, reduced)
template <class T>
class NiTObjectArray
{
public:
    unsigned short GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    void* __vftable;            // 00
    T* m_pBase;                 // 08
    unsigned short m_usMaxSize; // 10
    unsigned short m_usSize;    // 12
    unsigned short m_usESize;   // 14
    unsigned short m_usGrowBy;  // 16
};

// The DrawWorld lambda: adds each child with its world bound to the captured culling group.
struct AddChildToCullingGroup
{
    BSCullingGroup* pCullingGroup;

    BSContainer::ForEachResult operator()(NiAVObject* apChild) const
    {
        pCullingGroup->Add(apChild, apChild->GetWorldBound(), 0);
        return BSContainer::FER_CONTINUE;
    }
};

// src: PC_PDB_2019 (NiNode, reduced)
class NiNode : public NiAVObject
{
public:
    BSContainer::ForEachResult ForEachChild(const AddChildToCullingGroup& aFunctor) const;

    char cUnknown0c0[0x120 - 0xc0];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;  // 120
};

// src: PC_PDB_2019 0x142857fe0
// NiNode::ForEachChild<lambda> (BSShader/DrawWorld.cpp), instantiated for the culling-group lambda.
BSContainer::ForEachResult NiNode::ForEachChild(const AddChildToCullingGroup& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    for (unsigned int i = 0; eResult == BSContainer::FER_CONTINUE && i < m_kChildren.GetSize(); ++i)
    {
        NiAVObject* pChild = m_kChildren.GetAt(i);
        if (pChild)
            eResult = aFunctor(pChild);
    }
    return eResult;
}
}   // namespace ns_NiNode_ForEachChild_lambda_231906de

// @f4 0x142858050
namespace ns_NiNode_ForEachChild_lambda_3fba9338 {
namespace BSContainer
{
enum ForEachResult
{
    kContinue = 1,
    kStop = 0
};
}

class NiBound
{
public:
    float Center[3];
    float fRadius;
};

class NiAVObject
{
public:
    uint64_t BaseObjectData[22];
    NiBound WorldBound;
    uint64_t TransformAndParentData[9];
    union
    {
        uint8_t ucFlagsLow;
        uint64_t uiFlags;
    };
};

class BSCullingGroup
{
public:
    void Add(NiAVObject* apObject, const NiBound& arBound, unsigned int auiFlags);
};

extern BSCullingGroup DrawWorld_kCullingGroup;
extern BSCullingGroup DrawWorld_kNonShadowCullingGroup;

class NiNodeChildArray
{
public:
    void* pVtable;
    NiAVObject** pBase;
    unsigned short usAllocSize;
    unsigned short usSize;
    unsigned short usFilledSize;
    unsigned short usGrowBy;
};

struct DrawWorldFilterFunctor
{
    const bool* pSkipSecondGroup;

    BSContainer::ForEachResult operator()(NiAVObject* apChild) const
    {
        if ((apChild->ucFlagsLow & 1) == 0)
        {
            unsigned char ucFlag = static_cast<unsigned char>(~(apChild->uiFlags >> 40));
            if (ucFlag & 1)
                DrawWorld_kCullingGroup.Add(apChild, apChild->WorldBound, 0);
            else if (!*pSkipSecondGroup)
                DrawWorld_kNonShadowCullingGroup.Add(apChild, apChild->WorldBound, 0);
        }
        return BSContainer::kContinue;
    }
};

class NiNode
{
public:
    uint64_t BaseAVObjectData[36];
    NiNodeChildArray m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;

    BSContainer::ForEachResult ForEachChild(const DrawWorldFilterFunctor& aFunctor) const;
};

// src: PC_PDB_2019 0x142858050
BSContainer::ForEachResult NiNode::ForEachChild(const DrawWorldFilterFunctor& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (unsigned int i = 0; eResult == BSContainer::kContinue && i < m_kChildren.usSize; ++i)
    {
        NiAVObject* pChild = m_kChildren.pBase[i];
        if (pChild)
            eResult = aFunctor(pChild);
    }
    return eResult;
}
}   // namespace ns_NiNode_ForEachChild_lambda_3fba9338

// @f4 0x1428580f0
namespace ns_NiNode_ForEachChild_lambda_e531183c {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A bounding sphere.  src: RTTI (NiBound); layout src: reasoned
struct NiBound {
    float center[3];
    float radius;
};

// The collision object of a scene-graph object.  src: RTTI
class NiCollisionObject;

// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    T* get() const { return ptr; }

    T* ptr;
};

// An object in the scene graph.  src: RTTI; layout src: modding community (CommonLibF4 NiAVObject)
class NiAVObject {
public:
    uint8_t pad00[0xb0];
    NiBound worldBound;                           // src: reasoned (+0xb0)
    uint8_t padC0[0x40];
    NiPointer<NiCollisionObject> collisionObject;  // src: modding community (CommonLibF4, +0x100)
};

// An array of scene-graph pointers.  src: modding community (Buffout 4 PDB, name); layout src: modding community
// (CommonLibF4 NiTArray)
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    T* data;
    uint16_t capacity;
    uint16_t freeIndex;
    uint16_t size;
    uint16_t growBy;
};

// A scene-graph node with children.  src: RTTI; layout src: reasoned (children at +0x120)
class NiNode : public NiAVObject {
public:
    // NiNode::ForEachChild<_lambda_e531183cf5a275a93cf716eba281f0df_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult NiNode_ForEachChild_lambda_e531183c(F& functor);

    uint8_t pad108[0x18];
    NiTObjectArray<NiPointer<NiAVObject> > children;
};

// src: RTTI
class BSCullingGroup {
public:
    // BSCullingGroup::Add  // src: modding community (Buffout 4 PDB)
    void Add(NiAVObject* object, NiBound& bound, uint32_t flags);
};

// _lambda_e531183cf5a275a93cf716eba281f0df_: adds each child to a culling group (its type has no name in C++).
struct AddToGroupE531183c {
    BSContainer::ForEachResult operator()(NiAVObject* child)
    {
        group->Add(child, child->worldBound, 0);
        return BSContainer::kContinue;
    }

    BSCullingGroup* group;
};

// Calls the lambda on each child until it says to stop.
template <>
BSContainer::ForEachResult NiNode::NiNode_ForEachChild_lambda_e531183c<AddToGroupE531183c>(AddToGroupE531183c& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; result == BSContainer::kContinue && i < children.freeIndex; ++i) {
        NiAVObject* child = children.data[i].get();
        if (child) {
            result = functor(child);
        }
    }
    return result;
}
}   // namespace ns_NiNode_ForEachChild_lambda_e531183c

// @f4 0x142858160
namespace ns_ShadowSceneNode_ForEachDecal_lambda_013b46da {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

extern "C" void BSTArray_ForEach_lambda_013b46da(void* a, void* b);

class Manager {
public:
    uint8_t pad0[0x1d8];
    uint8_t data;
    uint8_t pad1d9[0x17];
    long lockWord;

    void ShadowSceneNode_ForEachDecal_lambda_013b46da(void* value);
};

void Manager::ShadowSceneNode_ForEachDecal_lambda_013b46da(void* value)
{
    long* lock = &lockWord;
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    BSTArray_ForEach_lambda_013b46da(&data, value);
    if (lock) {
        _mm_mfence();
        _InterlockedExchange(lock, 0);
    }
}
}   // namespace ns_ShadowSceneNode_ForEachDecal_lambda_013b46da

// @f4 0x1428581f0
namespace ns_SortedInsertLast {
namespace BSDeferredDecal
{
    class BSDFDecal;
}

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }
    unsigned int Add(const T& aValue)
    {
        unsigned int uiCapacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(T));
        if (uiIndex != (unsigned int)-1) {
            ConstructItems<const T&>(uiIndex, 1, aValue);
        }
        return uiIndex;
    }
    bool Insert(unsigned int auiIndex, const T& aValue);
private:
    template <class P0>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0);
        }
    }
};

template <class T, class Functor, class Allocator, class Key>
unsigned int FindFirstGreaterThanSorted(const BSTArray<T, Allocator>& arArray, const Key& arValue, Functor& arFunctor);

template <class T, class Functor, class Allocator>
unsigned int SortedInsertLast(BSTArray<T, Allocator>& arArray, const T& arValue, Functor& arFunctor);

typedef int DecalCompare(BSDeferredDecal::BSDFDecal*, BSDeferredDecal::BSDFDecal*);

// src: PC_PDB_2019 0x1428581f0
template <>
unsigned int SortedInsertLast<BSDeferredDecal::BSDFDecal*, DecalCompare, BSScrapArrayAllocator>(
    BSTArray<BSDeferredDecal::BSDFDecal*, BSScrapArrayAllocator>& arArray, BSDeferredDecal::BSDFDecal* const& aValue,
    DecalCompare& arFunctor)
{
    unsigned int uiIndex = FindFirstGreaterThanSorted<BSDeferredDecal::BSDFDecal*, DecalCompare, BSScrapArrayAllocator, BSDeferredDecal::BSDFDecal*>(arArray, aValue, arFunctor);
    if (uiIndex == (unsigned int)-1) {
        return arArray.Add(aValue);
    }
    arArray.Insert(uiIndex, aValue);
    return uiIndex;
}
}   // namespace ns_SortedInsertLast

// @f4 0x142858290
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_0c5e14d1 {
// src: PC_PDB_2019 0x142858290
// BSVisit::TraverseScenegraphGeometries<lambda> (BSShader/DrawWorld.cpp): depth-first walk over a scene graph, calling
// the visitor on each geometry until it asks to stop.

class NiNode;
class BSGeometry;

// src: RTTI / vtable layout; fields from PC_PDB_2019 (NiAVObject) (slot 4 IsNode and slot 8 IsGeometry return this in NiNode and BSGeometry)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual BSGeometry* IsGeometry();

    char pad08[0xbc - 0x08];         // NiObjectNET data, transforms, bound centre: not used here
    float m_kWorldBoundRadius;       // bc NiBound m_kWorldBound.m_fRadius
    char padc0[0x108 - 0xc0];
    uint64_t m_uFlags;               // 108 NiTFlags<unsigned __int64, NiAVObject>
};

class BSGeometry : public NiAVObject
{
};

class NiNode : public NiAVObject
{
public:
    char pad120[0x120 - sizeof(NiAVObject)];   // NiNode data before the children, not used here
    void* childrenVtable;       // 120 NiTObjectArray<NiPointer<NiAVObject>>
    NiAVObject** children;      // 128
    uint16_t childrenCapacity;  // 130
    uint16_t childrenSize;      // 132
};

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1
    };

    // The DrawWorld.cpp lambda this traversal was instantiated with: flags every geometry (bit 11) and gives it a
    // unit world-bound radius.
    struct DrawWorldGeometryFunctor
    {
        BSVisitControl operator()(BSGeometry* geometry) const
        {
            geometry->m_uFlags |= 0x800;
            geometry->m_kWorldBoundRadius = 1.0f;
            return kContinue;
        }
    };

    // src: modding community (BSVisit::TraverseScenegraphGeometries, depth-first walk calling the functor on each geometry)
    template <class Functor>
    BSVisitControl TraverseScenegraphGeometries(NiAVObject* object, const Functor& visitor)
    {
        BSVisitControl result = kContinue;
        if (object) {
            BSGeometry* geometry = object->IsGeometry();
            if (geometry) {
                result = visitor(geometry);
            } else {
                NiNode* node = object->IsNode();
                if (node) {
                    uint32_t count = node->childrenSize;
                    for (uint32_t i = 0; i < count; ++i) {
                        if (result == kStop)
                            break;
                        NiAVObject* child = node->children[i];
                        result = TraverseScenegraphGeometries(child, visitor);
                    }
                }
            }
        }
        return result;
    }

    template BSVisitControl TraverseScenegraphGeometries<DrawWorldGeometryFunctor>(NiAVObject* object, const DrawWorldGeometryFunctor& visitor);
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_0c5e14d1

// @f4 0x142858440
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_a13b353f {
extern float NiTransform_PlayerAdjust;
extern float NiTransform_PlayerAdjust_y;
extern float NiTransform_PlayerAdjust_z;

// The scene-graph objects this traversal walks.  The vtable slots used here are the
// geometry lookup (slot 8) and the node lookup (slot 4); the remaining slots keep
// their ordering so the lookups land on the same entries.
struct NiAVObject {
    virtual NiAVObject* CloneNode() = 0;
    virtual void UnusedVf1() = 0;
    virtual void UnusedVf2() = 0;
    virtual void UnusedVf3() = 0;
    virtual NiAVObject* GetNode() = 0;
    virtual void UnusedVf5() = 0;
    virtual void UnusedVf6() = 0;
    virtual void UnusedVf7() = 0;
    virtual NiAVObject* GetGeometry() = 0;

    char reserved0[0xa0 - 8];
    float worldTranslateX;
    float worldTranslateY;
    float worldTranslateZ;
    char reserved1[0x108 - 0xac];
    uint64_t flags;
    char reserved2[0x128 - 0x110];
    NiAVObject** children;
    char reserved3[0x132 - 0x130];
    uint16_t childCount;
};

namespace BSVisit {

enum BSVisitControl {
    VisitContinue = 0,
    VisitStop = 1
};

struct lambda_a13b353f7d9ceb866cfdb1a8ac317256 {
};

// src: PC_PDB_2019 0x142858440
BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject,
                                            const lambda_a13b353f7d9ceb866cfdb1a8ac317256& visitor)
{
    BSVisitControl result = VisitContinue;
    if (apAVObject) {
        NiAVObject* geometry = apAVObject->GetGeometry();
        if (geometry) {
            // Clear the geometry's fade flag and nudge its world translation.
            geometry->flags &= 0xfffffffffffff7ffULL;
            float newZ = NiTransform_PlayerAdjust_z + geometry->worldTranslateZ;
            float newX = NiTransform_PlayerAdjust + geometry->worldTranslateX;
            float newY = NiTransform_PlayerAdjust_y + geometry->worldTranslateY;
            geometry->worldTranslateZ = newZ;
            geometry->worldTranslateX = newX;
            geometry->worldTranslateY = newY;
        } else {
            NiAVObject* node = apAVObject->GetNode();
            if (node) {
                uint32_t i = 0;
                uint32_t count = node->childCount;
                for (; i < count; ++i) {
                    if (result == VisitStop)
                        break;
                    NiAVObject** slot = node->children + i;
                    NiAVObject* child = *slot;
                    result = TraverseScenegraphGeometries(child, visitor);
                }
            }
        }
    }
    return result;
}

} // namespace BSVisit
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_a13b353f

// @f4 0x142858550
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_e46435fb {
struct Point3 {
    float x, y, z;
    Point3 operator-(const Point3& p) const {
        Point3 r;
        r.x = x - p.x;
        r.y = y - p.y;
        r.z = z - p.z;
        return r;
    }
    Point3& operator-=(const Point3& p) {
        x -= p.x;
        y -= p.y;
        z -= p.z;
        return *this;
    }
};

extern Point3 NiTransform_PlayerAdjust;

struct Node;
struct Leaf;

class Object {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120;
    Object** children;
    uint16_t capacity;
    uint16_t count;
};

struct Leaf {
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098;
    Point3 translate;
};

int BSVisit_TraverseScenegraphGeometries_lambda_e46435fb(Object* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf* leaf = object->AsLeaf()) {
            leaf->translate = leaf->translate - NiTransform_PlayerAdjust;
        } else if (Node* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_e46435fb(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_e46435fb

// @f4 0x142858650
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_f68f0bc2 {
// BSVisit::TraverseScenegraphGeometries<<lambda_f68f0bc275c1b350f78baf816925f043> >
// src: PC_PDB_2019 0x142858650
class NiNode;
class BSGeometry;
class BSTriShape;

class NiAVObject
{
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual NiNode* IsNode();          // slot 4
    virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual BSGeometry* IsGeometry();  // slot 8
    virtual void vf09();
    virtual BSTriShape* IsTriShape();  // slot 10
};

class BSGeometry : public NiAVObject
{
public:
    char pad008[0xbc - 0x8];
    float fAlpha;              // +0xbc
    char pad0c0[0x108 - 0xc0];
    unsigned __int64 uiFlags;  // +0x108
};

template <class T> class NiTObjectArray
{
public:
    T* m_pBase;                    // +0x00
    unsigned short m_usMaxSize;    // +0x08
    unsigned short m_usSize;       // +0x0a
    unsigned short m_usESize;      // +0x0c
    unsigned short m_usGrowBy;     // +0x0e
    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int i) const { return m_pBase[i]; }
};

template <class T> class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class NiNode : public NiAVObject
{
public:
    char pad008[0x128 - 0x8];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren; // +0x128
};


namespace BSVisit {
enum BSVisitControl { kContinue = 0, kStop = 1 };

template <class F> BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, F& visitor)
{
    BSVisitControl eResult = kContinue;
    if (apAVObject)
    {
        BSGeometry* pGeometry = apAVObject->IsGeometry();
        if (pGeometry)
        {
            eResult = visitor(pGeometry);
        }
        else
        {
            NiNode* pNode = apAVObject->IsNode();
            if (pNode)
            {
                unsigned int uiCount = pNode->m_kChildren.GetSize();
                for (unsigned int i = 0; i < uiCount && eResult != kStop; ++i)
                    eResult = TraverseScenegraphGeometries(pNode->m_kChildren.GetAt(i), visitor);
            }
        }
    }
    return eResult;
}
}

struct Lambda
{
    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry) const
    {
        apGeometry->uiFlags |= 0x800;
        apGeometry->fAlpha = 1.0f;
        return BSVisit::kContinue;
    }
};

template BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<Lambda>(NiAVObject*, Lambda&);
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_f68f0bc2

// @f4 0x142858720
namespace ns_BSScrapArray_BSDeferredDecal_BSDFDecal_ctor {
class BSDeferredDecal_BSDFDecal;  // BSDeferredDecal::BSDFDecal
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSDeferredDecal::BSDFDecal*>: a BSTArray<BSDeferredDecal::BSDFDecal*, BSScrapArrayAllocator>.
class BSDeferredDecal_BSDFDecalPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSDeferredDecal_BSDFDecalPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSDeferredDecal_BSDFDecalPtrScrapArray* BSDeferredDecal_BSDFDecalPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(BSDeferredDecal_BSDFDecal*));
    return this;
}
}   // namespace ns_BSScrapArray_BSDeferredDecal_BSDFDecal_ctor

// @f4 0x142858790
namespace ns_BSTArray_BSDeferredDecal_BSDFDecal_BSScrapArrayAllocator_ctor {
class BSDeferredDecal_BSDFDecal;  // BSDeferredDecal::BSDFDecal
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSDeferredDecal::BSDFDecal*, BSScrapArrayAllocator>
class BSDeferredDecal_BSDFDecalPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSDeferredDecal_BSDFDecalPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSDeferredDecal_BSDFDecalPtrScrapBSTArray* BSDeferredDecal_BSDFDecalPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(BSDeferredDecal_BSDFDecal*));
    return this;
}
}   // namespace ns_BSTArray_BSDeferredDecal_BSDFDecal_BSScrapArrayAllocator_ctor

// @f4 0x142858800
namespace ns_BSTArray_NiBound_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_NiBound_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_NiBound_BSTArrayHeapAllocator_ctor

// @f4 0x142858820
namespace ns_BSTArray_BSCullingGroup_BSTAlignedHeapArrayAllocator_16_Allocator_ctor {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSCullingGroup_BSTAlignedHeapArrayAllocator_16_Allocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSCullingGroup_BSTAlignedHeapArrayAllocator_16_Allocator_ctor(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSCullingGroup_BSTAlignedHeapArrayAllocator_16_Allocator_ctor

// @f4 0x142858870
namespace ns_BSGeometryListCullingProcess_ctor {
// src: PC_PDB_2019 0x142858870 (BSShader/DrawWorld.cpp)
// BSGeometryListCullingProcess::BSGeometryListCullingProcess: culling process that collects the visible geometry into
// a flat list with alpha groups.

class NiVisibleArray;
class NiAVObject;
class NiBound;

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator) throw();   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(BSTArrayBase* apBase) throw();                 // BSTArrayBase::BSTArrayBase

// A BSTArray<T, BSTArrayHeapAllocator> as its constructor sees it.  src: reasoned name (layout from BSTArray.h)
template <class T>
struct HeapArray
{
    HeapArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

// src: PC_PDB_2019 (BSCullingProcess, reduced)
class BSCullingProcess
{
public:
    BSCullingProcess(NiVisibleArray* apVisibleSet) throw();
    virtual ~BSCullingProcess();

    char unk008[0x1A0 - 0x08];
};

// src: PC_PDB_2019 (BSGeometryListCullingProcess)
class BSGeometryListCullingProcess : public BSCullingProcess
{
public:
    BSGeometryListCullingProcess(NiVisibleArray* apVisibleSet);
    virtual ~BSGeometryListCullingProcess();

    void ClearCollectedGeometry() throw();

    HeapArray<NiAVObject*> pObjectA;                 // +0x1A0
    HeapArray<unsigned int> AlphaGroupStartIndexA;   // +0x1B8
    HeapArray<unsigned int> AlphaGroupStopIndexA;    // +0x1D0
    HeapArray<const NiBound*> AlphaGroupBoundA;      // +0x1E8
    HeapArray<bool> AlphaGroupZPrePassA;             // +0x200
    const NiBound* pAlphaGroupBound;                          // +0x218
    int uiAlphaGroupIndex;                                    // +0x220
    bool bAlphaGroupZPrePass;                                 // +0x224
    bool bGroupingAlphas;                                     // +0x225
};

BSGeometryListCullingProcess::BSGeometryListCullingProcess(NiVisibleArray* apVisibleSet)
    : BSCullingProcess(apVisibleSet),
      pAlphaGroupBound(0),
      uiAlphaGroupIndex(0),
      bAlphaGroupZPrePass(true),
      bGroupingAlphas(false)
{
    ClearCollectedGeometry();
}
}   // namespace ns_BSGeometryListCullingProcess_ctor

// @f4 0x142858bc0
namespace ns_BSScrapArray_BSDeferredDecal_BSDFDecal_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSDeferredDecal_BSDFDecal_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSDeferredDecal_BSDFDecal_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSDeferredDecal_BSDFDecal_dtor

// @f4 0x142858bf0
namespace ns_BSTArray_BSDeferredDecal_BSDFDecal_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSDeferredDecal_BSDFDecal_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSDeferredDecal_BSDFDecal_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSDeferredDecal_BSDFDecal_BSScrapArrayAllocator_dtor

// @f4 0x142858c20
namespace ns_BSTArray_NiBound_BSTArrayHeapAllocator_dtor {
struct NiBound;  // NiBound
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NiBound*, BSTArrayHeapAllocator>
struct NiBoundPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NiBound_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiBoundPtrArray::BSTArray_NiBound_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NiBound_BSTArrayHeapAllocator_dtor

// @f4 0x142858c60
namespace ns_BSTArray_BSCullingGroup_BSTAlignedHeapArrayAllocator_16_Allocator_dtor {
void BSTArray_BSCullingGroup_BSTAlignedHeapArrayAllocator_16_Allocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTAlignedHeapArrayAllocatorBase_dtor(void*);

void BSTArray_BSCullingGroup_BSTAlignedHeapArrayAllocator_16_Allocator_dtor(void* apArg1)
{
    BSTArray_BSCullingGroup_BSTAlignedHeapArrayAllocator_16_Allocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(apArg1);
}
}   // namespace ns_BSTArray_BSCullingGroup_BSTAlignedHeapArrayAllocator_16_Allocator_dtor

// @f4 0x142858cf0
namespace ns_BSCullingGroup_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSCullingGroup_operator_delete(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
}
}   // namespace ns_BSCullingGroup_operator_delete

// @f4 0x142858d30
namespace ns_NiPointer_BSShadowFrustumLight_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSShadowFrustumLight_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSShadowFrustumLight_operator_assign

// @f4 0x142858db0
namespace ns_BSTArray_operator_index_DrawWorld {
// src: REASONED returns the address of the indexed entry using the observed byte stride.
const uint8_t* GetArrayEntryAt0StrideF0(const uint8_t* const* fields, uint32_t index) {
    return fields[0] + static_cast<size_t>(index) * 0xf0;
}
}   // namespace ns_BSTArray_operator_index_DrawWorld

// @f4 0x142858dc0
namespace ns_BSTArray_operator_index_DrawWorld_2 {
// src: REASONED returns the address of the indexed entry using the observed byte stride.
const uint8_t* GetArrayEntryAt0Stride170(const uint8_t* const* fields, uint32_t index) {
    return fields[0] + static_cast<size_t>(index) * 0x170;
}
}   // namespace ns_BSTArray_operator_index_DrawWorld_2

// @f4 0x142858dd0
namespace ns_NiPointer_BSShadowFrustumLight_operator_cast_BSShadowFrustumLight {
struct UnkObject {
    void* unk00;
};

void* NiPointer_BSShadowFrustumLight_operator_cast_BSShadowFrustumLight(UnkObject* self) {
    return self->unk00;
}
}   // namespace ns_NiPointer_BSShadowFrustumLight_operator_cast_BSShadowFrustumLight

// @f4 0x142858de0
namespace ns_NiPointer_BSShadowFrustumLight_operator_arrow {
struct UnkObject {
    void* unk00;
};

void* NiPointer_BSShadowFrustumLight_operator_arrow(UnkObject* self) {
    return self->unk00;
}
}   // namespace ns_NiPointer_BSShadowFrustumLight_operator_arrow

// @f4 0x142858df0
namespace ns_BSTArrayConstIterator_NiPointer_NiAVObject_operator_mul {
struct UnkObject {
    void* unk00;
};

void* BSTArrayConstIterator_NiPointer_NiAVObject_operator_mul(UnkObject* self) {
    return self->unk00;
}
}   // namespace ns_BSTArrayConstIterator_NiPointer_NiAVObject_operator_mul

// @f4 0x142858e00
namespace ns_BSTArrayIterator_BSCullingGroup_operator_mul {
struct UnkObject {
    void* unk00;
};

void* BSTArrayIterator_BSCullingGroup_operator_mul(UnkObject* self) {
    return self->unk00;
}
}   // namespace ns_BSTArrayIterator_BSCullingGroup_operator_mul

// @f4 0x142858e10
namespace ns_BSTArrayConstIterator_NiPointer_NiAVObject_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayConstIterator_NiPointer_NiAVObject_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayConstIterator_NiPointer_NiAVObject_operator_inc

// @f4 0x142858e20
namespace ns_BSTArrayIterator_BSCullingGroup_operator_inc {
struct Object
{
    Object& BSTArrayIterator_BSCullingGroup_operator_inc();

    uint64_t value; // 0x00
};

// Advances the value by 0x170 and returns the object.
Object& Object::BSTArrayIterator_BSCullingGroup_operator_inc()
{
    value += 0x170;
    return *this;
}
}   // namespace ns_BSTArrayIterator_BSCullingGroup_operator_inc

// @f4 0x142858e30
namespace ns_NiPointer_BSShadowFrustumLight_vector_deleting_dtor {
// src: PC_PDB_2019 0x14282c700

extern "C" char MemoryManager_Instance_cbuffer[];        // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;      // uiinitFence

struct NiTexture
{
    void** vtbl;
    volatile long m_uiRefCount;
};

struct NiPointer
{
    NiTexture* m_pObject;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* buf, unsigned int* fence);

public:
    void Deallocate(void* p, bool b);

    static void FreeBlock(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(block, false);
    }
};

static inline void Release(NiTexture* o)
{
    if (o)
    {
        long r = _InterlockedDecrement(&o->m_uiRefCount);
        if (!r)
        {
            void** vt = o->vtbl;
            ((void (*)(NiTexture*))vt[1])(o);
        }
    }
}

void* NiPointer_BSShadowFrustumLight_vector_deleting_dtor(NiPointer* self, unsigned int flags)
{
    if (flags & 2)
    {
        char* header = (char*)self - 8;
        int count = *(int*)header;
        NiPointer* p = self + count;
        while (--count >= 0)
            Release((--p)->m_pObject);
        if (flags & 1)
            MemoryManager::FreeBlock(header);
        return header;
    }
    Release(self->m_pObject);
    if (flags & 1)
        MemoryManager::FreeBlock(self);
    return self;
}
}   // namespace ns_NiPointer_BSShadowFrustumLight_vector_deleting_dtor

// @f4 0x142858fb0
namespace ns_BSGeometryListCullingProcess_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSGeometryListCullingProcess_dtor(void*, int);

void* BSGeometryListCullingProcess_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSGeometryListCullingProcess_dtor(apArg1, apArg2);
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
}   // namespace ns_BSGeometryListCullingProcess_scalar_deleting_dtor

// @f4 0x142859010
namespace ns_BSImagespaceShaderCopyParam_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ImageSpaceEffectParam, vtable slot 0 is its scalar deleting destructor)
class ImageSpaceEffectParam
{
public:
	virtual ~ImageSpaceEffectParam() {}

	void* BSImagespaceShaderCopyParam_scalar_deleting_dtor(unsigned int flags);
};

void* ImageSpaceEffectParam::BSImagespaceShaderCopyParam_scalar_deleting_dtor(unsigned int flags)
{
	this->ImageSpaceEffectParam::~ImageSpaceEffectParam();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSImagespaceShaderCopyParam_scalar_deleting_dtor

// @f4 0x142859070
namespace ns_BSTArray_BSDeferredDecal_BSDFDecal_BSScrapArrayAllocator_Add {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_BSDeferredDecal_BSDFDecal_BSScrapArrayAllocator_Add(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSDeferredDecal_BSDFDecal_BSScrapArrayAllocator_Add

// @f4 0x1428590d0
namespace ns_BSTArray_BSCullingGroup_BSTAlignedHeapArrayAllocator_16_Allocator_Add {
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];
extern void BSTArray_ConstructDefaultItems_DrawWorld(uint8_t*, uint32_t, uint32_t);

// src: REASONED adds a slot, initializes one new entry on success, and returns the index.
uint32_t AppendDefaultAlignedEntryOfSize170(uint8_t* fields) {
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 0x8);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x170);
    if (index != UINT32_MAX) {
        BSTArray_ConstructDefaultItems_DrawWorld(fields, index, 1);
    }
    return index;
}
}   // namespace ns_BSTArray_BSCullingGroup_BSTAlignedHeapArrayAllocator_16_Allocator_Add

// @f4 0x142859130
namespace ns_BSTArray_AddUninitialized_DrawWorld {
struct BSDeferredDecal_BSDFDecal;  // BSDeferredDecal::BSDFDecal
class ScrapHeap;

// BSTArray<BSDeferredDecal::BSDFDecal*, BSScrapArrayAllocator>
struct BSDeferredDecal_BSDFDecalPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSDeferredDecal_BSDFDecalPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSDeferredDecal_BSDFDecal*));
}
}   // namespace ns_BSTArray_AddUninitialized_DrawWorld

// @f4 0x142859170
namespace ns_BSTArray_AddUninitialized_DrawWorld_2 {
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize170(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x170);
}
}   // namespace ns_BSTArray_AddUninitialized_DrawWorld_2

// @f4 0x142859200
namespace ns_BSTArray_BSDeferredDecal_BSDFDecal_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSDeferredDecal_BSDFDecal_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSDeferredDecal_BSDFDecal_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSDeferredDecal_BSDFDecal_BSScrapArrayAllocator_Clear

// @f4 0x142859230
namespace ns_BSTArray_NiBound_BSTArrayHeapAllocator_Clear {
struct NiBound;  // NiBound

// BSTArray<NiBound*, BSTArrayHeapAllocator>
struct NiBoundPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiBoundPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiBound_BSTArrayHeapAllocator_Clear

// @f4 0x142859260
namespace ns_BSTArray_BSCullingGroup_BSTAlignedHeapArrayAllocator_16_Allocator_Clear {
struct BigElement;
void BSCullingGroup_Cleanup(BigElement* element, bool first, bool second);
void BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor(void* member);
void BSTObjectArena_dtor_Precipitation(void* member);

struct BigElementArray : BSTArrayHeapAllocator, BSTArrayBase {
};

void BSTAlignedHeapArrayAllocatorBase_Deallocate(BigElementArray* array);

// Destroys one 0x170-byte element: its own cleanup, then its members from last to first.
inline void DestroyElement(char* element) {
    BSCullingGroup_Cleanup(reinterpret_cast<BigElement*>(element), true, true);
    BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor(element + 0x118);
    BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor(element + 0xD8);
    BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor(element + 0x98);
    BSTObjectArena_dtor_Precipitation(element + 0x60);
}

// Destroys every element; frees the block too when release is set.
void BSTArray_BSCullingGroup_BSTAlignedHeapArrayAllocator_16_Allocator_Clear(BigElementArray* array, bool release) {
    char* element = static_cast<char*>(array->data);
    if (element) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i) {
            DestroyElement(element);
            element += 0x170;
        }
        if (release) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTArray_BSCullingGroup_BSTAlignedHeapArrayAllocator_16_Allocator_Clear

// @f4 0x142859320
namespace ns_BSTArray_ConstructDefaultItems_DrawWorld {
struct Sub {
    uint64_t f00;
    uint64_t* f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    uint32_t unk34;

    Sub() : f00(0), f08(&f00), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};

struct Elem {
    uint64_t unk00[12];
    Sub s0;
    Sub s1;
    uint64_t fd0;
    Sub s2;
    uint64_t f110;
    Sub s3;
    uint64_t f150;
    uint64_t f158;
    uint64_t f160;
    uint16_t f168;
    uint8_t f16a;
    uint8_t unk16b[5];

    Elem() : fd0(0), f110(0), f150(0), f158(0), f160(0), f168(0), f16a(0) {}
};

struct Arr {
    Elem* data;
};

void BSTArray_ConstructDefaultItems_DrawWorld(Arr* arr, uint32_t start, uint32_t count) {
    Elem* p = arr->data + start;
    for (uint32_t i = 0; i < count; ++i, ++p) {
        if (p) {
            new (p) Elem();
        }
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_DrawWorld

// @f4 0x142859430
namespace ns_BSTArray_BSDeferredDecal_BSDFDecal_BSScrapArrayAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_BSDeferredDecal_BSDFDecal_BSScrapArrayAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_BSDeferredDecal_BSDFDecal_BSScrapArrayAllocator_DestructItems

// @f4 0x142859440
namespace ns_BSTArray_NiBound_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_NiBound_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_NiBound_BSTArrayHeapAllocator_DestructItems

// @f4 0x142859450
namespace ns_BSTArray_DestructItems_DrawWorld {
template<unsigned Alignment>
struct BSTAlignedHeapArrayAllocator {
    struct Allocator {
        void* data;
        unsigned capacity;
    };
};

struct CullingQueueState {
    void* firstBlock;
    void** nextBlockLink;
    void* lastBlock;
    void* writeCursor;
    void* writeEnd;
    void* readCursor;
    unsigned count;
};

struct SmallRecordQueue : CullingQueueState {
    void BSTObjectArena_dtor_Precipitation() throw();
    ~SmallRecordQueue() { BSTObjectArena_dtor_Precipitation(); }
};

struct LargeRecordQueue : CullingQueueState {
    void BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor() throw();
    ~LargeRecordQueue() { BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor(); }
};

struct CullingBatch {
    LargeRecordQueue queue;
    void* current;
};

class BSCullingGroup {
    unsigned char cullingData[0x60];
    SmallRecordQueue smallRecords;
    CullingBatch firstPrimary;
    CullingBatch secondPrimary;
    CullingBatch secondary;
    void* firstPending;
    void* lastPending;
    unsigned short state;
    bool active;
    void BSCullingGroup_Cleanup(bool clearPrimary, bool clearSecondary) throw();
public:
    ~BSCullingGroup() { BSCullingGroup_Cleanup(true, true); }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x142859450
void BSTArray<BSCullingGroup, BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    BSCullingGroup* next = static_cast<BSCullingGroup*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~BSCullingGroup();
}
}   // namespace ns_BSTArray_DestructItems_DrawWorld

// @f4 0x142859510
namespace ns_BSGeometryListCullingProcess_GetRTTI {
extern char BSGeometryListCullingProcess_ms_RTTI;

class BGSProcedureRangeExecState
{
public:
    const void* BSGeometryListCullingProcess_GetRTTI() const;
};

const void* BGSProcedureRangeExecState::BSGeometryListCullingProcess_GetRTTI() const
{
    return &BSGeometryListCullingProcess_ms_RTTI;
}
}   // namespace ns_BSGeometryListCullingProcess_GetRTTI

// @f4 0x142859520
namespace ns_BSTArray_BSDeferredDecal_BSDFDecal_BSScrapArrayAllocator_InitialReserve {
class PointerScrapArray : public BSScrapArrayAllocator
{
public:
    void BSTArray_BSDeferredDecal_BSDFDecal_BSScrapArrayAllocator_InitialReserve(uint32_t count);

    BSTArrayBase base;      // 0x18
};

// BSTArrayBase member (not declared in BSTArray.h yet): sizes the block for count items.
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// Reserves room for count pointers.
void PointerScrapArray::BSTArray_BSDeferredDecal_BSDFDecal_BSScrapArrayAllocator_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(&base, functor, count, sizeof(void*));
}
}   // namespace ns_BSTArray_BSDeferredDecal_BSDFDecal_BSScrapArrayAllocator_InitialReserve

// @f4 0x142859560
namespace ns_BSTArray_BSDeferredDecal_BSDFDecal_BSScrapArrayAllocator_Insert {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// The engine's array whose storage comes from a scrap heap.  src: reasoned name
class ScrapArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void** items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

bool BSTArray_BSDeferredDecal_BSDFDecal_BSScrapArrayAllocator_Insert(ScrapArray* array, uint32_t position, void* const& entry)
{
    ScrapArrayAllocatorFunctor allocator(array);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, allocator, static_cast<void**>(array->items),
                                  array->capacity, position, sizeof(void*));
    if (inserted)
    {
        void** slot = static_cast<void**>(array->items) + position;
        if (slot)
            *slot = entry;
    }
    return inserted;
}
}   // namespace ns_BSTArray_BSDeferredDecal_BSDFDecal_BSScrapArrayAllocator_Insert

// @f4 0x1428595e0
namespace ns_BSTArray_InsertUninitialized_DrawWorld {
struct Array {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

uint32_t BSTArrayBase_InsertUninitialized(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Adds count uninitialized 8-byte items to the scrap-heap array (BSTArrayBase_InsertUninitialized).
uint32_t BSTArray_InsertUninitialized_DrawWorld(Array* array, uint32_t count)
{
    uint32_t capacity = array->allocator.capacity;
    void* data = array->allocator.data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    return BSTArrayBase_InsertUninitialized(&array->base, functor, data, capacity, count, 8);
}
}   // namespace ns_BSTArray_InsertUninitialized_DrawWorld

// @f4 0x142859790
namespace ns_BSImagespaceShaderLensFlare_QueueLight {
// When the global switch (bLensFlare_uValue_str) is on, appends the object to the global NiPointer array (taking a
// reference). Real name unknown.

class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long m_uiRefCount;   // 08
};

template <class T>
struct NiPointer142859790
{
    NiPointer142859790(T* object) : m_pObject(object)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }

    T* m_pObject;
};

typedef NiPointer142859790<NiRefObject> ObjectPtr;

struct ObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void push_back(NiRefObject* object)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(ObjectPtr));
        if (index != 0xffffffff)
            ::new ((void*)&((ObjectPtr*)data)[index]) ObjectPtr(object);
    }
};

extern bool bLensFlare_uValue_str;                       // switch
extern ObjectPtrArray BSImagespaceShaderLensFlare_SceneLights;    // registered objects

void BSImagespaceShaderLensFlare_QueueLight(NiRefObject* object)
{
    if (bLensFlare_uValue_str)
        BSImagespaceShaderLensFlare_SceneLights.push_back(object);
}
}   // namespace ns_BSImagespaceShaderLensFlare_QueueLight

// @f4 0x1428598a0
namespace ns_DrawWorld_ComputeShaderDecalsInput_Set {
// src: PC_PDB_2019 0x1428598a0

struct NiPoint3 {
	float x;
	float y;
	float z;

	NiPoint3& operator=(const NiPoint3& o)
	{
		x = o.x;
		y = o.y;
		z = o.z;
		return *this;
	}
};

struct NiPoint3A : NiPoint3 {
	float pad;
};

struct NiPoint4 {
	float x;
	float y;
	float z;
	float w;

	NiPoint4& operator=(const NiPoint4& o)
	{
		float l_x = o.x;
		float l_w = o.w;
		float l_z = o.z;
		float l_y = o.y;
		x = l_x;
		y = l_y;
		z = l_z;
		w = l_w;
		return *this;
	}
};

struct NiMatrix3 {
	NiPoint4 m_pEntry[3];

};

struct NiTransform {
	NiMatrix3 m_Rotate;
	NiPoint3 m_Translate;
	float m_fScale;

};

struct NiRefObject {
	const void* vfptr;
	unsigned int m_uiRefCount;
	unsigned int unk0c;
};

struct NiObjectNET : NiRefObject {
	const void* m_kName;
	void* m_spControllers;
	void* pExtra;
};

struct NiAVObject : NiObjectNET {
	void* m_pkParent;
	NiTransform m_kLocal;
	NiTransform m_kWorld;
};

struct ResourceEntry {
	unsigned int NameID0;
	unsigned int NameID1;
	unsigned int NameID2;
	unsigned int Ctrl;
};

struct TextureHandle {
	ResourceEntry* pEntry;
};

namespace BSDeferredDecal {

struct BSDFDecal : NiRefObject {
	TextureHandle hTextureHandles[10];
	NiAVObject* spDynamicObject;
	void* pMultibound;
	NiMatrix3 kProjection;
	NiPoint3A kOrigin;
	float fDecalWidth;
	float fDecalHeight;
	float fDecalDepth;
	float fParallaxOcclusionScale;
	float fAlpha;
	unsigned short uiStencilRef;
	unsigned char ucSubTex;
	unsigned char maxParralaxOcclusionSteps;
	bool bMultiplicative;
	bool bUseGBufferNormals;
	bool bIsFirstInstance;
	bool bIntersectFrustrum;
	bool bParallaxOcclusionShadows;
};

}

extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern NiTransform NiTransform_IDENTITY;
extern NiPoint3 DrawWorld_GetWorldLightDirForDecal(const BSDeferredDecal::BSDFDecal* decal);

namespace DrawWorld {

struct ComputeShaderDecalsInput {
	NiTransform kObjXform;
	NiMatrix3 kProjection;
	NiPoint3 kOrigin;
	float fDecalWidth;
	float fDecalHeight;
	float fDecalDepth;
	float fAlpha;
	unsigned int uiStencilRef;
	unsigned int uiSubTex;
	NiPoint3 kWorldLightDir;

	void Set(const BSDeferredDecal::BSDFDecal* __restrict apDecalToCopy, bool aFindLightDir);
};

void ComputeShaderDecalsInput::Set(const BSDeferredDecal::BSDFDecal* __restrict apDecalToCopy, bool aFindLightDir)
{
	unsigned short stencil = apDecalToCopy->uiStencilRef;
	const NiTransform* world = stencil ? &apDecalToCopy->spDynamicObject->m_kWorld : &NiTransform_IDENTITY;
	kObjXform = *world;
	kProjection = apDecalToCopy->kProjection;
	kOrigin = apDecalToCopy->kOrigin;
	fDecalWidth = apDecalToCopy->fDecalWidth;
	fDecalHeight = apDecalToCopy->fDecalHeight;
	fDecalDepth = apDecalToCopy->fDecalDepth;
	fAlpha = apDecalToCopy->fAlpha;
	uiStencilRef = stencil;
	uiSubTex = apDecalToCopy->ucSubTex;

	const ResourceEntry* entry = apDecalToCopy->hTextureHandles[3].pEntry;
	if (entry) {
		unsigned int state = entry->Ctrl & 0x70000000;
		if ((state == 0x30000000 || state == 0x40000000) && apDecalToCopy->bParallaxOcclusionShadows && aFindLightDir) {
			kWorldLightDir = DrawWorld_GetWorldLightDirForDecal(apDecalToCopy);
			return;
		}
	}
	kWorldLightDir.x = NiPoint3_ZERO_2;
	kWorldLightDir.y = NiPoint3_ZERO_y;
	kWorldLightDir.z = NiPoint3_ZERO_z;
}

}
}   // namespace ns_DrawWorld_ComputeShaderDecalsInput_Set

// @f4 0x142859aa0
namespace ns_BSTArray_SetAllocSize_DrawWorld {
uint64_t BSTArrayBase_SetAllocSize(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

uint64_t BSTArray_SetAllocSize_DrawWorld(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable);
    const uint64_t callResult1 = BSTArrayBase_SetAllocSize((arg1 + 16), reinterpret_cast<uintptr_t>(&localState1), value1, static_cast<uint32_t>(arg2), 0x170);
    return callResult1;
}
}   // namespace ns_BSTArray_SetAllocSize_DrawWorld

// @f4 0x142859ae0
namespace ns_BSGraphics_Renderer_SetCSTexture {
// A texture: the GPU resource first, its address mode byte at +0x3c.  src: reasoned name
struct Texture {
    void* resource;
    char unknown008[0x34];
    uint8_t addressMode;
};

// The renderer's cached pipeline state (the part for one shader stage).  src: reasoned name
struct RendererState {
    char unknown000[0x1c];
    uint32_t dirtyTextures;
    uint32_t dirtyAddressModes;
    char unknown024[0x4fc];
    void* textures[16];
    uint32_t addressModes[16];
};

// src: reasoned name
struct RendererContext {
    char unknown000[0x1b70];
    RendererState state;
};

// The thread's renderer context, else the shared one.  src: reasoned name
extern __declspec(thread) RendererContext* BSGraphics_pCurContext;
extern RendererContext* BSGraphics_pDefaultContext;

// src: reasoned name
struct Renderer {
    void BSGraphics_Renderer_SetCSTexture(uint32_t slot, Texture* texture);
};

// Binds a texture to a slot, marking the slot dirty when the resource or address mode changes.
void Renderer::BSGraphics_Renderer_SetCSTexture(uint32_t slot, Texture* texture)
{
    void* resource = texture ? texture->resource : nullptr;
    RendererContext* context = BSGraphics_pCurContext;
    RendererState* state = context ? &context->state : &BSGraphics_pDefaultContext->state;
    if (state->textures[slot] != resource) {
        state->textures[slot] = resource;
        uint32_t bit = 1 << slot;
        state->dirtyTextures |= bit;
        if (texture) {
            uint32_t mode = texture->addressMode;
            if (state->addressModes[slot] != mode) {
                state->addressModes[slot] = mode;
                state->dirtyAddressModes |= bit;
            }
        }
    }
}
}   // namespace ns_BSGraphics_Renderer_SetCSTexture

// @f4 0x142859b60
namespace ns_BSCullingGroup_SetCompoundFrustum {
struct CullingContext;
struct CullingWork {
    unsigned char frustumAndVisibility[0x3a60];
    CullingContext* context;
    unsigned count;
    unsigned workFlags;
};

template<class T, unsigned Capacity>
struct BlockQueue {
    struct Block { T items[Capacity]; Block* next; };
    struct Iterator {
        T* item;
        Block* block;
        Iterator(const Iterator& source) : item(source.item), block(source.block) {}
        Iterator(T* value, Block* owner) : item(value), block(owner) {}
        Iterator& operator++() {
            ++item;
            if (item >= block->items + Capacity) {
                block = block->next;
                if (block)
                    item = block->items;
            }
            return *this;
        }
        T& operator*() const { return *item; }
        bool operator!=(const Iterator& other) const { return item != other.item; }
    };
    Block* first;
    Block** appendLink;
    Block* last;
    Block* freeBlocks;
    T* write;
    T* read;
    unsigned count;

    Iterator end() const {
        T* value = write;
        if (last && value >= last->items + Capacity && last->next)
            value = last->next->items;
        return Iterator(value, 0);
    }
    Iterator begin() const {
        return read == write ? end() : Iterator(first ? read : 0, first);
    }
};

struct WorkList {
    BlockQueue<CullingWork, 1> work;
    unsigned __int64 total;
};
struct CullingQueues {
    unsigned char state[0x60];
    BlockQueue<WorkList, 16> batches;
    WorkList lists[3];
    CullingContext* context;

    void BSCullingGroup_SetCompoundFrustum(CullingContext* newContext);
};
void CullingQueues::BSCullingGroup_SetCompoundFrustum(CullingContext* newContext) {
    context = newContext;
    for (CullingWork& item : lists[0].work)
        item.context = context;
    for (CullingWork& item : lists[1].work)
        item.context = context;
    for (WorkList& batch : batches)
        for (CullingWork& item : batch.work)
            item.context = context;
    for (CullingWork& item : lists[2].work)
        item.context = context;
}
}   // namespace ns_BSCullingGroup_SetCompoundFrustum

// @f4 0x142b4bfd0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_DrawWorld {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_DrawWorld();

void init_BSResource_StreamerTraits_MaxKeyValue_DrawWorld()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_DrawWorld);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_DrawWorld

// @f4 0x142b4bfe0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_DrawWorld_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_DrawWorld_2();

void init_BSResource_StreamerTraits_MaxKeyValue_DrawWorld_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_DrawWorld_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_DrawWorld_2

// @f4 0x142b4bff0
namespace ns_init_DrawWorld_Additional1stPersonGeom {
extern unsigned char DrawWorld_Additional1stPersonGeom[];
extern unsigned char DrawWorld_Additional1stPersonGeom_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_DrawWorld_Additional1stPersonGeom();

void init_DrawWorld_Additional1stPersonGeom()
{
    BSTArrayHeapAllocator_ctor(DrawWorld_Additional1stPersonGeom);
    BSTArrayBase_ctor(DrawWorld_Additional1stPersonGeom_iSize);
    atexit_atonexit(atexit_DrawWorld_Additional1stPersonGeom);
}
}   // namespace ns_init_DrawWorld_Additional1stPersonGeom

// @f4 0x142c095a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_DrawWorld {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_DrawWorld()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_DrawWorld

// @f4 0x142c095b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_DrawWorld_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_DrawWorld_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_DrawWorld_2

// @f4 0x142c095c0
namespace ns_atexit_DrawWorld_Additional1stPersonGeom {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DrawWorld_Additional1stPersonGeom_iSize;
extern void* DrawWorld_Additional1stPersonGeom;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void atexit_DrawWorld_Additional1stPersonGeom()
{
    Object* value7 = (Object*)DrawWorld_Additional1stPersonGeom;
    if (DrawWorld_Additional1stPersonGeom != 0)
    {
        Object* value6 = (Object*)DrawWorld_Additional1stPersonGeom;
        if (DrawWorld_Additional1stPersonGeom_iSize != 0)
        {
            void* value = DrawWorld_Additional1stPersonGeom;
            int value2 = DrawWorld_Additional1stPersonGeom_iSize;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object2* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&DrawWorld_Additional1stPersonGeom);
        DrawWorld_Additional1stPersonGeom_iSize = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&DrawWorld_Additional1stPersonGeom_iSize);
    BSTArrayHeapAllocator_dtor(&DrawWorld_Additional1stPersonGeom);
}
}   // namespace ns_atexit_DrawWorld_Additional1stPersonGeom

// @f4 0x142c097c0
namespace ns_atexit_DrawWorld_decalBufferManager {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DrawWorld_decalBufferManager;
void BSDecalStructuredBufferManager_dtor(void *object);

void atexit_DrawWorld_decalBufferManager() { BSDecalStructuredBufferManager_dtor(&DrawWorld_decalBufferManager); }
}   // namespace ns_atexit_DrawWorld_decalBufferManager

// @f4 0x142c098d0
namespace ns_atexit_DrawWorld_k1stPersonCullingGroup {
extern unsigned char DrawWorld_k1stPersonCullingGroup[];
extern unsigned char DrawWorld_k1stPersonCullingGroup_at_60[];
extern unsigned char DrawWorld_k1stPersonCullingGroup_at_98[];
extern unsigned char DrawWorld_k1stPersonCullingGroup_at_d8[];
extern unsigned char DrawWorld_k1stPersonCullingGroup_at_118[];

void BSTObjectArena_dtor_Precipitation(void*);
void BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor(void*);
void BSCullingGroup_Cleanup(void*, bool, bool);

void atexit_DrawWorld_k1stPersonCullingGroup()
{
    BSCullingGroup_Cleanup(DrawWorld_k1stPersonCullingGroup, true, true);
    BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor(DrawWorld_k1stPersonCullingGroup_at_118);
    BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor(DrawWorld_k1stPersonCullingGroup_at_d8);
    BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor(DrawWorld_k1stPersonCullingGroup_at_98);
    BSTObjectArena_dtor_Precipitation(DrawWorld_k1stPersonCullingGroup_at_60);
}
}   // namespace ns_atexit_DrawWorld_k1stPersonCullingGroup

// @f4 0x142c09920
namespace ns_atexit_DrawWorld_kAccumNonShadowA {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DrawWorld_kAccumNonShadowA_iSize;
extern void* DrawWorld_kAccumNonShadowA;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void atexit_DrawWorld_kAccumNonShadowA()
{
    Object* value7 = (Object*)DrawWorld_kAccumNonShadowA;
    if (DrawWorld_kAccumNonShadowA != 0)
    {
        Object* value6 = (Object*)DrawWorld_kAccumNonShadowA;
        if (DrawWorld_kAccumNonShadowA_iSize != 0)
        {
            void* value = DrawWorld_kAccumNonShadowA;
            int value2 = DrawWorld_kAccumNonShadowA_iSize;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object2* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&DrawWorld_kAccumNonShadowA);
        DrawWorld_kAccumNonShadowA_iSize = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&DrawWorld_kAccumNonShadowA_iSize);
    BSTArrayHeapAllocator_dtor(&DrawWorld_kAccumNonShadowA);
}
}   // namespace ns_atexit_DrawWorld_kAccumNonShadowA

// @f4 0x142c099a0
namespace ns_atexit_DrawWorld_kAccumOneA {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DrawWorld_kAccumOneA_iSize;
extern void* DrawWorld_kAccumOneA;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void atexit_DrawWorld_kAccumOneA()
{
    Object* value7 = (Object*)DrawWorld_kAccumOneA;
    if (DrawWorld_kAccumOneA != 0)
    {
        Object* value6 = (Object*)DrawWorld_kAccumOneA;
        if (DrawWorld_kAccumOneA_iSize != 0)
        {
            void* value = DrawWorld_kAccumOneA;
            int value2 = DrawWorld_kAccumOneA_iSize;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object2* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&DrawWorld_kAccumOneA);
        DrawWorld_kAccumOneA_iSize = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&DrawWorld_kAccumOneA_iSize);
    BSTArrayHeapAllocator_dtor(&DrawWorld_kAccumOneA);
}
}   // namespace ns_atexit_DrawWorld_kAccumOneA

// @f4 0x142c09a20
namespace ns_atexit_DrawWorld_kAccumTwoA {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DrawWorld_kAccumTwoA_iSize;
extern void* DrawWorld_kAccumTwoA;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void atexit_DrawWorld_kAccumTwoA()
{
    Object* value7 = (Object*)DrawWorld_kAccumTwoA;
    if (DrawWorld_kAccumTwoA != 0)
    {
        Object* value6 = (Object*)DrawWorld_kAccumTwoA;
        if (DrawWorld_kAccumTwoA_iSize != 0)
        {
            void* value = DrawWorld_kAccumTwoA;
            int value2 = DrawWorld_kAccumTwoA_iSize;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object2* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&DrawWorld_kAccumTwoA);
        DrawWorld_kAccumTwoA_iSize = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&DrawWorld_kAccumTwoA_iSize);
    BSTArrayHeapAllocator_dtor(&DrawWorld_kAccumTwoA);
}
}   // namespace ns_atexit_DrawWorld_kAccumTwoA

// @f4 0x142c09aa0
namespace ns_atexit_DrawWorld_kCullingGroup {
extern unsigned char DrawWorld_kCullingGroup[];
extern unsigned char DrawWorld_kCullingGroup_at_60[];
extern unsigned char DrawWorld_kCullingGroup_at_98[];
extern unsigned char DrawWorld_kCullingGroup_at_d8[];
extern unsigned char DrawWorld_kCullingGroup_at_118[];

void BSTObjectArena_dtor_Precipitation(void*);
void BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor(void*);
void BSCullingGroup_Cleanup(void*, bool, bool);

void atexit_DrawWorld_kCullingGroup()
{
    BSCullingGroup_Cleanup(DrawWorld_kCullingGroup, true, true);
    BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor(DrawWorld_kCullingGroup_at_118);
    BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor(DrawWorld_kCullingGroup_at_d8);
    BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor(DrawWorld_kCullingGroup_at_98);
    BSTObjectArena_dtor_Precipitation(DrawWorld_kCullingGroup_at_60);
}
}   // namespace ns_atexit_DrawWorld_kCullingGroup

// @f4 0x142c09af0
namespace ns_atexit_DrawWorld_kNonShadowCullingGroup {
extern unsigned char DrawWorld_kNonShadowCullingGroup[];
extern unsigned char DrawWorld_kNonShadowCullingGroup_at_60[];
extern unsigned char DrawWorld_kNonShadowCullingGroup_at_98[];
extern unsigned char DrawWorld_kNonShadowCullingGroup_at_d8[];
extern unsigned char DrawWorld_kNonShadowCullingGroup_at_118[];

void BSTObjectArena_dtor_Precipitation(void*);
void BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor(void*);
void BSCullingGroup_Cleanup(void*, bool, bool);

void atexit_DrawWorld_kNonShadowCullingGroup()
{
    BSCullingGroup_Cleanup(DrawWorld_kNonShadowCullingGroup, true, true);
    BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor(DrawWorld_kNonShadowCullingGroup_at_118);
    BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor(DrawWorld_kNonShadowCullingGroup_at_d8);
    BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor(DrawWorld_kNonShadowCullingGroup_at_98);
    BSTObjectArena_dtor_Precipitation(DrawWorld_kNonShadowCullingGroup_at_60);
}
}   // namespace ns_atexit_DrawWorld_kNonShadowCullingGroup

// @f4 0x142c09b40
namespace ns_atexit_DrawWorld_kRoomAndPortalGroups {
struct BaseRecordList
{
    uint8_t listState[0x38];
};

struct RecordList
{
    BaseRecordList base;
    uint64_t listFlags;
};

struct Record
{
    uint8_t recordState[0x60];
    BaseRecordList baseList;
    RecordList additionalLists[3];
    uint64_t recordTail[3];
};

struct RecordArray
{
    Record* entries;
    size_t capacity;
    uint32_t count;
};

extern RecordArray DrawWorld_kRoomAndPortalGroups;

void BSCullingGroup_Cleanup(Record* record, bool releaseChildren, bool resetFields);
void BSTObjectArena_dtor_Precipitation(BaseRecordList* list);
void BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor(RecordList* list);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(RecordArray* array);
void BSTArrayBase_dtor(uint32_t* count);
void BSTAlignedHeapArrayAllocatorBase_dtor(RecordArray* array);

void atexit_DrawWorld_kRoomAndPortalGroups()
{
    Record* record = DrawWorld_kRoomAndPortalGroups.entries;
    if (record)
    {
        const uint32_t count = DrawWorld_kRoomAndPortalGroups.count;
        if (count)
        {
            size_t remaining = count;
            do
            {
                BSCullingGroup_Cleanup(record, true, true);
                BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor(&record->additionalLists[2]);
                BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor(&record->additionalLists[1]);
                BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor(&record->additionalLists[0]);
                BSTObjectArena_dtor_Precipitation(&record->baseList);
                ++record;
            }
            while (--remaining);
        }
        BSTAlignedHeapArrayAllocatorBase_Deallocate(&DrawWorld_kRoomAndPortalGroups);
        DrawWorld_kRoomAndPortalGroups.count = 0;
    }
    BSTArrayBase_dtor(&DrawWorld_kRoomAndPortalGroups.count);
    BSTAlignedHeapArrayAllocatorBase_dtor(&DrawWorld_kRoomAndPortalGroups);
}
}   // namespace ns_atexit_DrawWorld_kRoomAndPortalGroups

// @f4 0x142c09bf0
namespace ns_atexit_DrawWorld_kUmbraCullingGroup {
extern char DrawWorld_kUmbraCullingGroup[];
extern char DrawWorld_kUmbraCullingGroup_at_60[];
extern char DrawWorld_kUmbraCullingGroup_at_98[];
extern char DrawWorld_kUmbraCullingGroup_at_d8[];
extern char DrawWorld_kUmbraCullingGroup_at_118[];
extern void BSCullingGroup_Cleanup(void* object, bool releaseA, bool releaseB);
extern void BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor(void* member);
extern void BSTObjectArena_dtor_Precipitation(void* member);

// src: reasoned name (exit-time destructor of the global at 0x146723810: clears it, then its members in reverse)
void DestroyGlobal()
{
    BSCullingGroup_Cleanup(DrawWorld_kUmbraCullingGroup, true, true);
    BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor(DrawWorld_kUmbraCullingGroup_at_118);
    BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor(DrawWorld_kUmbraCullingGroup_at_d8);
    BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor(DrawWorld_kUmbraCullingGroup_at_98);
    BSTObjectArena_dtor_Precipitation(DrawWorld_kUmbraCullingGroup_at_60);
}
}   // namespace ns_atexit_DrawWorld_kUmbraCullingGroup

// @f4 0x142c09c40
namespace ns_atexit_DrawWorld_sp1stPersonCamera {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* DrawWorld_sp1stPersonCamera;

void atexit_DrawWorld_sp1stPersonCamera()
{
    RefObject* object = DrawWorld_sp1stPersonCamera;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_DrawWorld_sp1stPersonCamera

// @f4 0x142c09c60
namespace ns_atexit_DrawWorld_spCombatDebugAccum {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* DrawWorld_spCombatDebugAccum;

void atexit_DrawWorld_spCombatDebugAccum()
{
    RefObject* object = DrawWorld_spCombatDebugAccum;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_DrawWorld_spCombatDebugAccum

// @f4 0x142c09c80
namespace ns_atexit_DrawWorld_spDraw1stPersonAccum {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* DrawWorld_spDraw1stPersonAccum;

void atexit_DrawWorld_spDraw1stPersonAccum()
{
    RefObject* object = DrawWorld_spDraw1stPersonAccum;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_DrawWorld_spDraw1stPersonAccum

// @f4 0x142c09ca0
namespace ns_atexit_DrawWorld_spDrawWorldAccum {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* DrawWorld_spDrawWorldAccum;

void atexit_DrawWorld_spDrawWorldAccum()
{
    RefObject* object = DrawWorld_spDrawWorldAccum;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_DrawWorld_spDrawWorldAccum

// @f4 0x142c09cc0
namespace ns_atexit_DrawWorld_spLookAtDebugAccum {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* DrawWorld_spLookAtDebugAccum;

void atexit_DrawWorld_spLookAtDebugAccum()
{
    RefObject* object = DrawWorld_spLookAtDebugAccum;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_DrawWorld_spLookAtDebugAccum

// @f4 0x142c09ce0
namespace ns_atexit_DrawWorld_spPathingDebugAccum {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* DrawWorld_spPathingDebugAccum;

void atexit_DrawWorld_spPathingDebugAccum()
{
    RefObject* object = DrawWorld_spPathingDebugAccum;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_DrawWorld_spPathingDebugAccum

// @f4 0x142c09d00
namespace ns_atexit_DrawWorld_spScreenSplatterAccum {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* DrawWorld_spScreenSplatterAccum;

void atexit_DrawWorld_spScreenSplatterAccum()
{
    RefObject* object = DrawWorld_spScreenSplatterAccum;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_DrawWorld_spScreenSplatterAccum

// @f4 0x142c09d20
namespace ns_atexit_DrawWorld_spUnitBox {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* DrawWorld_spUnitBox;

void atexit_DrawWorld_spUnitBox()
{
    RefObject* object = DrawWorld_spUnitBox;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_DrawWorld_spUnitBox
