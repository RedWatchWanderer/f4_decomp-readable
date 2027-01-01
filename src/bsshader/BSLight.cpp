// Functions of bsshader/BSLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <emmintrin.h>
#include <string.h>
#include <type_traits>
#include "MemoryManager.h"
#include "NiPoint2.h"
#include "BSTSingletonSDM.h"
#include "BSIntrusiveRefCounted.h"
#include "NiMatrix3.h"
#include "NiBound.h"
#include <DirectXMath.h>
#include "shared/NiTObjectArray.h"
#include <xmmintrin.h>
#include "NiTransform.h"
#include "shared/NiFrustum.h"
#include "shared/NiColorA.h"
#include "shared/BSShader.h"
#include <stdlib.h>
#include <windows.h>
#include "layout/BSResource_RHandleType_Entry_NiTexture.h"

template <class L, class R> struct ArrayEqualFunctor;
class BSMultiBoundNode;
class BSMultiBoundRoom;

// @f4 0x14285a930  bsshader/BSLight.cpp:93
namespace ns_BSLight_ctor {
extern long NiRefObject_ms_uiObjects;
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();

class NiRefObject {
public:
  NiRefObject() throw() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
  virtual ~NiRefObject() throw();
  virtual void DeleteThis() throw();
  void DecRefCount() throw() {
    unsigned int newRefCount = _InterlockedDecrement(&m_uiRefCount);
    if (newRefCount == 0)
      DeleteThis();
  }
  long m_uiRefCount;
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() throw() : m_pObject(0) {}
  NiPointer &operator=(T *rhs) throw() {
    T *old = m_pObject;
    if (old != rhs) {
      if (rhs)
        _InterlockedIncrement(&rhs->m_uiRefCount);
      m_pObject = rhs;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};

struct NiPoint3A {
  float x, y, z, w;
  NiPoint3A(const NiPoint3 &p) throw() : x(p.x), y(p.y), z(p.z) {}
};
extern const NiPoint3 NiPoint3_ZERO;

template <class T> struct BSTArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase array;
  BSTArray() throw() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&array);
  }
};

class BSPointerAllocator {
public:
  BSPointerAllocator() throw() : uiCount(0) {}
  void *Allocate() throw();
  unsigned int uiCount;
};

template <class T> class NiTPointerAllocator {};

template <class T> struct NiTListItem {
  NiTListItem *m_pkNext;
  NiTListItem *m_pkPrev;
  T m_element;
};

template <class Allocator, class T> class NiTPointerListBase {
public:
  NiTListItem<T> *m_pkHead;
  NiTListItem<T> *m_pkTail;
  BSPointerAllocator m_kAllocator;
  NiTPointerListBase() throw() {
    m_pkHead = 0;
    m_pkTail = 0;
  }
};

class BSFadeNode;
extern BSFadeNode *BSLight_spFadeNodeListFenceObject;

template <class T> class FadeNodeListT : public NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, T> {
public:
  NiTListItem<T> *pSpareNode;
  FadeNodeListT() throw() {
    pSpareNode = static_cast<NiTListItem<T> *>(this->m_kAllocator.Allocate());
    pSpareNode->m_element = BSLight_spFadeNodeListFenceObject;
  }
};

struct FadeLock : BSSpinLock {
  FadeLock() throw() {
    owningThread = 0;
    lockCount = 0;
  }
};

class NiLight : public NiRefObject {};
class BSFadeNode : public NiRefObject {};
class BSMultiBoundNode;
class BSPortal;
class NiNode;
class BSPortalGraph;
class BSCullingProcess;
class BSGeometry : public NiRefObject {};
class NiCamera : public NiRefObject {};
class NiTexture : public NiRefObject {};
class BSLensFlareRenderData;

class BSLight : public NiRefObject {
public:
  enum eShape { BSL_SHAPE_NONE = 0 };
  BSLight();
  virtual ~BSLight() throw();

  float fLODDimmer;
  float fLuminance;
  unsigned int usFrustumCull;
  unsigned int pad1c;
  char kGoboProjection[0x40];
  char kShapeRotation[0x24];
  char pad84[0xc];
  NiPoint3A bPointPosition;
  float fCenterAndHalfExtents[6];
  NiPointer<NiLight> spLight;
  FadeNodeListT<NiPointer<BSFadeNode> > lFadeNodeList;
  FadeLock FadeNodeListLock;
  void *kGeomListFence;
  BSTArray<BSMultiBoundNode *> kMultiboundRooms;
  BSTArray<BSPortal *> kPortals;
  BSTArray<NiNode *> kProcessedNodes;
  BSPortalGraph *pPortalGraph;
  BSCullingProcess *pCullingProcess;
  NiPointer<BSGeometry> spGeometry;
  NiPointer<NiCamera> spCamera;
  NiPointer<NiTexture> spGoboTexture;
  unsigned int uiAddFadeNodeLock;
  unsigned int LensFlareLastFrame;
  unsigned int LensFlareFrameCount;
  unsigned int LensFlareIndex;
  bool bPointLight;
  bool bAmbientLight;
  bool bDynamicLight;
  bool bPortalStrict;
  bool bShowDebugTexture;
  bool bAffectLand;
  bool bAffectWater;
  bool bLODFade;
  bool bSpecular;
  bool bAttenuationOnly;
  bool bIgnoreRoughness;
  bool bIgnoreRim;
  bool bOccluded;
  bool bStencilVolume;
  bool bTemporary;
  eShape kShape;
  BSLensFlareRenderData *pLensFlare;
};

// src: PC_PDB_2019 0x14285a930
BSLight::BSLight()
    : fLODDimmer(0), fLuminance(0), usFrustumCull(0), bPointPosition(NiPoint3_ZERO), kGeomListFence(0),
      pPortalGraph(0), pCullingProcess(0), uiAddFadeNodeLock(0), bPointLight(false), bAmbientLight(false),
      bDynamicLight(false), bPortalStrict(false), bShowDebugTexture(false), bAffectLand(true), bAffectWater(false),
      bLODFade(true), bSpecular(true), bAttenuationOnly(false), bIgnoreRoughness(false), bIgnoreRim(false),
      bOccluded(false), bStencilVolume(false), bTemporary(false), kShape(BSL_SHAPE_NONE), pLensFlare(0) {
}
}   // namespace ns_BSLight_ctor

