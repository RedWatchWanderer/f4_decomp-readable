// Functions of bsshader/ShadowSceneNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "NiObject.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "Setting.h"

// @f4 0x14280f950
namespace ns_ShadowSceneNode_AddQueuedLight {
// src: PC_PDB_2019 0x14280f950

extern "C" __declspec(thread) unsigned int etMemContextS_2;
class MemoryContext
{
public:
    MemoryContext(unsigned int context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContext() { etMemContextS_2 = previous; }
private:
    unsigned int previous;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
template<class T> class NiPointer
{
public:
    NiPointer(T* value) : ptr(value) { if (value) _InterlockedIncrement(&value->refCount); }
    T* ptr;
};
class NiLight;
class BSLight : public NiRefObject
{
public:
    virtual void SetLight(NiLight*);
    virtual bool IsShadowLight() const;
    unsigned char prefix[168];
    NiPointer<NiLight> spLight;
    unsigned char properties[177];
    bool bAmbientLight;
    unsigned char rest[30];
};
template<class T> class BSTArray
{
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
    class iterator
    {
    public:
        explicit iterator(T* p) : current(p) {}
        T& operator*() const { return *current; }
        iterator& operator++() { ++current; return *this; }
        bool operator!=(const iterator& other) const { return current != other.current; }
        T* current;
    };
    bool empty() const { return count.size == 0; }
    iterator begin() { return iterator(empty() ? 0 : static_cast<T*>(allocator.data)); }
    iterator end() { return iterator(empty() ? 0 : static_cast<T*>(allocator.data) + count.size); }
    template<class U> void Emplace(U* value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        unsigned int index = count.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (index != ~0u)
            new (static_cast<T*>(allocator.data) + index) T(value);
    }
};
class NiNode { public: unsigned char state[344]; };
class ShadowSceneNode : public NiNode
{
public:
    BSTArray<NiPointer<BSLight> > lLightList, lShadowLightList, lAmbientLightList;
    unsigned char sceneState[400];
    BSLight* AddQueuedLight(BSLight* apLight);
    void UpdateQueuedLight(BSLight*);
};
static_assert(sizeof(BSLight) == 400, "packet light layout");
static_assert(sizeof(ShadowSceneNode) == 816, "packet node layout");

BSLight* ShadowSceneNode::AddQueuedLight(BSLight* apLight)
{
    MemoryContext context(27);
    BSTArray<NiPointer<BSLight> >* list = &lLightList;
    if (apLight->IsShadowLight())
        list = &lShadowLightList;
    else if (apLight->bAmbientLight)
        list = &lAmbientLightList;
    auto&& it = list->begin();
    auto&& last = list->end();
    for (; it != last; ++it)
    {
        BSLight* current = (*it).ptr;
        if (current && current->spLight.ptr == apLight->spLight.ptr)
            return current;
    }
    list->Emplace(apLight);
    UpdateQueuedLight(apLight);
    return 0;
}
}   // namespace ns_ShadowSceneNode_AddQueuedLight

// @f4 0x1428101e0
namespace ns_ShadowSceneNode_ProcessQueuedLights {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void DecRefCount() {
        unsigned int uiNewRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiNewRefCount == 0)
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    T* m_pObject;
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
};

class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
    T* current;
    explicit BSTArrayIterator(T* p) : current(p) {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;
    __forceinline Iterator begin() {
        T* first = 0;
        if (size) first = static_cast<T*>(this->data);
        return Iterator(first);
    }
    __forceinline Iterator end() { return Iterator(!size ? 0 : static_cast<T*>(this->data) + size); }
    void DestructItems(unsigned aiStartIndex, unsigned aiCount) {
        T* next = static_cast<T*>(this->data) + aiStartIndex;
        for (unsigned i = 0; i < aiCount; ++i, ++next)
            next->~T();
    }
    void Clear() {
        if (this->data) {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
    }
};

class BSLight : public NiRefObject {
};
class BSCullingProcess;

class NiNode {
public:
    virtual ~NiNode();
    char pad08[0x138];
};

class ShadowSceneNode : public NiNode {
public:
    void ProcessQueuedLights(BSCullingProcess* apCullingProcess);
    BSLight* AddQueuedLight(BSLight* apLight);
    void RemoveQueuedLight(const NiPointer<BSLight>& apSSLight);

protected:
    unsigned int UpdateLightList(BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>& arLightList, BSCullingProcess* apCullingProcess);

public:
    bool bFrustumAddedToVis;
    float fStoredFarClip;
    unsigned int uiVisibleNonShadowLights;
    unsigned int uiVisibleShadowLights;
    unsigned int uiVisibleAmbientLights;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightList;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lShadowLightList;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lAmbientLightList;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightQueueAdd;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightQueueRemove;
    BSSpinLock SSNLightQueueCrit;
    char pad1d8[0x225 - 0x1d8];
    bool bDisableLightUpdate;
    char pad226[0x318 - 0x226];
    bool bAllowLightRemoveQueues;
};

// src: PC_PDB_2019 0x1428101e0
void ShadowSceneNode::ProcessQueuedLights(BSCullingProcess* apCullingProcess)
{
    SSNLightQueueCrit.Lock();
    for (NiPointer<BSLight>& spLight : lLightQueueAdd) {
        if (spLight)
            AddQueuedLight(spLight);
    }
    for (NiPointer<BSLight>& spLight : lLightQueueRemove) {
        if (spLight)
            RemoveQueuedLight(spLight);
    }
    lLightQueueAdd.Clear();
    lLightQueueRemove.Clear();
    bAllowLightRemoveQueues = true;
    if (!bDisableLightUpdate) {
        uiVisibleNonShadowLights = UpdateLightList(lLightList, apCullingProcess);
        uiVisibleShadowLights = UpdateLightList(lShadowLightList, apCullingProcess);
        uiVisibleAmbientLights = UpdateLightList(lAmbientLightList, apCullingProcess);
    }
    SSNLightQueueCrit.Unlock();
}
}   // namespace ns_ShadowSceneNode_ProcessQueuedLights

// @f4 0x142810960
namespace ns_ShadowSceneNode_UpdateQueuedLight {
// src: PC_PDB_2019 0x142810960

extern "C" __declspec(thread) unsigned int etMemContextS_2;
extern const float real_3d4ccccd;
extern const NiPoint3 NiPoint3_ZERO_2;

class MemoryContext {
public:
    MemoryContext(unsigned int context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContext() { etMemContextS_2 = previous; }
private:
    unsigned int previous;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};

template <class T>
class NiPointer {
public:
    T* ptr;
};

class NiBound {
public:
    NiBound() : m_kCenter(NiPoint3_ZERO_2), m_iRadius(0) {}
    void SetCenterAndRadius(const NiPoint3& arCenter, float afRadius)
    {
        m_kCenter = arCenter;
        m_fRadius = afRadius;
    }
    NiPoint3 m_kCenter;
    union {
        float m_fRadius;
        int m_iRadius;
    };
};

class NiAVObject;
class BSLight;
class BSPortalGraph;
class BSPortalGraphEntry;
class ShadowSceneNode;

extern ShadowSceneNode* BSShaderManager_St;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        explicit iterator(T* p) : current(p) {}
        T& operator*() const { return *current; }
        iterator& operator++() { ++current; return *this; }
        bool operator!=(const iterator& other) const { return current != other.current; }
        T* current;
    };

