// Functions of bsshader/BSShaderUtil in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "NiTransform.h"
#include "NiPoint2.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include <DirectXMath.h>
#include <new>
#include <xmmintrin.h>
#include <math.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/NiTObjectArray.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"
#include "NiPointer.h"
#include "shared/NiColorA.h"
#include "NiAVObject.h"
#include "NiPoint4.h"
#include "NiObjectNET.h"
#include "shared/NiFrustum.h"
#include "NiPoint3A.h"
#include "NiExtraData.h"
#include "types/NiCollisionObject.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/NiAlphaProperty.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiRTTI.h"
#include "types/NiCloningProcess.h"
#include "types/BSTriShape.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/NiNode.h"
#include "types/BSShaderUtil.h"
#include "types/BSMultiBound.h"
#include "types/BSGeometry.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"
#include "types/BSShaderProperty.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/BSResource_RHandleType_Entry_NiTexture.h"
#include "layout/BSStaticArray_unsigned_int.h"

// @f4 0x14281a880  bsshader/BSShaderUtil.cpp:114
namespace ns_BSShaderUtil_SetMaterialAlpha {
struct NiAVObject;

// The arguments passed on by value.
struct Arguments
{
    float afAlpha; // 0x00
    bool  abOnlyFade;  // 0x04
};

void BSVisit_TraverseScenegraphGeometries_lambda_053cdb09(NiAVObject* target, const Arguments* arguments);

struct NiAVObject
{
    uint8_t  unk00[0xBC];
    uint32_t m_kWorldBound_m_fRadius; // 0xBC
};

// Passes the value and flag to the target when it exists and is active.
void BSShaderUtil_SetMaterialAlpha(NiAVObject* apAVObj, float afAlpha, bool abOnlyFade)
{
    if (apAVObj && apAVObj->m_kWorldBound_m_fRadius)
    {
        Arguments alphaFunc;
        alphaFunc.afAlpha = afAlpha;
        alphaFunc.abOnlyFade = abOnlyFade;
        BSVisit_TraverseScenegraphGeometries_lambda_053cdb09(apAVObj, &alphaFunc);
    }
}
}   // namespace ns_BSShaderUtil_SetMaterialAlpha

// @f4 0x14281a8c0  bsshader/BSShaderUtil.cpp:144
uint64_t BSShaderProperty_SetFlagRecurse(uint64_t, uint32_t, uint32_t, uint32_t, uint32_t);

uint64_t BSShaderUtil_RecursiveSetPropertyWireframe(uint64_t apObject, uint64_t abWireframe)
{
    const uint64_t callResult1 = BSShaderProperty_SetFlagRecurse(apObject, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x30), static_cast<uint32_t>(static_cast<uint8_t>(abWireframe)), 0, BSShaderProperty::BSSP_FLAG_COUNT);
    return callResult1;
}

// @f4 0x14281a9f0  bsshader/BSShaderUtil.cpp:2255
namespace ns_BSShaderUtil_KillSDM {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* self, void* a);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void* BSShaderUtil_pConvertedTextureName;
extern "C" void* BSShaderUtil_pBGConvertedTextureName;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" int BSShaderUtil_KillSDM()
{
    void* rbx = BSShaderUtil_pConvertedTextureName;
    if (rbx != nullptr) {
        BSFixedString_dtor(rbx);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
    }
    rbx = BSShaderUtil_pBGConvertedTextureName;
    if (rbx != nullptr) {
        BSFixedString_dtor(rbx);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
    }
    BSShaderUtil_pBGConvertedTextureName = nullptr;
    BSShaderUtil_pConvertedTextureName = nullptr;
    return 0;
}
}   // namespace ns_BSShaderUtil_KillSDM

// @f4 0x14281aaa0  bsshader/BSShaderUtil.cpp:2294
namespace ns_BSShaderUtil_SetShadowFlags {

struct ShadowFlagResult
{
    uint8_t bShadowReceiverFound;
    uint8_t bShadowCasterFound;
};

extern "C" void BSVisit_TraverseScenegraphGeometries_RetrieveShadowFlagFunctor(NiAVObject* apObject, ShadowFlagResult* result);

class BSShaderUtil
{
public:
    static void SetShadowFlags(NiAVObject* apObject);
};

// src: PC_PDB_2019 0x14281aaa0
void BSShaderUtil::SetShadowFlags(NiAVObject* apObject)
{
    NiAVObject* const object = apObject;
    ShadowFlagResult shadowFlagFunctor;
    shadowFlagFunctor.bShadowReceiverFound = 0;
    shadowFlagFunctor.bShadowCasterFound = 0;
    BSVisit_TraverseScenegraphGeometries_RetrieveShadowFlagFunctor(object, &shadowFlagFunctor);
    if (!shadowFlagFunctor.bShadowCasterFound)
        apObject->m_uFlags |= 0x10000000000ull;
    else
        apObject->m_uFlags &= 0xfffffeffffffffffull;
}
}   // namespace ns_BSShaderUtil_SetShadowFlags

// @f4 0x14281ab00  bsshader/BSShaderUtil.cpp:270
namespace ns_BSShaderUtil_GetMultiBoundVisibleAgainstActiveOccluders_BSMultiBound {
// The record whose field at +0x18 is passed on.
class BSMultiBoundShape;

void BSShaderUtil_GetMultiBoundVisibleAgainstActiveOccluders_BSMultiBoundShape(void* a_first, void* a_second, void* a_value);

// Forwarder: hands the first two arguments and the record's field at +0x18 to BSShaderUtil_GetMultiBoundVisibleAgainstActiveOccluders_BSMultiBoundShape.
void BSShaderUtil_GetMultiBoundVisibleAgainstActiveOccluders_BSMultiBound(void* akViewPoint, void* akCuller, BSMultiBound* apMultiBound)
{
	BSShaderUtil_GetMultiBoundVisibleAgainstActiveOccluders_BSMultiBoundShape(akViewPoint, akCuller, apMultiBound->spShape);
}
}   // namespace ns_BSShaderUtil_GetMultiBoundVisibleAgainstActiveOccluders_BSMultiBound

// @f4 0x14281ab10  bsshader/BSShaderUtil.cpp:212
namespace ns_BSShaderUtil_GetMultiBoundVisibleAgainstActiveOccluders_BSMultiBoundShape {
class NiNode;
class NiRTTI;
class NiStream;
class NiTimeController;
class NiExtraDataContainer;





class NiPlane
{
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
};

// 112 bytes, 4-byte aligned (NiCullingProcess keeps two of them at 60 and 172).
class NiFrustumPlanes
{
public:
    NiPlane m_akCullingPlanes[6]; // One plane per frustum face.
    unsigned int m_uiActivePlanes; // meaning unknown
    unsigned int m_uiBasePlaneStates; // meaning unknown
    unsigned int uiUnknown68; // meaning unknown
    unsigned int uiUnknown6C; // meaning unknown
};







class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

class NiCamera : public NiAVObject
{
};

class NiVisibleArray;


class NiCullingProcess
{
public:
    virtual ~NiCullingProcess();

    const bool m_bUseVirtualAppend;
    NiVisibleArray* m_pkVisibleSet;
    const NiCamera* m_pkCamera;
    NiFrustum m_kFrustum;
    NiFrustumPlanes m_kPlanes;
};

class BSMultiBoundShape : public NiObject
{
public:
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150(); // one of the CheckBound overloads
    virtual void UnknownVirtual158(); // one of the CheckBound overloads
    virtual bool WithinFrustum(const NiFrustumPlanes& arPlanes) const;
    virtual bool CompletelyWithinFrustum(const NiFrustumPlanes& arPlanes) const;
};

class BSOcclusionShape : public NiObject
{
public:
    virtual bool IsPlane() const; // name is a guess: true in BSOcclusionPlane, false in BSOcclusionBox

    NiPoint3 kCenter; // Name inferred from the constructor parameter.
    NiMatrix3 kRotation; // Name inferred from the constructor parameter.
    unsigned int kCullResult; // name is a guess: 0 = not tested yet, 1 = active, 2 = culled
    bool bDirtyVertices; // meaning unknown
};

class BSOcclusionPlane : public BSOcclusionShape
{
public:
    bool WithinAdjustedFrustum(const NiPoint3& arViewPoint);
    bool ViewerOnCorrectSide(const NiPoint3& arViewPoint);
    void UpdateFrustumPlanes(const NiPoint3& arViewPoint);

    NiPoint2 kHalfExtents;
    NiFrustumPlanes kCachedPlanes;
};


class BSOcclusionBox : public BSOcclusionShape
{
public:
    bool WithinFrustum(const NiCamera& arCamera, const NiFrustumPlanes& arPlanes);
    bool UpdateFrustumPlanes(const NiCamera& arCamera);

    NiPoint3A kHalfExtents;
    NiFrustumPlanes kCachedPlanes[2];
};

template <class T>
class NiTListItem
{
public:
    NiTListItem* pNext;
    NiTListItem* pPrev;
    T Element;
};

template <class T>
class NiTPointerList
{
public:
    NiTListItem<T>* pHead;
    NiTListItem<T>* pTail;
};

class BSPortalGraph : public NiRefObject
{
public:
    NiTPointerList<BSOcclusionShape*> kOccluders; // name is a guess (AddOccluder/RemoveOccluder use it)
};

class ShadowSceneNode : public NiNode
{
public:
    unsigned __int64 uiUnknown140; // meaning unknown
    unsigned __int64 uiUnknown148; // meaning unknown
    unsigned __int64 uiUnknown150; // meaning unknown
    unsigned __int64 uiUnknown158; // meaning unknown
    unsigned __int64 uiUnknown160; // meaning unknown
    unsigned __int64 uiUnknown168; // meaning unknown
    unsigned __int64 uiUnknown170; // meaning unknown
    unsigned __int64 uiUnknown178; // meaning unknown
    unsigned __int64 uiUnknown180; // meaning unknown
    unsigned __int64 uiUnknown188; // meaning unknown
    unsigned __int64 uiUnknown190; // meaning unknown
    unsigned __int64 uiUnknown198; // meaning unknown
    unsigned __int64 uiUnknown1A0; // meaning unknown
    unsigned __int64 uiUnknown1A8; // meaning unknown
    unsigned __int64 uiUnknown1B0; // meaning unknown
    unsigned __int64 uiUnknown1B8; // meaning unknown
    unsigned __int64 uiUnknown1C0; // meaning unknown
    unsigned __int64 uiUnknown1C8; // meaning unknown
    unsigned __int64 uiUnknown1D0; // meaning unknown
    unsigned __int64 uiUnknown1D8; // meaning unknown
    unsigned __int64 uiUnknown1E0; // meaning unknown
    unsigned __int64 uiUnknown1E8; // meaning unknown
    unsigned __int64 uiUnknown1F0; // meaning unknown
    unsigned __int64 uiUnknown1F8; // meaning unknown
    unsigned __int64 uiUnknown200; // meaning unknown
    unsigned __int64 uiUnknown208; // meaning unknown
    unsigned __int64 uiUnknown210; // meaning unknown
    unsigned __int64 uiUnknown218; // meaning unknown
    unsigned __int64 uiUnknown220; // meaning unknown
    unsigned __int64 uiUnknown228; // meaning unknown
    unsigned __int64 uiUnknown230; // meaning unknown
    BSPortalGraph* pPortalGraph; // name inferred from SetPortalGraph
};

extern ShadowSceneNode* BSShaderManager_St; // the main shadow scene node (guess)

class BSShaderUtil
{
public:
    static bool GetMultiBoundVisibleAgainstActiveOccluders(const NiPoint3& akViewPoint, NiCullingProcess& akCuller, BSMultiBoundShape* apMultiBoundShape);
};

// src: PC_PDB_2019 0x14281ab10
bool BSShaderUtil::GetMultiBoundVisibleAgainstActiveOccluders(const NiPoint3& akViewPoint, NiCullingProcess& akCuller, BSMultiBoundShape* apMultiBoundShape)
{
    bool bresult = true;
    NiTListItem<BSOcclusionShape*>* kiter = BSShaderManager_St->pPortalGraph->kOccluders.pHead;
    while (kiter && bresult)
    {
        BSOcclusionShape*& rpShape = kiter->Element;
        kiter = kiter->pNext;
        BSOcclusionShape* poccluder = rpShape;
        if (!poccluder)
            continue;

        if (poccluder->IsPlane())
        {
            BSOcclusionPlane* pPlane = static_cast<BSOcclusionPlane*>(poccluder);
            bool bvis = pPlane->kCullResult != 2;
            if (pPlane->kCullResult == 0)
            {
                bvis = pPlane->WithinAdjustedFrustum(akCuller.m_pkCamera->m_kWorld.m_Translate);
                bvis &= pPlane->ViewerOnCorrectSide(akViewPoint);
                pPlane->kCullResult = bvis ? 1 : 2;
            }
            if (bvis)
            {
                pPlane->UpdateFrustumPlanes(akViewPoint);
                if (apMultiBoundShape->CompletelyWithinFrustum(pPlane->kCachedPlanes))
                    bresult = false;
            }
        }
        else
        {
            BSOcclusionBox* pBox = static_cast<BSOcclusionBox*>(poccluder);
            bool bvis = pBox->kCullResult != 2;
            if (pBox->kCullResult == 0)
            {
                bvis = pBox->WithinFrustum(*akCuller.m_pkCamera, akCuller.m_kPlanes);
                if (bvis)
                    bvis = pBox->UpdateFrustumPlanes(*akCuller.m_pkCamera);
                pBox->kCullResult = bvis ? 1 : 2;
            }
            if (bvis && apMultiBoundShape->CompletelyWithinFrustum(pBox->kCachedPlanes[0])
                && apMultiBoundShape->CompletelyWithinFrustum(pBox->kCachedPlanes[1]))
                bresult = false;
        }
    }
    return bresult;
}
}   // namespace ns_BSShaderUtil_GetMultiBoundVisibleAgainstActiveOccluders_BSMultiBoundShape

// @f4 0x14281acb0  bsshader/BSShaderUtil.cpp:276
namespace ns_BSShaderUtil_GetMultiBoundDebugColor {

struct NiFrustumPlanes {
    char data[112];
};

class NiAVObject {
public:
    char pad00[0xa0];
    NiPoint3 m_kWorldTranslate;
};

class NiCamera : public NiAVObject {};

class NiVisibleArray;
class NiCullingProcess {
public:
    virtual ~NiCullingProcess();

    const bool m_bUseVirtualAppend;
    NiVisibleArray* m_pkVisibleSet;
    const NiCamera* m_pkCamera;
    char m_kFrustum[28];
    NiFrustumPlanes m_kPlanes;
};

class BSMultiBoundShape {
public:
    enum BSMBCullResult { BS_CULL_UNTESTED, BS_CULL_VISIBLE, BS_CULL_CULLED, BS_CULL_OCCLUDED };

    virtual void Vfn00();  virtual void Vfn01();  virtual void Vfn02();  virtual void Vfn03();
    virtual void Vfn04();  virtual void Vfn05();  virtual void Vfn06();  virtual void Vfn07();
    virtual void Vfn08();  virtual void Vfn09();  virtual void Vfn10();  virtual void Vfn11();
    virtual void Vfn12();  virtual void Vfn13();  virtual void Vfn14();  virtual void Vfn15();
    virtual void Vfn16();  virtual void Vfn17();  virtual void Vfn18();  virtual void Vfn19();
    virtual void Vfn20();  virtual void Vfn21();  virtual void Vfn22();  virtual void Vfn23();
    virtual void Vfn24();  virtual void Vfn25();  virtual void Vfn26();  virtual void Vfn27();
    virtual void Vfn28();  virtual void Vfn29();  virtual void Vfn30();  virtual void Vfn31();
    virtual void Vfn32();  virtual void Vfn33();  virtual void Vfn34();  virtual void Vfn35();
    virtual void Vfn36();  virtual void Vfn37();  virtual void Vfn38();  virtual void Vfn39();
    virtual void Vfn40();  virtual void Vfn41();  virtual void Vfn42();  virtual void Vfn43();
    virtual bool WithinFrustum(const NiFrustumPlanes& arPlanes);

    unsigned int m_uiRefCount;
    unsigned int m_uiPad0C;
    BSMBCullResult kCullResult;
};

class BSMultiBound {
public:
    virtual ~BSMultiBound();

    unsigned int m_uiRefCount;
    unsigned int m_uiPad0C;
    unsigned int uiBoundFrameCount;
    BSMultiBoundShape* spShape;
};

extern "C" NiColorA BSMultiBoundShape_DebugVisColors[4];   // debug colors, by cull result

class BSShaderUtil {
public:
    static bool GetMultiBoundVisibleAgainstActiveOccluders(const NiPoint3& arCameraPos, NiCullingProcess& akCuller,
                                                           BSMultiBoundShape* apShape);
    static NiColorA GetMultiBoundDebugColor(NiCullingProcess& akCuller, BSMultiBound* apMultiBound);
};

// src: PC_PDB_2019 0x14281acb0
NiColorA BSShaderUtil::GetMultiBoundDebugColor(NiCullingProcess& akCuller, BSMultiBound* apMultiBound)
{
    bool bfrust = apMultiBound->spShape->WithinFrustum(akCuller.m_kPlanes);
    BSMultiBoundShape* pShape = apMultiBound->spShape;
    if (pShape->kCullResult == BSMultiBoundShape::BS_CULL_UNTESTED) {
        bool boccvis = GetMultiBoundVisibleAgainstActiveOccluders(akCuller.m_pkCamera->m_kWorldTranslate, akCuller, pShape);
        if (bfrust) {
            if (boccvis) {
                apMultiBound->spShape->kCullResult = BSMultiBoundShape::BS_CULL_VISIBLE;
                return BSMultiBoundShape_DebugVisColors[BSMultiBoundShape::BS_CULL_VISIBLE];
            }
            apMultiBound->spShape->kCullResult = BSMultiBoundShape::BS_CULL_OCCLUDED;
            return BSMultiBoundShape_DebugVisColors[BSMultiBoundShape::BS_CULL_OCCLUDED];
        }
        apMultiBound->spShape->kCullResult = BSMultiBoundShape::BS_CULL_CULLED;
        return BSMultiBoundShape_DebugVisColors[BSMultiBoundShape::BS_CULL_CULLED];
    }
    return BSMultiBoundShape_DebugVisColors[pShape->kCullResult];
}
}   // namespace ns_BSShaderUtil_GetMultiBoundDebugColor

// @f4 0x14281b0f0  bsshader/BSShaderUtil.cpp:1527
namespace ns_BSShaderUtil_AccumulateSceneArray {
struct SceneObject {
  char objectState[0x108];
  unsigned flags;
  bool hidden() const { return (flags & 1) != 0; }
};
struct SceneBatch {
  SceneObject **items;
  unsigned capacity, allocation;
  unsigned size;
};
struct SceneGroup;
struct BSCullingProcess;
struct CullMethods {
  void *inherited[25];
  void (*add)(BSCullingProcess *, SceneObject *);
  void (*begin)(BSCullingProcess *, SceneGroup *, SceneObject *, unsigned);
};
struct BSCullingProcess {
  CullMethods *methods;
  char processState[0x190];
  bool bRecurseToGeometry;
  void BSCullingProcess_ProcessNonRecurse_NiCamera(SceneGroup *, SceneObject *);
  void BSCullingProcess_ProcessNonRecurse(SceneObject *);
};
void BSShaderUtil_AccumulateSceneArray(SceneGroup *apCamera, SceneBatch *arSceneA,
                   BSCullingProcess& aCuller, bool abCheckAppCull) {
  if (!apCamera)
    return;
  unsigned count = arSceneA->size;
  if (count) {
    if (aCuller.bRecurseToGeometry) {
      if (abCheckAppCull) {
        if (!arSceneA->items[0]->hidden())
          aCuller.methods->begin(&aCuller, apCamera, arSceneA->items[0], 0);
        unsigned last = count - 1;
        for (unsigned i = 1; i < last; ++i) {
          SceneObject *object = arSceneA->items[i];
          if (!object->hidden())
            aCuller.methods->add(&aCuller, object);
        }
        if (count > 1) {
          if (!arSceneA->items[last]->hidden())
            aCuller.methods->add(&aCuller, arSceneA->items[last]);
        }
      } else {
        aCuller.methods->begin(&aCuller, apCamera, arSceneA->items[0], 0);
        unsigned last = count - 1;
        for (unsigned i = 1; i < last; ++i) {
          SceneObject *object = arSceneA->items[i];
          aCuller.methods->add(&aCuller, object);
        }
        if (count > 1) {
          aCuller.methods->add(&aCuller, arSceneA->items[last]);
        }
      }
    } else {
      if (abCheckAppCull) {
        if (!arSceneA->items[0]->hidden())
          aCuller.BSCullingProcess_ProcessNonRecurse_NiCamera(apCamera, arSceneA->items[0]);
        unsigned last = count - 1;
        for (unsigned i = 1; i < last; ++i) {
          SceneObject *object = arSceneA->items[i];
          if (!object->hidden())
            aCuller.BSCullingProcess_ProcessNonRecurse(object);
        }
        if (count > 1) {
          if (!arSceneA->items[last]->hidden())
            aCuller.BSCullingProcess_ProcessNonRecurse(arSceneA->items[last]);
        }
      } else {
        aCuller.BSCullingProcess_ProcessNonRecurse_NiCamera(apCamera, arSceneA->items[0]);
        unsigned last = count - 1;
        for (unsigned i = 1; i < last; ++i) {
          SceneObject *object = arSceneA->items[i];
          aCuller.BSCullingProcess_ProcessNonRecurse(object);
        }
        if (count > 1) {
          aCuller.BSCullingProcess_ProcessNonRecurse(arSceneA->items[last]);
        }
      }
    }
  }
}
}   // namespace ns_BSShaderUtil_AccumulateSceneArray

// @f4 0x14281b340  bsshader/BSShaderUtil.cpp:2210
namespace ns_BSShaderUtil_RenderScene {
class NiCamera;
extern uint8_t BSGraphics_gState;
extern void* BSShaderManager_spCamera;

void BSGraphics_State_SetCameraData(void* locator, void* config, void* passThrough, float minValue, float maxValue);
void BSShaderManager_SetCurrentAccumulator(void* target);

class BSShaderAccumulator {
public:
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void* StartAccumulating(void* config);
    virtual void FinishAccumulating();
    virtual void RegisterObjectArray();
    virtual void StartGroupingAlphas();
    virtual void StopGroupingAlphas();
    virtual void RegisterObject();
    virtual void FinishAccumulatingPreResolveDepth();
    virtual void* FinishAccumulatingPostResolveDepth();
};

void* BSShaderUtil_RenderScene(NiCamera* apCamera, BSShaderAccumulator* apAccumulator, void* abAddTemporalAAJitter)
{
    if (apCamera != 0)
    {
        BSGraphics_State_SetCameraData(&BSGraphics_gState, apCamera, abAddTemporalAAJitter, 0.0f, 1.0f);
        BSShaderManager_spCamera = apCamera;
        BSShaderManager_SetCurrentAccumulator(apAccumulator);
        apAccumulator->StartAccumulating(apCamera);
        apAccumulator->FinishAccumulatingPreResolveDepth();
    }
    return apAccumulator->FinishAccumulatingPostResolveDepth();
}
}   // namespace ns_BSShaderUtil_RenderScene

// @f4 0x14281cb70  bsshader/BSShaderUtil.cpp:2216
namespace ns_BSShaderUtil_RenderScenePreResolveDepth {
struct PreviewObject;
struct PreviewManager;
struct BSShaderAccumulator;

struct PreviewDispatch {
    void (*otherMethods[40])();
    void (*setObject)(BSShaderAccumulator*, PreviewObject*);
    void (*windowMethods[5])();
    void (*refresh)(BSShaderAccumulator*);
};

struct BSShaderAccumulator {
    const PreviewDispatch* dispatch;
};

extern PreviewManager BSGraphics_gState;
extern PreviewObject* BSShaderManager_spCamera;

void BSGraphics_State_SetCameraData(PreviewManager*, PreviewObject*, bool, float, float);
void BSShaderManager_SetCurrentAccumulator(BSShaderAccumulator*);

void BSShaderUtil_RenderScenePreResolveDepth(PreviewObject* apCamera, BSShaderAccumulator* apAccumulator, bool abAddTemporalAAJitter)
{
    if (apCamera) {
        BSGraphics_State_SetCameraData(&BSGraphics_gState, apCamera, abAddTemporalAAJitter, 0.0f, 1.0f);
        BSShaderManager_spCamera = apCamera;
        BSShaderManager_SetCurrentAccumulator(apAccumulator);
        apAccumulator->dispatch->setObject(apAccumulator, apCamera);
        apAccumulator->dispatch->refresh(apAccumulator);
    }
}
}   // namespace ns_BSShaderUtil_RenderScenePreResolveDepth