// @f4 0x14285aac0  bsshader/BSLight.cpp:102
namespace ns_BSLight_dtor {
extern long NiRefObject_ms_uiObjects;
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();

class NiRefObject {
public:
    virtual ~NiRefObject() throw() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
    virtual void DeleteThis() throw();
    void DecRefCount() throw() {
        unsigned count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }
    long m_uiRefCount;
};

template<class T> class NiPointer {
public:
    T* m_pObject;
    ~NiPointer() throw() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* rhs) throw() {
        if (m_pObject != rhs) {
            if (rhs)
                _InterlockedIncrement(&rhs->m_uiRefCount);
            T* old = m_pObject;
            m_pObject = rhs;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};

template<class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    void clear() throw() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    ~BSTArray() throw() {
        clear();
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class BSPointerAllocator {
public:
    void Deallocate(void* p) throw();
    unsigned __int64 uiCount;
};

template<class T> class NiTPointerAllocator {};

template<class T> struct NiTListItem {
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template<class Allocator, class T> class NiTPointerListBase {
public:
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    BSPointerAllocator m_kAllocator;
    ~NiTPointerListBase() throw() { RemoveAll(); }
    void RemoveAll() throw();
};

template<class T> class FadeNodeListT : public NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, T> {
public:
    NiTListItem<T>* pSpareNode;
    ~FadeNodeListT() throw() {
        NiTListItem<T>* pNode = pSpareNode;
        pNode->m_element = 0;
        this->m_kAllocator.Deallocate(pNode);
    }
};


class NiLight : public NiRefObject {};
class BSFadeNode : public NiRefObject {};
class BSMultiBoundNode;
class BSPortal;
class NiNode;
class BSPortalGraph;
class BSGeometry : public NiRefObject {};
class NiCamera : public NiRefObject {};
class NiTexture : public NiRefObject {};
class BSLensFlareRenderData;

class BSCullingProcess {
public:
    virtual void GetRTTI(); virtual void V01(); virtual void V02(); virtual void IsSwitchNode();
    virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips();
    virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom();
    virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight(); virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject();
    virtual ~BSCullingProcess() throw();
};

class BSLight : public NiRefObject {
public:
    virtual ~BSLight() throw();
    void RemoveAllObjects() throw();

    float fLODDimmer;
    float fLuminance;
    unsigned int usFrustumCull;
    char kGoboProjection[0x40];
    char kShapeRotation[0x24];
    char pad84[0xc];
    char bPointPosition[0x10];
    char fCenterAndHalfExtents[0x18];
    NiPointer<NiLight> spLight;
    FadeNodeListT<NiPointer<BSFadeNode> > lFadeNodeList;
    BSSpinLock FadeNodeListLock;
    void* kGeomListFence;
    BSTArray<BSMultiBoundNode*> kMultiboundRooms;
    BSTArray<BSPortal*> kPortals;
    BSTArray<NiNode*> kProcessedNodes;
    BSPortalGraph* pPortalGraph;
    BSCullingProcess* pCullingProcess;
    NiPointer<BSGeometry> spGeometry;
    NiPointer<NiCamera> spCamera;
    NiPointer<NiTexture> spGoboTexture;
    unsigned int uiAddFadeNodeLock;
    unsigned int LensFlareLastFrame;
    unsigned int LensFlareFrameCount;
    unsigned int LensFlareIndex;
    bool flags[15];
    int kShape;
    BSLensFlareRenderData* pLensFlare;
};

// src: PC_PDB_2019 0x14285aac0
BSLight::~BSLight()
{
    RemoveAllObjects();
    spLight = 0;
    usFrustumCull = 0;
    kGeomListFence = 0;
    kMultiboundRooms.clear();
    kPortals.clear();
    kProcessedNodes.clear();
    if (pCullingProcess)
        delete pCullingProcess;
}
}   // namespace ns_BSLight_dtor

// @f4 0x14285d690  bsshader/BSLight.cpp:655
namespace ns_BSLight_ParseObjectAddRadius {
class BSCullingProcess;
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
extern const NiPoint3 NiPoint3_ZERO;
struct NiBound {
  NiPoint3 m_kCenter;
  union {
    float radius;
    int radiusBits;
  };
  NiBound() : m_kCenter(NiPoint3_ZERO), radiusBits(0) {}
};
struct MultiBoundVolume;
struct VolumeMethods {
  void *baseMethods[43];
  int (*test)(MultiBoundVolume *, const NiBound &);
};
struct MultiBoundVolume {
  VolumeMethods *methods;
  int test(const NiBound &sphere) { return methods->test(this, sphere); }
};
struct MultiBound {
  char boundState[0x18];
  MultiBoundVolume *volume;
};
struct SceneObject {
  virtual ~SceneObject();
  virtual void DeleteThis();
  virtual const void *GetRTTI() const;
  virtual const SceneObject *AsConstNode() const;
  virtual SceneObject *IsNode();
  virtual SceneObject *AsSwitchNode();
  virtual SceneObject *AsFadeNode();
  virtual SceneObject *AsMultiBoundNode();
  char namedObject[0x20];
  SceneObject *m_pkParent;
  char transforms[0xd8];
  unsigned __int64 m_uFlags;
  char nodeState[0x18];
  SceneObject **m_kChildren_m_pBase;
  unsigned short m_kChildren_m_usMaxSize, m_kChildren_m_usSize;
  char childState[0xc];
  MultiBound *multiBound;
  bool flag(unsigned n) const { return (m_uFlags >> n) & 1; }
  bool visible() const { return flag(42) || flag(11); }
};
struct NiLight {
  char sceneState[0xa0];
  NiPoint3 m_kWorld_m_Translate;
  char frustumState[0x8c];
  float m_kSpec_r;
};
extern const char ShadowSceneNode_ms_RTTI;
struct BSLight {
  char state[0xb8];
  NiLight *spLight;
  void BSLight_ParseObjectAddRadiusRec(SceneObject *, void *, bool);
    void ParseObjectAddRadius(SceneObject *object, BSCullingProcess* context, bool filter);
};

void BSLight::ParseObjectAddRadius(SceneObject *apObject, BSCullingProcess* apCullingProcess,
                   bool abActiveOnly) {
  if (!apObject)
    return;
  SceneObject *pnode = apObject->IsNode();
  if (!pnode || (abActiveOnly && !pnode->visible()))
    return;
  if (pnode->m_pkParent && pnode->m_pkParent->GetRTTI() == &ShadowSceneNode_ms_RTTI) {
    NiBound lightBound;
    lightBound.m_kCenter = NiPoint3(spLight->m_kWorld_m_Translate);
    lightBound.radius = spLight->m_kSpec_r;
    for (unsigned I = 0; I < pnode->m_kChildren_m_usSize; ++I) {
      SceneObject *item = pnode->m_kChildren_m_pBase[I];
      SceneObject *pn = item ? item->IsNode() : 0;
      if (!pn)
        continue;
      if (!pn->flag(11)) {
        SceneObject *boundNode = pn->AsMultiBoundNode();
        if (boundNode && (!abActiveOnly || boundNode->visible()) &&
            !boundNode->multiBound->volume->test(lightBound))
          continue;
      }
      for (unsigned J = 0; J < pn->m_kChildren_m_usSize; ++J) {
        SceneObject *child = pn->m_kChildren_m_pBase[J];
        if (child && (!abActiveOnly || child->visible()))
          BSLight_ParseObjectAddRadiusRec(child, apCullingProcess, abActiveOnly);
      }
    }
  } else {
    BSLight_ParseObjectAddRadiusRec(pnode, apCullingProcess, abActiveOnly);
  }
}
}   // namespace ns_BSLight_ParseObjectAddRadius

// @f4 0x14285e8f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSLight_lambda_3aef1a35_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSLight_lambda_3aef1a35_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_NiTexture* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_BSLight_lambda_3aef1a35_operator_call

// @f4 0x14285e980  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSLight_lambda_df1b9a7f_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}

// @f4 0x14285e9a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSLight_lambda_df1b9a7f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSLight_lambda_df1b9a7f_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSLight_lambda_df1b9a7f_helper_func_cdecl

// @f4 0x14285e9d0  bscore/BSTArray.inl:629
namespace ns_BSTArray_BSMultiBoundNode_BSTArrayHeapAllocator_Add_BSMultiBoundRoom {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_BSMultiBoundNode_BSTArrayHeapAllocator_Add_BSMultiBoundRoom(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t iindex = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (iindex != uint32_t(-1))
        new (static_cast<void**>(array->data) + iindex) void*(aP0);
    return iindex;
}
}   // namespace ns_BSTArray_BSMultiBoundNode_BSTArrayHeapAllocator_Add_BSMultiBoundRoom

// @f4 0x14285ea60  bscore/bstarrayalg.h:197
namespace ns_Find_BSMultiBoundNode_ArrayEqualFunctor_BSMultiBoundRoom {
// An engine array of 8-byte elements (pointers): the heap block, then the element count.  src: modding community (layout)
class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t Find_BSMultiBoundNode_ArrayEqualFunctor_BSMultiBoundRoom(void* const& item, uint32_t startIndex,
    const ArrayEqualFunctor<BSMultiBoundNode*,BSMultiBoundRoom*>& arFunctor) const;
};

// Index of the first element equal to item at or after startIndex, or -1.  src: reasoned name
int32_t BSTPointerArray::Find_BSMultiBoundNode_ArrayEqualFunctor_BSMultiBoundRoom(void* const& arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSMultiBoundNode*,BSMultiBoundRoom*>& arFunctor) const
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < size && index == -1; ++i) {
        if (static_cast<void**>(data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSMultiBoundNode_ArrayEqualFunctor_BSMultiBoundRoom

// @f4 0x14285eab0  bscore/bstarrayalg.h:220
namespace ns_Find_BSMultiBoundNode_BSTArrayHeapAllocator_BSMultiBoundRoom {
// The same machine code as Find<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&) (0x14001cf40); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSMultiBoundNode_BSTArrayHeapAllocator_BSMultiBoundRoom(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& arArray, BSTEventSinkMovementMessageUpdateRequestImmediate*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSMultiBoundNode_BSTArrayHeapAllocator_BSMultiBoundRoom

// @f4 0x14285eb00  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSMultiBoundNode_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSMultiBoundNode_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x14285eb20  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSPortal_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSPortal_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSPortal_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSPortal_BSTArrayHeapAllocator_ctor

// @f4 0x14285eb60  bsshader/BSLight.h:71
namespace ns_FadeNodeListT_NiPointer_BSFadeNode_ctor {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_uiRefCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_uiRefCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_pObject) {
			m_pObject->DecRefCount();
		}
	}

	T* m_pObject;
};

// An entry handed to the owner: a reference-counted pointer at +0x10.
struct NiTListItem_NiPointer_BSFadeNode
{
	void* m_pkNext;  // 00
	void* m_pkPrev;  // 08
	NiPointer<NiRefObject> m_element;  // 10
};

// The member at +0x10: a word cleared on construction; BSPointerAllocator_Allocate takes a cleared entry from the shared queue.
struct NiTListBase_AntiBloatAllocator
{
	int m_uiCount;  // 00

	NiTListItem_NiPointer_BSFadeNode* BSPointerAllocator_Allocate();
};

// An owner with a current entry at +0x18, built by FadeNodeListT_NiPointer_BSFadeNode_ctor.
struct FadeNodeListT_NiPointer_BSFadeNode
{
	void* m_pkHead;  // 00
	void* m_pkTail;  // 08
	NiTListBase_AntiBloatAllocator m_kAllocator;  // 10
	NiTListItem_NiPointer_BSFadeNode* pFence;  // 18

	FadeNodeListT_NiPointer_BSFadeNode* FadeNodeListT_NiPointer_BSFadeNode_ctor(const NiPointer<NiRefObject>* a_object);
};

// Clears the first fields, takes a fresh entry as the current one and gives it a counted reference to a_object.
FadeNodeListT_NiPointer_BSFadeNode* FadeNodeListT_NiPointer_BSFadeNode::FadeNodeListT_NiPointer_BSFadeNode_ctor(const NiPointer<NiRefObject>* arItem)
{
	m_kAllocator.m_uiCount = 0;
	m_pkHead = 0;
	m_pkTail = 0;
	NiTListItem_NiPointer_BSFadeNode* entry = m_kAllocator.BSPointerAllocator_Allocate();
	pFence = entry;
	NiRefObject* old = entry->m_element.m_pObject;
	NiRefObject* object = arItem->m_pObject;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_uiRefCount);
		}
		entry->m_element.m_pObject = object;
		if (old) {
			old->DecRefCount();
		}
	}
	return this;
}
}   // namespace ns_FadeNodeListT_NiPointer_BSFadeNode_ctor

// @f4 0x14285ebf0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSMultiBoundNode_BSTArrayHeapAllocator_dtor {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSMultiBoundNode_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::BSTArray_BSMultiBoundNode_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSMultiBoundNode_BSTArrayHeapAllocator_dtor

// @f4 0x14285ec30  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSPortal_BSTArrayHeapAllocator_dtor {
struct BSPortal;  // BSPortal
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPortal*, BSTArrayHeapAllocator>
struct BSPortalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSPortal_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPortalPtrArray::BSTArray_BSPortal_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSPortal_BSTArrayHeapAllocator_dtor

// @f4 0x14285ec90  bsshader/BSLight.h:78
namespace ns_FadeNodeListT_NiPointer_BSFadeNode_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_pObject) {
			m_pObject->DecRefCount();
		}
	}

	T* m_pObject;
};
// An entry handed to the owner: a reference-counted pointer at +0x10.
struct NiTListItem_NiPointer_BSFadeNode
{
	void* m_pkNext;  // 00
	void* m_pkPrev;  // 08
	NiPointer<NiRefObject> m_element;  // 10
};

// The owner's member at +0x10 that takes the entry (BSPointerAllocator_Deallocate).
struct EntryList
{
	void* m_head;  // 00

	void BSPointerAllocator_Deallocate(NiTListItem_NiPointer_BSFadeNode* a_entry);
};

// An owner whose current entry sits at +0x18 and whose list is at +0x10.
struct FadeNodeListT_NiPointer_BSFadeNode
{
	void* m_pkHead;  // 00
	void* m_pkTail;  // 08
	EntryList m_list;  // 10
	NiTListItem_NiPointer_BSFadeNode* pFence;  // 18

	void* FadeNodeListT_NiPointer_BSFadeNode_dtor();
	void* NiTPointerListBase_RemoveAll_BSFadeNode();
};

// Drops the current entry's pointer at +0x10 (set to null, the old object released), hands the entry to the list at
// +0x10, then NiTPointerListBase_RemoveAll_BSFadeNode on this.
void* FadeNodeListT_NiPointer_BSFadeNode::FadeNodeListT_NiPointer_BSFadeNode_dtor()
{
	NiTListItem_NiPointer_BSFadeNode* entry = pFence;
	NiRefObject* old = entry->m_element.m_pObject;
	if (old) {
		entry->m_element.m_pObject = 0;
		old->DecRefCount();
	}
	m_list.BSPointerAllocator_Deallocate(entry);
	return NiTPointerListBase_RemoveAll_BSFadeNode();
}
}   // namespace ns_FadeNodeListT_NiPointer_BSFadeNode_dtor