    bool empty() const { return size == 0; }
    iterator begin() { return iterator(empty() ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(empty() ? 0 : static_cast<T*>(this->data) + size); }

    void Clear(bool abFreeMemory);

    int Find(const T& arKey) const
    {
        int iResult = -1;
        for (unsigned int i = 0; i < size && iResult == -1; ++i) {
            if (static_cast<const T*>(this->data)[i] == arKey) {
                iResult = static_cast<int>(i);
            }
        }
        return iResult;
    }
};

class NiLight : public NiRefObject {
public:
    unsigned char pad10[0x90];
    NiPoint3 m_kWorldTranslate;   // +0xa0
    unsigned char padAC[0x5c];
    unsigned int m_uFlags;        // +0x108
    unsigned char pad10C[0x2c];
    float m_fRadius;              // +0x138
    unsigned char pad13C[0x08];
    float m_fDimmer;              // +0x144
};

class BSMultiBoundRoom {
public:
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14(); virtual void VFunc15();
    virtual void VFunc16(); virtual void VFunc17(); virtual void VFunc18(); virtual void VFunc19();
    virtual void VFunc20(); virtual void VFunc21(); virtual void VFunc22(); virtual void VFunc23();
    virtual void VFunc24(); virtual void VFunc25(); virtual void VFunc26(); virtual void VFunc27();
    virtual void VFunc28(); virtual void VFunc29(); virtual void VFunc30(); virtual void VFunc31();
    virtual void VFunc32(); virtual void VFunc33(); virtual void VFunc34(); virtual void VFunc35();
    virtual void VFunc36(); virtual void VFunc37(); virtual void VFunc38(); virtual void VFunc39();
    virtual void VFunc40(); virtual void VFunc41(); virtual void VFunc42(); virtual void VFunc43();
    virtual void VFunc44(); virtual void VFunc45(); virtual void VFunc46(); virtual void VFunc47();
    virtual void VFunc48(); virtual void VFunc49(); virtual void VFunc50(); virtual void VFunc51();
    virtual void VFunc52(); virtual void VFunc53(); virtual void VFunc54(); virtual void VFunc55();
    virtual void VFunc56(); virtual void VFunc57(); virtual void VFunc58(); virtual void VFunc59();
    virtual void VFunc60(); virtual void VFunc61(); virtual void VFunc62(); virtual void VFunc63();
    virtual void VFunc64(); virtual void VFunc65(); virtual void VFunc66(); virtual void VFunc67();
    virtual void VFunc68(); virtual void VFunc69();
    virtual int QIntersects(const NiBound& arBound); // slot 70 (+0x230)

