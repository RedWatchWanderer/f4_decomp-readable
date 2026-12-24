// Functions of shared/tesforms/world/TESObjectCELL in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"

// @f4 0x1403af060
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESObjectCELL_RunAnimations {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSJobs {
enum SyncType { kSyncNone, kSyncStart, kSyncEnd };
class JobList {
public:
  void InsertSyncPoint(SyncType);
};
} // namespace BSJobs
struct RunAnimationsParams {
  unsigned frame;
  float elapsed;
  BSJobs::JobList *animations, *postRender;
};
template <int I, int J> class BSUntypedPointerHandle {
public:
  unsigned iHandle;
};
template <class T, class U> class BSPointerHandle : public U {
public:
  BSPointerHandle(const BSPointerHandle &h) { iHandle = h.iHandle; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
namespace CELLJobs {
int QueueRef(ObjectRefHandle, const RunAnimationsParams &);
}
class NiRTTI;
extern NiRTTI BSAttachRefController_ms_RTTI;
class NiTimeController;
class NiObjectNET {
public:
  NiTimeController *GetController(const NiRTTI *) const;
};
struct LOADED_REF_DATA {
  char objectAndWaterState[32];
  unsigned short iFlags;
  bool HasFlag(unsigned bit) const { return (iFlags >> bit) & 1; }
};
class TESObjectREFR {
public:
  struct Methods {
    void *preceding[140];
    NiObjectNET *(*Get3D)(TESObjectREFR *);
  } *methods;
  char referenceState[0xe8];
  LOADED_REF_DATA *pLoadedData;
};
class NiTimeController {
public:
  char controllerState[0x90];
  TESObjectREFR *attachedReference;
};
struct AnimatedRefObject {
  ObjectRefHandle handle;
  int nextFrame;
};
struct AttachedRef {
  AnimatedRefObject *animated;
  TESObjectREFR *ref;
};
template <class T> class ArrayIterator {
public:
  T *current;
  ArrayIterator(T *p) : current(p) {}
  ~ArrayIterator() {}
  bool operator!=(const ArrayIterator &rhs) const {
    return current != rhs.current;
  }
  ArrayIterator &operator++() {
    ++current;
    return *this;
  }
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  typedef ArrayIterator<T> iterator;
  template <class Visitor>
  __forceinline void ForEachRemovable(Visitor &visitor) {
    iterator it = begin();
    int result = 1;
    while (it != end() && result == 1) {
      bool remove = false;
      result = visitor(*it.current, remove);
      if (remove)
        it = Remove(it);
      else
        ++it;
    }
  }
  iterator begin() {
    if (!size)
      return iterator(0);
    return iterator(static_cast<T *>(this->data));
  }
  iterator end() {
    if (!size)
      return iterator(0);
    return iterator(static_cast<T *>(this->data) + size);
  }
  iterator Remove(iterator position) {
    unsigned index =
        static_cast<unsigned>(position.current - static_cast<T *>(this->data));
    unsigned count = size - index - 1;
    count = count < 1U ? count : 1U;
    MoveItems(this->data, index, size - count, count, sizeof(T));
    --size;
    if (!size)
      return iterator(0);
    return iterator(static_cast<T *>(this->data) + index);
  }
};
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  void Reserve(unsigned count) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    this->SetAllocSize(allocator, this->capacity, count, sizeof(T));
  }
  ~BSScrapArray() {
    if (this->data) {
      this->Deallocate();
      this->size = 0;
    }
  }
};
struct NiNode {
  char nodeState[0x128];
  NiObjectNET **children;
  unsigned short capacity, childCount;
};
struct LOADED_CELL_DATA {
  char referenceState[0xf0];
  BSTArray<AnimatedRefObject, BSTArrayHeapAllocator> AnimatedRefA;
  BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> FlickeringLightA;
  char cell3DState[0xa0];
  NiNode *spCell3D;
};
struct CollectAttachedRefs {
  BSScrapArray<AttachedRef> &attachedRefA;
  const RunAnimationsParams &params;
  int operator()(AnimatedRefObject &, bool &);
};
extern int lambda_1aedf1d0_operator_call(CollectAttachedRefs *, AnimatedRefObject *, bool *);
inline int CollectAttachedRefs::operator()(AnimatedRefObject &ref,
                                           bool &remove) {
  return lambda_1aedf1d0_operator_call(this, &ref, &remove);
}
struct AnimateChild {
  const RunAnimationsParams &params;
};
extern void NiNode_ForEachChild_lambda_756b4062(NiObjectNET *, const AnimateChild &);
struct QueueAttachedRef {
  const RunAnimationsParams &params;
  __forceinline int operator()(AttachedRef &attached, bool &remove) const {
    TESObjectREFR *ref = attached.ref;
    if (ref->pLoadedData ? ref->pLoadedData->HasFlag(13) : false) {
      NiTimeController *controller =
          ref->methods->Get3D(ref)->GetController(&BSAttachRefController_ms_RTTI);
      if (controller) {
        attached.ref = controller->attachedReference;
        return 1;
      }
    } else {
      attached.animated->nextFrame =
          CELLJobs::QueueRef(attached.animated->handle, params);
    }
    remove = true;
    return 1;
  }
};
struct AnimateLights {
  const NiPoint3 &position;
  const float &flightDistSq;
  const RunAnimationsParams &params;
};
extern void BSTArray_ConditionalRemove_lambda_30017407_bool(BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> *,
                          const AnimateLights &, bool);
class PlayerCharacter {
public:
  char referenceState[0xd0];
  NiPoint3 location;
};
extern PlayerCharacter *pPlayer_2;
extern float fFlickeringLightDistance_uValue_str;
class TESObjectCELL : public TESForm {
public:
  char cellFlags[0x24];
  unsigned char cCellState;
  char cellData[0x8b];
  LOADED_CELL_DATA *pLoadedData;
  void RunAnimations(const RunAnimationsParams &arParams) const;
};

// src: PC_PDB_2019 0x1403af060
void TESObjectCELL::RunAnimations(const RunAnimationsParams &arParams) const {
  if (cCellState == 8 && pLoadedData) {
    BSScrapArray<AttachedRef> attachedRefA;
    attachedRefA.Reserve(32);
    {
      CollectAttachedRefs collect = {attachedRefA, arParams};
      pLoadedData->AnimatedRefA.ForEachRemovable(collect);
    }
    if (pLoadedData && pLoadedData->spCell3D) {
      NiNode *node = pLoadedData->spCell3D;
      NiObjectNET *child = 4 < node->childCount ? node->children[4] : 0;
      if (child) {
        AnimateChild animate = {arParams};
        NiNode_ForEachChild_lambda_756b4062(child, animate);
      }
    }
    while (attachedRefA.size > 0U) {
      arParams.animations->InsertSyncPoint(BSJobs::kSyncStart);
      arParams.animations->InsertSyncPoint(BSJobs::kSyncEnd);
      arParams.postRender->InsertSyncPoint(BSJobs::kSyncStart);
      arParams.postRender->InsertSyncPoint(BSJobs::kSyncEnd);
      QueueAttachedRef queue = {arParams};
      attachedRefA.ForEachRemovable(queue);
    }
    if (pLoadedData->FlickeringLightA.size) {
      float flightDistSq = fFlickeringLightDistance_uValue_str * fFlickeringLightDistance_uValue_str;
      AnimateLights lights = {pPlayer_2->location, flightDistSq, arParams};
      BSTArray_ConditionalRemove_lambda_30017407_bool(&pLoadedData->FlickeringLightA, lights, true);
    }
  }
}
}   // namespace ns_TESObjectCELL_RunAnimations
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1403b95f0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESObjectCELL_UpdateReferences3DandProcess {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESObjectCELL;
class Actor;
class BSFadeNode;

class BSHandleRefObject : public NiRefObject
{
public:
    unsigned int DecRefCount()
    {
        unsigned int uiCount = static_cast<unsigned int>(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));
        if ((uiCount & 0x3FF) == 0)
            DeleteThis();
        return uiCount;
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
        m_pObject = arOther.m_pObject;
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class AllocatorT = BSTArrayHeapAllocator>
class BSTArray : public AllocatorT, public BSTArrayBase
{
public:
    BSTArray() {}

    explicit BSTArray(uint32_t auiInitialSize)
    {
        BSTArrayAllocatorFunctor<AllocatorT> functor(this);
        InitialReserve(functor, auiInitialSize, sizeof(T));
    }

    void DestroyElements(T* apItems, uint32_t auiCount)
    {
        for (uint32_t i = 0; i < auiCount; ++i)
            apItems[i].~T();
    }

    ~BSTArray()
    {
        T* pItems = static_cast<T*>(this->data);
        if (pItems)
        {
            DestroyElements(pItems, this->size);
            this->Deallocate();
            this->size = 0;
        }
    }

    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex;
        {
            BSTArrayAllocatorFunctor<AllocatorT> functor(this);
            uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        }
        if (uiIndex != static_cast<uint32_t>(-1))
        {
            T* pDest = static_cast<T*>(this->data) + uiIndex;
            if (pDest)
                new (pDest) T(arItem);
        }
        return uiIndex;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual BSFadeNode* IsFadeNode(); // +0x30 (slot 6)

    uint8_t aObjectData[0x100]; // +0x08..+0x107
    struct NiTFlags { uint64_t uiFlags; void ClearBit(uint64_t auiMask) { uiFlags &= ~auiMask; } } kFlags;
};

class BSFadeNode : public NiAVObject
{
public:
    uint8_t aNodeData[0x90]; // +0x110..+0x19f
    float fNearDistSqr;      // +0x1a0
    float fFarDistSqr;       // +0x1a4
    uint8_t aFadeData[0xc];  // +0x1a8..+0x1b3
    float fCurrentFade;      // +0x1b4
    float fBoundRadius;      // +0x1b8
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // TESForm has 74 slots (0..73, +0x000..+0x248); Get3D() is at +0x460 (slot 140)
    virtual void RefSlot74();
    virtual void RefSlot75();
    virtual void RefSlot76();
    virtual void RefSlot77();
    virtual void RefSlot78();
    virtual void RefSlot79();
    virtual void RefSlot80();
    virtual void RefSlot81();
    virtual void RefSlot82();
    virtual void RefSlot83();
    virtual void RefSlot84();
    virtual void RefSlot85();
    virtual void RefSlot86();
    virtual void RefSlot87();
    virtual void RefSlot88();
    virtual void RefSlot89();
    virtual void RefSlot90();
    virtual void RefSlot91();
    virtual void RefSlot92();
    virtual void RefSlot93();
    virtual void RefSlot94();
    virtual void RefSlot95();
    virtual void RefSlot96();
    virtual void RefSlot97();
    virtual void RefSlot98();
    virtual void RefSlot99();
    virtual void RefSlot100();
    virtual void RefSlot101();
    virtual void RefSlot102();
    virtual void RefSlot103();
    virtual void RefSlot104();
    virtual void RefSlot105();
    virtual void RefSlot106();
    virtual void RefSlot107();
    virtual void RefSlot108();
    virtual void RefSlot109();
    virtual void RefSlot110();
    virtual void RefSlot111();
    virtual void RefSlot112();
    virtual void RefSlot113();
    virtual void RefSlot114();
    virtual void RefSlot115();
    virtual void RefSlot116();
    virtual void RefSlot117();
    virtual void RefSlot118();
    virtual void RefSlot119();
    virtual void RefSlot120();
    virtual void RefSlot121();
    virtual void RefSlot122();
    virtual void RefSlot123();
    virtual void RefSlot124();
    virtual void RefSlot125();
    virtual void RefSlot126();
    virtual void RefSlot127();
    virtual void RefSlot128();
    virtual void RefSlot129();
    virtual void RefSlot130();
    virtual void RefSlot131();
    virtual void RefSlot132();
    virtual void RefSlot133();
    virtual void RefSlot134();
    virtual void RefSlot135();
    virtual void RefSlot136();
    virtual void RefSlot137();
    virtual void RefSlot138();
    virtual void RefSlot139();
    virtual NiAVObject* Get3D() const; // slot 140 (+0x460)

    void UpdateReference3D();
    bool GetVisibleDistant() const;

    Actor* AsActor()
    {
        return (cFormType == 0x41) ? reinterpret_cast<Actor*>(this) : 0;
    }
};

class ProcessLists
{
public:
    void ChangeProcessLevel(TESObjectCELL* apCell, bool abChangeToHigh, bool abForce);
};

struct CellProcessState
{
    uint8_t aData[0x100d];
    bool bSkipProcessChange;
};

extern CellProcessState* BSTSingletonSDMBase_pinstanceS_17;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_15;

class TESObjectCELL : public TESForm
{
private:
    void CellRefLockEnter();

public:
    void UpdateReferences3DandProcess();

    uint8_t aCellHeader[0x50];                                               // +0x20..+0x6f
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;   // +0x70..+0x87
    uint8_t aCellMiddle[0x38];                                               // +0x88..+0xbf
    BSSpinLock kSpinLock;                                                    // +0xc0..+0xc7
};

// src: PC_PDB_2019 0x1403b95f0
void TESObjectCELL::UpdateReferences3DandProcess()
{
    if (BSTSingletonSDMBase_pinstanceS_17 && !BSTSingletonSDMBase_pinstanceS_17->bSkipProcessChange)
        BSTSingletonSDMBase_pinstanceS_15->ChangeProcessLevel(this, false, false);

    CellRefLockEnter();

    BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator> kActorRefs(10);

    for (int32_t i = static_cast<int32_t>(ReferencesA.size) - 1; i >= 0; --i)
    {
        TESObjectREFR* pRaw = ReferencesA[i];
        if (pRaw)
        {
            NiPointer<TESObjectREFR> spRef(pRaw);
            if (spRef->AsActor())
                kActorRefs.Add(spRef);
            else
                spRef->UpdateReference3D();

            if (spRef->GetVisibleDistant() && spRef->Get3D())
            {
                NiAVObject* p3D = spRef->Get3D();
                if (static_cast<uint8_t>((p3D->kFlags.uiFlags >> 14) & 1))
                {
                    BSFadeNode* pFadeNode = p3D->IsFadeNode();
                    if (pFadeNode)
                    {
                        pFadeNode->fNearDistSqr = 0.0f;
                        pFadeNode->fFarDistSqr = 0.0f;
                        pFadeNode->fCurrentFade = 1.0f;
                        pFadeNode->fBoundRadius = 0.0f;
                        pFadeNode->kFlags.ClearBit(0x2000000000ULL);
                    }
                }
            }
        }
        else
        {
            ReferencesA.Remove(i, 1);
        }
    }

    for (uint32_t i = 0; i < kActorRefs.size; ++i)
        kActorRefs[i]->UpdateReference3D();

    kSpinLock.Unlock();
}
}   // namespace ns_TESObjectCELL_UpdateReferences3DandProcess
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1403ba0d0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESObjectCELL_AssignPersistentRefsToCell {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayAllocatorFunctor<Allocator> Functor;

    explicit BSTArray(uint32_t auiReserve)
    {
        InitialReserve(Functor(this), auiReserve, sizeof(T));
    }

    ~BSTArray()
    {
        if (this->data)
        {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
    }

    void DestructItems(uint32_t auiStart, uint32_t auiCount)
    {
        T* pItems = GetData() + auiStart;
        for (uint32_t i = 0; i < auiCount; ++i)
            pItems[i].~T();
    }

    T* GetData() const { return static_cast<T*>(this->data); }
    T& operator[](uint32_t auiIndex) { return GetData()[auiIndex]; }

    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(Functor(this), this->capacity, sizeof(T));
        if (uiIndex != uint32_t(-1))
            new (GetData() + uiIndex) T(arItem);
        return uiIndex;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
        m_pObject = arOther.m_pObject;
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

public:
    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class TESObjectCELL;

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void vfunc_4a();
    virtual void vfunc_4b();
    virtual void vfunc_4c();
    virtual void vfunc_4d();
    virtual void vfunc_4e();
    virtual void vfunc_4f();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual bool IsSkyCellRef() const; // +0x2a8

    void IncRefCount() { BSHandleRefObject::IncRefCount(); }
    void DecRefCount() { BSHandleRefObject::DecRefCount(); }

    uint8_t aRefrBasesPad[0x88];    // +0x30..0xb8
    TESObjectCELL* pParentCell;     // +0xb8
    OBJ_REFR data;                  // +0xc0 (Location at +0xd0)
};

class TESWorldSpace : public TESForm
{
public:
    void AddToSky(TESObjectREFR* apRef);
};

class TESFullName : public BaseFormComponent
{
public:
    const char* cFullName;
};

namespace BGSWaterCollisionManager
{
    class AutoWater;
    class BGSWaterUpdateI;
}

class ExtraDataList;
class TESObjectLAND;
class NavMeshArray;

struct EXTERIOR_DATA
{
    int iCellX;
    int iCellY;
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    void AssignPersistentRefsToCell(TESObjectCELL* apCell);
    void AddReference(TESObjectREFR* apReference, bool abNoLock);
    TESWorldSpace* GetWorldSpace() const;

private:
    void CellRefLockEnter();
    void CellRefLockLeave() { kSpinLock.Unlock(); }

public:
    BSSpinLock GrassCreateLock;                                         // +0x30
    BSSpinLock GrassTaskLock;                                           // +0x38
    unsigned short sCellFlags;                                          // +0x40
    unsigned short sCellGameFlags;                                      // +0x42
    unsigned char cCellState;                                           // +0x44
    bool bAutoWaterLoaded;                                              // +0x45
    bool bCellDetached;                                                 // +0x46
    BSTSmartPointer<ExtraDataList> spExtraList;                         // +0x48
    EXTERIOR_DATA* pCellDataExterior;                                   // +0x50
    TESObjectLAND* pCellLand;                                           // +0x58
    float fWaterHeight;                                                 // +0x60
    NavMeshArray* pNavMeshes;                                           // +0x68
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA; // +0x70
    BSTSmartPointer<BGSWaterCollisionManager::AutoWater> spAutoWater;   // +0x88
    uint64_t aWaterSet[6];                                              // +0x90
    BSSpinLock kSpinLock;                                               // +0xc0
};

// src: PC_PDB_2019 0x1403ba0d0
void TESObjectCELL::AssignPersistentRefsToCell(TESObjectCELL* apCell)
{
    if (iFormFlags & 0x400)
    {
        CellRefLockEnter();
        BSScrapArray<NiPointer<TESObjectREFR> > skyCellReferences(128);

        int iCellX;
        int iCellY;
        if (!(apCell->sCellFlags & 1) && apCell->pCellDataExterior)
        {
            iCellX = apCell->pCellDataExterior->iCellX;
            iCellY = apCell->pCellDataExterior->iCellY;
        }
        else
        {
            iCellX = 0;
            iCellY = 0;
        }

        for (int i = static_cast<int>(ReferencesA.size) - 1; i >= 0; --i)
        {
            TESObjectREFR* pRef = ReferencesA[i];
            if (pRef)
            {
                NiPointer<TESObjectREFR> spRef(pRef);
                if (!spRef->pParentCell)
                {
                    bool bSkyCell = ((apCell->iFormFlags >> 13) & 1) != 0;
                    if (bSkyCell)
                    {
                        if (spRef->IsSkyCellRef())
                            skyCellReferences.Add(spRef);
                    }
                    else if (!spRef->IsSkyCellRef())
                    {
                        float fX = spRef->data.Location.x;
                        float fFloorX = static_cast<float>(static_cast<int>(fX));
                        int iRefCellX = static_cast<int>(fX - fFloorX >= 0.0f ? fFloorX : fFloorX - 1.0f) >> 12;
                        if (iCellX == iRefCellX)
                        {
                            float fY = spRef->data.Location.y;
                            float fFloorY = static_cast<float>(static_cast<int>(fY));
                            int iRefCellY = static_cast<int>(fY - fFloorY >= 0.0f ? fFloorY : fFloorY - 1.0f) >> 12;
                            if (iCellY == iRefCellY)
                                apCell->AddReference(spRef, false);
                        }
                    }
                }
            }
        }

        for (uint32_t i = 0; i < skyCellReferences.size; ++i)
            apCell->GetWorldSpace()->AddToSky(skyCellReferences[i].m_pObject);

        CellRefLockLeave();
    }
}
}   // namespace ns_TESObjectCELL_AssignPersistentRefsToCell
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1403c47f0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESObjectCELL_CreateLoadedData {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESObjectCELL;
class TESWorldSpace;
class BGSLocation;
class BGSEncounterZone;

class BSMultiBoundNode;
static inline bool TestFlag(const TESForm *form, unsigned bit) {
  return ((form->iFormFlags >> bit) & 1) != 0;
}
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(const NiPointer &rhs) : ptr(rhs.ptr) { Acquire(ptr); }
  void Acquire(T *value) {
    if (value)
      value->IncRefCount();
    ptr = value;
  }
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
};

// The handle travels by address even as a by-value argument.
struct Handle : BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> {
  Handle() {}
  explicit Handle(unsigned value) { iBits = value; }
  Handle(const Handle &rhs) { iBits = rhs.iBits; }
};

extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern Handle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR *);
// GetHandle takes its return slot after the reference and returns its address.
extern Handle *TESObjectREFR_GetHandle(TESObjectREFR *, Handle *);
static inline Handle MakeHandle(TESObjectREFR *ref) {
  if (ref && !(ref->m_uiRefCount & 0x3ff))
    return Handle(BSUntypedPointerHandle_21_5_hNull);
  return BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ref);
}
// GetMasterRoom also returns its handle through a slot in the second argument.
extern Handle *ExtraDataList_GetMasterRoom(ExtraDataList *, Handle *);
extern TESBoundObject *pBoundMarker_2, *pRoomMarker_2;
static inline void *Allocate(size_t bytes) {
  return MemoryManager::Instance().Allocate(bytes, 0, false);
}
struct HandleNode : BSSimpleList<Handle> {
  HandleNode(const Handle &h) {
    m_item = h;
    // Q14: Naming the link keeps its initialization after the handle copy.
    BSSimpleList<Handle> *&link = m_pkNext;
    link = 0;
  }
  __forceinline void Add(const Handle &h) {
    if (h.iBits) {
      if (m_item.iBits) {
        void *storage = Allocate(sizeof(HandleNode));
        HandleNode *entry = storage ? new (storage) HandleNode(m_item) : 0;
        entry->m_pkNext = m_pkNext;
        m_pkNext = entry;
        m_item = h;
      } else {
        m_item = h;
      }
    }
  }
};