// @f4 0x14285ed10  bsshader/BSLight.h:205
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSLight_operator_delete(void* ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, true);
}

// @f4 0x14285edd0
namespace ns_BSLight_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSLight_dtor(void*, int);

void* BSLight_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSLight_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_BSLight_scalar_deleting_dtor

// @f4 0x14285ee70  gamebryo/corelibs/nimain/nitpointerlistbase.inl:209
namespace ns_NiTPointerListBase_AddHead_BSFadeNode {
// Allocates one list node from the owner's pool at +0x10.  src: reasoned name
extern "C" void* BSPointerAllocator_Allocate(void* pool);

// Reference-counted value held by a node.  src: reasoned name
struct Ref {
    void** vtable;      // +0
    volatile long m_uiRefCount; // +8
};

struct RefVtbl {
    void* pad000;
    void (*release)(Ref* self);     // +8
};

// Doubly-linked list node.  src: reasoned name
struct NiTListItem_NiPointer_BSFadeNode {
    NiTListItem_NiPointer_BSFadeNode* m_pkNext;         // +0
    NiTListItem_NiPointer_BSFadeNode* m_pkPrev;         // +8
    Ref* m_element;         // +0x10
};

// Owner of the linked list.  src: reasoned name
struct Owner {
    NiTListItem_NiPointer_BSFadeNode* head;         // +0
    NiTListItem_NiPointer_BSFadeNode* tail;         // +8
    uint32_t count;     // +0x10
    char pad014[4];
    char pool[0x10];    // +0x14 (allocator state starts at +0x10)
};

// Pushes a new node holding the value onto the front of the list.  src: reasoned name
void NiTPointerListBase_AddHead_BSFadeNode(Owner* self, Ref** element)
{
    NiTListItem_NiPointer_BSFadeNode* pkNode = (NiTListItem_NiPointer_BSFadeNode*)BSPointerAllocator_Allocate((char*)self + 0x10);

    Ref* old = pkNode->m_element;
    Ref* nv = *element;
    if (old != nv) {
        if (nv)
            _InterlockedIncrement(&nv->m_uiRefCount);
        pkNode->m_element = nv;
        if (old) {
            long refs = _InterlockedDecrement(&old->m_uiRefCount);
            if (refs == 0)
                ((RefVtbl*)old->vtable)->release(old);
        }
    }

    pkNode->m_pkPrev = 0;
    pkNode->m_pkNext = self->head;
    if (self->head)
        self->head->m_pkPrev = pkNode;
    else
        self->tail = pkNode;
    self->count++;
    self->head = pkNode;
}
}   // namespace ns_NiTPointerListBase_AddHead_BSFadeNode

// @f4 0x14285ef60  gamebryo/corelibs/nimain/nitpointerlistbase.inl:220
namespace ns_NiTPointerListBase_AddTail_BSFadeNode {
struct BSFadeNode {
    virtual void slot0();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct NiTListItem_NiPointer_BSFadeNode {
    NiTListItem_NiPointer_BSFadeNode* m_pkNext;
    NiTListItem_NiPointer_BSFadeNode* m_pkPrev;
    BSFadeNode* m_element;
};

struct NiTPointerListBase {
    NiTListItem_NiPointer_BSFadeNode* m_pkHead;
    NiTListItem_NiPointer_BSFadeNode* m_pkTail;
    unsigned int m_kAllocator;
};

extern NiTListItem_NiPointer_BSFadeNode* BSPointerAllocator_Allocate(unsigned int* pool);

// Appends a node holding a counted reference to the list.
void NiTPointerListBase_AddTail_BSFadeNode(NiTPointerListBase* list, BSFadeNode** element)
{
    NiTListItem_NiPointer_BSFadeNode* pkNode = BSPointerAllocator_Allocate(&list->m_kAllocator);
    BSFadeNode* old = pkNode->m_element;
    BSFadeNode* item = *element;
    if (old != item) {
        if (item) {
            _InterlockedIncrement(&item->m_uiRefCount);
        }
        pkNode->m_element = item;
        if (old) {
            unsigned int newRefCount = _InterlockedDecrement(&old->m_uiRefCount);
            if (newRefCount == 0) {
                old->DeleteThis();
            }
        }
    }
    pkNode->m_pkNext = 0;
    pkNode->m_pkPrev = list->m_pkTail;
    if (list->m_pkTail) {
        list->m_pkTail->m_pkNext = pkNode;
    } else {
        list->m_pkHead = pkNode;
    }
    ++list->m_kAllocator;
    list->m_pkTail = pkNode;
}
}   // namespace ns_NiTPointerListBase_AddTail_BSFadeNode

// @f4 0x14285eff0  bsshader/BSLight.h:114
namespace ns_FadeNodeListT_NiPointer_BSFadeNode_DeleteAfterFence {
struct BSShaderPropertyLightData {
    void* value;
};

class NiTimeController;
class NiExtraDataContainer;
class NiNode;
class NiCollisionObject;
struct BSFadeNode {
    void* unk00;
    uint32_t m_uiRefCount;
    uint32_t unk0c;
    void* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    void* unke0;
    void* unke8;
    void* unkf0;
    void* unkf8;
    NiCollisionObject* m_spCollisionObject;
    void* m_uFlags;
    void* uiUserData;
    void* unk118;
    void* unk120;
    void* m_kChildren_m_pBase;
    void* unk130;
    void* unk138;
    BSShaderPropertyLightData kLightData;
};

struct Node_FadeNodeListT_NiPointer_BSFadeNode_DeleteAfterFence {
    Node_FadeNodeListT_NiPointer_BSFadeNode_DeleteAfterFence* next;
    void* unk08;
    BSFadeNode* object;
};

struct Manager_FadeNodeListT_NiPointer_BSFadeNode_DeleteAfterFence {
    void* m_pkHead;
};

typedef void (*Hook_FadeNodeListT_NiPointer_BSFadeNode_DeleteAfterFence)(BSFadeNode*);
extern Hook_FadeNodeListT_NiPointer_BSFadeNode_DeleteAfterFence BSShaderManager_pGarbageCollectorCallback;

void FadeNodeListT_NiPointer_BSFadeNode_DetachFence(Manager_FadeNodeListT_NiPointer_BSFadeNode_DeleteAfterFence* self);
void BSShaderPropertyLightData_RemoveLight(BSShaderPropertyLightData* member, void* arg);
void FadeNodeListT_NiPointer_BSFadeNode_RemoveItem(Manager_FadeNodeListT_NiPointer_BSFadeNode_DeleteAfterFence* self, BSFadeNode* object, Node_FadeNodeListT_NiPointer_BSFadeNode_DeleteAfterFence* node);

void FadeNodeListT_NiPointer_BSFadeNode_DeleteAfterFence(Manager_FadeNodeListT_NiPointer_BSFadeNode_DeleteAfterFence* self, Node_FadeNodeListT_NiPointer_BSFadeNode_DeleteAfterFence** arIter, void* apLight) {
    FadeNodeListT_NiPointer_BSFadeNode_DetachFence(self);
    while (*arIter) {
        Node_FadeNodeListT_NiPointer_BSFadeNode_DeleteAfterFence* kprev = *arIter;
        *arIter = kprev->next;
        BSFadeNode* pfn = kprev->object;
        if (pfn) {
            BSShaderPropertyLightData_RemoveLight(&pfn->kLightData, apLight);
            if (pfn->m_uiRefCount == 1 && BSShaderManager_pGarbageCollectorCallback) {
                BSShaderManager_pGarbageCollectorCallback(pfn);
            }
            FadeNodeListT_NiPointer_BSFadeNode_RemoveItem(self, pfn, kprev);
        }
    }
}
}   // namespace ns_FadeNodeListT_NiPointer_BSFadeNode_DeleteAfterFence

// @f4 0x14285f090  gamebryo/corelibs/nimain/nitpointerlistbase.inl:50
namespace ns_NiTPointerListBase_DeleteItem_BSFadeNode {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_pObject) {
			m_pObject->DecRefCount();
		}
	}

	T* m_pObject;
};

// An entry handed to the owner: a reference-counted pointer at +0x10.
struct NiTListItem_NiPointer_BSFadeNode
{
	void* m_pkNext;  // 00
	void* m_pkPrev;  // 08
	NiPointer<NiRefObject> m_element;  // 10
};

// The owner's member at +0x10 that takes the entry (BSPointerAllocator_Deallocate).
struct EntryList
{
	void* m_head;  // 00

	void BSPointerAllocator_Deallocate(NiTListItem_NiPointer_BSFadeNode* a_entry);
};

struct EntryListOwner
{
	void* m_pkHead;  // 00
	void* m_pkTail;  // 08
	EntryList m_list;  // 10

	void NiTPointerListBase_DeleteItem_BSFadeNode(NiTListItem_NiPointer_BSFadeNode* a_entry);
};

// Drops the entry's pointer at +0x10 (set to null, the old object released), then hands the entry to the list at
// +0x10.
void EntryListOwner::NiTPointerListBase_DeleteItem_BSFadeNode(NiTListItem_NiPointer_BSFadeNode* pkItem)
{
	NiRefObject* old = pkItem->m_element.m_pObject;
	if (old) {
		pkItem->m_element.m_pObject = 0;
		old->DecRefCount();
	}
	m_list.BSPointerAllocator_Deallocate(pkItem);
}
}   // namespace ns_NiTPointerListBase_DeleteItem_BSFadeNode