// @f4 0x14281cc10  bsshader/BSShaderUtil.cpp:2347
namespace ns_BSShaderUtil_EnableBloodDecalGeometry {
struct Message {
    uint32_t id;
    bool flag;
};
void* BSVisit_TraverseScenegraphAVObjects_DoEnableWeaponBlood(void* object, Message* message);

// Sends message 26 with the flag.
void* BSShaderUtil_EnableBloodDecalGeometry(NiAVObject* apRoot, bool abEnable)
{
    Message enableFunctor;
    enableFunctor.id = 26;
    enableFunctor.flag = abEnable;
    return BSVisit_TraverseScenegraphAVObjects_DoEnableWeaponBlood(apRoot, &enableFunctor);
}
}   // namespace ns_BSShaderUtil_EnableBloodDecalGeometry

// @f4 0x14281cc40  bsshader/BSShaderUtil.cpp:2389
void BSVisit_TraverseScenegraphAVObjects_FindBloodDecalGeometryVisitor(void* object, void** value);

// Asks BSVisit_TraverseScenegraphAVObjects_FindBloodDecalGeometryVisitor for a pointer, starting from null.
void* BSShaderUtil_FindBloodDecalGeometry(void* apRoot)
{
    void* visitor = 0;
    BSVisit_TraverseScenegraphAVObjects_FindBloodDecalGeometryVisitor(apRoot, &visitor);
    return visitor;
}

// @f4 0x14281cc70  bsshader/BSShaderUtil.cpp:2458
namespace ns_BSShaderUtil_SetWeaponBloodAmount {
class NiAVObject;
extern "C" void* GeomTestFuncs_IsDecal;
extern "C" void BSVisit_TraverseScenegraphAVObjects_DoSetAlphaTestRef(void* self, void* param);

struct DoSetAlphaTestRef {
    void* fpGeometryTest;
    uint32_t uiRef;
    uint8_t BlendedGeomOnly;
};

extern "C" void BSShaderUtil_SetWeaponBloodAmount(NiAVObject* apRoot, float afAmount)
{
    DoSetAlphaTestRef setAlphaTestRefFunctor;
    setAlphaTestRefFunctor.fpGeometryTest = &GeomTestFuncs_IsDecal;
    setAlphaTestRefFunctor.uiRef = static_cast<uint32_t>(static_cast<int64_t>((1.0f - afAmount) * 255.0f));
    setAlphaTestRefFunctor.BlendedGeomOnly = 1;
    BSVisit_TraverseScenegraphAVObjects_DoSetAlphaTestRef(apRoot, &setAlphaTestRefFunctor);
}
}   // namespace ns_BSShaderUtil_SetWeaponBloodAmount

// @f4 0x14281ccc0  bsshader/BSShaderUtil.cpp:2471
namespace ns_BSShaderUtil_SetEditorAlphaTestRef {
uint64_t BSVisit_TraverseScenegraphAVObjects_DoSetAlphaTestRef(uint64_t, uint64_t);

extern unsigned char GeomTestFuncs_IsEditorModifiable[];

uint64_t BSShaderUtil_SetEditorAlphaTestRef(uint64_t apRoot, uint64_t ausTestRef)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint32_t value2;
        uint8_t value3;
    };
    LocalHelperState1 setAlphaTestRefFunctor;
    setAlphaTestRefFunctor.value3 = 0;
    setAlphaTestRefFunctor.value1 = reinterpret_cast<uintptr_t>(GeomTestFuncs_IsEditorModifiable);
    setAlphaTestRefFunctor.value2 = static_cast<uint32_t>(static_cast<uint16_t>(ausTestRef));
    const uint64_t callResult1 = BSVisit_TraverseScenegraphAVObjects_DoSetAlphaTestRef(apRoot, reinterpret_cast<uintptr_t>(&setAlphaTestRefFunctor));
    return callResult1;
}
}   // namespace ns_BSShaderUtil_SetEditorAlphaTestRef

// @f4 0x14281cd00  bsshader/BSShaderUtil.cpp:2508
struct BSShaderUtil_GetEditorAlphaTestRef_Object;
void BSVisit_TraverseScenegraphGeometries_DoGetEditorAlphaTestRef(BSShaderUtil_GetEditorAlphaTestRef_Object* object, int16_t* value);

// Reasoned: reads a 16-bit value (0xffff when not provided).
struct BSShaderUtil_GetEditorAlphaTestRef_Object
{
    uint16_t BSShaderUtil_GetEditorAlphaTestRef();
};

uint16_t BSShaderUtil_GetEditorAlphaTestRef_Object::BSShaderUtil_GetEditorAlphaTestRef()
{
    int16_t getTestRef = -1;
    BSVisit_TraverseScenegraphGeometries_DoGetEditorAlphaTestRef(this, &getTestRef);
    return getTestRef;
}

// @f4 0x14281cd30  bsshader/BSShaderUtil.cpp:2519
namespace ns_BSShaderUtil_SetTexturesCanDegrade {
class NiAVObject;
class BSFadeNode;

// Vtable of the local visitor class SetTexturesCanDegrade builds (derived from BSShaderProperty::ForEachVisitor).
extern const void* BSShaderUtil_SetTexturesCanDegrade_functor_vftable[];

class BSShaderProperty {
public:
    class ForEachVisitor;
};

// Image of the stack visitor: vtable plus the flag it applies to every texture.
struct CanDegradeVisitor {
    const void* const* vtable;
    bool canDegrade;
};

struct ShaderPropertyStandIn {
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Type();
    virtual void Update();
    virtual void SetupGeometry();
    virtual void GetRenderPasses();
    virtual void GetRenderPasses_ShadowMapOrMask();
    virtual void GetRenderPasses_LocalMap();
    virtual void CreateVatsMaskRenderPass();
    virtual void GetNumberofPasses();
    virtual void GetRenderDepthPass();
    virtual void CanMerge();
    virtual void SetMaterialAlpha();
    virtual void QMaterialAlpha();
    virtual void GetRootName();
    virtual void ForEachTexture(CanDegradeVisitor& visitor);
};

class BSGeometry {
public:
    uint8_t unk000[0x138];
    ShaderPropertyStandIn* shaderProperty; // +0x138
};

struct GeometryEntry {
    void* unk00;
    void* unk08;
    BSGeometry* geometry; // +0x10
    void* unk18;
};

struct GeometryArray {
    GeometryEntry* data; // +0x00
    uint32_t capacity;   // +0x08
    uint32_t pad0C;
    uint32_t size;       // +0x10

    GeometryEntry* begin()
    {
        GeometryEntry* first = 0;
        if (size) first = data;
        return first;
    }
    GeometryEntry* end()
    {
        GeometryEntry* last = 0;
        if (size) last = data + size;
        return last;
    }
};

class BSFadeNode {
public:
    uint8_t unk000[0x168];
    GeometryArray geometries; // +0x168
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual void* IsNode() const;
    virtual void* IsNode();
    virtual void* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
};

// Closure handed to the scene-graph walk: captures the visitor by reference.
struct CanDegradeClosure {
    CanDegradeVisitor* f;
};

int BSVisit_TraverseScenegraphGeometries_lambda_d171ebc8(NiAVObject* root, CanDegradeClosure& closure);

class BSShaderUtil {
public:
    static void SetTexturesCanDegrade(NiAVObject* apRoot, bool aCanDegrade);
};

// Marks every texture under apRoot as allowed (or not) to drop mip levels.
void BSShaderUtil::SetTexturesCanDegrade(NiAVObject* apRoot, bool aCanDegrade)
// src: PC_PDB_2019 0x14281cd30
{
    CanDegradeVisitor f;
    f.canDegrade = aCanDegrade;
    f.vtable = BSShaderUtil_SetTexturesCanDegrade_functor_vftable;
    BSFadeNode* fadeNode = apRoot->IsFadeNode();
    if (fadeNode) {
        for (GeometryEntry& entry : fadeNode->geometries) {
            ShaderPropertyStandIn* property = entry.geometry->shaderProperty;
            if (property) property->ForEachTexture(f);
        }
    } else {
        CanDegradeClosure closure = { &f };
        BSVisit_TraverseScenegraphGeometries_lambda_d171ebc8(apRoot, closure);
    }
}
}   // namespace ns_BSShaderUtil_SetTexturesCanDegrade

// @f4 0x14281cde0  bsshader/BSShaderUtil.cpp:2564
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace ns_BSShaderUtil_GenerateModelSpaceFromWorldSpaceVector {
#define NIPOINT3A_SPECIAL_MEMBERS

extern const __m128 DirectX_g_XMInfinity;   // DirectX::g_XMInfinity (0x7f800000 x 4)

// Inlined body of NiMatrix3::MultiplyTranspose(const NiPoint3A&, NiPoint3A&) (kept copy 0x14055a5e0).
// Q14: explicit XMMATRIX transpose and named lane splats in (y*r1 + x*r0) + z*r2 order match the game's SSE schedule.
static inline void MultiplyTransposePoint3A(const NiMatrix3& aMatrix, const NiPoint3A& arSrc, NiPoint3A& arDest)
{
    DirectX::XMVECTOR v = arSrc;
    DirectX::XMMATRIX m(
        *reinterpret_cast<const DirectX::XMVECTOR*>(&aMatrix.m_pEntry[0]),
        *reinterpret_cast<const DirectX::XMVECTOR*>(&aMatrix.m_pEntry[1]),
        *reinterpret_cast<const DirectX::XMVECTOR*>(&aMatrix.m_pEntry[2]),
        DirectX::g_XMIdentityR3.v);
    m = DirectX::XMMatrixTranspose(m);
    DirectX::XMVECTOR x = _mm_shuffle_ps(v, v, 0x00);
    DirectX::XMVECTOR y = _mm_shuffle_ps(v, v, 0x55);
    DirectX::XMVECTOR z = _mm_shuffle_ps(v, v, 0xAA);
    arDest = _mm_add_ps(_mm_add_ps(_mm_mul_ps(y, m.r[1]), _mm_mul_ps(x, m.r[0])), _mm_mul_ps(z, m.r[2]));
}

// Inlined body of NiPoint3A::Unitize() (kept copy 0x140026a20).
// Q14: reloads via _mm_load_ps and computes the infinity mask before the zero mask to match the game's register assignment and memory comparison.
static inline void UnitizePoint3A(NiPoint3A& arVec)
{
    DirectX::XMVECTOR vec = _mm_load_ps(&arVec.x);
    DirectX::XMVECTOR vLengthSq = DirectX::XMVector3LengthSq(vec);
    DirectX::XMVECTOR vLen = _mm_sqrt_ps(vLengthSq);
    DirectX::XMVECTOR vZero = _mm_setzero_ps();
    DirectX::XMVECTOR vInfMask = _mm_cmpneq_ps(vLen, DirectX_g_XMInfinity);
    DirectX::XMVECTOR vZeroMask = _mm_cmpneq_ps(vLen, vZero);
    DirectX::XMVECTOR vResult = _mm_div_ps(vec, vLen);
    vResult = _mm_and_ps(vResult, vZeroMask);
    vResult = _mm_and_ps(vResult, vInfMask);
    arVec = vResult;
}

class BSShaderUtil
{
public:
    static void GenerateModelSpaceFromWorldSpaceVector(const NiPoint3A& avWorldVec, const NiMatrix3& aObjectWorldRot, NiPoint3A& arvOutModelVec);
};

// src: PC_PDB_2019 0x14281cde0
// Transforms avWorldVec into model space via aObjectWorldRot^T and normalizes it, zeroing zero- or infinite-length results.
void BSShaderUtil::GenerateModelSpaceFromWorldSpaceVector(const NiPoint3A& avWorldVec, const NiMatrix3& aObjectWorldRot, NiPoint3A& arvOutModelVec)
{
    MultiplyTransposePoint3A(aObjectWorldRot, avWorldVec, arvOutModelVec);
    UnitizePoint3A(arvOutModelVec);
}
}   // namespace ns_BSShaderUtil_GenerateModelSpaceFromWorldSpaceVector
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")

// @f4 0x14281d200  bsshader/BSShaderUtil.cpp:2683
namespace ns_BSShaderUtil_GenerateWorldSpaceProjectionFromWorldSpaceVector_DirectX {
// A 4x4 matrix produced by the transform builder.  src: reasoned name
__declspec(align(16)) struct Transform {
    float m[16];   // +0x00
};

extern "C" Transform* BSShaderUtil_GenerateWorldSpaceProjectionFromWorldSpaceVector(Transform* scratch, const float* from, const float* to);

// Builds the transform between two points and copies it out.  src: reasoned name
void BSShaderUtil_GenerateWorldSpaceProjectionFromWorldSpaceVector_DirectX(const float* avWorldVec, const float* aObjectWorldTrans, Transform* arOutProjection)
{
    Transform scratch;
    Transform* result = BSShaderUtil_GenerateWorldSpaceProjectionFromWorldSpaceVector(&scratch, avWorldVec, aObjectWorldTrans);
    *arOutProjection = *result;
}
}   // namespace ns_BSShaderUtil_GenerateWorldSpaceProjectionFromWorldSpaceVector_DirectX

// @f4 0x14281d250  bsshader/BSShaderUtil.cpp:2697
namespace ns_BSShaderUtil_IsCulled {
union Flags
{
    struct
    {
        uint32_t flag0 : 1;
        uint32_t unk01 : 13;
        uint32_t flag14 : 1;
        uint32_t unk0f : 17;
    } bits;
    uint64_t value;
};

struct NiAVObject
{
    virtual void* unk00();
    virtual void* DeleteThis();
    virtual void* GetRTTI();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();

    uint64_t data08;
    uint64_t m_kName;
    uint64_t m_spControllers;
    uint64_t pExtra;
    NiAVObject* m_pkParent;
    uint64_t data30;
    uint64_t data38;
    uint64_t data40;
    uint64_t data48;
    uint64_t data50;
    uint64_t data58;
    uint64_t data60;
    uint64_t data68;
    uint64_t data70;
    uint64_t data78;
    uint64_t data80;
    uint64_t data88;
    uint64_t data90;
    uint64_t data98;
    uint64_t dataa0;
    uint64_t dataa8;
    uint64_t datab0;
    uint64_t datab8;
    uint64_t datac0;
    uint64_t datac8;
    uint64_t datad0;
    uint64_t datad8;
    uint64_t datae0;
    uint64_t datae8;
    uint64_t dataf0;
    uint64_t dataf8;
    uint64_t m_spCollisionObject;
    Flags m_uFlags;
};

extern uint8_t NiSwitchNode_ms_RTTI;
NiAVObject* NiSwitchNode_GetActiveChild(NiAVObject* node);

bool BSShaderUtil_IsCulled(NiAVObject* apObject)
{
    bool bculled = apObject->m_uFlags.bits.flag0;
    NiAVObject* pparent = apObject->m_pkParent;

    if (pparent != 0) {
        if (((uint8_t)(apObject->m_uFlags.value >> 14) & 1) != 0 && apObject->IsFadeNode() != 0)
            return bculled;
        if (bculled)
            return bculled;
        if (pparent->GetRTTI() == &NiSwitchNode_ms_RTTI) {
            if (NiSwitchNode_GetActiveChild(pparent) != apObject)
                return true;
        }
        bool (*const recurse)(NiAVObject*) = BSShaderUtil_IsCulled;
        return recurse(pparent);
    }
    return bculled;
}
}   // namespace ns_BSShaderUtil_IsCulled

// @f4 0x14281e610  bsshader/BSShaderUtil.cpp:543
namespace ns_BSShaderUtil_GenerateHemisphere {
extern float cosf_2(float angle); // cosine
extern float sinf_2(float angle); // sine

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};

struct NiColorA {
    float r, g, b, a;
    NiColorA() : r(0), g(0), b(0), a(0) {}
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool);
inline MemoryManager* meshHeap() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}

struct BSTriShape;
struct NiProperty;
struct NiPropertyMethods {
    void* destructor;
    void (*deleteThis)(NiProperty*);
    void* inherited[40];
    void (*attach)(NiProperty*, BSTriShape*);
};
struct NiObjectNET {
    const NiPropertyMethods* methods;
    long refCount;
    const char* name;
    struct NiTimeController* controllers;
    struct NiExtraDataContainer* extra;
};
struct NiProperty : NiObjectNET {};
struct BSEffectShaderProperty : NiProperty {};
template<class T, class Owner> struct NiTFlags {
    T flags;
    explicit NiTFlags(T value) : flags(value) {}
    NiTFlags& operator=(const NiTFlags& rhs) {
        flags = rhs.flags;
        return *this;
    }
};
struct NiAlphaProperty : NiProperty {
    NiTFlags<unsigned short, NiProperty> flags;
    signed char threshold;
};
extern const NiPropertyMethods NiAlphaProperty_vftable;
extern void NiObjectNET_ctor(NiProperty*);
extern BSEffectShaderProperty* BSEffectShaderProperty_ctor(void*);
extern void BSShaderProperty_SetFlag(BSEffectShaderProperty*, unsigned, bool);

struct BSTriShapeMethods {
    void* inherited[42];
    void (*attach)(BSTriShape*, NiProperty*);
};
struct BSTriShape {
    const BSTriShapeMethods* methods;
    char geometryData[0x128];
    NiProperty* spProperties[2];
};
extern BSTriShape* BSGraphics_Utility_CreateTriShape(unsigned, const unsigned short*, unsigned, const NiPoint3*,
                               void*, void*, void*, void*, void*, const NiColorA*,
                               void*, void*, void*, void*, void*, bool);

BSTriShape* BSShaderUtil_GenerateHemisphere(float afRadius, const NiColorA& akSphereColor) {
    const int slices = 18;
    const int vertexCapacity = 1080;
    const int faceCount = 324;
    const int vertexCount = 3 * faceCount;
    const float latitudeStep = 0.174532935f;
    const float longitudeStep = 0.34906587f;
    unsigned short* ptrilist = static_cast<unsigned short*>(MemoryManager_Allocate(meshHeap(), 1782 * sizeof(unsigned short), 0, false));
    NiPoint3* vertices = new (MemoryManager_Allocate(meshHeap(), vertexCapacity * sizeof(NiPoint3), 0, false)) NiPoint3[vertexCapacity];
    NiColorA* colors = new (MemoryManager_Allocate(meshHeap(), vertexCapacity * sizeof(NiColorA), 0, false)) NiColorA[vertexCapacity];

    float ringX = cosf_2(latitudeStep);
    float ringRadius = sinf_2(latitudeStep);
    afRadius *= 1.0f / cosf_2(latitudeStep);
    int triangle = 0;
    // Fan from the pole to the first ring.
    for (int j = slices; j > 0; --j, ++triangle) {
        NiPoint3* v = vertices + triangle * 3;
        v[0] = NiPoint3(afRadius, 0, 0);
        float y2 = cosf_2(j * longitudeStep) * ringRadius * afRadius;
        float z2 = sinf_2(j * longitudeStep) * ringRadius * afRadius;
        v[2] = NiPoint3(ringX * afRadius, y2, z2);
        float y1 = cosf_2((j - 1) * longitudeStep) * ringRadius * afRadius;
        float z1 = sinf_2((j - 1) * longitudeStep) * ringRadius * afRadius;
        v[1] = NiPoint3(ringX * afRadius, y1, z1);
        NiColorA* c = colors + triangle * 3;
        c[2] = akSphereColor;
        c[1] = akSphereColor;
        c[0] = akSphereColor;
    }

    // Two triangles connect each pair of adjacent meridians.
    for (int ring = 1; ring < 9; ++ring) {
        float oldX = ringX;
        ringX = cosf_2((ring + 1) * latitudeStep);
        float oldRadius = ringRadius;
        ringRadius = sinf_2((ring + 1) * latitudeStep);
        float previousHeight = oldX * afRadius;
        for (int j = 0; j < slices; ++j) {
            NiPoint3* v = vertices + triangle * 3;
            float angle = j * longitudeStep;
            float angleCos = cosf_2(angle);
            NiPoint3 lowerLeft;
            lowerLeft.x = ringX * afRadius;
            lowerLeft.y = angleCos * ringRadius * afRadius;
            float angleSin = sinf_2(angle);
            lowerLeft.z = angleSin * ringRadius * afRadius;
            v[0] = lowerLeft;
            NiPoint3 upperLeft;
            upperLeft.x = previousHeight;
            upperLeft.y = angleCos * oldRadius * afRadius;
            upperLeft.z = angleSin * oldRadius * afRadius;
            v[2] = upperLeft;
            float nextAngle = (j + 1) * longitudeStep;
            float nextAngleCos = cosf_2(nextAngle);
            NiPoint3 lowerRight;
            lowerRight.x = ringX * afRadius;
            lowerRight.y = nextAngleCos * ringRadius * afRadius;
            float nextAngleSin = sinf_2(nextAngle);
            lowerRight.z = nextAngleSin * ringRadius * afRadius;
            v[1] = lowerRight;
            NiColorA* c = colors + triangle * 3;
            c[2] = akSphereColor;
            c[1] = akSphereColor;
            c[0] = akSphereColor;
            NiPoint3 upperRight;
            upperRight.x = previousHeight;
            upperRight.y = nextAngleCos * oldRadius * afRadius;
            upperRight.z = nextAngleSin * oldRadius * afRadius;
            ++triangle;
            v = vertices + triangle * 3;
            c = colors + triangle * 3;
            v[0] = upperRight;
            v[2] = lowerRight;
            v[1] = upperLeft;
            c[2] = akSphereColor;
            c[1] = akSphereColor;
            c[0] = akSphereColor;
            ++triangle;
        }
    }

    // Close the equator with a fan about the origin.
    for (int j = 0; j < slices; ++j, ++triangle) {
        NiPoint3* v = vertices + triangle * 3;
        v[0] = NiPoint3(0, 0, 0);
        float y2 = cosf_2((j - 1) * longitudeStep) * ringRadius * afRadius;
        float z2 = sinf_2((j - 1) * longitudeStep) * ringRadius * afRadius;
        v[2] = NiPoint3(ringX * afRadius, y2, z2);
        float y1 = cosf_2(j * longitudeStep) * ringRadius * afRadius;
        float z1 = sinf_2(j * longitudeStep) * ringRadius * afRadius;
        v[1] = NiPoint3(ringX * afRadius, y1, z1);
        NiColorA* c = colors + triangle * 3;
        c[2] = akSphereColor;
        c[1] = akSphereColor;
        c[0] = akSphereColor;
    }
    for (int i = 0; i < vertexCount; ++i) ptrilist[i] = static_cast<unsigned short>(i);
    BSTriShape* ptrishape = BSGraphics_Utility_CreateTriShape(faceCount, ptrilist, vertexCount, vertices, 0, 0, 0, 0, 0, colors, 0, 0, 0, 0, 0, false);
    MemoryManager_Deallocate(meshHeap(), vertices, false);
    MemoryManager_Deallocate(meshHeap(), colors, false);
    MemoryManager_Deallocate(meshHeap(), ptrilist, false);
    NiAlphaProperty* alpha = static_cast<NiAlphaProperty*>(MemoryManager_Allocate(meshHeap(), sizeof(NiAlphaProperty), 0, false));
    if (alpha) {
        NiObjectNET_ctor(alpha);
        alpha->methods = &NiAlphaProperty_vftable;
        alpha->flags = NiTFlags<unsigned short, NiProperty>(0xec);
        alpha->threshold = 0;
    } else {
        alpha = 0;
    }
    alpha->flags.flags |= 1;
    alpha->flags.flags = (alpha->flags.flags & ~0x1e) | 12;
    alpha->flags.flags = (alpha->flags.flags & ~0x1e0) | 0xe0;
    ptrishape->methods->attach(ptrishape, alpha);
    void* storage = MemoryManager_Allocate(meshHeap(), 0x88, 0, false);
    BSEffectShaderProperty* property = storage ? BSEffectShaderProperty_ctor(storage) : 0;
    BSShaderProperty_SetFlag(property, 3, true);
    BSShaderProperty_SetFlag(property, 31, true);
    BSShaderProperty_SetFlag(property, 32, false);
    if (property) property->methods->attach(property, ptrishape);
    NiProperty* old = ptrishape->spProperties[1];
    if (old != property) {
        if (property) _InterlockedIncrement(&property->refCount);
        ptrishape->spProperties[1] = property;
        if (old && _InterlockedDecrement(&old->refCount) == 0) old->methods->deleteThis(old);
    }
    return ptrishape;
}
}   // namespace ns_BSShaderUtil_GenerateHemisphere