    unsigned char pad08[0x190];
    BSTArray<BSLight*, BSTArrayHeapAllocator> kLights; // +0x198
};

class BSPortalGraph {
public:
    unsigned char pad00[0x40];
    BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> kRooms; // +0x40
};

class BSLight : public NiRefObject {
public:
    virtual void SetLight(NiLight*);
    virtual bool IsShadowLight() const;

    void InsertUnusedFence();
    void RemoveUnusedGeom();
    void RemoveAllObjects();
    void UpdateGoboProjection();
    void AddLightToRoomAndPortals(BSPortalGraphEntry* apEntry, BSMultiBoundRoom* apRoom, bool abFlag);
    void RemoveLightFromRoomAndPortals(BSPortalGraphEntry* apEntry, BSMultiBoundRoom* apRoom);

    unsigned char pad10[0xa8];
    NiPointer<NiLight> spLight;       // +0xb8
    unsigned char padC0[0x78];
    BSPortalGraph* pPortalGraph;      // +0x138
    unsigned char pad140[0x18];
    void* pGoboData;                  // +0x158
    unsigned char pad160[0x12];
    bool bFlag172;                    // +0x172
    unsigned char pad173[0x45];
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> kAccumArray; // +0x1b8
};

void UpdateQueuedLightHelper_AddToAccumArray(ShadowSceneNode* apNode, BSLight* apLight, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>* apArray, bool abFlag);

class ShadowSceneNode {
public:
    unsigned char pad00[0x238];
    BSPortalGraph* pPortalGraph; // +0x238