// @f4 0x14285f0e0  bsshader/BSLight.h:144
namespace ns_FadeNodeListT_NiPointer_BSFadeNode_DetachFence {
struct AntiBloatAllocator { unsigned int m_uiCount; };   // the members used here
struct NiTListItem { NiTListItem* m_pkNext; NiTListItem* m_pkPrev; };   // the members used here
struct FadeNodeListT   // the members used here
{
    NiTListItem* m_pkHead;   // 0x00
    NiTListItem* m_pkTail;   // 0x08
    AntiBloatAllocator m_kAllocator;   // 0x10
};

void FadeNodeListT_NiPointer_BSFadeNode_DetachFence(FadeNodeListT* self, uint64_t arIter)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arIter);
    NiTListItem* value61 = self->m_pkHead;
    if (!(value1 != reinterpret_cast<uint64_t>(value61))) {
        const uint64_t value111 = *reinterpret_cast<const uint64_t*>(value1);
        *reinterpret_cast<uint64_t*>(arIter) = value111;
        NiTListItem* value171 = self->m_pkHead;
        NiTListItem* value201 = value171->m_pkNext;
        self->m_pkHead = value201;
        if (!(value201 == 0)) {
            value201->m_pkPrev = nullptr;
        } else {
            self->m_pkTail = nullptr;
        }
    } else {
        NiTListItem* value491 = self->m_pkTail;
        if (!(value1 != reinterpret_cast<uint64_t>(value491))) {
            *reinterpret_cast<uint64_t*>(arIter) = static_cast<uint64_t>(0);
            const uint64_t value601 = *reinterpret_cast<const uint64_t*>(value1 + 0x8);
            self->m_pkTail = reinterpret_cast<NiTListItem*>(value601);
            if (!(value601 == 0)) {
                *reinterpret_cast<uint64_t*>(value601) = static_cast<uint64_t>(0);
            } else {
                self->m_pkHead = nullptr;
            }
        } else {
            const uint64_t value871 = *reinterpret_cast<const uint64_t*>(value1 + 0x8);
            const uint64_t value911 = *reinterpret_cast<const uint64_t*>(value1);
            *reinterpret_cast<uint64_t*>(arIter) = value911;
            if (!(value871 == 0)) {
                *reinterpret_cast<uint64_t*>(value871) = value911;
            }
            if (!(value911 == 0)) {
                *reinterpret_cast<uint64_t*>(value911 + 0x8) = value871;
            }
        }
    }
    self->m_kAllocator.m_uiCount = (self->m_kAllocator.m_uiCount - 1);
}
}   // namespace ns_FadeNodeListT_NiPointer_BSFadeNode_DetachFence

// @f4 0x14285f160  gamebryo/corelibs/nimain/nitpointerlistbase.inl:333
namespace ns_NiTPointerListBase_FindPos {
struct NiTListItem_NiPointer_BSFadeNode
{
    NiTListItem_NiPointer_BSFadeNode* m_pkNext;
    uint8_t unknown008[0x8];
    uint64_t m_element;
};

struct NiTPointerListBase
{
    NiTListItem_NiPointer_BSFadeNode* m_pkHead;

    NiTListItem_NiPointer_BSFadeNode* NiTPointerListBase_FindPos(const uint64_t& value, NiTListItem_NiPointer_BSFadeNode* start);
};

NiTListItem_NiPointer_BSFadeNode* NiTPointerListBase::NiTPointerListBase_FindPos(const uint64_t& element, NiTListItem_NiPointer_BSFadeNode* kStart)
{
    if (!kStart)
    {
        kStart = m_pkHead;
    }
    if (kStart)
    {
        uint64_t target = element;
        do
        {
            const uint64_t& item = kStart->m_element;
            NiTListItem_NiPointer_BSFadeNode* kPos = kStart;
            kStart = kStart->m_pkNext;
            if (target == item)
            {
                return kPos;
            }
        } while (kStart);
    }
    return 0;
}
}   // namespace ns_NiTPointerListBase_FindPos

// @f4 0x14285f190  bsshader/BSShaderManager.h:234
namespace ns_BSShaderManager_GarbageCollectorAdd {
class NiAVObject;

class BSShaderManager
{
public:
    static void GarbageCollectorAdd(NiAVObject* apObject);
};

extern void (*BSShaderManager_pGarbageCollectorCallback)(NiAVObject*);

// src: PC_PDB_2019 0x14285f190
void BSShaderManager::GarbageCollectorAdd(NiAVObject* apObject)
{
    BSShaderManager_pGarbageCollectorCallback(apObject);
}
}   // namespace ns_BSShaderManager_GarbageCollectorAdd

// @f4 0x14285f1a0  bscore/BSTArray.inl:481
namespace ns_BSTArray_BSMultiBoundNode_BSTArrayHeapAllocator_GetAt {
// BSTArray_BSMultiBoundNode_BSTArrayHeapAllocator_GetAt: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct BSTArray_BSMultiBoundNode_ptr {
    uint64_t* pBuffer;  // 00

    uint64_t* BSTArray_BSMultiBoundNode_BSTArrayHeapAllocator_GetAt(uint32_t a_index);
};

uint64_t* BSTArray_BSMultiBoundNode_ptr::BSTArray_BSMultiBoundNode_BSTArrayHeapAllocator_GetAt(uint32_t aiIndex)
{
    return &pBuffer[aiIndex];
}
}   // namespace ns_BSTArray_BSMultiBoundNode_BSTArrayHeapAllocator_GetAt

// @f4 0x14285f1b0  gamebryo/corelibs/nimain/nitlistbase.inl:48
namespace ns_NiTListBase_GetHeadPos {
struct NiTListBase {
    void* m_pkHead;
};

void* NiTListBase_GetHeadPos(NiTListBase* self) {
    return self->m_pkHead;
}
}   // namespace ns_NiTListBase_GetHeadPos

// @f4 0x14285f1c0  bsshader/BSLight.h:266
namespace ns_BSLight_GetIsShadowLight {
class BSLight;

bool BSLight_GetIsShadowLight(const BSLight*)
{
    return false;
}
}   // namespace ns_BSLight_GetIsShadowLight

// @f4 0x14285f1d0  gamebryo/corelibs/nimain/nitpointerlistbase.inl:70
namespace ns_NiTPointerListBase_GetNext {
// The payload a list entry carries at offset 0x10.
struct ListPayload {
    void* unk00;
    void* unk08;
};

// One entry of the singly linked list.
struct ListEntry {
    ListEntry* next;
    void* unk08;
    ListPayload payload;
};

// Detach the head entry of the list and return the payload it carries.
ListPayload* NiTPointerListBase_GetNext(void* unused, ListEntry** kPos)
{
    ListPayload* element = &(*kPos)->payload;
    *kPos = (*kPos)->next;
    return element;
}
}   // namespace ns_NiTPointerListBase_GetNext

// @f4 0x14285f1e0  bsshader/BSLight.h:462
__m128 BSLight_GetProjection(uint64_t self, uint64_t arg2, uint64_t aProjection)
{
    const __m128 value1 = _mm_load_ps(reinterpret_cast<const float*>(self + 0x20));
    const __m128 value2 = _mm_load_ps(reinterpret_cast<const float*>(self + 0x30));
    const __m128 value3 = _mm_load_ps(reinterpret_cast<const float*>(self + 0x40));
    const __m128 value4 = _mm_load_ps(reinterpret_cast<const float*>(self + 0x50));
    _mm_store_ps(reinterpret_cast<float*>(aProjection), value1);
    _mm_store_ps(reinterpret_cast<float*>(aProjection + 0x10), value2);
    _mm_store_ps(reinterpret_cast<float*>(aProjection + 0x20), value3);
    _mm_store_ps(reinterpret_cast<float*>(aProjection + 0x30), value4);
    return value1;
}

// @f4 0x14285f210  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSLight_BSTArrayHeapAllocator_MoveItems {
struct BSLight;  // BSLight

// BSTArray<BSLight*, BSTArrayHeapAllocator>
struct BSLightPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSLightPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSLight*));
}
}   // namespace ns_BSTArray_BSLight_BSTArrayHeapAllocator_MoveItems

// @f4 0x14285f240  gamebryo/corelibs/nimain/nitlistbase.inl:148
namespace ns_NiTListBase_MoveToBefore {
struct NiTListItem_NiPointer_BSFadeNode {
    NiTListItem_NiPointer_BSFadeNode* m_pkNext;
    NiTListItem_NiPointer_BSFadeNode* m_pkPrev;
};

struct NiTListBase {
    NiTListItem_NiPointer_BSFadeNode* m_pkHead;
    NiTListItem_NiPointer_BSFadeNode* m_pkTail;
};

extern "C" void NiTListBase_MoveToBefore(NiTListBase* self, NiTListItem_NiPointer_BSFadeNode* kObjectToMove, NiTListItem_NiPointer_BSFadeNode* kDestination)
{
    if (kObjectToMove == kDestination) {
        return;
    }
    if (self->m_pkHead == kObjectToMove) {
        self->m_pkHead = kObjectToMove->m_pkNext;
    }
    if (self->m_pkHead == kDestination) {
        self->m_pkHead = kObjectToMove;
    }
    if (self->m_pkTail == kObjectToMove) {
        self->m_pkTail = kObjectToMove->m_pkPrev;
    }
    if (kObjectToMove->m_pkNext != nullptr) {
        kObjectToMove->m_pkNext->m_pkPrev = kObjectToMove->m_pkPrev;
    }
    if (kObjectToMove->m_pkPrev != nullptr) {
        kObjectToMove->m_pkPrev->m_pkNext = kObjectToMove->m_pkNext;
    }
    NiTListItem_NiPointer_BSFadeNode* prev = kDestination->m_pkPrev;
    kObjectToMove->m_pkNext = kDestination;
    kObjectToMove->m_pkPrev = prev;
    if (prev != nullptr) {
        prev->m_pkNext = kObjectToMove;
    }
    kDestination->m_pkPrev = kObjectToMove;
}
}   // namespace ns_NiTListBase_MoveToBefore

// @f4 0x14285f2a0  gamebryo/corelibs/nimain/nitpointerlistbase.inl:43
namespace ns_NiTPointerListBase_NewItem_BSFadeNode {
struct NiTPointerListBase;

struct NiTPointerListBase
{
    uint8_t pad0[0x10];
    unsigned char m_kAllocator[0x4]; // +0x10
};

void* BSPointerAllocator_Allocate(void*) throw();

void NiTPointerListBase_NewItem_BSFadeNode(NiTPointerListBase* apArg1)
{
    BSPointerAllocator_Allocate(apArg1->m_kAllocator);
}
}   // namespace ns_NiTPointerListBase_NewItem_BSFadeNode

// @f4 0x14285f2b0  bsshader/shaders/BSDFLightShader.h:65
uintptr_t BSDFLightShader_QBoxShape(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const uintptr_t*>(data + 0x138);
}

// @f4 0x14285f2c0  bsshader/BSLight.h:448
float BSLight_QFalloffPower(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xa0);
}

// @f4 0x14285f2d0  bsshader/BSShaderManager.h:251
namespace ns_BSShaderManager_QGarbageCollectorCallbackSet {
extern void* BSShaderManager_pGarbageCollectorCallback;

bool BSShaderManager_QGarbageCollectorCallbackSet()
{
    return BSShaderManager_pGarbageCollectorCallback != 0;
}
}   // namespace ns_BSShaderManager_QGarbageCollectorCallbackSet

// @f4 0x14285f2e0  bsshader/shaders/BSDFLightShader.h:64
namespace ns_BSDFLightShader_QHemisphereShape {
class BSGeometry;
struct BSDFLightShader {
    char m_pad_0x0[0x130];
    BSGeometry* spHemisphereShape;
    BSGeometry* QHemisphereShape();
};

BSGeometry* BSDFLightShader::QHemisphereShape() { return spHemisphereShape; }
}   // namespace ns_BSDFLightShader_QHemisphereShape