// @f4 0x14281f670  bsshader/BSShaderUtil.cpp:735
namespace ns_BSShaderUtil_GenerateBox {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};


extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool);
inline MemoryManager* meshHeap() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}

struct BSTriShape;
struct NiProperty;
struct NiPropertyMethods {
    void* destructor;
    void (*deleteThis)(NiProperty*);
    void* inherited[40];
    void (*attach)(NiProperty*, BSTriShape*);
};
struct NiObjectNET {
    const NiPropertyMethods* methods;
    long refCount;
    const char* name;
    struct NiTimeController* controllers;
    struct NiExtraDataContainer* extra;
};
struct NiProperty : NiObjectNET {};
struct BSEffectShaderProperty : NiProperty {};
template<class T, class Owner> struct NiTFlags {
    T flags;
    explicit NiTFlags(T value) : flags(value) {}
    NiTFlags& operator=(const NiTFlags& rhs) {
        flags = rhs.flags;
        return *this;
    }
};
struct NiAlphaProperty : NiProperty {
    NiTFlags<unsigned short, NiProperty> flags;
    signed char threshold;
};
extern const NiPropertyMethods NiAlphaProperty_vftable;
extern void NiObjectNET_ctor(NiProperty*);
extern BSEffectShaderProperty* BSEffectShaderProperty_ctor(void*);
extern void BSShaderProperty_SetFlag(BSEffectShaderProperty*, unsigned, bool);

struct BSTriShapeMethods {
    void* inherited[42];
    void (*attach)(BSTriShape*, NiProperty*);
};
struct BSTriShape {
    const BSTriShapeMethods* methods;
    char geometryData[0x128];
    NiProperty* spProperties[2];
};
extern BSTriShape* BSGraphics_Utility_CreateTriShape(unsigned, const unsigned short*, unsigned, const NiPoint3*,
                               void*, void*, void*, void*, void*, const NiColorA*,
                               void*, void*, void*, void*, void*, bool);

BSTriShape* BSShaderUtil_GenerateBox(float afLength, float afWidth, float afHeight, const NiColorA& akBoxColor, bool abWireframe) {
    afLength *= 0.5f;
    afWidth *= 0.5f;
    afHeight *= 0.5f;
    NiPoint3 pverts[] = {
        NiPoint3(-afLength, afWidth, afHeight),
        NiPoint3(afLength, afWidth, afHeight),
        NiPoint3(afLength, -afWidth, afHeight),
        NiPoint3(-afLength, -afWidth, afHeight),
        NiPoint3(-afLength, afWidth, -afHeight),
        NiPoint3(afLength, afWidth, -afHeight),
        NiPoint3(afLength, -afWidth, -afHeight),
        NiPoint3(-afLength, -afWidth, -afHeight)
    };
    unsigned short ptrilist[] = {
        0, 2, 1, 0, 3, 2,
        0, 7, 3, 0, 4, 7,
        1, 4, 0, 1, 5, 4,
        2, 5, 1, 2, 6, 5,
        3, 6, 2, 3, 7, 6,
        4, 6, 7, 4, 5, 6
    };
    NiColorA pcolors[] = {akBoxColor, akBoxColor, akBoxColor, akBoxColor, akBoxColor, akBoxColor, akBoxColor, akBoxColor};
    BSTriShape* ptrishape = BSGraphics_Utility_CreateTriShape(12, ptrilist, 8, pverts, 0, 0, 0, 0, 0, pcolors, 0, 0, 0, 0, 0, false);
    NiAlphaProperty* alpha = static_cast<NiAlphaProperty*>(MemoryManager_Allocate(meshHeap(), sizeof(NiAlphaProperty), 0, false));
    if (alpha) {
        NiObjectNET_ctor(alpha);
        alpha->methods = &NiAlphaProperty_vftable;
        alpha->flags = NiTFlags<unsigned short, NiProperty>(0xec);
        alpha->threshold = 0;
    } else {
        alpha = 0;
    }
    alpha->flags.flags |= 1;
    alpha->flags.flags = (alpha->flags.flags & ~0x1e) | 12;
    alpha->flags.flags = (alpha->flags.flags & ~0x1e0) | 0xe0;
    ptrishape->methods->attach(ptrishape, alpha);
    void* storage = MemoryManager_Allocate(meshHeap(), 0x88, 0, false);
    BSEffectShaderProperty* property = storage ? BSEffectShaderProperty_ctor(storage) : 0;
    BSShaderProperty_SetFlag(property, 3, true);
    BSShaderProperty_SetFlag(property, 31, true);
    BSShaderProperty_SetFlag(property, 32, false);
    if (abWireframe) BSShaderProperty_SetFlag(property, 48, true);
    if (property) property->methods->attach(property, ptrishape);
    NiProperty* old = ptrishape->spProperties[1];
    if (old != property) {
        if (property) _InterlockedIncrement(&property->refCount);
        ptrishape->spProperties[1] = property;
        if (old && _InterlockedDecrement(&old->refCount) == 0) old->methods->deleteThis(old);
    }
    return ptrishape;
}
}   // namespace ns_BSShaderUtil_GenerateBox

// @f4 0x14281f9c0  bsshader/BSShaderUtil.cpp:802
namespace ns_BSShaderUtil_GenerateUnscaledBox {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};


extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
inline MemoryManager *meshHeap() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return &MemoryManager_Instance_cbuffer;
}

struct BSTriShape;
struct NiProperty;
struct NiPropertyMethods {
  void *destructor;
  void (*deleteThis)(NiProperty *);
  void *inherited[40];
  void (*attach)(NiProperty *, BSTriShape *);
};
struct NiObjectNET {
  const NiPropertyMethods *methods;
  long refCount;
  const char *name;
  struct NiTimeController *controllers;
  struct NiExtraDataContainer *extra;
};
struct NiProperty : NiObjectNET {};
struct BSEffectShaderProperty : NiProperty {};
template <class T, class Owner> struct NiTFlags {
  T flags;
  explicit NiTFlags(T value) : flags(value) {}
  NiTFlags &operator=(const NiTFlags &rhs) {
    flags = rhs.flags;
    return *this;
  }
};
struct NiAlphaProperty : NiProperty {
  NiTFlags<unsigned short, NiProperty> flags;
  signed char threshold;
};
extern const NiPropertyMethods NiAlphaProperty_vftable;
extern void NiObjectNET_ctor(NiProperty *);
extern BSEffectShaderProperty *BSEffectShaderProperty_ctor(void *);
extern void BSShaderProperty_SetFlag(BSEffectShaderProperty *, unsigned, bool);

struct BSTriShapeMethods {
  void *inherited[42];
  void (*attach)(BSTriShape *, NiProperty *);
};
class BSGeometry {};
struct BSTriShape : BSGeometry {
  const BSTriShapeMethods *methods;
  char geometryData[0x128];
  NiProperty *spProperties[2];
};
extern BSTriShape *BSGraphics_Utility_CreateTriShape(unsigned, const unsigned short *, unsigned,
                                 const NiPoint3 *, void *, void *, void *,
                                 void *, void *, const NiColorA *, void *,
                                 void *, void *, void *, void *, bool);

class BSShaderUtil {
public:
  static BSGeometry *GenerateUnscaledBox();
};
// src: PC_PDB_2019 0x14281f9c0
BSGeometry *BSShaderUtil::GenerateUnscaledBox() {
  NiPoint3 kpoints[] = {
      NiPoint3(1, 1, 1),   NiPoint3(1, 1, -1),   NiPoint3(1, -1, 1),
      NiPoint3(1, -1, -1), NiPoint3(-1, 1, 1),   NiPoint3(-1, 1, -1),
      NiPoint3(-1, -1, 1), NiPoint3(-1, -1, -1),
  };
  unsigned short ktriconn[] = {
      2, 3, 1, 2, 1, 0, 5, 7, 6, 5, 6, 4, 7, 2, 6, 7, 3, 2,
      4, 0, 5, 5, 0, 1, 6, 0, 4, 6, 2, 0, 3, 7, 1, 7, 5, 1,
  };
  BSTriShape *ptrishape = BSGraphics_Utility_CreateTriShape(12, ktriconn, 8, kpoints, 0, 0, 0, 0, 0, 0,
                                   0, 0, 0, 0, 0, false);
  NiAlphaProperty *alpha = static_cast<NiAlphaProperty *>(
      MemoryManager_Allocate(meshHeap(), sizeof(NiAlphaProperty), 0, false));
  if (alpha) {
    NiObjectNET_ctor(alpha);
    alpha->methods = &NiAlphaProperty_vftable;
    alpha->flags = NiTFlags<unsigned short, NiProperty>(0xec);
    alpha->threshold = 0;
  } else {
    alpha = 0;
  }
  alpha->flags.flags |= 1;
  alpha->flags.flags = (alpha->flags.flags & ~0x1e) | 12;
  alpha->flags.flags = (alpha->flags.flags & ~0x1e0) | 0xe0;
  ptrishape->methods->attach(ptrishape, alpha);
  void *storage = MemoryManager_Allocate(meshHeap(), 0x88, 0, false);
  BSEffectShaderProperty *property = storage ? BSEffectShaderProperty_ctor(storage) : 0;
  BSShaderProperty_SetFlag(property, 3, true);
  BSShaderProperty_SetFlag(property, 31, true);
  BSShaderProperty_SetFlag(property, 32, false);
  if (property)
    property->methods->attach(property, ptrishape);
  NiProperty *old = ptrishape->spProperties[1];
  if (old != property) {
    if (property)
      _InterlockedIncrement(&property->refCount);
    ptrishape->spProperties[1] = property;
    if (old) {
      long remaining = _InterlockedDecrement(&old->refCount);
      if (!remaining)
        old->methods->deleteThis(old);
    }
  }
  return ptrishape;
}
}   // namespace ns_BSShaderUtil_GenerateUnscaledBox

// @f4 0x14281fc50  bsshader/BSShaderUtil.cpp:1417
namespace ns_BSShaderUtil_MakePlanesForMinMaxBox {
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& point) : NiPoint3(point) {}

    NiPoint3A& operator*=(__m128 scalar)
    {
        Vector() = _mm_mul_ps(Vector(), scalar);
        return *this;
    }

    NiPoint3A& operator+=(const NiPoint3A& other)
    {
        Vector() = _mm_add_ps(Vector(), other.Vector());
        return *this;
    }

private:
    // Only the first three lanes carry point coordinates.
    __m128& Vector() { return *reinterpret_cast<__m128*>(this); }
    const __m128& Vector() const { return *reinterpret_cast<const __m128*>(this); }
};

class NiMatrix3
{
public:
    float m_pEntry[3][4];

    NiPoint3A RotatePoint(const NiPoint3& point) const
    {
        NiPoint3A rotated;
        rotated.x = m_pEntry[0][0] * point.x + m_pEntry[1][0] * point.y + m_pEntry[2][0] * point.z;
        rotated.y = m_pEntry[0][1] * point.x + m_pEntry[1][1] * point.y + m_pEntry[2][1] * point.z;
        rotated.z = m_pEntry[0][2] * point.x + m_pEntry[1][2] * point.y + m_pEntry[2][2] * point.z;
        return rotated;
    }
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;

    NiPoint3A operator*(const NiPoint3& point) const
    {
        NiPoint3A translation(m_Translate);
        NiPoint3A rotated = m_Rotate.RotatePoint(point);
        rotated *= _mm_set1_ps(m_fScale);
        translation += rotated;
        return translation;
    }
};

class NiPlane
{
public:
    NiPlane(const NiPoint3& first, const NiPoint3& second, const NiPoint3& third);

    NiPlane& operator=(const NiPlane& other)
    {
        m_kNormal.x = other.m_kNormal.x;
        m_kNormal.y = other.m_kNormal.y;
        m_kNormal.z = other.m_kNormal.z;
        m_fConstant = other.m_fConstant;
        return *this;
    }

    NiPoint3 m_kNormal;
    float m_fConstant;
};

class NiFrustumPlanes
{
public:
    void SetPlane(unsigned index, const NiPlane& plane) { m_akCullingPlanes[index] = plane; }
    void EnableAllPlanes() { m_uiActivePlanes = (1u << 6) - 1; }

private:
    NiPlane m_akCullingPlanes[6];
    unsigned m_uiActivePlanes;
};

class BSShaderUtil
{
public:
    static void MakePlanesForMinMaxBox(NiFrustumPlanes& planes, NiPoint3 minimum, NiPoint3 maximum,
                                      NiTransform& transform);
};

// src: shared symbol map
void BSShaderUtil::MakePlanesForMinMaxBox(NiFrustumPlanes& akPlanes, NiPoint3 aBoxMin, NiPoint3 aBoxMax,
                                         NiTransform& aTransform)
{
    const NiPoint3 kmin = aTransform * aBoxMin;
    const NiPoint3 kmax = aTransform * aBoxMax;

    akPlanes.SetPlane(0, NiPlane(kmin, NiPoint3(kmax.x, kmax.y, kmin.z),
                               NiPoint3(kmax.x, kmin.y, kmin.z)));
    akPlanes.SetPlane(1, NiPlane(kmax, NiPoint3(kmin.x, kmin.y, kmax.z),
                               NiPoint3(kmax.x, kmin.y, kmax.z)));
    akPlanes.SetPlane(2, NiPlane(kmin, NiPoint3(kmin.x, kmax.y, kmax.z),
                               NiPoint3(kmin.x, kmax.y, kmin.z)));
    akPlanes.SetPlane(3, NiPlane(kmax, NiPoint3(kmax.x, kmin.y, kmin.z),
                               NiPoint3(kmax.x, kmax.y, kmin.z)));
    akPlanes.SetPlane(4, NiPlane(kmax, NiPoint3(kmin.x, kmax.y, kmin.z),
                               NiPoint3(kmin.x, kmax.y, kmax.z)));
    // For the minimum-Y plane, the second point takes its Z from the maximum X.
    akPlanes.SetPlane(5, NiPlane(kmin, NiPoint3(kmax.x, kmin.y, kmax.x),
                               NiPoint3(kmin.x, kmin.y, kmax.z)));
    akPlanes.EnableAllPlanes();
}
}   // namespace ns_BSShaderUtil_MakePlanesForMinMaxBox

// @f4 0x142820140  bsshader/BSShaderUtil.cpp:2855
namespace ns_BSShaderUtil_RecursiveSetProjectedData {
class NiAVObject;
// src: reasoned; a two-word value passed by value
struct DoSetProjectedUVData {
    void* rParams;
    void* rColor;
    DoSetProjectedUVData(void* first, void* second) : rParams(first), rColor(second) {}
};

void* BSVisit_TraverseScenegraphGeometries_DoSetProjectedUVData(void* object, const DoSetProjectedUVData& pair);

// src: reasoned; BSVisit_TraverseScenegraphGeometries_DoSetProjectedUVData with the two values packed into a pair. Name unknown.
void* BSShaderUtil_RecursiveSetProjectedData(NiAVObject* apObject, void* arParams, void* arColor)
{
    return BSVisit_TraverseScenegraphGeometries_DoSetProjectedUVData(apObject, DoSetProjectedUVData(arParams, arColor));
}
}   // namespace ns_BSShaderUtil_RecursiveSetProjectedData

// @f4 0x142820170  bsshader/BSShaderUtil.cpp:2760
namespace ns_BSShaderUtil_RecursiveSetProjectedUVParams {
class NiAVObject;
// Second argument points at an 8-byte value the callee reads.
void BSVisit_TraverseScenegraphGeometries_DoSetProjectedUVParams(void* owner, void* value);

void BSShaderUtil_RecursiveSetProjectedUVParams(NiAVObject* apObject, void* arParams)
{
    void* setfunc = arParams;
    BSVisit_TraverseScenegraphGeometries_DoSetProjectedUVParams(apObject, &setfunc);
}
}   // namespace ns_BSShaderUtil_RecursiveSetProjectedUVParams

// @f4 0x142820190  bsshader/BSShaderUtil.cpp:2805
namespace ns_BSShaderUtil_RecursiveSetProjectedUVColor {
class NiAVObject;
// Second argument points at an 8-byte value the callee reads.
void BSVisit_TraverseScenegraphGeometries_DoSetProjectedUVColor(void* owner, void* value);

void BSShaderUtil_RecursiveSetProjectedUVColor(NiAVObject* apObject, void* arColor)
{
    void* setfunc = arColor;
    BSVisit_TraverseScenegraphGeometries_DoSetProjectedUVColor(apObject, &setfunc);
}
}   // namespace ns_BSShaderUtil_RecursiveSetProjectedUVColor

// @f4 0x1428201b0  bsshader/BSShaderUtil.cpp:2904
void DoInvalidateRenderPasses();
void BSVisit_TraverseScenegraphGeometries_BSVisitControl(void*, void (*)());

void BSShaderUtil_InvalidateRenderPasses(void* apRoot)
{
    BSVisit_TraverseScenegraphGeometries_BSVisitControl(apRoot, DoInvalidateRenderPasses);
}

// @f4 0x1428201d0  bsshader/BSShaderUtil.cpp:2926
namespace ns_BSShaderUtil_ClearRenderPasses {
class BSGeometry;

typedef uint32_t (*GeometryVisitor)(BSGeometry* geometry);

uint32_t DoClearRenderPasses(BSGeometry* geometry);
uint32_t BSVisit_TraverseScenegraphGeometries_BSVisitControl(BSGeometry* root, GeometryVisitor visit);

// A piece of renderable geometry.  src: modding community (F4SE BSGeometry)
class BSGeometry {
public:
    uint32_t UpdateShaderProperty();
};

// Runs the shader property update over this geometry.  src: modding community (F4SE 0.6.23)
uint32_t BSGeometry::UpdateShaderProperty()
{
    return BSVisit_TraverseScenegraphGeometries_BSVisitControl(this, DoClearRenderPasses);
}
}   // namespace ns_BSShaderUtil_ClearRenderPasses

// @f4 0x142820430  bsshader/BSShaderUtil.cpp:2931
namespace ns_BSShaderUtil_SetCameraFOV {
class NiFrustum {
public:
    float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
    bool m_bOrtho;
    NiFrustum(bool bOrtho = false);
};

struct NiRect_float {
    float m_left, m_right, m_top, m_bottom;
};

class NiUpdateData {
public:
    float fTime;
    NiCamera* pCamera;
    void* pCuller;
    int FadeNodeDepth;
};

class NiAVObject {
public:
    // Only the base extent is known from the first NiCamera field.
    uint64_t field000, field008, field010, field018;
    uint64_t field020, field028, field030, field038;
    uint64_t field040, field048, field050, field058;
    uint64_t field060, field068, field070, field078;
    uint64_t field080, field088, field090, field098;
    uint64_t field0A0, field0A8, field0B0, field0B8;
    uint64_t field0C0, field0C8, field0D0, field0D8;
    uint64_t field0E0, field0E8, field0F0, field0F8;
    uint64_t field100, field108, field110, field118;
    void Update(NiUpdateData& kData);
};

class NiCamera : public NiAVObject {
public:
    float m_aafWorldToCam[4][4];
    NiFrustum m_kViewFrustum;
    float m_fMinNearPlaneDist;
    float m_fMaxFarNearRatio;
    NiRect_float m_kPort;
    float m_fLODAdjust;
    void SetViewFrustum(const NiFrustum& kFrustum);
};

extern const float DEG_TO_RAD_BSShaderUtil;  // DEG_TO_RAD
extern const float fDefaultFOV_uValue_str;  // Reference field of view in degrees
extern unsigned int BSGraphics_gRenderTargetManager;
extern unsigned int BSGraphics_gRenderTargetManager_pRenderTargetDataA_0_uiHeight;

class BSShaderUtil {
public:
    static void SetCameraFOV(NiCamera* apCamera, float afFOV, float afFar, float afNear);
};

// src: PC_PDB_2019 0x142820430
void BSShaderUtil::SetCameraFOV(NiCamera* apCamera, float afFOV, float afFar, float afNear)
{
    // Q14: Scope the independent writes and keep the paired calculations in evaluation order.
    {
        NiCamera* __restrict camera = apCamera;
        camera->m_fLODAdjust = afFOV / fDefaultFOV_uValue_str;
    }
    float halfFov = DEG_TO_RAD_BSShaderUtil * afFOV * 0.5f;

    NiFrustum fr;
    fr.m_fNear = afNear;
    NiRect_float rect = {0, 1, 1, 0};
    {
        NiRect_float* __restrict view = &apCamera->m_kPort;
        *view = rect;
    }
    fr.m_fFar = afFar;
    apCamera->m_fMaxFarNearRatio = afFar / afNear;

    // The viewport spans are vertical then horizontal. Pixel dimensions are width then height.
    float resolution[2] = {(float)BSGraphics_gRenderTargetManager, (float)BSGraphics_gRenderTargetManager_pRenderTargetDataA_0_uiHeight};
    float span[2] = {
        apCamera->m_kPort.m_top - rect.m_bottom,
        apCamera->m_kPort.m_right - apCamera->m_kPort.m_left
    };
    float pixels[2] = {span[1] * resolution[0], span[0] * resolution[1]};
    float aspect = pixels[1] / pixels[0];
    float scale = 0.5625f / aspect;
    float t = tanf(halfFov);
    fr.m_fLeft = -(t * scale);
    fr.m_fRight = t * scale;
    fr.m_fBottom = -(t * aspect * scale);
    fr.m_fTop = t * aspect * scale;
    apCamera->SetViewFrustum(fr);

    NiUpdateData UpdateData = {0.0f, 0, 0, 0};
    apCamera->Update(UpdateData);
}
}   // namespace ns_BSShaderUtil_SetCameraFOV

// @f4 0x1428205d0  bsshader/BSShaderUtil.cpp:3068
namespace ns_BSShaderUtil_GetD3DFromNi {
struct NiMatrix3 {
    float m_pEntry[3][4];
};

struct XMFLOAT4X4 {
    float m[4][4];
};

struct RendererState {
    uint8_t unk00;
};

extern __declspec(thread) RendererState* BSGraphics_pCurContext;
extern RendererState* BSGraphics_pDefaultContext;

// The renderer state block of the calling thread, or the default one when the thread has none.
inline uint8_t* GetShadowState()
{
    RendererState* state = BSGraphics_pCurContext;
    if (state)
        return reinterpret_cast<uint8_t*>(state) + 0x1b70;
    return reinterpret_cast<uint8_t*>(BSGraphics_pDefaultContext) + 0x1b70;
}

// Builds a scaled world matrix whose translation is relative to the camera position.
void BSShaderUtil_GetD3DFromNi(XMFLOAT4X4* kD3D, const NiMatrix3* kNiRot, const NiPoint3* kNiTrans, float fNiScale)
{
    kD3D->m[0][0] = fNiScale * kNiRot->m_pEntry[0][0];
    kD3D->m[0][1] = fNiScale * kNiRot->m_pEntry[0][1];
    kD3D->m[0][2] = fNiScale * kNiRot->m_pEntry[0][2];
    kD3D->m[0][3] = 0.0f;
    kD3D->m[1][0] = fNiScale * kNiRot->m_pEntry[1][0];
    kD3D->m[1][1] = fNiScale * kNiRot->m_pEntry[1][1];
    kD3D->m[1][2] = fNiScale * kNiRot->m_pEntry[1][2];
    kD3D->m[1][3] = 0.0f;
    kD3D->m[2][0] = fNiScale * kNiRot->m_pEntry[2][0];
    kD3D->m[2][1] = fNiScale * kNiRot->m_pEntry[2][1];
    kD3D->m[2][2] = fNiScale * kNiRot->m_pEntry[2][2];
    kD3D->m[2][3] = 0.0f;
    const NiPoint3& camera = *reinterpret_cast<const NiPoint3*>(GetShadowState() + 0x6b0);
    kD3D->m[3][0] = kNiTrans->x - camera.x;
    kD3D->m[3][1] = kNiTrans->y - camera.y;
    kD3D->m[3][2] = kNiTrans->z - camera.z;
    kD3D->m[3][3] = 1.0f;
}
}   // namespace ns_BSShaderUtil_GetD3DFromNi