    void UpdateQueuedLight(BSLight* apLight);
};

// src: PC_PDB_2019 0x142810960
void ShadowSceneNode::UpdateQueuedLight(BSLight* apLight)
{
    MemoryContext context(27);

    if (!apLight->IsShadowLight() || (pPortalGraph && pPortalGraph->kRooms.size != 0)) {
        NiLight* pNiLight = apLight->spLight.ptr;
        if ((pNiLight->m_uFlags & 1) != 0 || pNiLight->m_fDimmer < real_3d4ccccd) {
            apLight->RemoveAllObjects();
        } else {
            apLight->pPortalGraph = pPortalGraph;
            const bool bUseMainScene = apLight->bFlag172 && (this == BSShaderManager_St);

            if (!apLight->IsShadowLight()) {
                apLight->InsertUnusedFence();
            }

            BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>* pAccum = apLight->IsShadowLight() ? &apLight->kAccumArray : nullptr;
            if (pAccum) {
                pAccum->Clear(false);
                UpdateQueuedLightHelper_AddToAccumArray(this, apLight, pAccum, bUseMainScene);
            } else if (pPortalGraph && pPortalGraph->kRooms.size != 0) {
                NiBound kBound;
                NiLight* pLight = apLight->spLight.ptr;
                kBound.SetCenterAndRadius(pLight->m_kWorldTranslate, pLight->m_fRadius);

                for (auto& spRoom : pPortalGraph->kRooms) {
                    BSMultiBoundRoom* pRoom = spRoom.ptr;
                    if (pRoom) {
                        if (pRoom->QIntersects(kBound)) {
                            if (spRoom.ptr->kLights.Find(apLight) == -1) {
                                apLight->AddLightToRoomAndPortals(nullptr, spRoom.ptr, false);
                            }
                        } else {
                            apLight->RemoveLightFromRoomAndPortals(nullptr, spRoom.ptr);
                        }
                    }
                }
            }

            if (!apLight->IsShadowLight()) {
                apLight->RemoveUnusedGeom();
            }
        }
    }

    if (apLight->pGoboData && !apLight->IsShadowLight()) {
        apLight->UpdateGoboProjection();
    }
}
}   // namespace ns_ShadowSceneNode_UpdateQueuedLight

// @f4 0x1428128e0
namespace ns_ShadowSceneNode_UpdateOcclusionPlaneVisibility {
// src: PC_PDB_2019 0x1428128e0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and enumerator names, slots, layouts)

class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiCloningProcess;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiVisibleArray;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;

// src: PDB 1.10.155 (virtual slots 0 to 39, the reference count)
class NiTransform
{
public:
    uint8_t unknown000[0x30];
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiFrustum
{
public:
    uint8_t unknown000[0x1C];
};

// src: PDB 1.10.155 (members, the default constructor, out of line in the game)
class NiPlane
{
public:
    NiPlane();

    NiPoint3 m_kNormal;
    float m_fConstant;
};

// src: PDB 1.10.155 (members, the default constructor); the constructor marks all six planes active and all six base
// plane states set (0x3F), as the game's own copy of it (0x1401d11f0) stores them
class NiFrustumPlanes
{
public:
    NiFrustumPlanes()
    {
        m_uiActivePlanes = 0x3F;
        m_uiBasePlaneStates = 0x3F;
    }

private:
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes;
    unsigned int m_uiBasePlaneStates;
    uint8_t unknown068[0x8];
};

// src: PDB 1.10.155 (members, GetWorldTranslate)
class NiAVObject : public NiObject
{
public:
    const NiPoint3& GetWorldTranslate() const { return m_kWorld.m_Translate; }

private:
    uint8_t unknown010[0x60];
    NiTransform m_kWorld;
    uint8_t unknown0b0[0x70];
};

// src: PDB 1.10.155 (base, member, GetViewFrustum)
class NiCamera : public NiAVObject
{
public:
    const NiFrustum& GetViewFrustum() const { return m_kViewFrustum; }

private:
    uint8_t unknown120[0x40];
    NiFrustum m_kViewFrustum;
    uint8_t unknown17c[0x24];
};

// src: PDB 1.10.155 (members, constructor, virtual destructor, SetCamera and its parameter, GetCamera, SetFrustum)
class NiCullingProcess
{
public:
    NiCullingProcess(NiVisibleArray*);
    virtual ~NiCullingProcess();

    const NiCamera* GetCamera() const { return m_pkCamera; }
    void SetCamera(const NiCamera* apCamera) { m_pkCamera = apCamera; }
    void SetFrustum(const NiFrustum&);

private:
    uint8_t unknown008[0x10];
    const NiCamera* m_pkCamera;
    uint8_t unknown020[0x100];
};

// src: PDB 1.10.155 (list item members; the list base's head, GetHeadPos; the pointer list's GetNext)
template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template <class T>
class NiTPointerList
{
public:
    void* GetHeadPos() const { return m_pkHead; }