// @f4 0x14285f2f0  bsshader/BSLight.h:471
// src: PDB 1.10.155 name BSLight::QShapeCenter; description (ours): copies the observed fields in order.
uint32_t* BSLight_QShapeCenter(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[40];
    dest[1] = src[41];
    dest[2] = src[42];
    return dest;
}

// @f4 0x14285f310  bsshader/BSLight.h:477
namespace ns_BSLight_QShapeRotation {
struct BSLight {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint8_t unk60;
    void* QShapeRotation();
};

void* BSLight::QShapeRotation() {
    return &unk60;
}
}   // namespace ns_BSLight_QShapeRotation

// @f4 0x14285f320  bsshader/BSLight.h:474
// src: PDB 1.10.155 name BSLight::QShapeScale; description (ours): copies the observed fields in order.
uint32_t* BSLight_QShapeScale(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[43];
    dest[1] = src[44];
    dest[2] = src[45];
    return dest;
}

// @f4 0x14285f340  bscore/BSTArray.inl:1040
void BSTArray_BSLight_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x14285f5a0  gamebryo/corelibs/nimain/nitpointerlistbase.inl:16
namespace ns_NiTPointerListBase_RemoveAll_BSFadeNode {

struct NiTListItem
{
    NiTListItem* m_pkNext;    // +0x00
    NiTListItem* m_pkPrev;    // +0x08
    NiRefObject* m_element;  // +0x10
};

// Node storage of the list.
struct NiTListBase_AntiBloatAllocator
{
    uint32_t m_uiCount;   // +0x00
};

struct NiTPointerListBase
{
    NiTListItem* m_pkHead;   // +0x00
    NiTListItem* m_pkTail;    // +0x08
    NiTListBase_AntiBloatAllocator m_kAllocator;      // +0x10
};

extern void BSPointerAllocator_Deallocate(NiTListBase_AntiBloatAllocator* pool, NiTListItem* item);

// src: reasoned name (list node storage)
void NiTPointerListBase_RemoveAll_BSFadeNode(NiTPointerListBase* list)
{
    NiTListItem* pkCurr = list->m_pkHead;
    while (pkCurr)
    {
        NiTListItem* pkDel = pkCurr;
        pkCurr = pkCurr->m_pkNext;

        if (pkDel->m_element)
        {
            NiRefObject* object = pkDel->m_element;
            pkDel->m_element = 0;
            object->DecRefCount();
        }

        BSPointerAllocator_Deallocate(&list->m_kAllocator, pkDel);
    }

    list->m_kAllocator.m_uiCount = 0;
    list->m_pkHead = 0;
    list->m_pkTail = 0;
}
}   // namespace ns_NiTPointerListBase_RemoveAll_BSFadeNode

// @f4 0x14285f610  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSLight_BSTArrayHeapAllocator_RemoveFast {
// Stand-in (Q5 flagged until include/ has the class): data at 0, base at +0x10.
class BSTArray_BSLight_ptr {
public:
    void* pBuffer;                  // +0x00 data block
    char pad1[8];               // Q4 debt (0x08-0x0f)
    BSTArrayBase f10;           // +0x10 (size field at +0x10)

    void BSTArray_BSLight_BSTArrayHeapAllocator_RemoveFast(uint32_t idx, uint32_t num);
};

void BSTArray_BSLight_ptr::BSTArray_BSLight_BSTArrayHeapAllocator_RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t sz = f10.size;
    uint32_t avail = sz - aiIndex - aiHowMany;
    uint32_t n = avail < aiHowMany ? avail : aiHowMany;
    f10.MoveItems(pBuffer, aiIndex, sz - n, n, 8);
    f10.size -= aiHowMany;
}
}   // namespace ns_BSTArray_BSLight_BSTArrayHeapAllocator_RemoveFast

// @f4 0x14285f670  bscore/BSTArray.inl:1146
void BSTArray_BSMultiBoundNode_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x14285f6d0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSPortal_BSTArrayHeapAllocator_RemoveFast {
struct PointerArray
{
    void** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

void BSTArrayBase_MoveItems(uint32_t* count, void** entries, uint32_t start,
                   uint32_t source, uint32_t length, uint32_t elementSize);

void BSTArray_BSPortal_BSTArrayHeapAllocator_RemoveFast(PointerArray* array, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t available = array->count - aiIndex - aiHowMany;
    uint32_t moveCount = available < aiHowMany ? available : aiHowMany;
    BSTArrayBase_MoveItems(&array->count, array->entries, aiIndex, array->count - moveCount,
                  moveCount, sizeof(*array->entries));
    array->count -= aiHowMany;
}
}   // namespace ns_BSTArray_BSPortal_BSTArrayHeapAllocator_RemoveFast

// @f4 0x14285f860  gamebryo/corelibs/nimain/nitpointerlistbase.inl:148
// src: PC_PDB_2019 0x14285f860 (declaration types; members are read and written at byte offsets)

void BSPointerAllocator_Deallocate(uint8_t*, uint8_t*);
void NiTPointerListBase_RemoveHead_NiPointer();
void NiTPointerListBase_RemoveTail_NiPointer();

uint8_t* NiTPointerListBase_RemovePos_NiPointer(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    int32_t interlockedDecrement;
    int32_t interlockedDecrement2;
    t0 = *(uint64_t*)(a2);
    if ((t0 == *(uint64_t*)(self))) {
        *(uint64_t*)(a2) = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
        NiTPointerListBase_RemoveHead_NiPointer();
        return a1;
    } else {
        if ((t0 == *(uint64_t*)(self + 0x8))) {
            *(uint64_t*)(a2) = (uint64_t)0;
            NiTPointerListBase_RemoveTail_NiPointer();
            return a1;
        } else {
            t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8);
            t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
            *(uint64_t*)(a2) = t2;
            if ((t1 != (uint64_t)0)) {
                *(uint64_t*)((uint8_t*)(uint8_t*)t1) = t2;
                v0 = t1;
            } else {
                v0 = (uint64_t)0;
            }
            if ((t2 != (uint64_t)0)) {
                *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x8) = v0;
                v1 = t2;
            } else {
                v1 = (uint64_t)0;
            }
            t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x10);
            if ((t3 != (uint64_t)0)) {
                _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
                v2 = t3;
            } else {
                v2 = (uint64_t)0;
            }
            t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x10);
            if ((t4 != (uint64_t)0)) {
                *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x10) = (uint64_t)0;
                interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
                if ((interlockedDecrement == 0)) {
                    ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t4) + 0x8))();
                }
            }
            BSPointerAllocator_Deallocate((self + 0x10), (uint8_t*)t0);
            *(uint32_t*)(self + 0x10) = (*(uint32_t*)(self + 0x10) - 1);
            *(uint64_t*)(a1) = v2;
            if ((v2 != (uint64_t)0)) {
                _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)v2 + 0x8));
                v3 = v2;
            } else {
                v3 = (uint64_t)0;
            }
            *(uint64_t*)(a1) = v3;
            if ((v3 != (uint64_t)0)) {
                interlockedDecrement2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)v3 + 0x8));
                if ((interlockedDecrement2 == 0)) {
                    ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)v3) + 0x8))(v3);
                }
                v4 = v3;
            } else {
                v4 = (uint64_t)0;
            }
            return a1;
        }
    }
}