// @f4 0x1428206d0  bsshader/BSShaderUtil.cpp:3089
struct Matrix4x4 {
    float m00;
    float m01;
    float m02;
    float m03;
    float m10;
    float m11;
    float m12;
    float m13;
    float m20;
    float m21;
    float m22;
    float m23;
    float m30;
    float m31;
    float m32;
    float m33;
};

struct ScaledTransform {
    float r00;
    float r01;
    float r02;
    float unk0c;
    float r10;
    float r11;
    float r12;
    float unk1c;
    float r20;
    float r21;
    float r22;
    float unk2c;
    float m_Translate_x;
    float m_Translate_y;
    float m_Translate_z;
    float m_fScale;
};

void BSShaderUtil_GetD3DFromNiNoAdjust_NiTransform(Matrix4x4* kD3D, const ScaledTransform* kNi)
{
    float s = kNi->m_fScale;
    kD3D->m00 = kNi->r00 * s;
    kD3D->m01 = kNi->r01 * s;
    kD3D->m02 = kNi->r02 * s;
    kD3D->m03 = 0.0f;
    kD3D->m10 = kNi->r10 * s;
    kD3D->m11 = kNi->r11 * s;
    kD3D->m12 = kNi->r12 * s;
    kD3D->m13 = 0.0f;
    kD3D->m20 = kNi->r20 * s;
    kD3D->m21 = kNi->r21 * s;
    kD3D->m22 = kNi->r22 * s;
    kD3D->m23 = 0.0f;
    kD3D->m30 = kNi->m_Translate_x;
    kD3D->m31 = kNi->m_Translate_y;
    kD3D->m32 = kNi->m_Translate_z;
    kD3D->m33 = 1.0f;
}

// @f4 0x142820770  bsshader/BSShaderUtil.cpp:3094
struct Matrix4x3Scaled {
    float m00;
    float m01;
    float m02;
    uint32_t unk0c;
    float m10;
    float m11;
    float m12;
    uint32_t unk1c;
    float m20;
    float m21;
    float m22;
    uint32_t unk2c;
    float x;
    float y;
    float z;
    float w;
};

struct Vector3Float {
    float x;
    float y;
    float z;
};

struct Matrix3x3Float {
    float m00;
    float m01;
    float m02;
    float pad03;
    float m10;
    float m11;
    float m12;
    float pad13;
    float m20;
    float m21;
    float m22;
};

struct Vector3Int {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

void BSShaderUtil_GetD3DFromNiNoAdjust_NiMatrix3(Matrix4x3Scaled* kD3D, const Matrix3x3Float* kNiRot, const Vector3Int* kNiTrans, float fNiScale)
{
    kD3D->m00 = fNiScale * kNiRot->m00;
    kD3D->m01 = fNiScale * kNiRot->m01;
    kD3D->m02 = fNiScale * kNiRot->m02;
    kD3D->unk0c = 0;
    kD3D->m10 = fNiScale * kNiRot->m10;
    kD3D->m11 = fNiScale * kNiRot->m11;
    kD3D->m12 = fNiScale * kNiRot->m12;
    kD3D->unk1c = 0;
    kD3D->m20 = fNiScale * kNiRot->m20;
    kD3D->m21 = fNiScale * kNiRot->m21;
    kD3D->m22 = fNiScale * kNiRot->m22;
    kD3D->unk2c = 0;
    *(uint32_t*)&kD3D->x = kNiTrans->x;
    *(uint32_t*)&kD3D->y = kNiTrans->y;
    *(uint32_t*)&kD3D->z = kNiTrans->z;
    kD3D->w = 1.0f;
}

// @f4 0x142820810  bsshader/BSShaderUtil.cpp:3114
namespace ns_BSShaderUtil_GetD3DTransposeFromNi_NiTransform {
struct NiTransform {
    char pad00[0x30];
    char m_Translate[0xc];  // 30
    float m_fScale;     // 3C
};
void* BSShaderUtil_GetD3DTransposeFromNi_NiMatrix3(void* a, NiTransform* source, void* point, float radius);

// Calls BSShaderUtil_GetD3DTransposeFromNi_NiMatrix3 with the source's point (+0x30) and radius (+0x3c).
void* BSShaderUtil_GetD3DTransposeFromNi_NiTransform(void* kD3D, NiTransform* kNi)
{
    return BSShaderUtil_GetD3DTransposeFromNi_NiMatrix3(kD3D, kNi, kNi->m_Translate, kNi->m_fScale);
}
}   // namespace ns_BSShaderUtil_GetD3DTransposeFromNi_NiTransform

// @f4 0x142820830  bsshader/BSShaderUtil.cpp:3119
namespace ns_BSShaderUtil_GetD3DTransposeFromNi_NiMatrix3 {
struct RenderState {
    char pad00[0x6b0];
    float offset[3];            // 0x6b0
};

struct Context {
    char pad[0x1b70];
    RenderState state;
};

extern __declspec(thread) Context* BSGraphics_pCurContext;
extern Context* BSGraphics_pDefaultContext;

void BSShaderUtil_GetD3DTransposeFromNi_NiMatrix3(float* kD3D, const float* kNiRot, const NiPoint3* kNiTrans, float fNiScale)
{
    RenderState& s = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
    kD3D[0] = fNiScale * kNiRot[0];
    kD3D[1] = fNiScale * kNiRot[4];
    kD3D[2] = fNiScale * kNiRot[8];
    kD3D[3] = kNiTrans->x - s.offset[0];
    kD3D[4] = fNiScale * kNiRot[1];
    kD3D[5] = fNiScale * kNiRot[5];
    kD3D[6] = fNiScale * kNiRot[9];
    kD3D[7] = kNiTrans->y - s.offset[1];
    kD3D[8] = fNiScale * kNiRot[2];
    kD3D[9] = fNiScale * kNiRot[6];
    kD3D[10] = fNiScale * kNiRot[10];
    kD3D[11] = kNiTrans->z - s.offset[2];
    kD3D[15] = 1.0f;
}
}   // namespace ns_BSShaderUtil_GetD3DTransposeFromNi_NiMatrix3

// @f4 0x142820920  bsshader/BSShaderUtil.cpp:3137
// A row/column transform matrix. Rows 0-2 hold the rotation, row 3 holds the
// translation along x, y, z, and the bottom-right element holds the scale.
struct Matrix44 {
    float m[4][4];
};

void BSShaderUtil_GetD3DTransposeFromNiNoAdjust_NiTransform(Matrix44* kD3D, const Matrix44* kNi)
{
    float s = kNi->m[3][3];
    kD3D->m[0][0] = kNi->m[0][0] * s;
    kD3D->m[0][1] = kNi->m[1][0] * s;
    kD3D->m[0][2] = kNi->m[2][0] * s;
    kD3D->m[0][3] = kNi->m[3][0];
    kD3D->m[1][0] = kNi->m[0][1] * s;
    kD3D->m[1][2] = kNi->m[2][1] * s;
    kD3D->m[1][1] = kNi->m[1][1] * s;
    kD3D->m[1][3] = kNi->m[3][1];
    kD3D->m[2][0] = kNi->m[0][2] * s;
    kD3D->m[2][1] = kNi->m[1][2] * s;
    kD3D->m[2][2] = kNi->m[2][2] * s;
    kD3D->m[2][3] = kNi->m[3][2];
    kD3D->m[3][0] = 0.0f;
    kD3D->m[3][1] = 0.0f;
    kD3D->m[3][2] = 0.0f;
    kD3D->m[3][3] = 1.0f;
}

// @f4 0x1428209c0  bsshader/BSShaderUtil.cpp:3142
namespace ns_BSShaderUtil_GetD3DTransposeFromNiNoAdjust_NiMatrix3 {
struct NiMatrix3;
struct XMFLOAT4X4;
struct NiPoint3;

struct NiMatrix3
{
	float f0;
	float f4;
	float f8;
	char pad0c[0x4];
	float f10;
	float f14;
	float f18;
	char pad1c[0x4];
	float f20;
	float f24;
	float f28;
};

struct XMFLOAT4X4
{
	float _11;
	float _12;
	float _13;
	unsigned int _14;
	float _21;
	float _22;
	float _23;
	unsigned int _24;
	float _31;
	float _32;
	float _33;
	unsigned int _34;
	unsigned __int64 u30;
	unsigned int _43;
	unsigned int _44;
};

struct NiPoint3
{
	unsigned int x;
	unsigned int y;
	unsigned int z;
};

void BSShaderUtil_GetD3DTransposeFromNiNoAdjust_NiMatrix3(XMFLOAT4X4* kD3D, NiMatrix3* kNiRot, const NiPoint3& kNiTrans, float fNiScale)
{
	kD3D->_11 = fNiScale * kNiRot->f0;
	kD3D->_12 = fNiScale * kNiRot->f10;
	kD3D->_13 = fNiScale * kNiRot->f20;
	kD3D->_14 = kNiTrans.x;
	kD3D->_21 = fNiScale * kNiRot->f4;
	kD3D->_23 = fNiScale * kNiRot->f24;
	kD3D->_22 = fNiScale * kNiRot->f14;
	kD3D->_24 = kNiTrans.y;
	float v0 = fNiScale * kNiRot->f8;
	kD3D->_31 = v0;
	kD3D->_32 = fNiScale * kNiRot->f18;
	kD3D->_33 = fNiScale * kNiRot->f28;
	unsigned int v1 = kNiTrans.z;
	kD3D->_44 = 0x3f800000;
	kD3D->_34 = v1;
	kD3D->u30 = 0;
	kD3D->_43 = 0;
}
}   // namespace ns_BSShaderUtil_GetD3DTransposeFromNiNoAdjust_NiMatrix3

// @f4 0x142820a60  bsshader/BSShaderUtil.cpp:3389
namespace ns_BSShaderUtil_CombineObjects {
struct ShaderProperty;
struct ShaderMethods {
  void *propertyMethods[54];
  unsigned (*getType)(ShaderProperty *);
};
struct ShaderProperty {
  ShaderMethods *methods;
};
struct Geometry {
  char sceneState[0x138];
  ShaderProperty *property;
};
struct BSScrapArray_BSTriShape_ptr {
  void *pScrapHeap;
  Geometry **pBuffer;
};
struct MaterialKey {
  unsigned uiWidth[5], uiHeight[5], uiFormat[5];
  unsigned char options[6];
  unsigned __int64 uiVertexDecl;
};
extern void BSGraphics_FillCanMergeStruct(MaterialKey *, Geometry *);
extern void BSCRC32_GenerateCRC(unsigned *, const void *, unsigned, unsigned);
struct ScratchAllocator {
  void *heap;
  void BSTObjectArenaScrapAllocBase_ctor();
  void *BSTObjectArenaScrapAlloc_Allocate(size_t);
};
struct GeometryGroup {
  Geometry *objects[512];
  unsigned count, hash;
  GeometryGroup() : count(0), hash(0) { memset(objects, 0, sizeof(objects)); }
  void append(Geometry *object) { objects[count++] = object; }
};
enum VisitControl { Stop, Continue };

template <class T> struct ScratchQueue : ScratchAllocator {
  struct Page {
    unsigned char storage[sizeof(T) * 32];
    Page *next;
    Page(Page **&link, Page *&last) : next(0) {
      *link = this;
      link = &next;
      last = this;
    }
    T *begin() { return reinterpret_cast<T *>(storage); }
    T *end() { return begin() + 32; }
  };
  Page *head, **appendLink, *tail, *spare;
  T *back, *front;
  unsigned size;
  ScratchQueue() {
    BSTObjectArenaScrapAllocBase_ctor();
    head = 0;
    appendLink = &head;
    tail = 0;
    spare = 0;
    back = 0;
    front = 0;
    size = 0;
  }
  T *allocate() {
    if (!tail || back == tail->end()) {
      Page *page = spare;
      if (page)
        spare = page->next;
      else
        page = static_cast<Page *>(BSTObjectArenaScrapAlloc_Allocate(sizeof(Page)));
      if (page)
        new (page) Page(appendLink, tail);
      else
        tail = 0;
      back = reinterpret_cast<T *>(tail);
      if (!front)
        front = back;
    }
    ++size;
    return back++;
  }
  struct Iterator {
    T *element;
    Page *page;
    Iterator(const Iterator &it) : element(it.element), page(it.page) {}
    Iterator(T *v, Page *p) : element(v), page(p) {}
  };
  Iterator end() const {
    T *value = back;
    if (tail && value >= tail->end() && tail->next)
      value = tail->next->begin();
    return Iterator(value, 0);
  }
  Iterator begin() const {
    return front == back ? end() : Iterator(head ? front : 0, head);
  }
  template <class Visitor> void visit(Visitor &visitor) {
    Page *p = head;
    T *value = front, *end = p->end();
    VisitControl control = Continue;
    for (unsigned remaining = size; remaining-- && control == Continue;) {
      control = visitor(*value);
      if (++value >= end) {
        p = p->next;
        if (p) {
          value = p->begin();
          end = p->end();
        }
      }
    }
  }
};
struct GroupCollector {
  Geometry *const &object;
  const unsigned &hash;
  bool found;
  VisitControl operator()(GeometryGroup &group) {
    if (group.hash == hash) {
      group.append(object);
      found = true;
      return Stop;
    }
    return Continue;
  }
};
struct GeometryBatcher;
extern void BSShaderUtil_CombineSortedObjects(GeometryBatcher *, Geometry **, unsigned, bool);
struct GroupDispatcher {
  GeometryBatcher *const &batcher;
  const bool &mode;
  VisitControl operator()(GeometryGroup &group) {
    if (group.count)
      BSShaderUtil_CombineSortedObjects(batcher, group.objects, group.count, mode);
    return Continue;
  }
};
extern void BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_dtor(ScratchQueue<Geometry *> *);
extern void BSTObjectArena_dtor_BSShaderUtil(ScratchQueue<GeometryGroup> *);
void BSShaderUtil_CombineObjects(GeometryBatcher *apParent, BSScrapArray_BSTriShape_ptr *apGeoms, unsigned auiCount,
                   bool aDetachGeometries, unsigned start) {
  while (auiCount > 512) {
    ScratchQueue<Geometry *> sublist;
    BSShaderUtil_CombineObjects(apParent, apGeoms, 512, aDetachGeometries, start);
    auiCount -= 512;
    start += 512;
    BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_dtor(&sublist);
  }
  ScratchQueue<GeometryGroup> buckets;
  new (buckets.allocate()) GeometryGroup;
  for (unsigned i = start; i < auiCount; ++i) {
    Geometry *geometry = apGeoms->pBuffer[i];
    if (geometry &&
        geometry->property->methods->getType(geometry->property) == 8) {
      MaterialKey key;
      BSGraphics_FillCanMergeStruct(&key, geometry);
      unsigned hash;
      BSCRC32_GenerateCRC(&hash, &key, sizeof(key), 0);
      GroupCollector collector = {geometry, hash, false};
      buckets.visit(collector);
      if (!collector.found) {
        GeometryGroup *group = new (buckets.allocate()) GeometryGroup;
        group->objects[0] = geometry;
        group->hash = hash;
        group->count = 1;
      }
    } else {
      buckets.begin().element->append(geometry);
    }
  }
  GroupDispatcher dispatch = {apParent, aDetachGeometries};
  buckets.visit(dispatch);
  BSTObjectArena_dtor_BSShaderUtil(&buckets);
}
}   // namespace ns_BSShaderUtil_CombineObjects

// @f4 0x1428224b0  bsshader/BSShaderUtil.cpp:3919
namespace ns_BSShaderUtil_UndoTintGeometry {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class NiRefObject
{
public:
    virtual void Dummy0();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

struct Ext
{
    char pad00[0x18];
    NiRefObject* ref;         // 0x18
    int32_t value;              // 0x20
};

struct BSGeometry
{
    char pad00[0x138];
    NiRefObject* ref;         // 0x138
};

extern char UndoTintExtraTag;
Ext* NiObjectNET_GetExtraData(BSGeometry* obj, void* key);
void NiObjectNET_RemoveExtraData(BSGeometry* obj, void* key);

void BSShaderUtil_UndoTintGeometry(BSGeometry* apGeom, void* unused)
{
    if (!apGeom)
        return;
    Ext* pextra = NiObjectNET_GetExtraData(apGeom, &UndoTintExtraTag);
    if (!pextra)
        return;
    NiRefObject* prawdata = pextra->ref;
    NiRefObject* old = apGeom->ref;
    if (old != prawdata)
    {
        if (prawdata)
            _InterlockedIncrement(&prawdata->refCount);
        apGeom->ref = prawdata;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
    if (prawdata && AtomicDecrement(&prawdata->refCount) == 0)
        prawdata->DeleteThis();
    pextra->value = 0;
    pextra->ref = 0;
    NiObjectNET_RemoveExtraData(apGeom, &UndoTintExtraTag);
}
}   // namespace ns_BSShaderUtil_UndoTintGeometry

// @f4 0x142822640  bsshader/BSShaderUtil.cpp:4099
namespace ns_BSShaderUtil_PrepareObjectWithNoLightingRecurse {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
void BSGeometry_AttachProperty_NiShadeProperty(__int64, __int64);
__int64 MemoryManager_Allocate(__int64, int, int, int);
void MemoryManager_UpdateInitState(__int64, __int64);
void BSShaderProperty_SetFlag(__int64, int, unsigned char);
__int64 BSEffectShaderProperty_ctor(__int64);
void BSShaderUtil_PrepareObjectWithNoLightingRecurse(__int64);

void BSShaderUtil_PrepareObjectWithNoLightingRecurse(__int64 apObject)
{
    __int64 allocate;
    __int64 value3;
    unsigned int index;
    __int64 value4;
    unsigned int value5;
    __int64 ptr = (__int64)((NiAVObject *)apObject)->IsGeometry();
    __int64 value = ptr;
    if (ptr != 0) {
        if (*(__int64*)(ptr + 0x138) == 0) {
            if (*(int*)MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)MemoryManager_Instance_uiinitFence);
            }
            allocate = MemoryManager_Allocate((__int64)MemoryManager_Instance_cbuffer, 136, 0, 0);
            if (allocate != 0) {
                value3 = BSEffectShaderProperty_ctor(allocate);
            } else {
                value3 = 0;
            }
            BSShaderProperty_SetFlag(value3, 48, 1);
            BSGeometry_AttachProperty_NiShadeProperty(value, value3);
            return;
        }
    }
    __int64 ptr2 = (__int64)((NiAVObject *)apObject)->IsNode();
    __int64 ptr3 = ptr2;
    if (ptr2 != 0) {
        if (*(int*)(ptr2 + 0xbc) != 0) {
            index = 0;
            if ((unsigned short)index < *(unsigned short*)(ptr2 + 0x132)) {
                do {
                    value4 = *(__int64*)((char*)*(__int64*)(ptr3 + 0x128) + (__int64)index * 8);
                    if (value4 != 0) {
                        BSShaderUtil_PrepareObjectWithNoLightingRecurse(value4);
                    }
                    value5 = *(unsigned short*)(ptr3 + 0x132);
                    ++index;
                } while (index < value5);
            }
        }
    }
}
}   // namespace ns_BSShaderUtil_PrepareObjectWithNoLightingRecurse

// @f4 0x1428227c0  bsshader/BSShaderUtil.cpp:119
namespace ns_BSShaderUtil_lambda_053cdb09_operator_call {
class BSShaderMaterial
{
public:
	uint8_t unk00[0x30];
	uint32_t uiRefCount;  // 30
};

class BSShaderProperty
{
public:
	virtual void Unk00();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void Unk03();
	virtual void Unk04();
	virtual void IsSwitchNode();
	virtual void IsFadeNode();
	virtual void IsMultiBoundNode();
	virtual void IsGeometry();
	virtual void IsTriStrips();
	virtual void IsTriShape();
	virtual void IsDynamicTriShape();
	virtual void IsSegmentedTriShape();
	virtual void IsSubIndexTriShape();
	virtual void IsNiGeometry();
	virtual void IsNiTriBasedGeom();
	virtual void IsNiTriShape();
	virtual void IsParticlesGeom();
	virtual void IsParticleSystem();
	virtual void IsLinesGeom();
	virtual void IsLight();
	virtual void IsBhkNiCollisionObject();
	virtual void IsBhkBlendCollisionObject();
	virtual void IsBhkRigidBody();
	virtual void IsBhkLimitedHingeConstraint();
	virtual void IsbhkNPCollisionObject();
	virtual void CreateClone();
	virtual void LoadBinary();
	virtual void LinkObject();
	virtual void RegisterStreamables();
	virtual void SaveBinary();
	virtual void IsEqual();
	virtual void ProcessClone();
	virtual void PostLinkObject();
	virtual void StreamCanSkip();
	virtual void GetStreamableRTTI();
	virtual void GetBlockAllocationSize();
	virtual void GetGroup();
	virtual void SetGroup();
	virtual void IsNiControllerManager();
	virtual void Type();
	virtual void Update();
	virtual void SetupGeometry();
	virtual void GetRenderPasses();
	virtual void GetRenderPasses_ShadowMapOrMask();
	virtual void GetRenderPasses_LocalMap();
	virtual void CreateVatsMaskRenderPass();
	virtual void GetNumberofPasses();
	virtual void GetRenderDepthPass();
	virtual void CanMerge();
	virtual void SetMaterialAlpha(float afAlpha);  // 190
	virtual float QMaterialAlpha() const;        // 198

	void SetMaterial(BSShaderMaterial* apMaterial, bool abUnique);

	uint8_t unk08[0x50];
	BSShaderMaterial* pMaterial;  // 58
};

class BSGeometry
{
public:
	uint8_t unk00[0x138];
	BSShaderProperty* pShaderProperty;  // 138
};

// src: reasoned - geometry visitor that applies an alpha to each shader property (optionally only lowering it),
// re-setting the material as unique first when the count at material+0x30 is zero.
struct SetGeometryAlphaFunctor
{
	uint32_t BSShaderUtil_lambda_053cdb09_operator_call(BSGeometry* apGeometry);

	float fAlpha;          // 00
	bool abOnlyFade;     // 04
};

uint32_t SetGeometryAlphaFunctor::BSShaderUtil_lambda_053cdb09_operator_call(BSGeometry* apGeometry)
{
	BSShaderProperty* pshaderProp = apGeometry->pShaderProperty;
	if (pshaderProp && (!abOnlyFade || pshaderProp->QMaterialAlpha() > fAlpha)) {
		if (pshaderProp->pMaterial->uiRefCount == 0)
			pshaderProp->SetMaterial(pshaderProp->pMaterial, true);
		pshaderProp->SetMaterialAlpha(fAlpha);
	}
	return BSVisit::Continue;
}
}   // namespace ns_BSShaderUtil_lambda_053cdb09_operator_call

// @f4 0x142822830  bsshader/BSShaderUtil.cpp:2402
namespace ns_GeomTestFuncs_IsEditorModifiable {
struct AlphaPropertyData
{
    bool HasHighestFlag() const
    {
        const uint16_t highestFlag = flags >> 15;
        return (highestFlag & 1) != 0;
    }