    // the element at the position, which then moves on to the next item
    const T& GetNext(void*& position) const
    {
        const T& current = static_cast<NiTListItem<T>*>(position)->m_element;
        position = static_cast<NiTListItem<T>*>(position)->m_pkNext;
        return current;
    }

private:
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    uint8_t unknown010[0x8];
};

// src: PDB 1.10.155 (enumerators)
class BSMultiBoundShape
{
public:
    enum BSMBCullResult
    {
        BS_CULL_UNTESTED = 0,
        BS_CULL_VISIBLE = 1,
        BS_CULL_CULLED = 2,
        BS_CULL_OCCLUDED = 3
    };
};

// src: PDB 1.10.155 (slot 40 GetIsPlane, member, SetCullResult and its parameter)
class BSOcclusionShape : public NiObject
{
public:
    virtual bool GetIsPlane() = 0;  // slot 40

    void SetCullResult(BSMultiBoundShape::BSMBCullResult kcullres) { kCullResult = kcullres; }

private:
    uint8_t unknown010[0x40];
    BSMultiBoundShape::BSMBCullResult kCullResult;
};

// src: PDB 1.10.155 (WithinAdjustedFrustum, ViewerOnCorrectSide)
class BSOcclusionPlane : public BSOcclusionShape
{
public:
    bool WithinAdjustedFrustum(const NiPoint3&);
    bool ViewerOnCorrectSide(const NiPoint3&);
};

// src: PDB 1.10.155 (member)
class BSPortalGraph
{
public:
    uint8_t unknown000[0x10];
    NiTPointerList<BSOcclusionShape*> lOccluderList;
};

// src: PDB 1.10.155 (member, UpdateOcclusionPlaneVisibility)
class ShadowSceneNode
{
public:
    void UpdateOcclusionPlaneVisibility(NiCamera* apCamera);

private:
    uint8_t unknown000[0x238];
    BSPortalGraph* pBSPortalGraph;
};

// Marks each occlusion plane of the portal graph visible when the culling camera is within its adjusted frustum and
// the viewer is on its correct side, otherwise culled.
void ShadowSceneNode::UpdateOcclusionPlaneVisibility(NiCamera* apCamera)
{
    if (!pBSPortalGraph)
        return;

    NiCullingProcess kcullproc(0);
    kcullproc.SetCamera(apCamera);
    kcullproc.SetFrustum(apCamera->GetViewFrustum());

    NiTPointerList<BSOcclusionShape*>& occluders = pBSPortalGraph->lOccluderList;
    void* position = occluders.GetHeadPos();
    NiFrustumPlanes kPlanes;  // declared but never used, as the PDB and the game's code show
    while (position)
    {
        BSOcclusionShape* shape = occluders.GetNext(position);
        if (shape && shape->GetIsPlane())
        {
            BSOcclusionPlane* plane = static_cast<BSOcclusionPlane*>(shape);
            bool within = plane->WithinAdjustedFrustum(kcullproc.GetCamera()->GetWorldTranslate());
            bool correctSide = plane->ViewerOnCorrectSide(apCamera->GetWorldTranslate());
            plane->SetCullResult((within & correctSide) ? BSMultiBoundShape::BS_CULL_VISIBLE
                                                        : BSMultiBoundShape::BS_CULL_CULLED);
        }
    }
}
}   // namespace ns_ShadowSceneNode_UpdateOcclusionPlaneVisibility

// @f4 0x142812b50
namespace ns_ShadowSceneNode_SetFogProperty {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct ScopedMemoryContext {
  explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
  ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

  uint32_t saved;
};

extern const float real_3f000000;

template <class T>
class NiPointer {
public:
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }

  T *m_pObject;
};

struct FogColor {
  float r, g, b;
};

class BSFogProperty : public NiRefObject {
public:
  BSFogProperty() throw();
  static void *operator new(size_t aSize) throw() { return MemoryManager::Instance().Allocate(aSize, 0, false); }