// @f4 0x142c09da0
namespace ns_atexit_BSLight_spFadeNodeListFenceObject {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* BSLight_spFadeNodeListFenceObject;

void atexit_BSLight_spFadeNodeListFenceObject()
{
    NiRefObject* object = BSLight_spFadeNodeListFenceObject;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_BSLight_spFadeNodeListFenceObject

// @f4 0x14285b250  bsshader/BSLight.cpp:294
namespace ns_BSLight_RemoveLightFromRoomAndPortals {
template <class T>
struct SceneLinks : BSTArrayHeapAllocator, BSTArrayBase {
    int find(T* item) const {
        int index = -1;
        for (unsigned i = 0; i < size && index == -1; ++i)
            if (static_cast<T**>(data)[i] == item)
                index = i;
        return index;
    }
    void removeAt(unsigned index) {
        unsigned remaining = size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        MoveItems(data, index, size - moved, moved, sizeof(T*));
        --size;
    }
};

struct BSMultiBoundRoom;
struct BSPortal;
struct BSLight {
    char sceneState[0xf0];
    SceneLinks<BSMultiBoundRoom> kMultiboundRooms;
    SceneLinks<BSPortal> kPortals;
};
struct BSPortalSharedNode {
    char objectState[0x140];
    SceneLinks<BSLight> kLights;
};
struct BSPortal {
    char memberState[0x140];
    BSPortalSharedNode* spSharedGeometry;
};
struct NiTListItem_BSPortal_ptr {
    NiTListItem_BSPortal_ptr* m_pkNext;
    NiTListItem_BSPortal_ptr* m_pkPrev;
    BSPortal* m_element;
};
struct BSMultiBoundRoom {
    char groupState[0x150];
    NiTListItem_BSPortal_ptr* kPortalList_m_pkHead;
    char listState[0x40];
    SceneLinks<BSLight> kLights;
};
struct SceneFilter;
void* BSPortalGraphEntry_GetVisibilityFromMap(SceneFilter*, BSPortalSharedNode*);

void BSLight_RemoveLightFromRoomAndPortals(BSLight* owner, SceneFilter* apPortalGraphEntry, BSMultiBoundRoom* apRoom)
{
    int ownerIndex = apRoom->kLights.find(owner);
    if (ownerIndex != -1)
        apRoom->kLights.removeAt(ownerIndex);
    int groupIndex = owner->kMultiboundRooms.find(apRoom);
    if (groupIndex != -1)
        owner->kMultiboundRooms.removeAt(groupIndex);
    NiTListItem_BSPortal_ptr* kportaliter = apRoom->kPortalList_m_pkHead;
    while (kportaliter) {
        BSPortal*& value = kportaliter->m_element;
        kportaliter = kportaliter->m_pkNext;
        BSPortal* pportal = value;
        if (pportal && (!apPortalGraphEntry || !BSPortalGraphEntry_GetVisibilityFromMap(apPortalGraphEntry, pportal->spSharedGeometry))) {
            int objectOwnerIndex = pportal->spSharedGeometry->kLights.find(owner);
            if (objectOwnerIndex != -1)
                pportal->spSharedGeometry->kLights.removeAt(objectOwnerIndex);
            int memberIndex = owner->kPortals.find(pportal);
            if (memberIndex != -1)
                owner->kPortals.removeAt(memberIndex);
        }
    }
}
}   // namespace ns_BSLight_RemoveLightFromRoomAndPortals

// @f4 0x14285b4c0  bsshader/BSLight.cpp:343
namespace ns_BSLight_AddObject {
// src: reasoned 0x14285b4c0
class BSCullingProcess;
class NiGeometry_x { public: char pad[0xbc]; int vertexCount; };
class NiAVObject {
public:
    virtual void v0(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void v3();
    virtual NiGeometry_x* IsNode();
    char pad[0x108 - 8];
    unsigned __int64 m_uFlags;
};
class NiRefObject { public: virtual ~NiRefObject(); virtual void DeleteThis(); virtual void v2(); };
class BSLight : public NiRefObject {
public:
    virtual bool GetIsShadowLight();
    void AddObject(NiAVObject* apAVObject, BSCullingProcess* apCullingProcess, bool abActiveOnly);
    friend void BSLight_AddObject(BSLight*, NiAVObject*, BSCullingProcess*, bool);
protected:
    void ParseObjectAddRadius(NiAVObject* apAVObject, BSCullingProcess* apCullingProcess, bool abActiveOnly);
};
void BSLight_AddObject(BSLight* self, NiAVObject* apAVObject, BSCullingProcess* apCullingProcess, bool abActiveOnly)
{
    if (self->GetIsShadowLight())
        return;
    if (!apAVObject)
        return;
    NiGeometry_x* pnode = apAVObject->IsNode();
    if (!pnode)
        return;
    if (abActiveOnly) {
        unsigned __int64 f = apAVObject->m_uFlags;
        unsigned char b42 = (unsigned char)(f >> 42) & 1;
        if (!b42) {
            unsigned char b11 = (unsigned char)(f >> 11) & 1;
            if (!b11)
                return;
        }
    }
    if (apAVObject->m_uFlags & 1)
        return;
    if (pnode->vertexCount == 0)
        return;
    self->ParseObjectAddRadius((NiAVObject*)pnode, apCullingProcess, abActiveOnly);
}
}   // namespace ns_BSLight_AddObject

// @f4 0x14285b560  bsshader/BSLight.cpp:371
namespace ns_BSLight_AddObjectCullVis {
class NiNode;
class BSFadeNode;


class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual NiNode* IsNode();          // 20
    virtual void IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();  // 30

    bool GetFlag(unsigned int uiBit) const { return ((m_uFlags >> uiBit) & 1) != 0; }

    char pad08[0xb0 - 0x08];
    NiBound m_kWorldBound;       // B0
    char padc0[0x108 - 0xc0];
    unsigned __int64 m_uFlags;   // 108
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiNode : public NiAVObject {
public:
    char pad110[0x120 - 0x110];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;  // 120
};

class BSFadeNode : public NiNode {
};

class BSCullingProcess {
public:
    virtual void GetRTTI();
    virtual void Unk01();
    virtual void Unk02();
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
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void AppendVirtual();
    virtual void AppendNonAccum();
    virtual void Unk29();
    virtual void Unk30();
    virtual bool TestBaseVisibility(const NiBound& kBound);  // F8
};

class BSLight : public NiRefObject {
public:
    void AddObjectCullVis(NiAVObject* apAVObject, BSCullingProcess* apCullingProcess, bool abActiveOnly);
    void AddFadeNode(BSFadeNode* apFadeNode);
};

// src: PC_PDB_2019 0x14285b560
void BSLight::AddObjectCullVis(NiAVObject* apAVObject, BSCullingProcess* apCullingProcess, bool abActiveOnly)
{
    if (abActiveOnly && !apAVObject->GetFlag(42) && !apAVObject->GetFlag(11))
        return;
    if (!apAVObject)
        return;

    NiNode* pnode = apAVObject->IsNode();
    if (!pnode || !apCullingProcess->TestBaseVisibility(apAVObject->m_kWorldBound))
        return;

    unsigned int iarraycount = pnode->m_kChildren.m_usSize;
    for (unsigned int i = 0; i < iarraycount; ++i) {
        NiAVObject* pchild = pnode->m_kChildren.m_pBase[i];
        if (!pchild)
            continue;
        if (pchild->GetFlag(14)) {
            BSFadeNode* pfn = pchild->IsFadeNode();
            if (pfn) {
                if (apCullingProcess->TestBaseVisibility(apAVObject->m_kWorldBound))
                    AddFadeNode(pfn);
                continue;
            }
        }
        AddObjectCullVis(pchild, apCullingProcess, abActiveOnly);
    }
}
}   // namespace ns_BSLight_AddObjectCullVis

// @f4 0x14285b860  bsshader/BSLight.cpp:473
namespace ns_BSLight_AddFadeNodeLocked {
extern "C" __declspec(dllimport) int __stdcall SwitchToThread();

struct Request;

struct BSLight;
void BSLight_AddFadeNode(BSLight* queue, Request* request);

// Queue guarded by a simple yield lock at 0x160.
struct BSLight
{
    uint8_t pad000[0x160];
    long uiAddFadeNodeLock;  // 0x160

    void BSLight_AddFadeNodeLocked(Request* request);
};

// Runs the queue operation while holding the lock, yielding the thread while it is taken.
void BSLight::BSLight_AddFadeNodeLocked(Request* apFadeNode)
{
    while (_InterlockedCompareExchange(&uiAddFadeNodeLock, 1, 0) == 1)
        SwitchToThread();
    _mm_mfence();
    BSLight_AddFadeNode(this, apFadeNode);
    uiAddFadeNodeLock = 0;
}
}   // namespace ns_BSLight_AddFadeNodeLocked

// @f4 0x14285b8d0  bsshader/BSLight.cpp:487
class Item {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void* IsNode();  // slot 4
};
void BSLight_ParseObjectRemove(void* object, void* value);

// Passes the item's slot-4 value to BSLight_ParseObjectRemove when there is one.
void BSLight_RemoveObject(void* object, Item* apAVObject)
{
    if (apAVObject) {
        void* pnode = apAVObject->IsNode();
        if (pnode) {
            BSLight_ParseObjectRemove(object, pnode);
        }
    }
}

// @f4 0x14285b910  bsshader/BSLight.cpp:497
namespace ns_BSLight_RemoveFadeNode {
// src: RTTI, the scene graph's primary inheritance chain.
class NiObject : public NiRefObject {};
class NiAVObject : public NiObject {};
class NiNode : public NiAVObject {};
class BSFadeNode : public NiNode {
    template <class T> friend class NiPointer;
};
class NiLight;

// src: PC_PDB_2019, reference-counted scene object pointer.
template <class T>
class NiPointer {
public:
    NiPointer(T* object) : m_pObject(object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    // src: reasoned name for initializing a lookup view.
    enum Borrowed { Borrow };
    NiPointer(T* object, Borrowed) : m_pObject(object) {}

    // Q14: Keep the pointer load in the deletion path after the reference-count update.
    ~NiPointer() throw()
    {
        if (m_pObject) {
            const long count = DecrementReference(m_pObject);
            if (count == 0)
                m_pObject->DeleteThis();
        }
    }

private:
    // src: reasoned name for the atomic reference count update.
    static long DecrementReference(T* object)
    {
        return _InterlockedDecrement(reinterpret_cast<long*>(&object->m_uiRefCount));
    }

    T* m_pObject; // src: reasoned name for the retained object.
};

// src: PC_PDB_2019, list type and specialization in the Remove symbol.
template <class T>
class NiTPointerAllocator;
template <class T>
class NiTListItem;

template <class Allocator, class T>
class NiTListBase {
protected:
    virtual ~NiTListBase();

    // src: reasoned names for the doubly linked list state.
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    unsigned int m_uiCount;
};

template <class Allocator, class T>
class NiTPointerListBase : public NiTListBase<Allocator, T> {
public:
    // src: PC_PDB_2019 0x14285f3a0
    T Remove(const T& item) throw(); // Q14: The removal call has no exception cleanup in this build.
    T RemovePos(void*& position) throw(); // src: PC_PDB_2019 0x14285f860
};

template <class T>
class FadeNodeListT : public NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, T> {
public:
    // src: PC_PDB_2019 0x14285f7b0
    void RemoveItem(BSFadeNode* node, void* position) throw()
    {
        if (!position) {
            // Q14: The scoped reference owns the node while the list reads the lookup key.
            static_assert(sizeof(T) == sizeof(position), "Lookup key must fit in the cursor storage");
            static_assert(__alignof(T) <= __alignof(void*), "Lookup key must use pointer alignment");
            const T* key = ::new (&position) T(node, T::Borrow);
            const T retainedNode(node);
            const T removed = this->Remove(*key);
        } else {
            this->RemovePos(position);
        }
    }

};

// src: PC_PDB_2019, aligned position and rotation types in BSLight.
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};


// src: PC_PDB_2019, BSLight layout through FadeNodeListLock.
class BSLight : public NiRefObject {
public:
    void RemoveFadeNode(BSFadeNode* apGeom);

private:
    float fLODDimmer;
    float fLuminance;
    unsigned int usFrustumCull;
    DirectX::XMFLOAT4X4A kGoboProjection;
    NiMatrix3 kShapeRotation;
    NiPoint3A bPointPosition;
    union {
        float fCenterAndHalfExtents[6];
        float fRadius;
        float fSpotParam[2];
    };
    NiPointer<NiLight> spLight;
    FadeNodeListT<NiPointer<BSFadeNode> > lFadeNodeList;
    BSSpinLock FadeNodeListLock;
};

// src: PC_PDB_2019 0x14285b910
void BSLight::RemoveFadeNode(BSFadeNode* apGeom)
{
    BSAutoLock<BSSpinLock> lock(FadeNodeListLock);
    lFadeNodeList.RemoveItem(apGeom, nullptr);
}
}   // namespace ns_BSLight_RemoveFadeNode

// @f4 0x14285bb70  bsshader/BSLight.cpp:831
namespace ns_BSLight_InitSDM {
struct NiRefObject {
    virtual void s0();
    virtual void DeleteThis();
};

extern "C" {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSLight_spFadeNodeListFenceObject;
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, unsigned char);
__int64 BSFadeNode_ctor(__int64);
__int64 BSFixedString_ctor_char(__int64, __int64);
void NiObjectNET_SetName_2(__int64, __int64);
void BSFixedString_dtor(__int64);
}

void BSLight_InitSDM(__int64 dummy)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    __int64 result = (__int64)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x1c0, 0x10, 1);
    if (result != 0) {
        result = BSFadeNode_ctor(result);
    }
    __int64 old = (__int64)BSLight_spFadeNodeListFenceObject;
    if (old != result) {
        __int64 prev = old;
        if (result != 0) {
            _InterlockedIncrement((long*)(result + 8));
        }
        old = result;
        BSLight_spFadeNodeListFenceObject = (void*)result;
        if (prev != 0) {
            if (_InterlockedDecrement((long*)(prev + 8)) == 0) {
                ((NiRefObject*)prev)->DeleteThis();
            }
            old = (__int64)BSLight_spFadeNodeListFenceObject;
        }
    }
    __int64 temp;
    __int64 str = BSFixedString_ctor_char((__int64)&temp, (__int64)"fence");
    NiObjectNET_SetName_2(old, str);
    BSFixedString_dtor((__int64)&temp);
}
}   // namespace ns_BSLight_InitSDM