class LOADED_CELL_DATA {
public:
  LOADED_CELL_DATA();
  char sceneData[0x198];
  HandleNode activatingRefs;
  char cellData[0x1f0 - 0x1a8];
  BGSEncounterZone *encounterZone;
  char tail[0x218 - 0x1f8];
};

extern __declspec(thread) unsigned etMemContextS_2;
class MemoryContext {
  unsigned previous;

public:
  MemoryContext() : previous(etMemContextS_2) { etMemContextS_2 = 0x67; }
  ~MemoryContext() { etMemContextS_2 = previous; }
};

class BoundArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  NiPointer<TESObjectREFR> *Items() {
    return static_cast<NiPointer<TESObjectREFR> *>(data);
  }
  ~BoundArray() {
    if (data) {
      unsigned n = size;
      NiPointer<TESObjectREFR> *slot = Items();
      for (unsigned i = 0; i < n; ++i)
        slot[i].~NiPointer<TESObjectREFR>();
      Deallocate();
      size = 0;
    }
  }
  void Push(const NiPointer<TESObjectREFR> &ref) {
    unsigned cap = capacity;
    unsigned index;
    {
      BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
      index = AddUninitialized(functor, cap, sizeof(ref));
    }
    if (index != ~0u)
      new (Items() + index) NiPointer<TESObjectREFR>(ref);
  }
};