    uint64_t unk00, unk08, m_kName, m_spControllers, pExtra;
    uint16_t flags;   // 0x28
};

struct BSGeometry
{
    uint64_t unk000, unk008, m_kName, m_spControllers, pExtra, m_pkParent, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t m_spCollisionObject, m_uFlags, uiUserData, unk118, unk120, unk128;
    AlphaPropertyData* alphaProperty;   // 0x130
};

// Selects the geometry for BSShaderUtil::SetEditorAlphaTestRef: true when bit 15 of the alpha property's flags is set.
bool GeomTestFuncs_IsEditorModifiable(BSGeometry& arGeom)
{
    if (arGeom.alphaProperty && arGeom.alphaProperty->HasHighestFlag())
        return true;
    return false;
}
}   // namespace ns_GeomTestFuncs_IsEditorModifiable

// @f4 0x142822860  bsshader/BSShaderUtil.cpp:2410
namespace ns_GeomTestFuncs_IsDecal {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct BSGeometry;
struct Object2;

struct BSGeometry
{
    uint8_t pad0[0x138];
    Object2* m138; // +0x138
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30; // +0x30
};


bool GeomTestFuncs_IsDecal(BSGeometry& arGeom)
{
    if (arGeom.m138 != 0 && (unsigned __int64)(arGeom.m138->m30 & 0x4000000) > 0)
    {
        return true;
    }
    return false;
}
}   // namespace ns_GeomTestFuncs_IsDecal

// @f4 0x1428228b0  bsshader/BSShaderUtil.cpp:2524
namespace ns_BSShaderUtil_SetTexturesCanDegrade_functor_operator_call {
struct NiTexture {
    char pad00[0x18];
    uint32_t uiFlags;  // 18
};
struct Object {
    char pad00[8];
    bool CanDegrade;  // 08
};

// Copies the object's flag into bit 6 of the target's flags; answers 1.
uint32_t BSShaderUtil_SetTexturesCanDegrade_functor_operator_call(Object* object, NiTexture* apTexture)
{
    if (apTexture) {
        if (object->CanDegrade) {
            apTexture->uiFlags |= 0x40;
        } else {
            apTexture->uiFlags &= ~0x40u;
        }
    }
    return 1;
}
}   // namespace ns_BSShaderUtil_SetTexturesCanDegrade_functor_operator_call

// @f4 0x1428228e0  bsshader/BSShaderUtil.cpp:2540
void* BSShaderUtil_lambda_0e61fceb_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x1428228f0  bsshader/BSShaderUtil.cpp:2536
namespace ns_BSShaderUtil_lambda_0e61fceb_operator_call {
struct BSShaderProperty
{
    virtual void unknown000() = 0;
    virtual void DeleteThis() = 0;
    virtual void GetRTTI() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void IsSwitchNode() = 0;
    virtual void IsFadeNode() = 0;
    virtual void IsMultiBoundNode() = 0;
    virtual void IsGeometry() = 0;
    virtual void IsTriStrips() = 0;
    virtual void IsTriShape() = 0;
    virtual void IsDynamicTriShape() = 0;
    virtual void IsSegmentedTriShape() = 0;
    virtual void IsSubIndexTriShape() = 0;
    virtual void IsNiGeometry() = 0;
    virtual void IsNiTriBasedGeom() = 0;
    virtual void IsNiTriShape() = 0;
    virtual void IsParticlesGeom() = 0;
    virtual void IsParticleSystem() = 0;
    virtual void IsLinesGeom() = 0;
    virtual void IsLight() = 0;
    virtual void IsBhkNiCollisionObject() = 0;
    virtual void IsBhkBlendCollisionObject() = 0;
    virtual void IsBhkRigidBody() = 0;
    virtual void IsBhkLimitedHingeConstraint() = 0;
    virtual void IsbhkNPCollisionObject() = 0;
    virtual void CreateClone() = 0;
    virtual void LoadBinary() = 0;
    virtual void LinkObject() = 0;
    virtual void RegisterStreamables() = 0;
    virtual void SaveBinary() = 0;
    virtual void IsEqual() = 0;
    virtual void ProcessClone() = 0;
    virtual void PostLinkObject() = 0;
    virtual void StreamCanSkip() = 0;
    virtual void GetStreamableRTTI() = 0;
    virtual void GetBlockAllocationSize() = 0;
    virtual void GetGroup() = 0;
    virtual void SetGroup() = 0;
    virtual void IsNiControllerManager() = 0;
    virtual void Type() = 0;
    virtual void Update() = 0;
    virtual void SetupGeometry() = 0;
    virtual void GetRenderPasses() = 0;
    virtual void GetRenderPasses_ShadowMapOrMask() = 0;
    virtual void GetRenderPasses_LocalMap() = 0;
    virtual void CreateVatsMaskRenderPass() = 0;
    virtual void GetNumberofPasses() = 0;
    virtual void GetRenderDepthPass() = 0;
    virtual void CanMerge() = 0;
    virtual void SetMaterialAlpha() = 0;
    virtual void QMaterialAlpha() = 0;
    virtual void GetRootName() = 0;
    virtual void ForEachTexture(void* value) = 0;
};

struct Object
{
    uint8_t unknown000[0x138];
    BSShaderProperty* target;
};

bool BSShaderUtil_lambda_0e61fceb_operator_call(void* const& object, Object* apGeometry)
{
    BSShaderProperty* psp = apGeometry->target;
    if (psp != NULL)
    {
        psp->ForEachTexture(object);
    }
    return true;
}
}   // namespace ns_BSShaderUtil_lambda_0e61fceb_operator_call

// @f4 0x142822930  bsshader/BSShaderUtil.cpp:2545
namespace ns_BSShaderUtil_lambda_d171ebc8_operator_call {
struct BSShaderProperty
{
    virtual void unknown000();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unknown018();
    virtual void unknown020();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Type();
    virtual void Update();
    virtual void SetupGeometry();
    virtual void GetRenderPasses();
    virtual void GetRenderPasses_ShadowMapOrMask();
    virtual void GetRenderPasses_LocalMap();
    virtual void CreateVatsMaskRenderPass();
    virtual void GetNumberofPasses();
    virtual void GetRenderDepthPass();
    virtual void CanMerge();
    virtual void SetMaterialAlpha();
    virtual void QMaterialAlpha();
    virtual void GetRootName();
    virtual void ForEachTexture(void* value);
};

struct Container
{
    uint8_t unknown000[0x138];
    BSShaderProperty* object;
};

struct Holder
{
    void* f;
};

int BSShaderUtil_lambda_d171ebc8_operator_call(Holder* holder, Container* apGeometry)
{
    BSShaderProperty* psp = apGeometry->object;
    if (psp != NULL)
    {
        psp->ForEachTexture(holder->f);
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSShaderUtil_lambda_d171ebc8_operator_call

// @f4 0x142822960  bsshader/BSShaderUtil.cpp:2864
namespace ns_SetModelSpaceProjectionFlag {
extern uint8_t BSLightingShaderProperty_ms_RTTI;
extern uint8_t BSGrassShaderProperty_ms_RTTI;

// src: RTTI
struct BSShaderProperty
{
    virtual void unk00();
    virtual void DeleteThis();
    virtual void* GetRTTI();

    void SetFlag(uint32_t flag, bool enabled);
};

struct ShaderOwner
{
    uint8_t unk00[0x138];
    BSShaderProperty* shader;
};

int SetModelSpaceProjectionFlag(ShaderOwner* apAVObject)
{
    if ((apAVObject->shader != 0 && apAVObject->shader->GetRTTI() == &BSLightingShaderProperty_ms_RTTI) ||
        (apAVObject->shader != 0 && apAVObject->shader->GetRTTI() == &BSGrassShaderProperty_ms_RTTI))
    {
        BSShaderProperty* plprop = apAVObject->shader;
        if (plprop != 0)
            plprop->SetFlag(0x17, true);
    }
    return BSVisit::Continue;
}
}   // namespace ns_SetModelSpaceProjectionFlag

// @f4 0x1428229d0  bsshader/BSShaderUtil.cpp:2889
namespace ns_DoInvalidateRenderPasses {
struct ShaderPropertyData
{
    uint64_t unk00, unk08, unk10, unk18, unk20;
    uint32_t unk28;
    int lastRenderPassState;   // 0x2c
};

struct GeometryProperties
{
    uint64_t unk000, unk008, m_kName, m_spControllers, pExtra, m_pkParent, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t m_spCollisionObject, m_uFlags, uiUserData, unk118, unk120, unk128, unk130;
    ShaderPropertyData* shaderProperty;   // 0x138
};

enum VisitControl
{
    kVisit_Continue = 0
};

// Visitor of the geometry below an object: resets the render pass state kept in the shader property.
VisitControl DoInvalidateRenderPasses(GeometryProperties* apAVObject)
{
    if (apAVObject->shaderProperty)
        apAVObject->shaderProperty->lastRenderPassState = INT32_MAX;
    return kVisit_Continue;
}
}   // namespace ns_DoInvalidateRenderPasses

// @f4 0x1428229f0  bsshader/BSShaderUtil.cpp:2911
namespace ns_DoClearRenderPasses {
struct Object {
    char pad00[0x138];
    void* target;  // 138
};
void BSShaderProperty_ClearRenderPasses(void* target);

// Runs BSShaderProperty_ClearRenderPasses on the target at +0x138 when there is one; answers 0.
uint32_t DoClearRenderPasses(Object* apAVObject)
{
    void* pprop = apAVObject->target;
    if (pprop) {
        BSShaderProperty_ClearRenderPasses(pprop);
    }
    return BSVisit::Continue;
}
}   // namespace ns_DoClearRenderPasses

// @f4 0x142822a20  bsshader/BSShaderUtil.cpp:3176
namespace ns_CanObjectMerge {
class BSShaderProperty {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Type();
    virtual void Update();
    virtual void SetupGeometry();
    virtual void GetRenderPasses();
    virtual void GetRenderPasses_ShadowMapOrMask();
    virtual void GetRenderPasses_LocalMap();
    virtual void CreateVatsMaskRenderPass();
    virtual void GetNumberofPasses();
    virtual void GetRenderDepthPass();
    virtual void CanMerge();
    virtual void SetMaterialAlpha();
    virtual void QMaterialAlpha();
    virtual void GetRootName();
    virtual void ForEachTexture();
    virtual int32_t GetKind();  // slot 54
};
struct BSTriShape {
    char pad00[0x138];
    BSShaderProperty* target;  // 138
};

// True when the object exists and its target's kind (slot 54) is 8.
bool CanObjectMerge(const BSTriShape* apTrishape)
{
    if (!apTrishape) {
        return false;
    }
    return apTrishape->target->GetKind() == 8;
}
}   // namespace ns_CanObjectMerge

// @f4 0x142822a60  bsshader/BSShaderUtil.cpp:3197
namespace ns_BSGraphics_FillCanMergeStruct {
namespace BSGraphics {
class Texture;
enum Format { FORMAT_UNKNOWN = 0 };

class Renderer {
public:
  void GetTextureDimensions(Texture *apTexture, unsigned int &arWidth,
                            unsigned int &arHeight);
  Format GetTextureFormat(Texture *apTexture);
};
}

extern BSGraphics::Renderer BSGraphics_gRenderer;

class NiTexture {
public:
  char pad00[0x38];
  BSGraphics::Texture *pRendererTexture;
};

class BSShaderMaterial {
public:
  virtual ~BSShaderMaterial();
  virtual void Create();
  virtual void CopyMembers();
  virtual void ComputeCRC32();
  virtual void GetDefault();
  virtual int GetType() const;
  virtual void v6();
  virtual void ReceiveValuesFromRootMaterial();
  virtual void DoIsCopy();
  virtual void *GetDetailTexture() const;
  char pad08[0x48 - 0x08];
  NiTexture *spDiffuseTexture;
  NiTexture *spNormalTexture;
  NiTexture *spRimSoftLightingTexture;
  NiTexture *spSmoothSpecTexture;
  char pad68[0xc0 - 0x68];
  NiTexture *spEnvironmentTexture;
};

class BSShaderProperty {
public:
  char pad00[0x30];
  unsigned __int64 ulFlags;
  char pad38[0x58 - 0x38];
  BSShaderMaterial *pMaterial;
  bool GetFlag(unsigned __int64 auiFlag) const {
    return (ulFlags & auiFlag) > 0;
  }
};

class BSGeometry {
public:
  char pad00[0x138];
  BSShaderProperty *spShaderProperty;
  unsigned __int64 GetVertexDesc() const;
};

class BSTriShape : public BSGeometry {};

namespace BSGraphics {
struct CanMergeStruct {
  unsigned int uiWidth[5];
  unsigned int uiHeight[5];
  Format uiFormat[5];
  bool bDecal;
  bool bTwoSided;
  bool bGlowMap;
  bool bEnvMap;
  bool bVertexColor;
  bool bLookUpTexture;
  unsigned __int64 uiVertexDecl;
};

void FillCanMergeStruct(CanMergeStruct &arData, const BSTriShape &arGeom);
}

// src: PC_PDB_2019 0x142822a60
void BSGraphics::FillCanMergeStruct(CanMergeStruct &arData,
                                    const BSTriShape &arGeom) {
  BSShaderProperty *pShaderProp = arGeom.spShaderProperty;
  BSShaderMaterial *pMaterial = pShaderProp->pMaterial;
  NiTexture *pnitex[5] = {pMaterial->spDiffuseTexture,
                          pMaterial->spNormalTexture,
                          pMaterial->spSmoothSpecTexture, (NiTexture *)0};
  if (pMaterial->GetType() == 2)
    pnitex[3] = pMaterial->spEnvironmentTexture;
  for (unsigned int j = 0; j < 5; ++j) {
    if (pnitex[j]) {
      Texture *ptex = pnitex[j]->pRendererTexture;
      BSGraphics_gRenderer.GetTextureDimensions(ptex, arData.uiWidth[j],
                                         arData.uiHeight[j]);
      arData.uiFormat[j] = BSGraphics_gRenderer.GetTextureFormat(ptex);
    } else {
      arData.uiFormat[j] = FORMAT_UNKNOWN;
      arData.uiHeight[j] = 0;
      arData.uiWidth[j] = 0;
    }
  }
  arData.bDecal = pShaderProp->GetFlag(0x4000000);
  arData.bTwoSided = pShaderProp->GetFlag(0x1000000000);
  arData.bGlowMap = pShaderProp->GetFlag(0x4000000000) && pnitex[3];
  arData.bVertexColor = pShaderProp->GetFlag(0x2000000000);
  arData.bLookUpTexture = pShaderProp->GetFlag(0x10);
  arData.uiVertexDecl = arGeom.GetVertexDesc() & 0xf7fdfffff0ffff00;
  arData.bEnvMap = pMaterial->GetDetailTexture() != 0;
}
}   // namespace ns_BSGraphics_FillCanMergeStruct

// @f4 0x142822bf0  bsshader/BSShaderUtil.cpp:3395
// Zeroes a 0x1000-byte block and the trailing qword after it.
void* BSShaderUtil_CombineObjects_Bucket_ctor(void* self)
{
    memset(reinterpret_cast<char*>(self) + 0x1000, 0, 8);
    memset(self, 0, 0x1000);
    return self;
}

// @f4 0x142822ca0  bsshader/BSShaderUtil.cpp:3458
namespace ns_BSShaderUtil_lambda_e5d2ff3f_operator_call {
struct Buffer {
    char data[0x1000];
    uint32_t used;  // 1000
};
struct Context {
    void** apParent;  // 00
    uint8_t* aDetachGeometries;  // 08
};
void BSShaderUtil_CombineSortedObjects(void* target, Buffer* buffer, uint32_t used, uint8_t flag);

// Flushes the buffer to the target when it holds anything; answers 1.
uint32_t BSShaderUtil_lambda_e5d2ff3f_operator_call(Context* context, Buffer* arBucket)
{
    uint32_t used = arBucket->used;
    if (used) {
        BSShaderUtil_CombineSortedObjects(*context->apParent, arBucket, used, *context->aDetachGeometries);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSShaderUtil_lambda_e5d2ff3f_operator_call

// @f4 0x142822d00  bsshader/BSShaderUtil.cpp:3611
namespace ns_BSShaderUtil_lambda_b27fa9bd_operator_call {
namespace BSGraphics
{
    class Texture;
    enum Format : int;

    class Renderer
    {
    public:
        void GetTextureDimensions(Texture* texture, unsigned int& width,
                                  unsigned int& height, unsigned int& arraySize);
        Format GetTextureFormat(Texture* texture);
        static bool IsFormatSRGB(unsigned int format);
    };
}

extern "C" BSGraphics::Renderer BSGraphics_gRenderer;

namespace BSResource
{
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;

        FileID() : uiFile(0), uiExt(0) {}
    };

    struct ID : public FileID
    {
        unsigned int uiDir;

        ID() : uiDir(0) {}
    };
}

namespace BSTextureArray
{
    namespace StaticTexture
    {
        struct LoadDesc
        {
            BSResource::ID ID;
            unsigned int uiIndex;
            unsigned int uiPriority;
            bool bSuccess;

            static void* operator new[](size_t size)
            {
                return MemoryManager::Instance().Allocate(size, 0, false);
            }
        };
    }
}

template <class T>
struct BSStaticArray
{
    T* pData;
    unsigned int uiSize;
};

namespace BSCombinedTriShape
{
    struct TextureArrayDescription
    {
        BSStaticArray<unsigned int> TexIndicesA;
        BSTextureArray::StaticTexture::LoadDesc* pLoadDescs;
        unsigned int uiDescCount;
        unsigned int uiMipCount;
        bool bIsSrgb;
    };
}

struct lambda_b27fa9bdf2ab79b38a35d3cda3a059c4
{
    BSCombinedTriShape::TextureArrayDescription* Descs;
    BSGraphics::Texture** textures;
    unsigned int uiDescCount;
    void operator()(unsigned int aeTexType) const;
};

// src: PC_PDB_2019 0x142822d00
void lambda_b27fa9bdf2ab79b38a35d3cda3a059c4::operator()(unsigned int aeTexType) const
{
    BSCombinedTriShape::TextureArrayDescription& desc = Descs[aeTexType];
    unsigned int uiarrayWidth = 0;
    unsigned int uiarrayHeight = 0;
    BSGraphics_gRenderer.GetTextureDimensions(textures[aeTexType],
                                       uiarrayWidth, uiarrayHeight, desc.uiMipCount);
    desc.bIsSrgb = BSGraphics::Renderer::IsFormatSRGB(
        BSGraphics_gRenderer.GetTextureFormat(textures[aeTexType]));
    desc.pLoadDescs = new BSTextureArray::StaticTexture::LoadDesc[uiDescCount];
    for (unsigned int i = 0; i < uiDescCount; ++i) {
        BSTextureArray::StaticTexture::LoadDesc& loadDesc = desc.pLoadDescs[i];
        loadDesc.uiIndex = 0;
        loadDesc.uiPriority = 0;
        loadDesc.bSuccess = false;
    }
}
}   // namespace ns_BSShaderUtil_lambda_b27fa9bd_operator_call

// @f4 0x142822e70  bsshader/BSShaderUtil.cpp:3657
// Twelve-byte key: a 64-bit id kept as two 32-bit halves, plus a tag.
struct SplitKey {
    unsigned int uiFile;
    unsigned int uiExt;
    unsigned int uiDir;

    unsigned __int64 Id() const { return ((unsigned __int64)uiExt << 32) | uiFile; }
    void SetId(unsigned __int64 id)
    {
        uiFile = (unsigned int)id;
        uiExt = (unsigned int)(id >> 32);
    }
    bool operator==(const SplitKey& other) const
    {
        bool sameId = Id() == other.Id();
        bool sameTag = uiDir == other.uiDir;
        return sameId & sameTag;
    }
};

struct KeyEntry {
    SplitKey key;
    unsigned int index;
    unsigned int uses;
    unsigned int pad14;
};

struct KeyGroup {
    unsigned int* slots;
    void* pad08;
    KeyEntry* entries;
    unsigned int count;
    char pad1c[0xc];
};

void BSTextureSet_GetTextureFileID(void* context, unsigned int id, SplitKey* key);

struct KeyCollector {
    void* context;
    KeyGroup* groups;
    unsigned int* ids;
    void* pad18;
    unsigned int slot;

    void BSShaderUtil_lambda_2eb45f00_operator_call(unsigned int group);
};

// Reads the key for one group and stores its entry index in the group's current slot, adding a new entry when absent.
void KeyCollector::BSShaderUtil_lambda_2eb45f00_operator_call(unsigned int group)
{
    KeyGroup* target = &groups[group];
    SplitKey key;
    key.SetId(0);
    key.uiDir = 0;
    BSTextureSet_GetTextureFileID(context, ids[group], &key);
    unsigned int index = 0;
    for (; index < target->count; ++index) {
        if (key == target->entries[index].key) {
            break;
        }
    }
    target->slots[slot] = index;
    if (index == target->count) {
        KeyEntry* entry = &target->entries[index];
        entry->key.uiDir = key.uiDir;
        entry->key.SetId(key.Id());
        entry->index = index;
        entry->uses = 0;
        ++target->count;
    }
}

// @f4 0x142822fe0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSShaderUtil_lambda_eb0abfbb_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BSShaderUtil_lambda_eb0abfbb_operator_call(HandleOwner* owner, layout::BSResource_RHandleType_Entry_NiTexture* aHandle)
{
    void* entry = aHandle->pEntry;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiTexture((char*)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BSShaderUtil_lambda_eb0abfbb_operator_call

// @f4 0x142823060  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSShaderUtil_lambda_0694dcf1_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BSShaderUtil_lambda_0694dcf1_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_BSShaderUtil_lambda_0694dcf1_operator_call

// @f4 0x1428230f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSShaderUtil_lambda_96d4c346_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool BSShaderUtil_lambda_96d4c346_operator_call(void* context, void* const& aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSShaderUtil_lambda_96d4c346_operator_call

// @f4 0x142823110  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSShaderUtil_lambda_96d4c346_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSShaderUtil_lambda_96d4c346_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSShaderUtil_lambda_96d4c346_helper_func_cdecl

// @f4 0x142823160  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSShaderUtil_lambda_99804d48_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSShaderUtil_lambda_99804d48_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSShaderUtil_lambda_99804d48_operator_call

// @f4 0x1428231b0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSShaderUtil_lambda_99804d48_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x142823210  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_lambda_bebcec85 {
// src: PC_PDB_2019 0x142823210
// BSTObjectArena<Bucket, BSTObjectArenaScrapAlloc, 32>::ForEach: walks the arena's filled buckets and offers each of
// them to the functor until the functor asks to stop. BSShaderUtil::CombineObjects uses it to group the triangles of a
// node into buckets that share a key.


namespace BSContainer
{
enum ForEachResult
{
    kContinue = 1,
    kStop = 0
};
}

// Allocator base of the arena (the arena's own fields start at offset 8).

struct BSTObjectArenaBucket
{
    BSTriShape* pShapes[512];    // 0x0000: the shapes that share this bucket's key
    unsigned int uCount;         // 0x1000: how many of them are used
    unsigned int uKey;           // 0x1004: the key the bucket collects
};

// The functor CombineObjects hands to ForEach: remember the shape under the bucket with the matching key.
struct BucketMatchFunctor
{
    const unsigned int* pKey;
    BSTriShape* const* ppShape;
    bool* pbFound;

    BSContainer::ForEachResult operator()(BSTObjectArenaBucket& aBucket) const
    {
        if (aBucket.uKey == *pKey)
        {
            aBucket.pShapes[aBucket.uCount++] = *ppShape;
            *pbFound = true;
            return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
};

class BSTObjectArena : public BSTObjectArenaScrapAlloc
{
public:
    struct Page
    {
        BSTObjectArenaBucket cBuffer[32];   // 0x00000: 32 buckets of 0x1008 bytes
        Page* pNext;                         // 0x20100
    };

    Page* pHead;            // 0x08
    Page** ppTail;          // 0x10
    Page* pCurr;            // 0x18
    Page* pAvail;           // 0x20
    char* pCurrAddPos;      // 0x28
    char* pCurrHeadPos;     // 0x30: first bucket handed out
    unsigned int Size;      // 0x38: how many buckets are in use

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor const& aFunctor) const;
};

template <class Functor>
BSContainer::ForEachResult BSTObjectArena::ForEach(Functor const& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    Page* pPage = pHead;
    unsigned int uinumObj = Size;
    BSTObjectArenaBucket* pCurr = reinterpret_cast<BSTObjectArenaBucket*>(pCurrHeadPos);
    BSTObjectArenaBucket* pEnd = pPage->cBuffer + 32;

    while (uinumObj != 0)
    {
        --uinumObj;
        if (eResult != BSContainer::kContinue)
            break;

        eResult = aFunctor(*pCurr);

        ++pCurr;
        if (pCurr >= pEnd)
        {
            pPage = pPage->pNext;
            if (pPage)
            {
                pCurr = pPage->cBuffer;
                pEnd = pCurr + 32;
            }
        }
    }
    return eResult;
}

template BSContainer::ForEachResult BSTObjectArena::ForEach<BucketMatchFunctor>(BucketMatchFunctor const& aFunctor) const;
}   // namespace ns_BSTObjectArena_ForEach_lambda_bebcec85

// @f4 0x1428232b0  bscore/BSTObjectArena.h:401


struct UnkShapeBucket
{
    BSTriShape* shapes[0x200];
    uint32_t count;
    uint32_t unk1004;
};

struct UnkShapeBlock
{
    UnkShapeBucket cBuffer[0x20];
    UnkShapeBlock* pNext;
};

struct UnkShapeBucketList
{
    void* pScrapHeap;
    UnkShapeBlock* pHead;
    uint64_t ppTail;
    uint64_t pCurr;
    uint64_t pAvail;
    uint64_t pCurrAddPos;
    UnkShapeBucket* pCurrHeadPos;
    uint32_t Size;
};

struct UnkCombineContext
{
    NiNode** apParent;
    bool* aDetachGeometries;
};

uint32_t BSTObjectArena_ForEach_BSShaderUtil(UnkShapeBucketList* a_list, UnkCombineContext* a_context)
{
    UnkShapeBlock* block = a_list->pHead;
    uint32_t uinumObj = a_list->Size;
    UnkShapeBucket* it = a_list->pCurrHeadPos;
    UnkShapeBucket* end = block->cBuffer + 0x20;
    while (uinumObj) {
        --uinumObj;
        if (it->count) {
            BSShaderUtil::CombineSortedObjects(*a_context->apParent, it->shapes, it->count, *a_context->aDetachGeometries);
        }
        ++it;
        if (it >= end) {
            block = block->pNext;
            if (block) {
                it = block->cBuffer;
                end = block->cBuffer + 0x20;
            }
        }
    }
    return BSContainer::Continue;
}

// @f4 0x142823360  bsshader/BSFadeNode.h:318
namespace ns_BSFadeNode_ForEachGeometry_lambda_0e61fceb {
class BSShaderProperty
{
public:
    virtual void unknown000();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unknown018();
    virtual void unknown020();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Type();
    virtual void Update();
    virtual void SetupGeometry();
    virtual void GetRenderPasses();
    virtual void GetRenderPasses_ShadowMapOrMask();
    virtual void GetRenderPasses_LocalMap();
    virtual void CreateVatsMaskRenderPass();
    virtual void GetNumberofPasses();
    virtual void GetRenderDepthPass();
    virtual void CanMerge();
    virtual void SetMaterialAlpha();
    virtual void QMaterialAlpha();
    virtual void GetRootName();
    virtual void ForEachTexture(uint64_t value);
};

struct Intermediate
{
    uint8_t unknown000[0x138];
    BSShaderProperty* unknown138;
};

struct BSFadeNode_FlattenedGeometryData
{
    uint8_t unknown000[0x10];
    Intermediate* spGeometry;
    uint8_t unknown018[0x8];
};

struct BSFadeNode
{
    uint8_t unknown000[0x168];
    BSFadeNode_FlattenedGeometryData* kGeomArray_pBuffer;
    uint8_t CreateVatsMaskRenderPass[0x8];
    uint32_t kGeomArray_iSize;
    void ForEachGeometry(const uint64_t& value);
};

void BSFadeNode::ForEachGeometry(const uint64_t& aFunc)
{
    uint32_t count = kGeomArray_iSize;
    BSFadeNode_FlattenedGeometryData* last = 0;
    BSFadeNode_FlattenedGeometryData* first = last;
    if (count != 0)
    {
        first = kGeomArray_pBuffer;
        last = first + count;
    }
    for (BSFadeNode_FlattenedGeometryData* entry = first; entry != last; ++entry)
    {
        BSShaderProperty* target = entry->spGeometry->unknown138;
        if (target != 0)
            target->ForEachTexture(aFunc);
    }
}
}   // namespace ns_BSFadeNode_ForEachGeometry_lambda_0e61fceb

// @f4 0x1428233e0  bsresource/bsresourceentryqueue.h:275
// An entry waiting to be released.  src: PDB 1.10.155
struct ReleaseEntry {
    char payload[0x18];
    ReleaseEntry* pNext;
};

// One bucket: a non-reentrant spin lock and a singly linked queue.  src: PDB 1.10.155
struct EntryQueue {
    volatile long Lock;
    unsigned int reserved;
    ReleaseEntry* pHead;
    ReleaseEntry** ppTail;
};

// 512 buckets followed by the rotating step counter.  src: PDB 1.10.155
struct EntryBucketQueue {
    EntryQueue Buckets[512];
    volatile long uiStep;
};

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
    // src: PDB 1.10.155 EntryDBBase<...>::ReleaseEntry
    void __fastcall BSResource_EntryDBBase_ReleaseEntry_BSModelDB(void* database, ReleaseEntry* entry, unsigned int step);
}

// Drains one bucket of the release queue, releasing every entry it finds.  src: PDB 1.10.155
extern "C" void __fastcall BSResource_EntryBucketQueue_Process_lambda_096f9708(EntryBucketQueue* queue, void** database)
{
    unsigned int step;
    for (;;)
    {
        step = (unsigned int)queue->uiStep;
        long previous = (long)step;
        if (_InterlockedCompareExchange(&queue->uiStep, (long)((step + 1) & 0x1FF), previous) == previous)
            break;
    }

    EntryQueue* bucket = &queue->Buckets[step];
    ReleaseEntry* entry = nullptr;
    ReleaseEntry** head = &bucket->pHead;

    unsigned int spin;
    for (;;)
    {
        spin = 0;
        while (_InterlockedCompareExchange(&bucket->Lock, 1L, 0L) != 0L)
        {
            if (spin < 10000)
            {
                ++spin;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();

        ReleaseEntry* current = *head;
        unsigned char tookEntry = (unsigned char)(uintptr_t)current;
        if (current != nullptr)
        {
            entry = current;
            *head = current->pNext;
            current->pNext = nullptr;
            tookEntry = 1;
            if (*head == nullptr)
                bucket->ppTail = head;
        }
        _mm_mfence();
        _InterlockedExchange(&bucket->Lock, 0L);

        if (tookEntry == 0)
            break;

        BSResource_EntryDBBase_ReleaseEntry_BSModelDB(*database, entry, step);
    }
}

// @f4 0x1428234e0  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_8c53fafb {
struct BSResource_Entry {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t pStream;
    BSResource_Entry* pNext;
};

struct BSResource_EntryQueue {
    uint32_t Lock;
    uint32_t field_04;
    BSResource_Entry* pHead;
    BSResource_Entry** ppTail;

    bool PopHead(BSResource_Entry*& node) {
        BSResource_Entry* first = pHead;
        if (first == 0) {
            return false;
        }
        node = first;
        pHead = first->pNext;
        first->pNext = 0;
        return true;
    }
};

struct BSResource_EntryBucketQueue {
    BSResource_EntryQueue Buckets[64];
    uint32_t uiStep;
};

struct PoolOwner {
    void* target;
};

extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t milliseconds);
void BSResource_EntryDBBase_ReleaseEntry_BSTextureDB(void* target, BSResource_Entry* node, uint32_t index);

// Takes the next bucket in round-robin order, then drains its list one node at a time.
void BSResource_EntryBucketQueue_Process_lambda_8c53fafb(BSResource_EntryBucketQueue* pool, PoolOwner* aFunctor) {
    uint32_t index;
    do {
        index = pool->uiStep;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&pool->uiStep), (index + 1) & 0x3f, index) != index);

    BSResource_EntryQueue* bucket = &pool->Buckets[index];
    BSResource_Entry* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&bucket->Lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();

        bool popped = bucket->PopHead(node);
        if (popped && bucket->pHead == 0) {
            bucket->ppTail = &bucket->pHead;
        }

        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&bucket->Lock), 0);

        if (!popped) {
            break;
        }
        BSResource_EntryDBBase_ReleaseEntry_BSTextureDB(aFunctor->target, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_8c53fafb

// @f4 0x1428235d0  bsmain/bsnodevisitation.h:394
namespace ns_BSVisit_TraverseScenegraphAVObjects_DoEnableWeaponBlood {
struct TraversalVisitor;

int DoEnableWeaponBlood_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_DoEnableWeaponBlood(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int i = 0;
    int result = 0;
    if (apAVObject) {
        result = DoEnableWeaponBlood_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* pnode = apAVObject->GetChildren();
            if (pnode) {
                unsigned int icount = pnode->childCount;
                for (; i < icount && result != 1; ++i) {
                    TraversalNode* child = static_cast<TraversalNode*>(pnode->children[i]);
                    result = BSVisit_TraverseScenegraphAVObjects_DoEnableWeaponBlood(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_DoEnableWeaponBlood

// @f4 0x1428236a0  bsmain/bsnodevisitation.h:394
namespace ns_BSVisit_TraverseScenegraphAVObjects_DoSetAlphaTestRef {
struct Leaf;
struct Node;

class NiAVObject {
public:
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual Node* unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* IsGeometry();
};

struct Flags {
    uint8_t unk00[0x28];
    uint16_t flags;
    uint8_t value;
};

struct Leaf {
    uint8_t unk00[0x130];
    Flags* flags;
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** m_kChildren_m_pBase;
    uint16_t m_kChildren_m_usMaxSize;
    uint16_t m_kChildren_m_usSize;
};

struct DoSetAlphaTestRef {
    bool (*fpGeometryTest)(Leaf* leaf);
    uint8_t byte08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t BlendedGeomOnly;
};

int BSVisit_TraverseScenegraphAVObjects_DoSetAlphaTestRef(NiAVObject* apAVObject, DoSetAlphaTestRef* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->IsGeometry()) {
            if (Flags* flags = leaf->flags) {
                if (visitor->fpGeometryTest(leaf)) {
                    if (visitor->BlendedGeomOnly == 0 || (flags->flags & 1)) {
                        flags->flags |= 0x200;
                        flags->value = visitor->byte08;
                    }
                }
            }
        }
        if (Node* pnode = apAVObject->unk20()) {
            uint32_t icount = pnode->m_kChildren_m_usSize;
            for (uint32_t i = 0; i < icount; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = pnode->m_kChildren_m_pBase[i];
                result = BSVisit_TraverseScenegraphAVObjects_DoSetAlphaTestRef(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_DoSetAlphaTestRef

// @f4 0x142823770  bsmain/bsnodevisitation.h:394
namespace ns_BSVisit_TraverseScenegraphAVObjects_FindBloodDecalGeometryVisitor {
struct NiRTTI;
class NiNode;
class BSGeometry;
class NiTimeController;
class NiSwitchNode;
class NiSkinInstance;
class BSGraphicsGeometryData;



class NiObject : public NiRefObject { // src: RTTI
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual const NiNode* AsNodeConst() const;
    virtual NiNode* AsNode();
    virtual NiSwitchNode* AsSwitchNode();
    virtual BSFadeNode* AsFadeNode();
    virtual BSMultiBoundNode* AsMultiBoundNode();
    virtual BSGeometry* AsGeometry();
};

class NiObjectNET : public NiObject { // src: RTTI
public:
    const char* name;
    NiTimeController* controller;
    NiExtraData** extraData;
};

class NiAVObject : public NiObjectNET { // src: RTTI
public:
    NiNode* parent;
    NiTransform local;
    NiTransform world;
    NiTransform previousWorld;
    NiBound worldBound;
    NiCollisionObject* collisionObject;
    uint64_t flags;
    uintptr_t userData;
    uint32_t lastUpdate;
    uint32_t updateFlags;
};

template <class T>
class NiPointer { // src: RTTI
public:
    T* m_pObject;
};

template <class T>
class NiTObjectArray { // src: RTTI
public:
    virtual ~NiTObjectArray();

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

class NiNode : public NiAVObject { // src: RTTI
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

class BSShaderProperty : public NiObjectNET { // src: RTTI
public:
    float alpha;
    uint32_t lastRenderPassState;
    uint64_t flags;
};

class BSGeometry : public NiAVObject { // src: RTTI
public:
    BSGraphicsGeometryData* geometryData;
    NiAlphaProperty* alphaProperty;
    NiSkinInstance* skinInstance;
    BSShaderProperty* shaderProperty;
};

enum VisitResult { // src: reasoned from the traversal control flow
    kContinue,
    kStop,
    kSkipChildren,
};

// src: reasoned from the shader test and scene traversal
VisitResult FindGeometryByShaderFlags(NiAVObject* apAVObject, NiAVObject*& visitor)
{
    const uint64_t decalFlag = 1ULL << 26;
    const uint64_t secondaryShaderFlag = 1ULL << 49;
    VisitResult econtrol = kContinue;
    if (apAVObject) {
        BSGeometry* geometry = apAVObject->AsGeometry();
        if (geometry && geometry->shaderProperty) {
            const uint64_t flags = geometry->shaderProperty->flags;
            if ((flags & decalFlag) > 0 || (flags & secondaryShaderFlag) > 0) {
                visitor = apAVObject;
            }
        }


        econtrol = visitor ? kStop : kContinue;
        if (econtrol == kSkipChildren) {
            econtrol = kContinue;
        } else {
            NiNode* pnode = apAVObject->AsNode();
            if (pnode) {
                const uint32_t icount = pnode->m_kChildren.m_usSize;
                for (uint32_t childIndex = 0; childIndex < icount; ++childIndex) {
                    if (econtrol == kStop) {
                        break;
                    }
                    NiAVObject* child = pnode->m_kChildren.m_pBase[childIndex].m_pObject;
                    econtrol = FindGeometryByShaderFlags(child, visitor);
                }
            }
        }
    }

    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_FindBloodDecalGeometryVisitor

// @f4 0x142823850  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_BSVisitControl {
struct SceneNode;
struct SceneGeometry;

// A scene-graph object with the type-cast virtuals at slots 4 (node) and 8 (geometry).
struct NiAVObject
{
	virtual void Unk00();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void Unk03();
	virtual SceneNode* IsNode();
	virtual void IsSwitchNode();
	virtual void IsFadeNode();
	virtual void IsMultiBoundNode();
	virtual SceneGeometry* IsGeometry();
};

struct SceneObjectArray
{
	NiAVObject** m_pBase;
	unsigned short m_usMaxSize;
	unsigned short m_usSize;
};

struct SceneNode
{
	void* m_vtable;
	unsigned long long m_unk008;
	unsigned long long m_kName;
	unsigned long long m_spControllers;
	unsigned long long pExtra;
	unsigned long long m_pkParent;
	unsigned long long m_unk030;
	unsigned long long m_unk038;
	unsigned long long m_unk040;
	unsigned long long m_unk048;
	unsigned long long m_unk050;
	unsigned long long m_unk058;
	unsigned long long m_unk060;
	unsigned long long m_unk068;
	unsigned long long m_unk070;
	unsigned long long m_unk078;
	unsigned long long m_unk080;
	unsigned long long m_unk088;
	unsigned long long m_unk090;
	unsigned long long m_unk098;
	unsigned long long m_unk0A0;
	unsigned long long m_unk0A8;
	unsigned long long m_unk0B0;
	unsigned long long m_unk0B8;
	unsigned long long m_unk0C0;
	unsigned long long m_unk0C8;
	unsigned long long m_unk0D0;
	unsigned long long m_unk0D8;
	unsigned long long m_unk0E0;
	unsigned long long m_unk0E8;
	unsigned long long m_unk0F0;
	unsigned long long m_unk0F8;
	unsigned long long m_spCollisionObject;
	unsigned long long m_uFlags;
	unsigned long long uiUserData;
	unsigned long long m_unk118;
	unsigned long long m_unk120;
	SceneObjectArray m_children;
};

typedef int (*GeometryVisitor)(SceneGeometry* a_geometry);

// Visits every geometry under an object until the visitor returns 1.
int BSVisit_TraverseScenegraphGeometries_BSVisitControl(NiAVObject* apAVObject, GeometryVisitor visitor)
{
	int econtrol = BSVisit::Continue;
	if (apAVObject)
	{
		SceneGeometry* pgeom = apAVObject->IsGeometry();
		if (pgeom)
		{
			econtrol = visitor(pgeom);
		}
		else
		{
			SceneNode* pnode = apAVObject->IsNode();
			if (pnode)
			{
				unsigned int icount = pnode->m_children.m_usSize;
				for (unsigned int i = 0; i < icount && econtrol != BSVisit::Stop; ++i)
				{
					NiAVObject* child = pnode->m_children.m_pBase[i];
					econtrol = BSVisit_TraverseScenegraphGeometries_BSVisitControl(child, visitor);
				}
			}
		}
	}
	return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_BSVisitControl

// @f4 0x142823900  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_053cdb09 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* IsGeometry();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** m_kChildren_m_pBase;    // 0x128
    uint16_t m_kChildren_m_usMaxSize;              // 0x130
    uint16_t m_kChildren_m_usSize;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BSShaderUtil_lambda_053cdb09_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_053cdb09(NiAVObject* apAVObject, void* visitor)
{
    int econtrol = BSVisit::Continue;
    if (apAVObject) {
        if (Leaf* pgeom = apAVObject->IsGeometry()) {
            econtrol = BSShaderUtil_lambda_053cdb09_operator_call(visitor, pgeom);
        } else if (Node* pnode = apAVObject->IsNode()) {
            uint32_t icount = pnode->m_kChildren_m_usSize;
            for (uint32_t i = 0; i < icount; ++i) {
                if (econtrol == BSVisit::Stop)
                    break;
                NiAVObject* child = pnode->m_kChildren_m_pBase[i];
                econtrol = BSVisit_TraverseScenegraphGeometries_lambda_053cdb09(child, visitor);
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_053cdb09

// @f4 0x1428239c0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_d171ebc8 {
class NiNode;
class BSGeometry;
class NiTimeController;





class NiObject : public NiRefObject {
public:
    virtual void GetRTTI();
    virtual void IsNodeConst();
    virtual NiNode* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    unsigned __int64 m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class NiNode : public NiAVObject {
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

class NiShadeProperty {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Type();
    virtual void Update();
    virtual void SetupGeometry();
    virtual void GetRenderPasses();
    virtual void GetRenderPasses_ShadowMapOrMask();
    virtual void GetRenderPasses_LocalMap();
    virtual void CreateVatsMaskRenderPass();
    virtual void GetNumberofPasses();
    virtual void GetRenderDepthPass();
    virtual void CanMerge();
    virtual void SetMaterialAlpha();
    virtual void QMaterialAlpha();
    virtual void GetRootName();
    virtual void Apply(void* apData);
};

class BSGeometry : public NiAVObject {
public:
    NiBound kModelBound;
    NiPointer<NiShadeProperty> m_spEffectState;
    NiPointer<NiShadeProperty> m_spShaderProperty;
};

namespace BSVisit {

enum BSVisitControl {
    BSVISIT_CONTINUE = 0,
    BSVISIT_STOP = 1
};

struct GeometryVisitor {
    void* f;
    BSVisitControl operator()(BSGeometry* apGeometry) const
    {
        NiShadeProperty* pProperty = apGeometry->m_spShaderProperty;
        if (pProperty)
            pProperty->Apply(f);
        return BSVISIT_CONTINUE;
    }
};

// src: PC_PDB_2019 0x1428239c0
BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, const GeometryVisitor& visitor)
{
    BSVisitControl econtrol = BSVISIT_CONTINUE;
    if (apAVObject) {
        BSGeometry* pgeom = apAVObject->IsGeometry();
        if (pgeom) {
            econtrol = visitor(pgeom);
        } else {
            NiNode* pnode = apAVObject->IsNode();
            if (pnode) {
                unsigned int icount = pnode->m_kChildren.m_usSize;
                for (unsigned int i = 0; i < icount && econtrol != BSVISIT_STOP; ++i)
                    econtrol = TraverseScenegraphGeometries(pnode->m_kChildren.m_pBase[i], visitor);
            }
        }
    }
    return econtrol;
}

}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_d171ebc8

// @f4 0x142823a80  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_DoGetEditorAlphaTestRef {
namespace BSVisit
{
    enum BSVisitControl
    {
        BSVISIT_CONTINUE = 0,
        BSVISIT_STOP = 1
    };
}

class NiNode;
class BSGeometry;

class BSShaderProperty
{
public:
    unsigned char pad00[0x28];
    unsigned short usFlags;
    unsigned char ucAlphaTestRef;
    bool GetFlag15() const { return ((usFlags >> 15) & 1) != 0; }
};

class NiAVObject
{
public:
    virtual void V00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void V03();
    virtual NiNode* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

class NiNode : public NiAVObject
{
public:
    unsigned char pad08[0x120];
    NiAVObject** m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned int GetArrayCount() const { return m_usSize; }
    NiAVObject* GetAt(unsigned int i) const { return m_pBase[i]; }
};

class BSGeometry : public NiAVObject
{
public:
    unsigned char pad08[0x128];
    BSShaderProperty* m_pShaderProperty;
};

class DoGetEditorAlphaTestRef
{
public:
    short sAlphaTestRef;
    BSVisit::BSVisitControl operator()(BSGeometry* apGeom)
    {
        BSVisit::BSVisitControl eResult = BSVisit::BSVISIT_CONTINUE;
        BSShaderProperty* p = apGeom->m_pShaderProperty;
        if (p && p->GetFlag15()) {
            sAlphaTestRef = p->ucAlphaTestRef;
            eResult = BSVisit::BSVISIT_STOP;
        }
        return eResult;
    }
};

namespace BSVisit
{
    template <class T>
    BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, T& visitor)
    {
        BSVisitControl econtrol = BSVISIT_CONTINUE;
        if (apAVObject) {
            BSGeometry* pgeom = apAVObject->IsGeometry();
            if (pgeom) {
                econtrol = visitor(pgeom);
            } else {
                NiNode* pnode = apAVObject->IsNode();
                if (pnode) {
                    unsigned int icount = pnode->GetArrayCount();
                    for (unsigned int i = 0; i < icount && econtrol != BSVISIT_STOP; ++i)
                        econtrol = TraverseScenegraphGeometries(pnode->GetAt(i), visitor);
                }
            }
        }
        return econtrol;
    }

    // src: PC_PDB_2019 0x142823a80
    template BSVisitControl TraverseScenegraphGeometries<DoGetEditorAlphaTestRef>(NiAVObject*, DoGetEditorAlphaTestRef&);
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_DoGetEditorAlphaTestRef

// @f4 0x142823b50  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_DoSetProjectedUVColor {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* IsGeometry();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** m_kChildren_m_pBase;    // 0x128
    uint16_t m_kChildren_m_usMaxSize;              // 0x130
    uint16_t m_kChildren_m_usSize;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int DoSetProjectedUVColor_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_DoSetProjectedUVColor(NiAVObject* apAVObject, void* visitor)
{
    int econtrol = BSVisit::Continue;
    if (apAVObject) {
        if (Leaf* pgeom = apAVObject->IsGeometry()) {
            econtrol = DoSetProjectedUVColor_operator_call(visitor, pgeom);
        } else if (Node* pnode = apAVObject->IsNode()) {
            uint32_t icount = pnode->m_kChildren_m_usSize;
            for (uint32_t i = 0; i < icount; ++i) {
                if (econtrol == BSVisit::Stop)
                    break;
                NiAVObject* child = pnode->m_kChildren_m_pBase[i];
                econtrol = BSVisit_TraverseScenegraphGeometries_DoSetProjectedUVColor(child, visitor);
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_DoSetProjectedUVColor

// @f4 0x142823c10  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_DoSetProjectedUVData {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* IsGeometry();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** m_kChildren_m_pBase;    // 0x128
    uint16_t m_kChildren_m_usMaxSize;              // 0x130
    uint16_t m_kChildren_m_usSize;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int DoSetProjectedUVData_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_DoSetProjectedUVData(NiAVObject* apAVObject, void* visitor)
{
    int econtrol = BSVisit::Continue;
    if (apAVObject) {
        if (Leaf* pgeom = apAVObject->IsGeometry()) {
            econtrol = DoSetProjectedUVData_operator_call(visitor, pgeom);
        } else if (Node* pnode = apAVObject->IsNode()) {
            uint32_t icount = pnode->m_kChildren_m_usSize;
            for (uint32_t i = 0; i < icount; ++i) {
                if (econtrol == BSVisit::Stop)
                    break;
                NiAVObject* child = pnode->m_kChildren_m_pBase[i];
                econtrol = BSVisit_TraverseScenegraphGeometries_DoSetProjectedUVData(child, visitor);
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_DoSetProjectedUVData

// @f4 0x142823cd0  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_DoSetProjectedUVParams {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* IsGeometry();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** m_kChildren_m_pBase;    // 0x128
    uint16_t m_kChildren_m_usMaxSize;              // 0x130
    uint16_t m_kChildren_m_usSize;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int DoSetProjectedUVParams_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_DoSetProjectedUVParams(NiAVObject* apAVObject, void* visitor)
{
    int econtrol = BSVisit::Continue;
    if (apAVObject) {
        if (Leaf* pgeom = apAVObject->IsGeometry()) {
            econtrol = DoSetProjectedUVParams_operator_call(visitor, pgeom);
        } else if (Node* pnode = apAVObject->IsNode()) {
            uint32_t icount = pnode->m_kChildren_m_usSize;
            for (uint32_t i = 0; i < icount; ++i) {
                if (econtrol == BSVisit::Stop)
                    break;
                NiAVObject* child = pnode->m_kChildren_m_pBase[i];
                econtrol = BSVisit_TraverseScenegraphGeometries_DoSetProjectedUVParams(child, visitor);
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_DoSetProjectedUVParams

// @f4 0x142823d90  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_RetrieveShadowFlagFunctor {
struct Node;
struct Geometry;

class NiAVObject {
public:
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual Node* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Geometry* IsGeometry();
};

struct FlagsHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t m_spControllers;
    uint64_t pExtra;
    uint64_t unk28;
    uint64_t flags;
};

struct Geometry {
    uint8_t unk00[0x138];
    FlagsHolder* holder;
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** m_kChildren_m_pBase;
    uint16_t m_kChildren_m_usMaxSize;
    uint16_t m_kChildren_m_usSize;
};

struct RetrieveShadowFlagFunctor {
    uint8_t bShadowReceiverFound;
    uint8_t bShadowCasterFound;
};

// src: PC_PDB_2019 0x142823d90
int BSVisit_TraverseScenegraphGeometries_RetrieveShadowFlagFunctor(NiAVObject* apAVObject, RetrieveShadowFlagFunctor* visitor)
{
    int result = 0;

    if (apAVObject) {
        if (Geometry* pgeom = apAVObject->IsGeometry()) {
            uint64_t flags = pgeom->holder->flags;
            if (!((flags & 0x4000000) > 0 || (flags & 0x8000000) > 0)) {
                visitor->bShadowCasterFound |= (flags & 0x200) > 0;
            }
            if (visitor->bShadowReceiverFound != 0 && visitor->bShadowCasterFound != 0)
                return BSVisit::Stop;
        } else if (Node* pnode = apAVObject->IsNode()) {
            uint32_t icount = pnode->m_kChildren_m_usSize;
            uint32_t i = 0;
            for (; i < icount; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = pnode->m_kChildren_m_pBase[i];
                result = BSVisit_TraverseScenegraphGeometries_RetrieveShadowFlagFunctor(child, visitor);
            }
        }
    }

    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_RetrieveShadowFlagFunctor

// @f4 0x142823e60  bscore/BSScrapArray.inl:48
namespace ns_BSScrapArray_BSGraphics_TriShape_ctor {
void BSTArray_BSGraphics_TriShape_BSScrapArrayAllocator_ctor(void* apThis);

void* BSScrapArray_BSGraphics_TriShape_ctor(void* apThis)
{
	BSTArray_BSGraphics_TriShape_BSScrapArrayAllocator_ctor(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_BSGraphics_TriShape_ctor

// @f4 0x142823e90  bscore/BSTArray.inl:72
namespace ns_BSTArray_BSGraphics_TriShape_BSScrapArrayAllocator_ctor {
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSTArray of 8-byte items on the scrap heap.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    ScrapPointerArray* BSTArray_BSGraphics_TriShape_BSScrapArrayAllocator_ctor(uint32_t capacity, uint32_t count);
};

ScrapPointerArray* ScrapPointerArray::BSTArray_BSGraphics_TriShape_BSScrapArrayAllocator_ctor(uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    allocator.heap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    if (BSTArrayBase_InitialReserve(&base, functor, aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize, 8) && aiInitialSize != 0) {
        base.size = aiInitialSize;
    }
    return this;
}
}   // namespace ns_BSTArray_BSGraphics_TriShape_BSScrapArrayAllocator_ctor

// @f4 0x142823f20  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_BSShaderUtil {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BSShaderUtil(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BSShaderUtil

// @f4 0x142824090
namespace ns_BSScrapArray_BSGraphics_TriShape_dtor {
struct BSGraphics_TriShape;  // BSGraphics::TriShape
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSGraphics::TriShape*, BSScrapArrayAllocator>
struct BSGraphics_TriShapePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSGraphics_TriShape_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSGraphics_TriShapePtrArrayScrap::BSScrapArray_BSGraphics_TriShape_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSGraphics_TriShape_dtor

// @f4 0x1428240c0  bscore/bsstaticarray.h:136
namespace ns_BSStaticArray_unsigned_int_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSStaticArray_unsigned_int_dtor(layout::BSStaticArray_unsigned_int* apArg1)
{
    void* obj = apArg1->pElements;
    if (obj != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
        apArg1->pElements = nullptr;
    }
}
}   // namespace ns_BSStaticArray_unsigned_int_dtor

// @f4 0x142824120  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSGraphics_TriShape_BSScrapArrayAllocator_dtor {
void BSScrapArrayAllocator_Deallocate(void* array);
void BSTArrayBase_dtor(void* base);

// src: REASONED; Releases the small array storage and base.
void BSTArray_BSGraphics_TriShape_BSScrapArrayAllocator_dtor(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        BSScrapArrayAllocator_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x18);
}
}   // namespace ns_BSTArray_BSGraphics_TriShape_BSScrapArrayAllocator_dtor

// @f4 0x142824150  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSShaderUtil {
// One 0x1008-byte queue element.
struct QueueItem {
    uint8_t data[0x1008];
};

// A block of 32 elements; the link to the next block is stored right after the last element.
struct QueueBlock {
    QueueItem cBuffer[32];

    QueueItem* End() { return cBuffer + 32; }
    QueueBlock*& Next() { return *(QueueBlock**)End(); }
};

// A FIFO queue stored in a chain of blocks, with a list of spare blocks.
struct BlockQueue {
    void* pScrapHeap;
    QueueBlock* pHead;
    QueueBlock** ppTail;
    QueueBlock* pCurr;
    QueueBlock* pAvail;
    QueueItem* pCurrAddPos;
    QueueItem* pCurrHeadPos;
    uint32_t Size;

    // Unlinks and frees the first block; the next block's start becomes the front.
    void PopBlock()
    {
        QueueBlock* next = pHead->Next();
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        BSTObjectArenaScrapAlloc_Deallocate(pHead);
        pHead = next;
    }

    void BSTObjectArenaScrapAlloc_Deallocate(QueueBlock* block);
    void BSTObjectArenaScrapAllocBase_dtor();
    void BSTObjectArena_dtor_BSShaderUtil();
};

// Empties the queue: drops every element, frees the used blocks and the spare ones, then finishes with BSTObjectArenaScrapAllocBase_dtor.
void BlockQueue::BSTObjectArena_dtor_BSShaderUtil()
{
    while (Size != 0) {
        QueueBlock* block = pHead;
        ++pCurrHeadPos;
        QueueItem* end = block->End();
        if (pCurrHeadPos >= end) {
            QueueBlock* next = *(QueueBlock**)end;
            if (block == pCurr) {
                pCurrAddPos = 0;
                pCurrHeadPos = 0;
                ppTail = &pHead;
                pCurr = 0;
            } else {
                pCurrHeadPos = next->cBuffer;
            }
            BSTObjectArenaScrapAlloc_Deallocate(block);
            pHead = next;
        }
        --Size;
    }
    while (pHead)
        PopBlock();
    pCurr = 0;
    pCurrAddPos = 0;
    pCurrHeadPos = 0;
    ppTail = &pHead;
    while (pAvail) {
        QueueBlock* next = pAvail->Next();
        BSTObjectArenaScrapAlloc_Deallocate(pAvail);
        pAvail = next;
    }
    BSTObjectArenaScrapAllocBase_dtor();
}
}   // namespace ns_BSTObjectArena_dtor_BSShaderUtil

// @f4 0x142824260
namespace ns_BSCombinedTriShape_TextureArrayDescription_dtor {
struct TextureArrayDescription { layout::BSStaticArray_unsigned_int TexIndicesA; };   // the members used here

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSCombinedTriShape_TextureArrayDescription_dtor(TextureArrayDescription* apArg1)
{
    void* obj = apArg1->TexIndicesA.pElements;
    if (obj != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
        apArg1->TexIndicesA.pElements = nullptr;
    }
}
}   // namespace ns_BSCombinedTriShape_TextureArrayDescription_dtor

// @f4 0x1428242c0
namespace ns_BSCombinedTriShape_TextureArrayInfo_dtor {
struct TextureArrayDescription {
    void* data;
    unsigned char reserved[32];
};

struct TextureArrayInfo {
    TextureArrayDescription Descs[5];
};

extern "C" void MemoryManager_Deallocate(void* manager, void* block, bool discard);
extern "C" void MemoryManager_UpdateInitState(char* manager, unsigned int* fence);

extern unsigned char MemoryManager_Instance_cbuffer[1];
extern unsigned int MemoryManager_Instance_uiinitFence;

void BSCombinedTriShape_TextureArrayInfo_dtor(TextureArrayInfo* info)
{
    TextureArrayDescription* desc = info->Descs + 5;
    for (int i = 4; i >= 0; --i) {
        --desc;
        void* block = desc->data;
        if (block) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(reinterpret_cast<char*>(MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, false);
            desc->data = 0;
        }
    }
}
}   // namespace ns_BSCombinedTriShape_TextureArrayInfo_dtor

// @f4 0x142824390  bsshader/BSShaderUtil.cpp:2313
namespace ns_DoEnableWeaponBlood_operator_call {
// src: PC_PDB_2019 0x142824390
// BSVisit::BSVisitControl DoEnableWeaponBlood::operator()(NiAVObject* apAVObject)

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVISIT_CONTINUE = 0,
        BSVISIT_STOP = 1
    };
}

class NiRTTI;
class BSGeometry;

class NiAVObject
{
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

class BSShaderProperty
{
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    void SetFlag(unsigned int auiFlag, bool abValue);
    bool GetFlag(unsigned int auiFlag) const { return (ulFlags & (1ull << auiFlag)) > 0; }

    char pad08[0x2c - 8];
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
};

struct BSGeometryRendererData
{
    char pad00[0x28];
    unsigned short usFlags;
};

class BSGeometry
{
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled(bool abEnabled);

    char pad08[0x130 - 8];
    BSGeometryRendererData* pRendererData;
    BSShaderProperty* pShaderProperty;
};

extern NiRTTI BSLightingShaderProperty_ms_RTTI;

struct DoEnableWeaponBlood
{
    unsigned int uiFlag;
    bool bEnabled;

    BSVisit::BSVisitControl operator()(NiAVObject* apAVObject);
};

BSVisit::BSVisitControl DoEnableWeaponBlood::operator()(NiAVObject* apAVObject)
{
    BSGeometry* pgeom = apAVObject->IsGeometry();
    if (pgeom)
    {
        BSShaderProperty* pprop = pgeom->pShaderProperty;
        if (pprop && pprop->GetFlag(uiFlag) && !pprop->GetFlag(35))
        {
            pgeom->SetAppCulled(!bEnabled);
            pprop->SetFlag(0x31, true);
            BSGeometryRendererData* pRendererData = pgeom->pRendererData;
            if (pRendererData && pprop->GetRTTI() == &BSLightingShaderProperty_ms_RTTI)
                pRendererData->usFlags &= 0xfe01;
            pgeom->pShaderProperty->iLastRenderPassState = 0x7fffffff;
        }
    }
    return BSVisit::BSVISIT_CONTINUE;
}
}   // namespace ns_DoEnableWeaponBlood_operator_call

// @f4 0x142824490  bsshader/BSShaderUtil.cpp:2431
namespace ns_DoSetAlphaTestRef_operator_call {
namespace BSVisit {
enum BSVisitControl {
    BSVisitControl_Continue = 0
};
}

struct NiAVObject;

struct NiAVObjectVtbl {
    uint8_t pad00[0x40];
    NiAVObject* (*GetParent)(NiAVObject* object);
};

struct NiAVObject {
    NiAVObjectVtbl* vtable;
    uint8_t pad08[0x128];
    NiAVObject* geometryData;
};

class DoSetAlphaTestRef {
public:
    bool (*fpGeometryTest)(NiAVObject* object);
    uint8_t uiRef;
    uint8_t pad09[3];
    bool BlendedGeomOnly;

    BSVisit::BSVisitControl operator()(NiAVObject* apAVObject);
};

// src: PC_PDB_2019 0x142824490
BSVisit::BSVisitControl DoSetAlphaTestRef::operator()(NiAVObject* apAVObject)
{
    NiAVObject* pgeom = apAVObject->vtable->GetParent(apAVObject);
    if (pgeom) {
        NiAVObject* pprop = *(NiAVObject**)((uint8_t*)pgeom + 0x130);
        if (pprop && fpGeometryTest(pgeom) && (!BlendedGeomOnly || (*(uint16_t*)((uint8_t*)pprop + 0x28) & 1))) {
            *(uint16_t*)((uint8_t*)pprop + 0x28) |= 0x200;
            *(uint8_t*)((uint8_t*)pprop + 0x2a) = uiRef;
        }
    }
    return BSVisit::BSVisitControl_Continue;
}
}   // namespace ns_DoSetAlphaTestRef_operator_call

// @f4 0x1428244f0  bsshader/BSShaderUtil.cpp:2778
namespace ns_DoSetProjectedUVColor_operator_call {
class NiObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t GetRTTI() = 0;
};
class DispatchInterface_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t GetRTTI() = 0;
};

extern unsigned char BSLightingShaderProperty_ms_RTTI[];
extern unsigned char BSGrassShaderProperty_ms_RTTI[];

uint32_t DoSetProjectedUVColor_operator_call(uint64_t arg1, uint64_t apAVObject)
{
    const uint64_t pprop = *reinterpret_cast<const uint64_t*>(apAVObject + 0x138);
    if (pprop == 0) {
        return BSVisit::Continue;
    }
    const uint64_t callResult1 = reinterpret_cast<NiObject*>(pprop)->GetRTTI();
    if (callResult1 == reinterpret_cast<uintptr_t>(BSLightingShaderProperty_ms_RTTI)) {
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value4);
        *reinterpret_cast<uint32_t*>(pprop + 0x80) = value5;
        const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value4 + 0x4);
        *reinterpret_cast<uint32_t*>(pprop + 0x84) = value7;
        const uint32_t value9 = *reinterpret_cast<const uint32_t*>(value4 + 0x8);
        *reinterpret_cast<uint32_t*>(pprop + 0x88) = value9;
        const uint32_t value11 = *reinterpret_cast<const uint32_t*>(value4 + 0xc);
        *reinterpret_cast<uint32_t*>(pprop + 0x8c) = value11;
        return BSVisit::Continue;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(pprop);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_34*>(pprop)->GetRTTI();
    if (callResult2 != reinterpret_cast<uintptr_t>(BSGrassShaderProperty_ms_RTTI)) {
        return BSVisit::Continue;
    }
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value6);
    *reinterpret_cast<uint32_t*>(pprop + 0x80) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(value6 + 0x4);
    *reinterpret_cast<uint32_t*>(pprop + 0x84) = value9;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(value6 + 0x8);
    *reinterpret_cast<uint32_t*>(pprop + 0x88) = value11;
    const uint32_t value13 = *reinterpret_cast<const uint32_t*>(value6 + 0xc);
    *reinterpret_cast<uint32_t*>(pprop + 0x8c) = value13;
    return BSVisit::Continue;
}
}   // namespace ns_DoSetProjectedUVColor_operator_call

// @f4 0x142824570  bsshader/BSShaderUtil.cpp:2823
namespace ns_DoSetProjectedUVData_operator_call {
extern unsigned char BSLightingShaderProperty_ms_RTTI[];  // BSLightingShaderProperty::ms_RTTI  // src: PDB 1.10.155
extern unsigned char BSGrassShaderProperty_ms_RTTI[];  // BSGrassShaderProperty::ms_RTTI  // src: PDB 1.10.155

void BSShaderProperty_SetFlag(void* apProperty, int aFlag, bool aEnable);  // BSShaderProperty::SetFlag  // src: PDB 1.10.155


struct BSLightingShaderProperty
{
    virtual void v0() {}
    virtual void v1() {}
    virtual const unsigned char* GetRTTI() const { return nullptr; }  // vtable slot 2, +0x10
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void v14() {}
    virtual void v15() {}
    virtual void v16() {}
    virtual void v17() {}
    virtual void v18() {}
    virtual void v19() {}
    virtual void v20() {}
    virtual void v21() {}
    virtual void v22() {}
    virtual void v23() {}
    virtual void v24() {}
    virtual void v25() {}
    virtual void v26() {}
    virtual void v27() {}
    virtual void v28() {}
    virtual void v29() {}
    virtual void v30() {}
    virtual void v31() {}
    virtual void v32() {}
    virtual void v33() {}
    virtual void v34() {}
    virtual void v35() {}
    virtual void v36() {}
    virtual void v37() {}
    virtual void v38() {}
    virtual void v39() {}
    virtual void v40() {}
    virtual void v41() {}
    virtual bool SetupGeometry(void* apAVObject) {}  // vtable slot 42, +0x150

    char pad[0x68];
    float projectedUVParams[4];  // 0x70
    float projectedUVColor[4];   // 0x80
};

struct NiUpdateDataLike
{
    char pad[0x138];
    BSLightingShaderProperty* shaderProperty;  // 0x138
};

struct DoSetProjectedUVData
{
    const NiColorA* rParams;  // 0  // src: PDB 1.10.155
    const NiColorA* rColor;   // 8  // src: PDB 1.10.155
};

int DoSetProjectedUVData_operator_call(DoSetProjectedUVData* apThis, NiUpdateDataLike* apAVObject)  // DoSetProjectedUVData::operator()  // src: PDB 1.10.155
{
    BSLightingShaderProperty* property = apAVObject->shaderProperty;
    if (property != nullptr && (property->GetRTTI() == BSLightingShaderProperty_ms_RTTI || property->GetRTTI() == BSGrassShaderProperty_ms_RTTI))
    {
        BSShaderProperty_SetFlag(property, 23, true);
        const NiColorA* params = apThis->rParams;
        property->projectedUVParams[0] = params->r;
        property->projectedUVParams[1] = params->g;
        property->projectedUVParams[2] = params->b;
        property->projectedUVParams[3] = params->a;
        const NiColorA* color = apThis->rColor;
        property->projectedUVColor[0] = color->r;
        property->projectedUVColor[1] = color->g;
        property->projectedUVColor[2] = color->b;
        property->projectedUVColor[3] = color->a;
        property->SetupGeometry(apAVObject);
    }
    return BSVisit::Continue;
}
}   // namespace ns_DoSetProjectedUVData_operator_call

// @f4 0x142824640  bsshader/BSShaderUtil.cpp:2735
namespace ns_DoSetProjectedUVParams_operator_call {


extern const NiRTTI BSLightingShaderProperty_ms_RTTI; // the RTTI of the first matching property class
extern const NiRTTI BSGrassShaderProperty_ms_RTTI; // the RTTI of the second matching property class

// src: reasoned (a shader property; GetRTTI is slot 2)
class Property_14282464
{
public:
    virtual void          Unk00();
    virtual void          DeleteThis();
    virtual const NiRTTI* GetRTTI() const; // slot 2

    uint8_t  unk08[0x68];
    NiColorA color; // 0x70
};

// src: reasoned
struct Geometry
{
    uint8_t            unk000[0x138];
    Property_14282464* property; // 0x138
};

// src: reasoned
struct DoSetProjectedUVParams
{
    int32_t DoSetProjectedUVParams_operator_call(Geometry* geometry);

    const NiColorA* rParams; // 0x00
};

// Sets the colour on the geometry's property when it is one of the two matching classes. Always continues.
int32_t DoSetProjectedUVParams::DoSetProjectedUVParams_operator_call(Geometry* apAVObject)
{
    Property_14282464* pprop = apAVObject->property;
    if (pprop && (pprop->GetRTTI() == &BSLightingShaderProperty_ms_RTTI || pprop->GetRTTI() == &BSGrassShaderProperty_ms_RTTI))
    {
        pprop->color = *rParams;
    }
    return BSVisit::Continue;
}
}   // namespace ns_DoSetProjectedUVParams_operator_call

// @f4 0x1428246b0  bsshader/BSShaderUtil.cpp:2366
namespace ns_FindBloodDecalGeometryVisitor_operator_call {
struct FindBloodDecalGeometryVisitor { NiAVObject* pResult; };   // the members used here

class DispatchInterface_16 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t IsGeometry() = 0;
};

bool FindBloodDecalGeometryVisitor_operator_call(FindBloodDecalGeometryVisitor* arg1, uint64_t apAVObject)
{
    const uint64_t pgeom = reinterpret_cast<DispatchInterface_16*>(apAVObject)->IsGeometry();
    if (!(pgeom == 0)) {
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(pgeom + 0x138);
        if (!(value301 == 0)) {
            const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value301 + 0x30);
            if ((value421 & 0x4000000) > 0) {
                arg1->pResult = reinterpret_cast<NiAVObject*>(apAVObject);
            } else {
                if (!((0x2000000000000ULL & value421) <= 0)) {
                    arg1->pResult = reinterpret_cast<NiAVObject*>(apAVObject);
                }
            }
        }
    }
    NiAVObject* value751 = arg1->pResult;
    return value751 != static_cast<uint64_t>(0);
}
}   // namespace ns_FindBloodDecalGeometryVisitor_operator_call

// @f4 0x142824750
namespace ns_BSShaderUtil_SetTexturesCanDegrade_functor_scalar_deleting_dtor {
// The event sink's virtual table.
extern const void* const BSShaderProperty_ForEachVisitor_vftable[];

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct functor
{
    const void* const* vtable; // 0x00
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, functor* object, int mode);

void* BSShaderUtil_SetTexturesCanDegrade_functor_scalar_deleting_dtor(functor* sink, uint32_t flags)
{
    sink->vtable = BSShaderProperty_ForEachVisitor_vftable;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, sink, 0);
    }
    return sink;
}
}   // namespace ns_BSShaderUtil_SetTexturesCanDegrade_functor_scalar_deleting_dtor

// @f4 0x1428247a0  bscore/BSTObjectArena.h:160
struct Bucket {
    char data[0x1000];
    void* next;  // 1000
};
Bucket* BSTObjectArena_Reserve_BSShaderUtil();

// Clears the block's data and link.
inline Bucket* InitBlock(Bucket* block)
{
    block->next = 0;
    memset(block->data, 0, sizeof(block->data));
    return block;
}

// A new cleared 4 KB block from BSTObjectArena_Reserve_BSShaderUtil.
Bucket* BSTObjectArena_Allocate_BSShaderUtil()
{
    Bucket* block = BSTObjectArena_Reserve_BSShaderUtil();
    return block ? InitBlock(block) : 0;
}

// @f4 0x1428247e0  bscore/BSTObjectArena.h:554
// src: reasoned name. A block of a chunked queue: 0x20100 bytes of items, then the link to the next block.
struct QueueBlock200 {
    char cBuffer[0x20100];    // 000
    QueueBlock200* pNext;  // 20100
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition {
    QueuePosition(char* item, QueueBlock200* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock200* block;  // 08
};

// src: reasoned name. A chunked queue of 0x20100-byte blocks.
struct ChunkedQueue200 {
    void* unk00;           // 00
    QueueBlock200* first;  // 08
    void* unk10;           // 10
    QueueBlock200* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueue200Reader : public ChunkedQueue200 {
public:
    QueuePosition BSTObjectArena_Begin_BSShaderUtil();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->cBuffer + sizeof(last->cBuffer);
            if (item >= end && last->pNext) {
                item = reinterpret_cast<char*>(last->pNext);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition ChunkedQueue200Reader::BSTObjectArena_Begin_BSShaderUtil()
{
    return writePosition == readPosition ? QueuePosition(ReadStart(), 0)
                                         : QueuePosition(first ? writePosition : 0, first);
}

// @f4 0x142824850  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSGraphics_TriShape_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSGraphics_TriShape_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSGraphics_TriShape_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSGraphics_TriShape_BSScrapArrayAllocator_Clear

// @f4 0x142824880  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSShaderUtil {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* alloc, void* page);

struct Item {
    uint32_t data[1026];
};

struct Page {
    Item cBuffer[32];
    Page* pNext;
};

struct ChunkQueue {
    void* pScrapHeap;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    Item* pCurrAddPos;
    Item* pCurrHeadPos;
    uint32_t Size;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == pCurr) {
            pCurrAddPos = NULL;
            pCurrHeadPos = NULL;
            ppTail = &pHead;
            pCurr = NULL;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }

    void Clear(bool freePages);
};

// Clears all active arena entries and either returns pages to free list or frees them.
// src: PC_PDB_2019 0x142824880
void ChunkQueue::Clear(bool abFreeMemory) {
    while (Size != 0) {
        Page* cur = pHead;
        ++pCurrHeadPos;
        if (pCurrHeadPos >= &cur->cBuffer[32]) {
            PopFrontPage(cur, cur->pNext, abFreeMemory);
        }
        --Size;
    }
    while (pHead != NULL) {
        PopFrontPage(pHead, pHead->pNext, abFreeMemory);
    }
    pCurr = NULL;
    pCurrAddPos = NULL;
    pCurrHeadPos = NULL;
    ppTail = &pHead;
    if (abFreeMemory) {
        while (pAvail != NULL) {
            Page* next = pAvail->pNext;
            BSTObjectArenaScrapAlloc_Deallocate(this, pAvail);
            pAvail = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSShaderUtil

// @f4 0x1428249d0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSShaderUtil {
struct Page;
struct BSTObjectArena   // the members used here
{
    char pad00[0x8];
    Page* pHead;   // 0x08
    Page** ppTail;   // 0x10
    Page* pCurr;   // 0x18
    Page* pAvail;   // 0x20
    char* pCurrAddPos;   // 0x28
    char* pCurrHeadPos;   // 0x30
    unsigned int Size;   // 0x38
};

// src: PC_PDB_2019 0x1428249d0 (declaration types; members are read and written at byte offsets)

void BSTObjectArenaScrapAlloc_Deallocate(uint8_t*, uint8_t*);

void BSTObjectArena_ClearFront_BSShaderUtil(BSTObjectArena* self, bool abFreeMemory)
{
    Page* t0;
    uint64_t t1;
    self->pCurrHeadPos = reinterpret_cast<char*>(reinterpret_cast<uint64_t>(self->pCurrHeadPos) + (uint64_t)0x1008);
    t0 = self->pHead;
    if ((reinterpret_cast<uint64_t>(self->pCurrHeadPos) >= (reinterpret_cast<uint64_t>(t0) + (uint64_t)0x20100))) {
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)(reinterpret_cast<uint64_t>(t0) + (uint64_t)0x20100));
        if ((t0 == self->pCurr)) {
            self->ppTail = reinterpret_cast<Page**>(reinterpret_cast<uint8_t*>(self) + 0x8);
            self->pCurrAddPos = nullptr;
            self->pCurrHeadPos = nullptr;
            self->pCurr = nullptr;
        } else {
            self->pCurrHeadPos = reinterpret_cast<char*>(t1);
        }
        if (((uint8_t)(uint8_t)abFreeMemory != (uint8_t)0x0)) {
            BSTObjectArenaScrapAlloc_Deallocate(reinterpret_cast<uint8_t*>(self), (uint8_t*)t0);
        } else {
            *(uint64_t*)((uint8_t*)(uint8_t*)(reinterpret_cast<uint64_t>(t0) + (uint64_t)0x20100)) = reinterpret_cast<uint64_t>(self->pAvail);
            self->pAvail = self->pHead;
        }
        self->pHead = reinterpret_cast<Page*>(t1);
    }
    self->Size = (self->Size - 1);
}
}   // namespace ns_BSTObjectArena_ClearFront_BSShaderUtil

// @f4 0x142824a70  bsgraphics/win32/BSGraphicsRenderer.inl:414
namespace ns_BSGraphics_Renderer_DepthStencilStateSetExMode {
namespace BSGraphics {

enum class DepthStencilExtraMode : uint32_t;

class Renderer {
public:
    // src: shared symbol map (PC_PDB_2019)
    void DepthStencilStateSetExMode(DepthStencilExtraMode mode);
};

struct DepthStencilExtraState {
    uint32_t uiDirty;       // +0x00
    uint8_t  pad[0xb0 - 0x04];  // +0x04
    uint32_t eDepthStencilExMode;   // +0xb0
};

// The depth-stencil state block sits 0x1b70 bytes past the current-state
// base: a per-thread base when present, otherwise the module-wide base.
extern "C" __declspec(thread) char* BSGraphics_pCurContext;
extern "C" char* BSGraphics_pDefaultContext;

void Renderer::DepthStencilStateSetExMode(DepthStencilExtraMode aeMode)
{
    DepthStencilExtraState* rshadowState;
    if (BSGraphics_pCurContext)
        rshadowState = reinterpret_cast<DepthStencilExtraState*>(BSGraphics_pCurContext + 0x1b70);
    else
        rshadowState = reinterpret_cast<DepthStencilExtraState*>(BSGraphics_pDefaultContext + 0x1b70);

    const uint32_t value = static_cast<uint32_t>(aeMode);
    if (rshadowState->eDepthStencilExMode != value) {
        rshadowState->uiDirty |= 4u;
        rshadowState->eDepthStencilExMode = value;
    }
}

} // namespace BSGraphics
}   // namespace ns_BSGraphics_Renderer_DepthStencilStateSetExMode

// @f4 0x142824ac0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_BSGraphics_TriShape_BSScrapArrayAllocator_DestructItems()
{
}

// @f4 0x142824ad0  bscore/BSTObjectArena.h:535
struct ResultPair
{
    uint64_t pCurrPos;
    uint64_t pCurrPage;
};

struct SourceObject
{
    uint64_t pScrapHeap;
    uint64_t pHead;
    uint64_t ppTail;
    uint64_t pCurr;
    uint64_t pAvail;
    uint64_t pCurrAddPos;
};

ResultPair* BSTObjectArena_End_BSShaderUtil(SourceObject* source, ResultPair* result)
{
    uint64_t base = source->pCurr;
    uint64_t pcurrPos = source->pCurrAddPos;

    if (base != 0)
    {
        uint64_t candidate = base + 0x20100;
        if (pcurrPos >= candidate)
        {
            uint64_t deref = *(uint64_t*)candidate;
            if (deref != 0)
                pcurrPos = deref;
        }
    }

    result->pCurrPos = pcurrPos;
    result->pCurrPage = 0;
    return result;
}

// @f4 0x142824b10  bsshader/BSShaderManager.h:654
extern unsigned int BSShaderManager_St_usDebugMode;
unsigned int BSShaderManager_GetDebugMode()
{
    return BSShaderManager_St_usDebugMode;
}

// @f4 0x142824b20  bsshader/shaders/BSLightingShaderProperty.h:561
struct NiColor
{
    float r, g, b;
};

struct BSLightingShaderProperty
{
    char pad00[0xb8];
    NiColor* pEmitColor;      // 0xb8
    char padc0[8];
    float fEmitColorScale;                    // 0xc8

    NiColor* BSLightingShaderProperty_GetEmitColor(NiColor* out);
};

// Writes the scaled direction vector.
NiColor* BSLightingShaderProperty::BSLightingShaderProperty_GetEmitColor(NiColor* out)
{
    float s = fEmitColorScale;
    *out = *pEmitColor;
    out->r *= s;
    out->g *= s;
    out->b *= s;
    return out;
}

// @f4 0x142824b70  gamebryo/corelibs/nimain/NiAlphaProperty.inl:122
// Stand-in for the object this getter reads; only the flag word at 0x28 is known.
struct Unk142824B70 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t m_spControllers;
    uint64_t pExtra;
    uint16_t m_uFlags;
};

static_assert(offsetof(Unk142824B70, m_uFlags) == 0x28, "flag word offset");

// Returns bit 15 of the flag word.
unsigned int NiAlphaProperty_GetEnableEditorAlphaRef(const Unk142824B70* obj) {
    return obj->m_uFlags >> 15;
}

// @f4 0x142824b80  bsshader/BSBatchRenderer.h:479
namespace ns_BSBatchRenderer_GetGroupCount {
struct GeometryGroup {
    char pad00[0x1c];
    uint32_t uiCount;  // 1C
};
struct BSBatchRenderer {
    char pad00[0x358];
    GeometryGroup* entries[1];  // 358
    uint32_t GetGroupCount(int32_t index);
};

// The value at +0x1c of entry index of the pointer array at +0x358.
uint32_t BSBatchRenderer::GetGroupCount(int32_t aeGroup)
{
    return entries[aeGroup]->uiCount;
}
}   // namespace ns_BSBatchRenderer_GetGroupCount

// @f4 0x142824b90  bsmain/BSCombinedTriShape.h:104
class NiTexture;
struct BSCombinedTriShape {
    char pad00[0x198];
    void* entries[1];  // 198
    void* GetNiTexture(uint32_t aTexType);
};

// Returns entry index of the pointer array at +0x198.
void* BSCombinedTriShape::GetNiTexture(uint32_t aTexType)
{
    return entries[aTexType];
}

// @f4 0x142824ba0  bsshader/BSShaderAccumulator.h:214
namespace ns_BSShaderAccumulator_GetRenderMode {
struct BSShaderAccumulator {
    char m_pad_0x0[0x560];
    int eRenderMode;
    int GetRenderMode();
};

int BSShaderAccumulator::GetRenderMode() { return eRenderMode; }
}   // namespace ns_BSShaderAccumulator_GetRenderMode

// @f4 0x142824bb0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSGraphics_TriShape_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_BSGraphics_TriShape_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_BSGraphics_TriShape_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_BSGraphics_TriShape_BSScrapArrayAllocator_InitialReserve

// @f4 0x142824bf0  bscore/BSTArray.inl:1495
namespace ns_BSTArray_BSGraphics_TriShape_BSScrapArrayAllocator_InitialSetup {
struct BSTArray_BSGraphics_TriShape_ptr_BSScrapArrayAllocator { char pad00[0x18]; unsigned int iSize; };   // the members used here

uint64_t BSTArrayBase_InitialReserve(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

void BSTArray_BSGraphics_TriShape_BSScrapArrayAllocator_InitialSetup(BSTArray_BSGraphics_TriShape_ptr_BSScrapArrayAllocator* self, uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = reinterpret_cast<uint64_t>(self);
    self->iSize = 0;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
    const uint64_t callResult1 = BSTArrayBase_InitialReserve(reinterpret_cast<uint64_t>(self) + 0x18, reinterpret_cast<uintptr_t>(&localState1), (aiReserveSize > aiInitialSize) ? aiReserveSize : aiInitialSize, 8);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        if (!(aiInitialSize == 0)) {
            self->iSize = aiInitialSize;
            return;
        }
        return;
    }
    return;
}
}   // namespace ns_BSTArray_BSGraphics_TriShape_BSScrapArrayAllocator_InitialSetup

// @f4 0x142824cc0  gamebryo/corelibs/nimain/NiCullingProcess.h:140
    struct NiCullingProcess { char m_pad[1];
    NiCullingProcess* QCustomCullPlanes();
};
NiCullingProcess* NiCullingProcess::QCustomCullPlanes() { return (NiCullingProcess*)(this + 0xac); }

// @f4 0x142824cd0  bscore/BSTObjectArena.h:157
namespace ns_BSTObjectArena_QEmpty_BSShaderUtil {
class NiAVObject {
public:
    bool IsHidden();

    void* pScrapHeap;
    uint8_t pad8[0x30];
    uint32_t Size;
};

bool NiAVObject::IsHidden()
{
    return Size == 0;
}
}   // namespace ns_BSTObjectArena_QEmpty_BSShaderUtil

// @f4 0x142824ce0  bsshader/shaders/BSLightingShaderMaterial.h:428
class NiTexture;
struct BSLightingShaderMaterialGlowmap {
    char m_pad_0x0[0xc0];
    NiTexture* spGlowTexture;
    NiTexture* QGlowTexture();
};

NiTexture* BSLightingShaderMaterialGlowmap::QGlowTexture() { return spGlowTexture; }

// @f4 0x142824cf0  bsshader/shaders/BSLightingShaderMaterial.h:149
class NiTexture;
struct BSLightingShaderMaterialBase {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spDiffuseTexture;
    uint64_t spNormalTexture;
    uint64_t spRimSoftLightingTexture;
    uint64_t spSmoothnessSpecMaskTexture;
    NiTexture* spLookupTexture;
    NiTexture* QLookupTexture();
};

NiTexture* BSLightingShaderMaterialBase::QLookupTexture() {
    return spLookupTexture;
}

// @f4 0x142824d00  bsmain/BSSceneGraph.h:67
// BSSceneGraph_QMenuSceneGraph: returns the byte at +0x158.
// src: reasoned (name unknown)
struct BSSceneGraph {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_kName;  // 10
    uint64_t m_spControllers;  // 18
    uint64_t pExtra;  // 20
    uint64_t m_pkParent;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t m_spCollisionObject;  // 100
    uint64_t m_uFlags;  // 108
    uint64_t uiUserData;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t m_kChildren_m_pBase;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t spCamera;  // 140
    uint64_t pVisArray;  // 148
    uint64_t pCuller;  // 150
    uint8_t  bMenuSceneGraph;  // 158

    uint8_t BSSceneGraph_QMenuSceneGraph();
};

uint8_t BSSceneGraph::BSSceneGraph_QMenuSceneGraph()
{
    return bMenuSceneGraph;
}

// @f4 0x142824d10  bsshader/shaders/BSDFLightShader.h:68
extern unsigned int BSDFLightShader_uiNonOrthoFilter;
unsigned int BSDFLightShader_QNonOrthoFilter()
{
    return BSDFLightShader_uiNonOrthoFilter;
}

// @f4 0x142824d20  bsmain/BSCullingProcess.h:453
namespace ns_BSCullingProcess_QRecurseToGeometry {
// BSCullingProcess_QRecurseToGeometry: returns the byte at +0x198.
// src: reasoned (name unknown)
struct BSCullingProcess {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_pkVisibleSet;  // 10
    uint64_t m_pkCamera;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t kRoomSharedMap_pTerminator;  // 138
    uint64_t unk140;  // 140
    uint64_t kRoomSharedMap_pTable;  // 148
    uint64_t pPortalGraphEntry;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t pCompoundFrustum;  // 188
    uint64_t spAccumulator;  // 190
    uint8_t  bRecurseToGeometry;  // 198

    uint8_t BSCullingProcess_QRecurseToGeometry();
};

uint8_t BSCullingProcess::BSCullingProcess_QRecurseToGeometry()
{
    return bRecurseToGeometry;
}
}   // namespace ns_BSCullingProcess_QRecurseToGeometry

// @f4 0x142824d30  bsshader/BSShaderUtil.cpp:2360
namespace ns_FindBloodDecalGeometryVisitor_QResult {
class NiAVObject;
struct FindBloodDecalGeometryVisitor {
    NiAVObject* pResult;
    NiAVObject* QResult();
};

NiAVObject* FindBloodDecalGeometryVisitor::QResult() {
    return pResult;
}
}   // namespace ns_FindBloodDecalGeometryVisitor_QResult

// @f4 0x142824d40  bsshader/shaders/BSDFCompositeShader.h:67
struct BSDFCompositeShader {
    char m_pad_0x0[0x120];
    BSTriShape* spScreenTriShape;
    BSTriShape* QScreenTriShape();
};

BSTriShape* BSDFCompositeShader::QScreenTriShape() { return spScreenTriShape; }

// @f4 0x142824d50  bsshader/BSShadowLight.h:158
// One element stored in the indexed table; the field read by this accessor sits at 0x50.
struct Record {
    __int64 unk00;
    __int64 unk08;
    __int64 unk10;
    __int64 unk18;
    __int64 unk20;
    __int64 unk28;
    __int64 unk30;
    __int64 unk38;
    __int64 spCamera;
    __int64 spAccumulator;
    int iShadowMap;  // 0x50
    int iShadowMapIndex;
    int unk58;
    int unk5C;
    int unk60;
    int unk64;
    int unk68;
    int unk6C;
    int unk70;
    int unk74;
    int unk78;
    int unk7C;
    int unk80;
    int unk84;
    int unk88;
    int unk8C;
    int unk90;
    int unk94;
    int unk98;
    int unk9C;
    int unkA0;
    int unkA4;
    int unkA8;
    int unkAC;
    int unkB0;
    int unkB4;
    int kClipPlanes_m_uiActivePlanes;
    int kClipPlanes_m_uiBasePlaneStates;
    int unkC0;
    int unkC4;
    float fUnitsPerTexel;
    int iUnitsPerTexel;
    int kShadowMapRect_m_left;
    int kShadowMapRect_m_right;
    int kShadowMapRect_m_top;
    int kShadowMapRect_m_bottom;
    int unkE0;
    int unkE4;
    int unkE8;
    int unkEC;
};

// The owner object; the pointer to the table of Records lives at 0x198.
struct BSShadowLight {
    __int64 unk000;
    __int64 unk008;
    __int64 unk010;
    __int64 unk018;
    __int64 unk020;
    __int64 unk028;
    __int64 unk030;
    __int64 unk038;
    __int64 unk040;
    __int64 unk048;
    __int64 unk050;
    __int64 unk058;
    __int64 unk060;
    __int64 unk068;
    __int64 unk070;
    __int64 unk078;
    __int64 unk080;
    __int64 unk088;
    __int64 unk090;
    __int64 unk098;
    __int64 fSpotParam;
    __int64 unk0A8;
    __int64 unk0B0;
    __int64 spLight;
    __int64 lFadeNodeList_m_pkHead;
    __int64 lFadeNodeList_m_pkTail;
    __int64 unk0D0;
    __int64 lFadeNodeList_pFence;
    __int64 FadeNodeListLock;
    __int64 kGeomListFence;
    __int64 kMultiboundRooms_pBuffer;
    __int64 unk0F8;
    __int64 unk100;
    __int64 kPortals_pBuffer;
    __int64 unk110;
    __int64 unk118;
    __int64 kProcessedNodes_pBuffer;
    __int64 unk128;
    __int64 unk130;
    __int64 pPortalGraph;
    __int64 pCullingProcess;
    __int64 spGeometry;
    __int64 spCamera;
    __int64 spGoboTexture;
    __int64 unk160;
    __int64 unk168;
    __int64 unk170;
    __int64 unk178;
    __int64 unk180;
    __int64 pLensFlare;
    __int64 unk190;
    Record* lShadowMapData_pBuffer;  // 0x198
    int QShadowMap(uint32_t index);
};

// Returns the value field of the indexed record.  src: indexed table, stride 0xf0.
int BSShadowLight::QShadowMap(uint32_t index) {
    return lShadowMapData_pBuffer[index].iShadowMap;
}

// @f4 0x142824d70  bsshader/shaders/BSDFLightShader.h:63
struct BSDFLightShader {
    char m_pad_0x0[0x128];
    BSGeometry* spSphereShape;
    BSGeometry* QSphereShape();
};

BSGeometry* BSDFLightShader::QSphereShape() { return spSphereShape; }

// @f4 0x142824d80  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSShaderUtil {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* queue, void* page);

struct Page {
    uint8_t cBuffer[0x20100];
    Page* pNext;
};

struct ChunkQueue {
    uint64_t pScrapHeap;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    uint8_t* pCurrAddPos;
    uint8_t* pCurrHeadPos;
    uint32_t Size;
};

// src: reasoned name
void PopFrontPage(ChunkQueue* queue, bool abFreeMemory) {
    Page* cur = queue->pHead;
    Page* next = cur->pNext;
    if (cur == queue->pCurr) {
        queue->ppTail = &queue->pHead;
        queue->pCurrAddPos = 0;
        queue->pCurrHeadPos = 0;
        queue->pCurr = 0;
    } else {
        queue->pCurrHeadPos = next->cBuffer;
    }
    if (abFreeMemory) {
        BSTObjectArenaScrapAlloc_Deallocate(queue, cur);
    } else {
        cur->pNext = queue->pAvail;
        queue->pAvail = queue->pHead;
    }
    queue->pHead = next;
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSShaderUtil

// @f4 0x142824e00  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSShaderUtil {
struct Pool;

extern "C" void* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, unsigned int size);

struct Block
{
    unsigned char data[0x20100];
    Block* next;
};

struct Pool
{
    unsigned char pad_0[0x10];
    Block** ppTail;
    Block* pCurr;
    Block* pAvail;
    unsigned char* pCurrAddPos;
    Block* pCurrHeadPos;
    unsigned int Size;
};

// src: reasoned name
void* PoolAlloc(Pool* pool)
{
    Block* block = pool->pCurr;
    if (block == 0 || pool->pCurrAddPos == block->data + 0x20100)
    {
        Block* fresh = pool->pAvail;
        if (fresh != 0)
        {
            pool->pAvail = fresh->next;
        }
        else
        {
            fresh = (Block*)BSTObjectArenaScrapAlloc_Allocate(pool, 0x20108);
        }
        if (fresh != 0)
        {
            Block** link = &fresh->next;
            *link = 0;
            Block** oldTail = pool->ppTail;
            *oldTail = fresh;
            pool->ppTail = link;
        }
        pool->pCurr = fresh;
        pool->pCurrAddPos = fresh->data;
        if (pool->pCurrHeadPos == 0)
        {
            pool->pCurrHeadPos = fresh;
        }
    }
    unsigned char* result = pool->pCurrAddPos;
    ++pool->Size;
    pool->pCurrAddPos = result + 0x1008;
    return result;
}
}   // namespace ns_BSTObjectArena_Reserve_BSShaderUtil

// @f4 0x142b4b790  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BSShaderUtil {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BSShaderUtil();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BSShaderUtil()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BSShaderUtil);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BSShaderUtil

// @f4 0x142b4b7a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BSShaderUtil {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BSShaderUtil();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BSShaderUtil()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BSShaderUtil);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BSShaderUtil

// @f4 0x142b4b7b0  bsshader/BSShaderUtil.cpp:3840
namespace ns_init_UndoTintExtraTag {
class BSFixedString;

extern BSFixedString UndoTintExtraTag;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_UndoTintExtraTag();

// src: The initializer's string literal supplies the name.
void InitializeUTNTFixedString()
{
    BSFixedString_ctor_char(&UndoTintExtraTag, "UTNT");
    atexit_atonexit(atexit_UndoTintExtraTag);
}
}   // namespace ns_init_UndoTintExtraTag

// @f4 0x142c09130
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BSShaderUtil {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BSShaderUtil()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BSShaderUtil

// @f4 0x142c09140
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BSShaderUtil {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BSShaderUtil()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BSShaderUtil

// @f4 0x142c09150
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UndoTintExtraTag;
void BSFixedString_dtor(void *object);

void atexit_UndoTintExtraTag() { BSFixedString_dtor(&UndoTintExtraTag); }