// @f4 0x14285bc30  bsshader/BSLight.cpp:837
namespace ns_BSLight_KillSDM {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

extern NiRefObject* BSLight_spFadeNodeListFenceObject;

void BSLight_KillSDM()
{
	NiRefObject* pObject = BSLight_spFadeNodeListFenceObject;
	if (pObject)
	{
		BSLight_spFadeNodeListFenceObject = 0;
		if (_InterlockedDecrement(&pObject->m_uiRefCount) == 0)
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSLight_KillSDM

// @f4 0x14285bc60  bsshader/BSLight.cpp:1018
namespace ns_BSLight_SetLight {
struct NiRTTI {
    const char* m_pcName;           // src: reasoned name from the type descriptor
    const NiRTTI* m_pkBaseRTTI;     // src: reasoned name from the base type chain
};

extern const NiRTTI NiPointLight_ms_RTTI;
extern const NiRTTI NiAmbientLight_ms_RTTI;

class NiRefObject { // src: RTTI
public:
    virtual ~NiRefObject();
    virtual void DeleteThis(); // src: reasoned name from the reference release

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount() {
        const unsigned int count = static_cast<unsigned int>(_InterlockedDecrement(&m_uiRefCount));
        if (count == 0)
            DeleteThis();
    }

private:
    volatile long m_uiRefCount; // src: reasoned name from the atomic reference count
};

template <class T>
class NiPointer { // src: PC_PDB_2019, BSLight::spLight
public:
    NiPointer& operator=(T* object) {
        T* previous = m_pObject;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

private:
    T* m_pObject; // src: reasoned name from the reference assignment
};

class NiObject : public NiRefObject { // src: RTTI
public:
    virtual const NiRTTI* GetRTTI() const; // src: PC_PDB_2019, NiLight vtable slot 2

    static bool IsKindOf(const NiRTTI* type, const NiObject* object) {
        if (!object)
            return false;
        return object->IsKindOf(type);
    }

    bool IsKindOf(const NiRTTI* type) const { // src: reasoned name from the base type search
        for (const NiRTTI* current = GetRTTI(); current; current = current->m_pkBaseRTTI) {
            if (current == type)
                return true;
        }
        return false;
    }
};

class NiExtraData;
class NiTimeController;
class NiNode;

class NiObjectNET : public NiObject { // src: RTTI
    const char* m_kName;                      // src: modding community
    NiPointer<NiTimeController> m_spControllers;
    NiExtraData** pExtra;
};

__declspec(align(16)) struct NiPoint3A { // src: PC_PDB_2019, BSLight::bPointPosition
    float x;
    float y;
    float z;

    NiPoint3A& operator=(const NiPoint3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};


struct NiTransform { // src: modding community
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiAVObject : public NiObjectNET { // src: RTTI
public:
    NiNode* m_pkParent;     // src: modding community
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

class NiLight : public NiAVObject {}; // src: RTTI

namespace DirectX {
__declspec(align(16)) struct XMFLOAT4X4A { // src: PC_PDB_2019, BSLight::kGoboProjection
    float m[4][4];
};
}

class BSFadeNode;
class BSMultiBoundNode;
class BSPortal;
class BSPortalGraph;
class BSCullingProcess;
class BSGeometry;
class NiCamera;
class NiTexture;

template <class T>
class FadeNodeListT { // src: PC_PDB_2019, BSLight::lFadeNodeList
    struct Node {
        T item;
        Node* next;
    };

    Node* head; // src: reasoned names for the list state
    Node* tail;
    Node* freeNodes;
    unsigned int size;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {}; // src: PC_PDB_2019, BSLight::kPortals

class BSLight : public NiRefObject { // src: PC_PDB_2019, BSLight layout
public:
    virtual void SetLight(NiLight* apLight);

private:
    float fLODDimmer;
    float fLuminance;
    unsigned int usFrustumCull;
    DirectX::XMFLOAT4X4A kGoboProjection;
    NiMatrix3 kShapeRotation;
    NiPoint3A bPointPosition;
    union {
        float fCenterAndHalfExtents[6];
        float fRadius;
        float fSpotParam[2];
    };
    NiPointer<NiLight> spLight;
    FadeNodeListT<NiPointer<BSFadeNode> > lFadeNodeList;
    BSSpinLock FadeNodeListLock;
    void* kGeomListFence;
    BSTArray<BSMultiBoundNode*, BSTArrayHeapAllocator> kMultiboundRooms;
    BSTArray<BSPortal*, BSTArrayHeapAllocator> kPortals;
    BSTArray<NiNode*, BSTArrayHeapAllocator> kProcessedNodes;
    BSPortalGraph* pPortalGraph;
    BSCullingProcess* pCullingProcess;
    NiPointer<BSGeometry> spGeometry;
    NiPointer<NiCamera> spCamera;
    NiPointer<NiTexture> spGoboTexture;
    unsigned int uiAddFadeNodeLock;
    unsigned int LensFlareLastFrame;
    unsigned int LensFlareFrameCount;
    unsigned int LensFlareIndex;
    bool bPointLight;
    bool bAmbientLight;
    bool bDynamicLight;
};

// src: PC_PDB_2019 0x14285bc60
void BSLight::SetLight(NiLight* apLight) {
    spLight = apLight;
    bPointLight = NiObject::IsKindOf(&NiPointLight_ms_RTTI, apLight);
    if (bPointLight && bDynamicLight)
        bPointPosition = apLight->m_kWorld.m_Translate;
    if (!bPointLight)
        fLODDimmer = 1.0f;
    if (!apLight) {
        bAmbientLight = false;
        return;
    }
    bAmbientLight = apLight->IsKindOf(&NiAmbientLight_ms_RTTI);
}
}   // namespace ns_BSLight_SetLight

// @f4 0x14285c3c0  bsshader/BSLight.cpp:1281
namespace ns_BSLight_InsertUnusedFence {
struct NiTListItem_NiPointer_BSFadeNode {
    NiTListItem_NiPointer_BSFadeNode* m_pkNext;
    NiTListItem_NiPointer_BSFadeNode* m_pkPrev;
};

struct BSLight {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t fSpotParam;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t spLight;
    NiTListItem_NiPointer_BSFadeNode* lFadeNodeList_m_pkHead;
    NiTListItem_NiPointer_BSFadeNode* lFadeNodeList_m_pkTail;
    uint32_t lFadeNodeList_m_kAllocator;
    uint32_t unkD4;
    NiTListItem_NiPointer_BSFadeNode* lFadeNodeList_pFence;
    BSSpinLock FadeNodeListLock;
    uint64_t kGeomListFence;
    void InsertUnusedFence();
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t mode);

void BSLight::InsertUnusedFence()
{
    BSSpinLock* lock = &this->FadeNodeListLock;
    BSSpinLock_Lock(lock, 0);

    NiTListItem_NiPointer_BSFadeNode* node = lFadeNodeList_pFence;
    node->m_pkPrev = 0;
    node->m_pkNext = lFadeNodeList_m_pkHead;

    if (lFadeNodeList_m_pkHead != 0)
        lFadeNodeList_m_pkHead->m_pkPrev = node;
    else
        lFadeNodeList_m_pkTail = node;

    ++lFadeNodeList_m_kAllocator;
    lFadeNodeList_m_pkHead = node;
    kGeomListFence = (uint64_t)node;

    if (lock != 0) {
        uint32_t previous = lock->lockCount;
        uint32_t remaining = previous - 1;
        if (remaining == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, remaining, previous);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace ns_BSLight_InsertUnusedFence

// @f4 0x14285c460  bsshader/BSLight.cpp:1293
namespace ns_BSLight_RemoveUnusedGeom {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Table
{
    void FadeNodeListT_NiPointer_BSFadeNode_DeleteAfterFence(void* key, void* owner) throw();
};

struct BSLight
{
    void BSLight_RemoveUnusedGeom();

    char pad00[0xc0];
    Table table;          // 0xc0
    char padc1[0xe0 - 0xc1];
    BSSpinLock FadeNodeListLock;                // 0xe0
    char pade8[8];                  // 0xe8
};

void BSLight::BSLight_RemoveUnusedGeom()
{
    BSAutoLock guard(&FadeNodeListLock);
    table.FadeNodeListT_NiPointer_BSFadeNode_DeleteAfterFence(pade8, this);
}
}   // namespace ns_BSLight_RemoveUnusedGeom

// @f4 0x14285c740  bsshader/BSLight.cpp:1355
namespace ns_BSLight_ComputeProjection {
class NiCamera {
  public:
    NiPoint3 GetAxis(int i) const {
        const NiPoint4 &axis = m_kWorld.m_Rotate.m_pEntry[i];
        NiPoint3 point = {axis.v.x, axis.v.y, axis.v.z};
        return point;
    }

    char objectData[0x70];
    NiTransform m_kWorld;
};

namespace DirectX {
struct XMMATRIX {
    __m128 rows[4];

    __m128 transform(const __m128 &row) const {
        // Pair the Y and W products, then X and Z, before the final sum.
        return _mm_add_ps(
            _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(row, row, 0x55), rows[1]),
                       _mm_mul_ps(_mm_shuffle_ps(row, row, 0xff), rows[3])),
            _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(row, row, 0x00), rows[0]),
                       _mm_mul_ps(_mm_shuffle_ps(row, row, 0xaa), rows[2])));
    }
};

inline XMMATRIX operator*(const XMMATRIX &a, const XMMATRIX &b) {
    XMMATRIX result = {{
        b.transform(a.rows[0]), b.transform(a.rows[1]),
        b.transform(a.rows[2]), b.transform(a.rows[3])
    }};
    return result;
}

struct __declspec(align(16)) XMFLOAT4X4A {
    float m[4][4];
};
} // namespace DirectX

using DirectX::XMMATRIX;

class BSLight {
  public:
    void ComputeProjection(DirectX::XMFLOAT4X4A &, const NiCamera *, const NiFrustum &, bool) const;
};

namespace BSGraphics {
class State {
  public:
    void CalculateCameraViewProj(DirectX::XMMATRIX &, DirectX::XMMATRIX &, DirectX::XMMATRIX &,
                                 const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiFrustum &) const;
};
} // namespace BSGraphics

extern BSGraphics::State BSGraphics_gState;
extern const __m128 xmm_0000000000000000000000003f000000, xmm_00000000000000003f00000000000000, DirectX_g_XMIdentityR2, xmm_3f800000000000003f0000003f000000;

// src: PC_PDB_2019 0x14285c740
void BSLight::ComputeProjection(DirectX::XMFLOAT4X4A &aOutProj, const NiCamera *apCamera,
                                const NiFrustum &akFrustum, bool abParabolic) const {
    NiFrustum kfrustum = akFrustum;
    kfrustum.m_fBottom = akFrustum.m_fTop;
    kfrustum.m_fTop = akFrustum.m_fBottom;

    NiPoint3 forward = apCamera->GetAxis(0);
    NiPoint3 up = apCamera->GetAxis(1);
    NiPoint3 right = apCamera->GetAxis(2);
    XMMATRIX kview, kproj, kviewproj;
    BSGraphics_gState.CalculateCameraViewProj(kview, kproj, kviewproj, forward, up, right, kfrustum);
    if (kfrustum.m_bOrtho && !abParabolic) {
        // Map clip-space X and Y into texture coordinates.
        XMMATRIX kshift;
        kshift.rows[0] = xmm_0000000000000000000000003f000000;
        kshift.rows[1] = xmm_00000000000000003f00000000000000;
        kshift.rows[2] = DirectX_g_XMIdentityR2;
        kshift.rows[3] = xmm_3f800000000000003f0000003f000000;
        kproj = kproj * kshift;
    }

    // The view axes are right, up and forward.
    const NiPoint3 &position = apCamera->m_kWorld.m_Translate;
    const float cameraY = position.y;
    const float forwardY = forward.y;
    const float forwardX = forward.x;
    const float forwardZ = forward.z;
    float tz = forwardY * cameraY;
    tz += forwardX * position.x;
    tz = -(tz + forwardZ * position.z);
    const float tx = -(right.y * position.y + right.x * position.x + right.z * position.z);
    const float ty = -(up.y * position.y + up.x * position.x + up.z * position.z);
    kview.rows[3].m128_f32[0] = tx;
    kview.rows[3].m128_f32[1] = ty;
    kview.rows[3].m128_f32[2] = tz;

    XMMATRIX &result = *reinterpret_cast<XMMATRIX *>(&aOutProj);
    result = kview * kproj;
}
}   // namespace ns_BSLight_ComputeProjection

// @f4 0x14285cb80  bsshader/BSLight.cpp:1431
namespace ns_BSLight_RemoveFromPortalGraph {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct iterator
    {
        T* p;
        iterator(T* ptr = 0) : p(ptr) {}
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& o) const { return p != o.p; }
    };
    iterator begin() { T* p = 0; if (size) p = static_cast<T*>(this->data); return iterator(p); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    T& operator[](uint32_t i)
    {
        return static_cast<T*>(this->data)[i];
    }

    uint32_t Find(const T& item) const
    {
        uint32_t idx = ~0u;
        uint32_t n = size;
        for (uint32_t i = 0; i < n && idx == ~0u; ++i) {
            if (static_cast<const T*>(this->data)[i] == item)
                idx = i;
        }
        return idx;
    }

    void RemoveAt(uint32_t idx)
    {
        if (size == 1) {
            if (this->data)
                size = 0;
        } else {
            MoveItems(this->data, idx, idx + 1, size - idx - 1, sizeof(T));
            --size;
        }
    }

    void Remove(const T& item)
    {
        uint32_t idx = Find(item);
        if (idx != ~0u)
            RemoveAt(idx);
    }
};

class BSLight;
class NiNode;

struct Block64
{
    uint64_t q0, q1, q2, q3, q4, q5, q6, q7;
};

class BSPortalGraph
{
public:
    Block64 b0;
    uint64_t lMultiBoundRoomList_pBuffer;
    uint64_t f48;
    uint32_t lMultiBoundRoomList_iSize;
};

class BSMultiBoundNode
{
public:
    // 0x198 = 408 = 6 * 64 (384) + 3 * 8 (24)
    Block64 b0, b1, b2, b3, b4, b5;
    uint64_t f180, f188, f190;
    BSTArray<BSLight*> kLights;
};

class BSPortalSharedNode
{
public:
    // 0x140 = 320 = 5 * 64
    Block64 b0, b1, b2, b3, b4;
    BSTArray<BSLight*> kLights;
};

class BSPortal
{
public:
    // 0x140 = 320 = 5 * 64
    Block64 b0, b1, b2, b3, b4;
    BSPortalSharedNode* pSharedNode;
};

class BSLight : public NiRefObject
{
public:
    void RemoveFromPortalGraph();

    // 0x10..0xf0 = 224 bytes = 3 * 64 (192) + 4 * 8 (32)
    Block64 b0, b1, b2;
    uint64_t fD0, lFadeNodeList_pFence, FadeNodeListLock, kGeomListFence;
    BSTArray<BSMultiBoundNode*> kMultiboundRooms;
    BSTArray<BSPortal*> kPortals;
    BSTArray<NiNode*> kProcessedNodes;
    BSPortalGraph* pPortalGraph;
};

// src: PC_PDB_2019 0x14285cb80
void BSLight::RemoveFromPortalGraph()
{
    if (pPortalGraph->lMultiBoundRoomList_iSize > 0) {
        for (uint32_t i = 0; i < kMultiboundRooms.size; ++i) {
            BSMultiBoundNode* pRoom = kMultiboundRooms[i];
            if (pRoom && pRoom->kLights.size != 0)
                pRoom->kLights.Remove(this);
        }

        for (BSPortal* pPortal : kPortals) {
            if (pPortal && pPortal->pSharedNode && pPortal->pSharedNode->kLights.size != 0)
                {
                uint32_t idx = pPortal->pSharedNode->kLights.Find(this);
                if (idx != ~0u)
                    pPortal->pSharedNode->kLights.RemoveAt(idx);
            }
        }
    }
}
}   // namespace ns_BSLight_RemoveFromPortalGraph

// @f4 0x14285cd80  bsshader/BSLight.cpp:1472
namespace ns_BSLight_SetShape {
struct NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;
    void Set(const NiPoint3& center, float radius) {
        m_kCenter = center;
        m_fRadius = radius;
    }
};
class BSGeometry {
public:
    virtual ~BSGeometry();
    virtual void DeleteThis();
    long m_uiRefCount;
    char sceneState[0x114];
    NiBound kModelBound;
};
class NiLight {
public:
    char lightData[0x150];
    NiBound ModelBound;
    void SetModelBound(const NiBound& bound) { ModelBound.Set(bound.m_kCenter, bound.m_fRadius); }
};
class BSDFLightShader {
public:
    char shaderState[0x120];
    BSGeometry* spScreenShape;
    BSGeometry* spSphereShape;
    BSGeometry* spHemisphereShape;
    BSGeometry* spBoxShape;
};
extern BSShader* BSShaderManager_GetShader(int);
extern void* NiPointer_BSGeometry_operator_assign_BGSShaderParticleGeometryData(void*, BSGeometry*);
extern bool BSGraphics_Renderer_TryLock(void*);
extern void BSGraphics_Renderer_Unlock(void*);
extern BSGeometry* BSShaderUtil_GenerateCone(float, float, float, unsigned short, NiColorA, bool);
extern char BSGraphics_gRenderer[];
extern NiColorA NiColorA_WHITE;

class BSLight {
public:
    enum eShape { BSL_SHAPE_NONE, BSL_SHAPE_SCREENQUAD, BSL_SHAPE_SPHERE, BSL_SHAPE_HEMISPHERE, BSL_SHAPE_OVOID, BSL_SHAPE_BOX, BSL_SHAPE_CONE };
    char transforms[0xa0];
    float fCenterAndHalfExtents[6];
    NiLight* spLight;
    char geometryLists[0x88];
    BSGeometry* spGeometry;
    char lightFlags[0x2d];
    bool bStencilVolume;
    bool bTemporary;
    eShape kShape;
    void SetShape(eShape aShape, float afParamX, float afParamY, float afParamZ,
                  float afParamHX, float afParamHY, float afParamHZ);
};

// src: PC_PDB_2019 0x14285cd80
void BSLight::SetShape(eShape aShape, float afParamX, float afParamY, float afParamZ,
                       float afParamHX, float afParamHY, float afParamHZ) {
    if (kShape == aShape) return;
    kShape = aShape;
    bStencilVolume = false;
    BSDFLightShader* pdflightshader = reinterpret_cast<BSDFLightShader*>(BSShaderManager_GetShader(5));
    if (!pdflightshader) return;
    switch (kShape) {
    case BSL_SHAPE_SCREENQUAD: NiPointer_BSGeometry_operator_assign_BGSShaderParticleGeometryData(&spGeometry, pdflightshader->spScreenShape); break;
    case BSL_SHAPE_SPHERE: NiPointer_BSGeometry_operator_assign_BGSShaderParticleGeometryData(&spGeometry, pdflightshader->spSphereShape); break;
    case BSL_SHAPE_HEMISPHERE:
        NiPointer_BSGeometry_operator_assign_BGSShaderParticleGeometryData(&spGeometry, pdflightshader->spHemisphereShape);
        bStencilVolume = true;
        break;
    case BSL_SHAPE_BOX:
        NiPointer_BSGeometry_operator_assign_BGSShaderParticleGeometryData(&spGeometry, pdflightshader->spBoxShape);
        fCenterAndHalfExtents[0] = afParamX;
        fCenterAndHalfExtents[1] = afParamY;
        fCenterAndHalfExtents[2] = afParamZ;
        fCenterAndHalfExtents[3] = afParamHX;
        fCenterAndHalfExtents[4] = afParamHY;
        fCenterAndHalfExtents[5] = afParamHZ;
        bStencilVolume = true;
        break;
    case BSL_SHAPE_CONE:
        if (BSGraphics_Renderer_TryLock(BSGraphics_gRenderer)) {
            NiPointer_BSGeometry_operator_assign_BGSShaderParticleGeometryData(&spGeometry, BSShaderUtil_GenerateCone(afParamX, afParamY, afParamZ, 18, NiColorA_WHITE, false));
            spLight->SetModelBound(spGeometry->kModelBound);
            BSGraphics_Renderer_Unlock(BSGraphics_gRenderer);
        }
        bStencilVolume = true;
        break;
    case BSL_SHAPE_OVOID: break;
    default:
        BSGeometry* previous = spGeometry;
        if (previous) {
            spGeometry = 0;
            if (!_InterlockedDecrement(&previous->m_uiRefCount)) previous->DeleteThis();
        }
    }
}
}   // namespace ns_BSLight_SetShape

// @f4 0x142b4ca90  bsshader/BSLight.cpp:828
void atexit_atonexit(void (*)());
void atexit_BSLight_spFadeNodeListFenceObject();

void init_BSLight_spFadeNodeListFenceObject()
{
    atexit_atonexit(atexit_BSLight_spFadeNodeListFenceObject);
}