class TESObjectCELL : public TESForm {
  char cellHeader[0x40 - sizeof(TESForm)];
  unsigned short sCellFlags;
  char cellState[6];
  BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
  char terrain[0x20];
  struct ReferenceArray : BSTArrayHeapAllocator, BSTArrayBase {};

  ReferenceArray ReferencesA;
  char waterData[0xc0 - 0x88];
  BSSpinLock kSpinLock;
  TESWorldSpace *pWorldSpace;
  LOADED_CELL_DATA *pLoadedData;
  void CellRefLockEnter();
  void CreateLoadedData();

public:
  void AddSkyActorRef(Actor *);
};

class BSMultiBoundNode {
public:
  struct Methods {
    void *base[0x3a];
    void (*AttachChild)(BSMultiBoundNode *, BSMultiBoundNode *, bool);
  };

  Methods *methods;
  void AttachChild(BSMultiBoundNode *child, bool update) {
    methods->AttachChild(this, child, update);
  }
};

extern bool TESObjectREFR_IsActivatingChildren(TESObjectREFR *);
// AddMultiBoundRef consumes the returned handle directly through its address.
extern BSMultiBoundNode *TESObjectCELL_AddMultiBoundRef(TESObjectCELL *, const Handle &, bool);
extern TESObjectREFR *TESObjectREFR_GetMultiBoundRef(const TESObjectREFR *);
// GetMultiBoundNode takes a copy of the handle through a temporary.
extern BSMultiBoundNode *TESObjectCELL_GetMultiBoundNode(TESObjectCELL *, Handle);
extern BSSimpleList<TESObjectREFR *> *TESWorldSpace_GetOverlappedMultiBoundRefs(TESWorldSpace *,
                                                    TESObjectCELL *);