  unsigned char pad10[0x20];
  FogColor kNearColor;     // 0x30
  FogColor kFarColor;      // 0x3c
  float fNearDistance;     // 0x48
  float fNearFarDistance;  // 0x4c
  float fFarNearDistance;  // 0x50
  float fFarDistance;      // 0x54
  unsigned char pad58[0x18];
  FogColor kAmbient;       // 0x70
  float fNearScale;        // 0x7c
  float fFarScale;         // 0x80
  unsigned char pad84[4];

  void SetDistances(float afNear, float afNearFar, float afNearScale, float afFarScale, float afFarNear,
                    float afFar) throw() {
    fNearDistance = afNear;
    fNearFarDistance = afNearFar;
    fNearScale = afNearScale;
    fFarScale = afFarScale;
    fFarNearDistance = afFarNear;
    fFarDistance = afFar;
  }
};

class ShadowSceneNode {
public:
  void SetFogProperty(BSFogProperty *apFog);

  unsigned char pad00[0x230];
  NiPointer<BSFogProperty> spFog;   // 0x230
};

// src: PC_PDB_2019 0x142812b50
void ShadowSceneNode::SetFogProperty(BSFogProperty *apFog) {
  ScopedMemoryContext scope(0x18);
  if (!apFog) {
    spFog = new BSFogProperty;
    float fColor = real_3f000000;
    FogColor kColor = { fColor, fColor, fColor };
    spFog->SetDistances(500000.0f, 500000.0f, 1.0f, 1.0f, 500000.0f, 500000.0f);
    spFog->kNearColor = kColor;
    spFog->kFarColor = kColor;
    spFog->kAmbient = kColor;
  } else {
    spFog = apFog;
  }
}
}   // namespace ns_ShadowSceneNode_SetFogProperty

// @f4 0x1428143b0
namespace ns_BSTArray_Add_ShadowSceneNode {
// The scene-graph nodes are only used through pointers here; the reference counting is NiRefObject's inline
// IncRefCount / DecRefCount (the shared header does not declare them yet, so the node class carries them).
class BSMultiBoundNode : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        unsigned int uiCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if (uiCount == 0)
            DeleteThis();
    }
};

class BSMultiBoundRoom : public BSMultiBoundNode
{
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& ptr)
    {
        T* pObject = ptr.m_pObject;
        m_pObject = pObject;
        if (pObject)
            pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* QData() { return static_cast<T*>(this->data); }

    template <class P0>
    unsigned int Add(P0 aP0);
};

// src: PC_PDB_2019 0x1428143b0
template <>
template <>
unsigned int BSTArray<BSMultiBoundNode*, BSTArrayHeapAllocator>::Add<NiPointer<BSMultiBoundRoom> >(NiPointer<BSMultiBoundRoom> aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, capacity, sizeof(BSMultiBoundNode*));
    if (uiIndex != (unsigned int)-1)
    {
        NiPointer<BSMultiBoundRoom> spRoom(aP0);
        new (QData() + uiIndex) BSMultiBoundNode*(spRoom);
    }
    return uiIndex;
}
}   // namespace ns_BSTArray_Add_ShadowSceneNode

// @f4 0x142814460
namespace ns_BSTArray_Add_ShadowSceneNode_2 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject
{
};

class BSMultiBoundRoom : public NiAVObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* object) : m_pObject(object)
    {
        if (object)
            _InterlockedIncrement(&object->m_uiRefCount);
    }
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object)
        {
            long count = _InterlockedDecrement(&object->m_uiRefCount);
            if (count == 0)
                object->DeleteThis();
        }
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class Arg>
    unsigned int Add(Arg aP0);

};

// src: PC_PDB_2019 0x142814460
template <>
template <>
unsigned int BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::Add<NiPointer<BSMultiBoundRoom> >(NiPointer<BSMultiBoundRoom> aP0)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int index = AddUninitialized(functor, currentCapacity, sizeof(NiPointer<NiAVObject>));
    if (index != 0xFFFFFFFF)
    {
        NiPointer<NiAVObject> item(aP0);
        new (static_cast<NiPointer<NiAVObject>*>(data) + index) NiPointer<NiAVObject>(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_ShadowSceneNode_2

// @f4 0x1428145c0
namespace ns_BSTArray_ConditionalRemove_lambda_024759aa_bool {
class BSLight;

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes items by moving as many of the last ones into their place.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        const uint32_t uiAvailable = size - auiIndex - auiCount;
        if (uiAvailable < uiMoveCount)
            uiMoveCount = uiAvailable;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(this->data)[auiIndex + i].~T();
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }

};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSLight, a NiRefObject); only the reference count is used here
class BSLight : public NiRefObject
{
};

// The functor the light list update hands to ConditionalRemove.  src: PC_PDB_2019 (<lambda_024759aa3974c863099415bbd0383369>)
struct lambda_024759aa3974c863099415bbd0383369
{
    BSContainer::ForEachResult operator()(const NiPointer<BSLight>& arspLight, bool& abShouldDelete) const
    {
        return lambda_024759aa_operator_call(arspLight, abShouldDelete);
    }

    // The lambda's body, kept out of line; the shared map names only its identical-code twin
    // UpdateLightListVisitor::operator() at this address, so it is declared under its address.
    BSContainer::ForEachResult lambda_024759aa_operator_call(const NiPointer<BSLight>& arspLight, bool& abShouldDelete) const;
};

// src: PC_PDB_2019 0x1428145c0
template void BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::ConditionalRemove<const lambda_024759aa3974c863099415bbd0383369>(
    const lambda_024759aa3974c863099415bbd0383369& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_024759aa_bool

// @f4 0x142814790
namespace ns_BSTArray_ConditionalRemove_lambda_21473b4c_bool {
class BSLight;

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes items by moving as many of the last ones into their place.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        const uint32_t uiAvailable = size - auiIndex - auiCount;
        if (uiAvailable < uiMoveCount)
            uiMoveCount = uiAvailable;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(this->data)[auiIndex + i].~T();
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }

};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSLight; only the field compared here)
class BSLight : public NiRefObject
{
public:
    char cPad10[0xb8 - 0x10];
    void* pLight;   // +0xb8 src: reasoned name (the light object the entry wraps)
};

// The functor that drops the entries for a given light (<lambda_21473b4cc14076b4d48a864bb88c417f>): captures the light
// and a removed flag by reference.
struct lambda_21473b4cc14076b4d48a864bb88c417f
{
    BSLight*& rpLight;
    bool& rbRemoved;

    BSContainer::ForEachResult operator()(const NiPointer<BSLight>& arspLight, bool& abShouldDelete) const
    {
        if (arspLight && (arspLight->pLight == rpLight->pLight || arspLight == rpLight)) {
            rbRemoved = true;
            abShouldDelete = true;
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x142814790
template void BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::ConditionalRemove<const lambda_21473b4cc14076b4d48a864bb88c417f>(
    const lambda_21473b4cc14076b4d48a864bb88c417f& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_21473b4c_bool

// @f4 0x142b4b5c0
namespace ns_init_bEnableWetnessMaterials {
// src: PC_PDB_2019 0x142b4b5c0: bEnableWetnessMaterials. One definition, two functions: its dynamic initializer 0x142b4b5c0 and its atexit
// destructor 0x142c08fb0.
SettingT<INIPrefSettingCollection> bEnableWetnessMaterials("bEnableWetnessMaterials:Display", true);
}   // namespace ns_init_bEnableWetnessMaterials

// @f4 0x142c08fb0
namespace ns_atexit_bEnableWetnessMaterials {
// src: PC_PDB_2019 0x142b4b5c0: bEnableWetnessMaterials. One definition, two functions: its dynamic initializer 0x142b4b5c0 and its atexit
// destructor 0x142c08fb0.
SettingT<INIPrefSettingCollection> bEnableWetnessMaterials("bEnableWetnessMaterials:Display", true);
}   // namespace ns_atexit_bEnableWetnessMaterials