extern BGSEncounterZone *ExtraDataList_GetEncounterZone(const ExtraDataList *);
extern BGSLocation *ExtraDataList_GetLocation(const ExtraDataList *);
extern BGSEncounterZone *BGSLocation_GetEncounterZone(const BGSLocation *, bool);
extern BGSEncounterZone *TESWorldSpace_GetEncounterZone(const TESWorldSpace *);

// src: PC_PDB_2019 0x1403c47f0
void TESObjectCELL::CreateLoadedData() {
  MemoryContext context;
  if (!pLoadedData)
    pLoadedData = new (Allocate(sizeof(LOADED_CELL_DATA))) LOADED_CELL_DATA;
  CellRefLockEnter();
  BoundArray boundChildren;
  for (int i = ReferencesA.size - 1; i >= 0; --i) {
    NiPointer<TESObjectREFR> ref(
        static_cast<NiPointer<TESObjectREFR> *>(ReferencesA.data)[i]);
    if (!ref.ptr || TestFlag(ref.ptr, 5))
      continue;
    if (ref.ptr->data.pObjectReference == pBoundMarker_2 ||
        ref.ptr->data.pObjectReference == pRoomMarker_2) {
      Handle bound, master;
      TESObjectCELL_AddMultiBoundRef(this, *TESObjectREFR_GetHandle(ref.ptr, &bound), false);
      if (TESObjectREFR_GetMultiBoundRef(ref.ptr) &&
          !ExtraDataList_GetMasterRoom(ref.ptr->spExtraList.pPtr, &master)->iBits)
        boundChildren.Push(ref);
    } else {
      Handle handle;
      Actor *actor =
          ref.ptr->cFormType == 0x41 ? static_cast<Actor *>(ref.ptr) : 0;
      if (actor && TestFlag(this, 13))
        AddSkyActorRef(actor);
      if (TESObjectREFR_IsActivatingChildren(ref.ptr))
        pLoadedData->activatingRefs.Add(*TESObjectREFR_GetHandle(ref.ptr, &handle));
    }
  }
  kSpinLock.Unlock();
  for (unsigned i = 0; i < boundChildren.size; ++i) {
    NiPointer<TESObjectREFR> child(boundChildren.Items()[i]);
    if (child.ptr) {
      TESObjectREFR *parent = TESObjectREFR_GetMultiBoundRef(child.ptr);
      BSMultiBoundNode *childNode = TESObjectCELL_GetMultiBoundNode(this, MakeHandle(child.ptr));
      BSMultiBoundNode *parentNode = TESObjectCELL_GetMultiBoundNode(this, MakeHandle(parent));
      if (childNode != parentNode && childNode && parentNode)
        parentNode->AttachChild(childNode, true);
    }
  }
  if (!(sCellFlags & 1) && pWorldSpace) {
    for (BSSimpleList<TESObjectREFR *> *n = TESWorldSpace_GetOverlappedMultiBoundRefs(pWorldSpace, this);
         n && (n->m_pkNext || n->m_item); n = n->m_pkNext)
      TESObjectCELL_AddMultiBoundRef(this, MakeHandle(n->m_item), true);
  }
  BGSEncounterZone *zone = ExtraDataList_GetEncounterZone(spExtraList.pPtr);
  if (!zone && TestFlag(this, 3)) {
    BGSLocation *loc = ExtraDataList_GetLocation(spExtraList.pPtr);
    if (loc)
      zone = BGSLocation_GetEncounterZone(loc, true);
  }
  if (!zone && !(sCellFlags & 1) && pWorldSpace)
    zone = TESWorldSpace_GetEncounterZone(pWorldSpace);
  pLoadedData->encounterZone = zone;
}
}   // namespace ns_TESObjectCELL_CreateLoadedData
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
