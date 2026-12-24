// Functions of shared/ai/BGSProcedureRange in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <new>
#include <float.h>
#include "Setting.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <string.h>

// @f4 0x140015080
namespace ns_BGSProcedureRange_UpdateLeader {
class Actor;
class TESPackage;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR
{
public:
    void* formVtable;
    void* pSourceFiles;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
    uint32_t uiInGameFormFlags;
    uint8_t ucFormType;
    BSHandleRefObject handleRef;

    void IncRefCount() { handleRef.IncRefCount(); }
    void DecRefCount() { handleRef.DecRefCount(); }

    static TESObjectREFR* FromHandleRef(BSHandleRefObject* apObject)
    {
        return reinterpret_cast<TESObjectREFR*>(reinterpret_cast<uint8_t*>(apObject) - 0x20);
    }
};

template <typename T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        T* pPrevious = m_pObject;
        if (pPrevious != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pPrevious)
                pPrevious->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arOther) { return *this = arOther.m_pObject; }

    operator T*() const { return m_pObject; }
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_uiHandle;

    BSUntypedPointerHandle() : m_uiHandle(0) {}
};

template <typename T, typename HandleType = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public HandleType
{
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// One slot of the global handle table: age and in-use bits plus the object's handle-reference base.
struct HandleEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;

template <typename T, typename Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

template <typename T, typename Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
{
    const uint32_t uiValue = arHandle.m_uiHandle;
    if (uiValue == 0)
    {
        arSmartPointer = 0;
        return false;
    }

    const uint32_t uiIndex = uiValue & 0x1fffff;
    const HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
    arSmartPointer = rEntry.pObject ? T::FromHandleRef(rEntry.pObject) : 0;
    if ((rEntry.uiBits & 0x4000000) != 0 && (rEntry.uiBits & 0x3e00000) == (uiValue & 0x3e00000) &&
        (static_cast<uint32_t>(arSmartPointer.m_pObject->handleRef.m_uiRefCount) >> 11) == uiIndex)
    {
        return true;
    }
    arSmartPointer = 0;
    return false;
}

extern TESObjectREFR* pPlayer_2;

struct BGSProcessParams
{
    Actor* pActor;
    TESPackage* pPackage;
    void* pPackageData;
};

class IProcedureTreeExecState
{
public:
    uint8_t execStateData[0xf8];
    NiPointer<TESObjectREFR> spLeader;
};

struct BGSProcessContext
{
    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

struct PackageTargetContext
{
    Actor* pActor;
    TESPackage* pPackage;

    PackageTargetContext(Actor* apActor, TESPackage* apPackage) : pActor(apActor), pPackage(apPackage) {}
};

class BGSPackageDataBase
{
public:
    virtual ~BGSPackageDataBase();
};

class BGSPackageDataTarget
{
public:
    virtual ~BGSPackageDataTarget();
};

class BGSPackageDataTargetSelector : public BGSPackageDataTarget, public BGSPackageDataBase
{
public:
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual ObjectRefHandle GetTargetHandle(const PackageTargetContext& arContext) const;
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual bool HasNextTarget() const;
    virtual void NextTarget() const;
};

class BGSProcedureParameterArray
{
public:
    void* pData;
};

// BGSProcedureBase::ParameterArray::GetParam
BGSPackageDataBase* BGSProcedureBase_ParameterArray_GetParam_BGSProcedure_2(const BGSProcedureParameterArray* apArray, uint32_t auiIndex, void* apPackageData);

class BGSProcedureRange
{
public:
    void* vtable;
    BGSProcedureParameterArray kParams;

    void UpdateLeader(BGSProcessContext& arContext) const;
};

// src: PC_PDB_2019 0x140015080
void BGSProcedureRange::UpdateLeader(BGSProcessContext& arContext) const
{
    NiPointer<TESObjectREFR> spleaderRef;
    Actor* pActor = arContext.rParams.pActor;
    BGSPackageDataTargetSelector* pSelector =
        static_cast<BGSPackageDataTargetSelector*>(BGSProcedureBase_ParameterArray_GetParam_BGSProcedure_2(&kParams, 11, arContext.rParams.pPackageData));
    if (pSelector)
    {
        PackageTargetContext targContext(pActor, arContext.rParams.pPackage);
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pSelector->GetTargetHandle(targContext), spleaderRef);
        while (!spleaderRef && pSelector->HasNextTarget())
        {
            pSelector->NextTarget();
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pSelector->GetTargetHandle(targContext), spleaderRef);
        }
    }
    else
    {
        spleaderRef = pPlayer_2;
    }
    arContext.rExecState.spLeader = spleaderRef;
}
}   // namespace ns_BGSProcedureRange_UpdateLeader

// @f4 0x140017730
namespace ns_BGSProcedureRange_GetFollowTarget {
class Actor;
class TESPackage;
class ObjectListIterInterface;

template <unsigned Bits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  const unsigned *Raw() const { return &this->iBits; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern ObjectHandle hPlayer_2;

struct SmartPtr;
bool ResolveHandle(const unsigned *, SmartPtr &) throw();
struct SmartPtr {
  TESObjectREFR *p;
  SmartPtr() throw() : p(0) {}
  ~SmartPtr() throw() {
    if (p)
      p->DecRefCount();
  }
  void Set(TESObjectREFR *value) throw() {
    TESObjectREFR *old = p;
    if (old != value) {
      if (value)
        value->IncRefCount();
      p = value;
      if (old)
        old->DecRefCount();
    }
  }
};

inline bool ResolveHandle(const unsigned *ahHandle, SmartPtr &out) throw() {
  if (*ahHandle) {
    unsigned index = *ahHandle & 0x1fffff;
    unsigned age = *ahHandle & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    out.Set(static_cast<TESObjectREFR *>(entry.object));
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (out.p->m_uiRefCount >> 11) != index)
      out.Set(0);
  } else
    out.Set(0);
  return out.p != 0;
}

class HandleManager;
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T *apPtr) throw();
};
static __forceinline ObjectHandle GetHandle(TESObjectREFR *apRef) throw() {
  if (apRef && (apRef->m_uiRefCount & 0x3ff) == 0) {
    ObjectHandle h;
    h.iBits = BSUntypedPointerHandle_21_5_hNull;
    return h;
  }
  return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}

struct TargetContext {
  Actor *actor;
  TESPackage *package;
  TargetContext(Actor *actor, TESPackage *package) : actor(actor), package(package) {}
};
class IAITarget {
public:
  virtual void TargetMethod0();
  virtual void TargetMethod1();
  virtual void TargetMethod2();
  virtual void TargetMethod3();
  virtual ObjectHandle GetTarget(const TargetContext &) throw();
  virtual void TargetMethod5();
  virtual void TargetMethod6();
  virtual void TargetMethod7();
  virtual bool HasNextTarget() throw();
  virtual void NextTarget() throw();
};
class IPackageData {
public:
  virtual ~IPackageData();
  unsigned char flags;
};
class TargetData : public IAITarget, public IPackageData {};

class BGSPackageDataList;
struct PackageContext {
  Actor *actor;
  TESPackage *package;
  BGSPackageDataList *data;
};
class BGSProcessContext {
public:
  PackageContext *package;
  void *state;
  BGSPackageDataList &Data() const { return *package->data; }
};
class BGSProcedureBase {
public:
  struct ParameterArray {
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;
    bool bPointerMode;
    IPackageData *GetParam(unsigned, BGSPackageDataList &) const throw();
  };
  virtual ~BGSProcedureBase();
  ParameterArray Parameters;
};

class BGSProcedureRange : public BGSProcedureBase {
public:
  virtual ObjectHandle GetFollowTarget(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x140017730
ObjectHandle BGSProcedureRange::GetFollowTarget(BGSProcessContext &arContext) const {
  ObjectHandle result;
  SmartPtr spleaderRef;
  TargetData *pTarget =
      static_cast<TargetData *>(Parameters.GetParam(11, arContext.Data()));
  if (pTarget) {
    TargetContext targContext(arContext.package->actor, arContext.package->package);
    ResolveHandle(pTarget->GetTarget(targContext).Raw(), spleaderRef);
    while (!spleaderRef.p && pTarget->HasNextTarget()) {
      pTarget->NextTarget();
      ResolveHandle(pTarget->GetTarget(targContext).Raw(), spleaderRef);
    }
    result = GetHandle(spleaderRef.p);
  } else {
    result = hPlayer_2;
  }
  return result;
}
}   // namespace ns_BGSProcedureRange_GetFollowTarget

// @f4 0x140017bb0
namespace ns_BGSProcedureRangeExecState_ctor {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }
    // src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 (bound name)
    void Deallocate(void* block, bool aligned);
protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);
    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// A reference count kept in the object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : refCount(0) {}
    long refCount;
};
// A counted pointer to an object with its own count.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}
    BSTSmartPointer(T* object) : pointer(object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    ~BSTSmartPointer();
    T* pointer;
};

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);
// A BSTArray on the heap.  src: PC_PDB_2019 (class name BSTArray)
struct ExecArray {
    ExecArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// A BSTArray with room for a few items inside it.  src: PC_PDB_2019 (class name BSTSmallArray); layout src: reasoned
struct SmallArray {
    SmallArray() : capacity(0x80000000) { BSTArrayBase_ctor(&base); }
    uint32_t capacity;
    union {
        void* heap;
        uint8_t local[0x18];
    };
    BSTArrayBase base;
};
// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}
    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// A value that is -1 until set.  src: reasoned (the first parameter is built by its own constructor)
struct DefaultFloat {
    DefaultFloat() : value(-1.0f) {}
    float value;
};
// The speeds and rotation rates an actor moves with (-1: the default).  src: PC_PDB_2019 (class name); layout src:
// reasoned
class MovementParameters : public BSIntrusiveRefCounted {
public:
    MovementParameters() : speedRun(-1.0f), speedSprint(-1.0f), speedSneak(-1.0f),
                           rotateWalk(-1.0f), rotateRun(-1.0f), rotateSprint(-1.0f) {}
    virtual ~MovementParameters();
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
    uint32_t padC;
    DefaultFloat speedWalk;
    float speedRun, speedSprint, speedSneak, rotateWalk, rotateRun, rotateSprint;
};
// An actor's queue of pathing messages, with its lock.  src: PC_PDB_2019 (class name); layout src: reasoned
struct BSActorPathingMessageQueue : public BSIntrusiveRefCounted {
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
    SmallArray messages;     // +08
    BSReadWriteLock lock;    // +30
};

// A place a path can start or end.  src: PC_PDB_2019 (class name); size src: reasoned
class BSPathingLocation {
public:
    // src: PC_PDB_2019 (bound name)
    BSPathingLocation();
    ~BSPathingLocation();
    void* data00;
    uint8_t pad08[0x28];
};
// Moves a companion next to the player when it falls too far behind.  src: PC_PDB_2019 (class name); size src:
// reasoned
class CompanionWarpUtil {
public:
    // src: PC_PDB_2019 (bound names)
    CompanionWarpUtil();
    void Initialize(uint32_t a, float b, uint32_t c, bool d);
    uint8_t pad00[0xC];
};
namespace BSRandom {
    // A random number between low and high.  src: PC_PDB_2019 (bound name)
    float Float(float low, float high);
}
// A setting and constants the range procedure reads.  src: reasoned
extern float AITimer_fTimer;
extern const uint32_t uRangingCompanionFailsBeforeWarpAttempt_uValue_str;
extern const float fRangingCompanionFailsAtDistanceRatio_uValue_str;

// The state of one running procedure of an actor's package.  src: PC_PDB_2019 (class name)
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
// Names the concrete type of an item.  src: PC_PDB_2019 (class name)
template <class T, class Base>
class BGSTypedItem : public Base {
};
// Receives events of one type.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
class MovementMessageUpdateRequestImmediate;

class NiNode;
class TESObjectREFR;
class Actor;
class BSPathingRequest;
class BSPathingSolution;
// A counted reference to a NetImmerse object.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer();
    T* m_pObject;
};
// A handle to an actor.  src: PC_PDB_2019 (class name BSPointerHandle); layout src: reasoned
struct ActorHandle {
    ActorHandle() : iHandle(0) {}
    uint32_t iHandle;
};
// A point in AI time; -FLT_MAX when unset.  src: PC_PDB_2019 (class name); layout src: reasoned
struct AITimeStamp {
    AITimeStamp() : fTime(-3.402823466e+38f) {}
    float fTime;
};
// A point on the navmesh.  src: PC_PDB_2019 (class name); layout src: reasoned
struct BSNavmeshWaypoint {
    uint8_t pad00[0xC];
    uint16_t usTriangle;
    uint8_t pad0E[6];
};

// The state of a running Range procedure.  src: PC_PDB_2019 (class name, bases and layout)
class BGSProcedureRangeExecState : public BGSTypedItem<BGSProcedureRangeExecState, IProcedureTreeExecState>,
                                   public BSTEventSink<MovementMessageUpdateRequestImmediate> {
public:
    // src: PC_PDB_2019 (bound name)
    BGSProcedureRangeExecState();
    virtual ~BGSProcedureRangeExecState();

    // What the actor is doing.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum RANGE_STATE {
        kRangeState_0 = 0
    };
    // Where the actor is heading.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum DESTINATION_MODE {
        kDestination_2 = 2
    };

    NiPointer<NiNode> spWaypointGeometry;                               // +10
    BSPathingLocation CurrentTargetLocation;                            // +18
    ExecArray ValidWaypoints;                                           // +48
    ExecArray InvalidWaypoints;                                         // +60
    BSNavmeshWaypoint CurrentWaypoint;                                  // +78
    CompanionWarpUtil WarpUtil;                                         // +8C
    float fLastWaypointEvalTime;                                        // +98
    ActorHandle hActor;                                                 // +9C
    BSTSmartPointer<BSPathingRequest> spRequest;                        // +A0
    BSTSmartPointer<MovementParameters> spParameters;                   // +A8
    BSTSmartPointer<BSActorPathingMessageQueue> spMessageQueue;                      // +B0
    BSTSmartPointer<BSPathingRequest> spRequestFromLeaderToLocation;    // +B8
    RANGE_STATE eState;                                                 // +C0
    DESTINATION_MODE eDestination;                                      // +C4
    BSTSmartPointer<BSPathingSolution> spSolution;                      // +C8
    int32_t iSpliceStartIndex;                                          // +D0
    int32_t iSpliceEndIndex;                                            // +D4
    AITimeStamp MovementTimer;                                          // +D8
    AITimeStamp GoToLeaderCooldown;                                     // +DC
    AITimeStamp SideSwitchCooldown;                                     // +E0
    NiPoint3 IdleWanderPoint;                                           // +E4
    bool bDoSplice;                                                     // +F0
    bool bPreferRightSide;                                              // +F1
    bool RequiresDirectPathFromLeader;                                  // +F2
    bool IsVisible;                                                     // +F3
    NiPointer<TESObjectREFR> spLeaderRef;                               // +F8
};

// Builds the state with the default movement parameters and an empty message queue, then picks a random first
// movement time and sets up the companion warp.
// src: PC_PDB_2019 0x140017bb0
BGSProcedureRangeExecState::BGSProcedureRangeExecState()
    : spParameters(new MovementParameters), spMessageQueue(new BSActorPathingMessageQueue), eState(kRangeState_0),
      eDestination(kDestination_2), bPreferRightSide(true), RequiresDirectPathFromLeader(false), IsVisible(true)
{
    CurrentWaypoint.usTriangle = 0xffff;
    fLastWaypointEvalTime = -3.402823466e+38f;
    float delay = BSRandom::Float(1.0f, 3.0f);
    MovementTimer.fTime = AITimer_fTimer + delay;
    WarpUtil.Initialize(uRangingCompanionFailsBeforeWarpAttempt_uValue_str, fRangingCompanionFailsAtDistanceRatio_uValue_str, 2, true);
}
}   // namespace ns_BGSProcedureRangeExecState_ctor

// @f4 0x1400189c0
namespace ns_BGSProcedureRangeExecState_UpdateInvalidWaypoints {
// A 3-float point with member-wise copy.  src: PC_PDB_2019 (NiPoint3)
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// A point on a navmesh.  src: PC_PDB_2019 (BSNavmeshWaypoint)
struct BSNavmeshWaypoint {
    NiPoint3 Position;
    uint16_t usTriangleIndex;
    uint32_t uiFlags;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

extern float real_41700000;

// src: PC_PDB_2019 0x1400189c0
class BGSProcedureRangeExecState {
public:
    // A waypoint and when it was found invalid.  src: PC_PDB_2019 (BGSProcedureRangeExecState::WaypointRecord)
    struct WaypointRecord {
        float fHeuristicScore;
        float fTime;
        BSNavmeshWaypoint Waypoint;
    };

    // A position in a waypoint array.
    class Iterator {
    public:
        explicit Iterator(WaypointRecord* item) : item(item) {}
        WaypointRecord& operator*() const { return *item; }
        Iterator& operator++()
        {
            ++item;
            return *this;
        }
        bool operator!=(const Iterator& other) const { return item != other.item; }

        WaypointRecord* item;
    };

    // A BSTArray<WaypointRecord>.
    struct WaypointArray {
        WaypointArray()
        {
            BSTArrayHeapAllocator_ctor(&allocator);
            BSTArrayBase_ctor(&base);
        }
        explicit WaypointArray(uint32_t count)
        {
            BSTArrayHeapAllocator_ctor(&allocator);
            BSTArrayBase_ctor(&base);
            Reserve(count);
        }
        ~WaypointArray()
        {
            if (allocator.data) {
                allocator.Deallocate();
                base.size = 0;
            }
            BSTArrayBase_dtor(&base);
            BSTArrayHeapAllocator_dtor(&allocator);
        }

        WaypointRecord* Data() const { return static_cast<WaypointRecord*>(allocator.data); }

        Iterator begin() const
        {
            WaypointRecord* first;
            if (base.size == 0) {
                first = nullptr;
            } else {
                first = Data();
            }
            return Iterator(first);
        }
        Iterator end() const
        {
            WaypointRecord* last;
            if (base.size == 0) {
                last = nullptr;
            } else {
                last = Data() + base.size;
            }
            return Iterator(last);
        }

        void Reserve(uint32_t count)
        {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &allocator;
            BSTArrayBase_InitialReserve(&base, functor, count, sizeof(WaypointRecord));
        }

        void Add(const WaypointRecord& item)
        {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &allocator;
            uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(WaypointRecord));
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
            if (index != 0xffffffff) {
                new (Data() + index) WaypointRecord(item);
            }
        }

        bool BSTArray_CopyTo_BGSProcedureRange(WaypointArray& arDestArray) const;

        BSTArrayHeapAllocator allocator;
        BSTArrayBase base;
    };

    void UpdateInvalidWaypoints(float afCurrentTime);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t spWaypointGeometry;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    WaypointArray ValidWaypoints;
    WaypointArray InvalidWaypoints;
};

// Drops the invalid waypoints that have been invalid long enough to try again.
// src: PC_PDB_2019 0x1400189c0
void BGSProcedureRangeExecState::UpdateInvalidWaypoints(float afCurrentTime)
{
    WaypointArray stillInvalid(InvalidWaypoints.base.size);
    for (auto& record : InvalidWaypoints) {
        if (!(afCurrentTime - record.fTime >= real_41700000)) {
            stillInvalid.Add(record);
        }
    }
    stillInvalid.BSTArray_CopyTo_BGSProcedureRange(InvalidWaypoints);
}
}   // namespace ns_BGSProcedureRangeExecState_UpdateInvalidWaypoints

// @f4 0x140019930
namespace ns_RangeLeaderInfo_SaveGame {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its own members are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BGSSaveGameBuffer; its members are not used here)
class BGSSaveGameBuffer
{
public:
    // src: PC_PDB_2019 0x140d09c70
    void SaveVariableSizedValue(unsigned int auiValue);
    // src: PC_PDB_2019 0x140d09aa0
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
};

// src: PC_PDB_2019 (AITimeStamp; 8 bytes, as RangeLeaderInfo's next member starts at 08)
// src: reasoned layout (the time and the day it was stamped on)
class AITimeStamp
{
public:
    // src: PC_PDB_2019 0x140e8f180
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fTime;                // 00
    uint32_t uiDay;             // 04
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (RangeLeaderInfo, 0x20 bytes)
class RangeLeaderInfo
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    AITimeStamp fExpiration;                        // 00
    BSTArray<BSPointerHandle<Actor> > FollowersA;   // 08
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(BSPointerHandle<Actor> handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 0x140019930
void RangeLeaderInfo::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    // Save when the leader information expires.
    fExpiration.SaveGame(apSaveGameBuffer);
    // Save the number of followers.
    // Q14: the count is read behind a test of the array's address; reading FollowersA.GetSize() directly compiles
    // to different code (no test, a shorter function).
    const BSTArray<BSPointerHandle<Actor> >* pFollowers = &FollowersA;
    uint32_t uiCount = pFollowers ? FollowersA.GetSize() : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);
    // Save each follower as the form ID of the actor its handle refers to; the reference is dropped after each one.
    for (uint32_t i = 0; i < uiCount; ++i) {
        // Q14: the element is bound to a reference first; handing the indexed element straight to the lookup
        // compiles to different code (the handle is read before the pointer is cleared, not after).
        const BSPointerHandle<Actor>& rFollower = (*pFollowers)[i];
        BSScopedHandleRef<Actor> spref(LookupActorByHandle(rFollower));
        apSaveGameBuffer->SaveFormID(spref, 0);
    }
}
}   // namespace ns_RangeLeaderInfo_SaveGame

// @f4 0x14001a300
namespace ns_BGSRangeFormationsSingleton_QFollowerInfo {
// addr: 0x14001a300
// src: public symbol PC_PDB_2019 0x14001a300
// BGSRangeFormationsSingleton::QFollowerInfo(ahFollower)

class Actor_14001a300;

template <int ID, int Version>
class BSUntypedPointerHandle_14001a300 {
public:
    uint32_t m_value;
};

class BSReadWriteLock_14001a300;

// BSReadWriteLock::LockForRead, UnlockRead, BSCRC32::GenerateCRC
extern void BSReadWriteLock_LockForRead(BSReadWriteLock_14001a300* self);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock_14001a300* self);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t& result, uint32_t value, uint32_t seed);

class BSReadWriteLock_14001a300 {
public:
    void LockForRead() { BSReadWriteLock_LockForRead(this); }
    void UnlockRead() { BSReadWriteLock_UnlockRead(this); }

    uint32_t m_lock;
    uint32_t m_readerCount;
    uint32_t m_writerThreadId;
};

class RangeFollowerInfo_14001a300 {
public:
    uint32_t fExpiration;
    int iGroup;
    float fRelativeRowSpacing;
    float fAbsoluteRowSpacing;
    float fNormalizedSideOffset;
};

struct BSTScatterTableEntry_14001a300 {
    uint32_t key;
    uint32_t pad04;
    RangeFollowerInfo_14001a300* value;
    BSTScatterTableEntry_14001a300* next;
};

struct BSTHashMap_14001a300 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t unk10;
    uint32_t unk14;
    BSTScatterTableEntry_14001a300* sentinel;
    uint32_t unk20;
    uint32_t unk24;
    BSTScatterTableEntry_14001a300* entries;

    BSTScatterTableEntry_14001a300* Find(uint32_t hash, const uint32_t& key) const {
        BSTScatterTableEntry_14001a300* result = nullptr;
        if (entries) {
            BSTScatterTableEntry_14001a300* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }
};

class BSAutoReadLock_14001a300 {
public:
    BSAutoReadLock_14001a300(BSReadWriteLock_14001a300* l) : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock_14001a300() { if (lock) lock->UnlockRead(); }
    BSReadWriteLock_14001a300* lock;
};

class BGSRangeFormationsSingleton_14001a300 {
public:
    RangeFollowerInfo_14001a300* BGSRangeFormationsSingleton_QFollowerInfo(BSUntypedPointerHandle_14001a300<21, 5>& ahFollower);

private:
    uint32_t m_base;
    BSReadWriteLock_14001a300 MapsLock;
    BSTHashMap_14001a300 FollowerInfoMap;
    BSTHashMap_14001a300 LeaderInfoMap;
};

RangeFollowerInfo_14001a300* BGSRangeFormationsSingleton_14001a300::BGSRangeFormationsSingleton_QFollowerInfo(BSUntypedPointerHandle_14001a300<21, 5>& ahFollower)
{
    BSAutoReadLock_14001a300 guard(&MapsLock);
    uint32_t crc;
    RangeFollowerInfo_14001a300* result = nullptr;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(crc, ahFollower.m_value, 0);
    BSTScatterTableEntry_14001a300* entry = FollowerInfoMap.Find(crc, ahFollower.m_value);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace ns_BGSRangeFormationsSingleton_QFollowerInfo

// @f4 0x14001a3b0
namespace ns_BGSRangeFormationsSingleton_AddFollower {
// src: PC_PDB_2019 0x14001a3b0 (Shared/AI/BGSProcedureRange.cpp)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
void BSTArrayBase_ctor(BSTArrayBase* apBase);

class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

// The memory context of the calling thread: allocations are tagged with it.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for the lifetime of the scope.
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& arCRC, uint32_t auiData, uint32_t auiSeed);
}

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    uint32_t uiLockCount;
};

// Holds a write lock for its scope.
class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

class Actor;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
    bool operator==(const BSPointerHandle& aRhs) const { return this->uiHandle == aRhs.uiHandle; }
};

typedef BSPointerHandle<Actor> ActorHandle;

// The allocator part of a BSTArray, built by its out-of-line constructor.
struct BSTArrayHeapAllocatorPart : BSTArrayHeapAllocator {
    BSTArrayHeapAllocatorPart() { BSTArrayHeapAllocator_ctor(this); }
};

// The count part of a BSTArray, built by its out-of-line constructor.
struct BSTArrayBasePart : BSTArrayBase {
    BSTArrayBasePart() { BSTArrayBase_ctor(this); }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocatorPart, BSTArrayBasePart {
};

struct RangeFollowerInfo;

class RangeLeaderInfo {
public:
    RangeLeaderInfo() : fMaxDistance(-FLT_MAX) {}

    void AddFollower(ActorHandle ahFollower, ActorHandle ahLeader, int aiGroup, float afRowSpacing);

    float fMaxDistance;                       // 00
    BSTArray<RangeFollowerInfo*> Followers;   // 08
};

template <class Key, class Value>
struct BSTScatterTableEntry {
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* pNext;    // 10
};

struct NoOpPreviousValueFunctor {
};

template <class Key, class Value>
class BSTScatterTableKernel {
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, const Key& aKey) const
    {
        const Entry* result = 0;
        if (apTable) {
            const Entry* entry = &apTable[aHashValue & (uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->key == aKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }
    bool BSTScatterTableKernel_SetAt_BGSProcedureRange_2(Entry* apTable, unsigned int aHashValue, const Key& aKey, const Value& aValue, const NoOpPreviousValueFunctor& arFunctor);
    void BSTScatterTableBase_Rehash_BGSProcedureRange_2();

    uint32_t unk00;        // 00
    uint32_t uiSize;       // 04
    uint32_t uiFree;       // 08
    uint32_t uiLastFree;   // 0C
    Entry* pTerminator;    // 10
    uint64_t unk18;        // 18
    Entry* pTable;         // 20
};

// The value-level operations of a scatter table.
template <class Key, class Value>
class BSTScatterTable : public BSTScatterTableKernel<Key, Value> {
public:
    typedef BSTScatterTableKernel<Key, Value> Kernel;

    static unsigned int CalculateHash(const Key& aKey)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, aKey.uiHandle, 0);
        return hash;
    }
    bool GetAt(const Key& aKey, Value& arValue) const
    {
        unsigned int hash = CalculateHash(aKey);
        const typename Kernel::Entry* entry = Kernel::GetAt(this->pTable, hash, aKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    __forceinline void SetAt(const Key& aKey, Value aValue)
    {
        unsigned int hash = CalculateHash(aKey);
        NoOpPreviousValueFunctor functor;
        while (!this->BSTScatterTableKernel_SetAt_BGSProcedureRange_2(this->pTable, hash, aKey, aValue, functor))
            this->BSTScatterTableBase_Rehash_BGSProcedureRange_2();
    }
};

struct BSTHashMapHeader {
    uint64_t unk00;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapHeader, public BSTScatterTable<Key, Value> {
};

template <class T, class Buffer>
struct BSTSingletonSDM {
    uint32_t unk00;
};

struct BSTSingletonSDMOpStaticBuffer;

class BGSRangeFormationsSingleton : public BSTSingletonSDM<BGSRangeFormationsSingleton, BSTSingletonSDMOpStaticBuffer> {
public:
    void AddFollower(ActorHandle ahFollower, ActorHandle ahLeader, int aiGroup, float afRowSpacing);

    BSReadWriteLock MapsLock;                                      // 04
    uint32_t unk0c;
    BSTHashMap<ActorHandle, RangeFollowerInfo*> FollowerInfoMap;   // 10
    BSTHashMap<ActorHandle, RangeLeaderInfo*> LeaderInfoMap;       // 40
};

// src: PC_PDB_2019 0x14001a3b0
void BGSRangeFormationsSingleton::AddFollower(ActorHandle ahFollower, ActorHandle ahLeader, int aiGroup, float afRowSpacing)
{
    MemoryContextScope context(0x6d);
    BSAutoWriteLock lock(&MapsLock);
    RangeLeaderInfo* pinfo = 0;
    LeaderInfoMap.GetAt(ahLeader, pinfo);
    if (!pinfo) {
        void* memory = MemoryManager::GetSingleton().Allocate(sizeof(RangeLeaderInfo), 0, false);
        pinfo = memory ? new (memory) RangeLeaderInfo : 0;
        LeaderInfoMap.SetAt(ahLeader, pinfo);
    }
    pinfo->AddFollower(ahFollower, ahLeader, aiGroup, afRowSpacing);
}
}   // namespace ns_BGSRangeFormationsSingleton_AddFollower

// @f4 0x14001a5d0
namespace ns_BGSRangeFormationsSingleton_RemoveFollower {
class Actor;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiSeed);
}

extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS_2))
    {
        etMemContextS_2 = eContext;
    }
    ~AutoMemContext() { etMemContextS_2 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    bool operator==(const BSUntypedPointerHandle& arHandle) const { return uiHandle == arHandle.uiHandle; }

    unsigned int uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// src: PC_PDB_2019 (class AITimeStamp, 4 bytes)
class AITimeStamp
{
public:
    float fTimeStamp;
};

// src: PC_PDB_2019 (class RangeFollowerInfo, 20 bytes)
class RangeFollowerInfo
{
public:
    static void operator delete(void* pMemory) { MemoryManager::GetSingleton().Deallocate(pMemory, false); }

    AITimeStamp fExpiration;
    int iGroup;
    float fRelativeRowSpacing;
    float fAbsoluteRowSpacing;
    float fNormalizedSideOffset;
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K, V>
{
    BSTScatterTableEntry* pNext;
};
template <class K> struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const K& akKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, akKey.uiHandle, 0);
        return uiCRC;
    }
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;
    struct AlwaysMatchFunctor {};

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& akKey, F& afMatch);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type entry_type;

    // Name is a guess: the entry that holds akKey, or null.
    entry_type* Find(unsigned int auiHash, const typename Traits::key_type& akKey) const
    {
        entry_type* pFound = 0;
        if (pTable)
        {
            entry_type* pEntry = &pTable[auiHash & (this->uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == akKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != this->pTerminator);
            }
        }
        return pFound;
    }

    // Name is a guess: removes the entry that holds akKey.
    bool RemoveAt(const typename Traits::key_type& akKey)
    {
        const unsigned int uiHash = this->hash_policy_type::operator()(akKey);
        typename BSTScatterTableKernel<Traits>::AlwaysMatchFunctor kMatch;
        return BSTScatterTableKernel<Traits>::ConditionalRemoveAt(pTable, uiHash, akKey, kMatch);
    }

    entry_type* pTable;
};

template <class K, class V>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> entry_type;
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<entry_type>, 8> > type;
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap
{
public:
    unsigned long long uiUnknown00;   // meaning unknown
    typename Table<K, V>::type kTable;   // name is a guess
};

class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;   // name is a guess
    volatile unsigned int uiLock;   // name is a guess
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

class RangeLeaderInfo;

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};

class BGSRangeFormationsSingleton : public BSTSingletonSDM<BGSRangeFormationsSingleton, BSTSingletonSDMOpStaticBuffer>
{
public:
    void RemoveFollower(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahFollower);

private:
    BSReadWriteLock MapsLock;   // +04
    BSTHashMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, RangeFollowerInfo*, BSTDefaultScatterTable> FollowerInfoMap;   // +10
    BSTHashMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, RangeLeaderInfo*, BSTDefaultScatterTable> LeaderInfoMap;   // +40
};

// src: PC_PDB_2019 0x14001a5d0
void BGSRangeFormationsSingleton::RemoveFollower(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahFollower)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x6d), false, 0, 0);
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLock(MapsLock);
    BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, RangeFollowerInfo*>::type& kMap = FollowerInfoMap.kTable;
    BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, RangeFollowerInfo*, BSTScatterTableDefaultKVStorage>* pEntry =
        kMap.Find(kMap(ahFollower), ahFollower);
    if (pEntry && pEntry->value)
        delete pEntry->value;
    kMap.RemoveAt(ahFollower);
}
}   // namespace ns_BGSRangeFormationsSingleton_RemoveFollower

// @f4 0x14001af00
namespace ns_BGSRangeFormationsSingleton_GetOrCreateFollowerInfo {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

class Actor;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
};

extern __declspec(thread) unsigned int etMemContextS_2;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~AutoMemContext() { etMemContextS_2 = previous; }

    uint32_t previous;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key.handle, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x14001e370
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class AITimeStamp {
public:
    AITimeStamp() : fTime(-FLT_MAX) {}

    float fTime;
};

class RangeFollowerInfo {
public:
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    RangeFollowerInfo() : iGroup(0), fRelativeRowSpacing(0.0f), fAbsoluteRowSpacing(0.0f), fNormalizedSideOffset(1.0f) {}

    AITimeStamp fExpiration;
    int iGroup;
    float fRelativeRowSpacing;
    float fAbsoluteRowSpacing;
    float fNormalizedSideOffset;
};

class RangeLeaderInfo;

class BSReadWriteLock {
public:
    uint32_t writerThread;
    uint32_t lockCount;
};

class BGSRangeFormationsSingleton {
public:
    RangeFollowerInfo& GetOrCreateFollowerInfo(BSPointerHandle<Actor> ahFollower);

    char cSingleton;
    BSReadWriteLock MapsLock;
    BSTHashMap<BSPointerHandle<Actor>, RangeFollowerInfo*, BSTDefaultScatterTable> FollowerInfoMap;
    BSTHashMap<BSPointerHandle<Actor>, RangeLeaderInfo*, BSTDefaultScatterTable> LeaderInfoMap;
};

// src: PC_PDB_2019 0x14001af00
// Returns the formation data of a follower, creating it (with default spacing) the first time.
RangeFollowerInfo& BGSRangeFormationsSingleton::GetOrCreateFollowerInfo(BSPointerHandle<Actor> ahFollower)
{
    AutoMemContext kContext(0x6d);
    RangeFollowerInfo* pinfo = 0;
    FollowerInfoMap.GetAt(ahFollower, pinfo);
    if (!pinfo) {
        pinfo = new RangeFollowerInfo;
        FollowerInfoMap.SetAt(ahFollower, pinfo);
    }
    return *pinfo;
}
}   // namespace ns_BGSRangeFormationsSingleton_GetOrCreateFollowerInfo

// @f4 0x14001d380
namespace ns_BSTBTreePolicy_InsertEntry_BGSProcedureRange {
struct BSFixedString {
  const char *entry;
  BSFixedString() { BSFixedString_ctor_void(); }
  BSFixedString(const BSFixedString &other) { BSFixedString_ctor_BSFixedString(other); }
  ~BSFixedString() { BSFixedString_dtor(); }
  BSFixedString &operator=(const BSFixedString &other) {
    BSFixedString_operator_assign_BSFixedString(other);
    return *this;
  }
  const char *QString() const;
  void BSFixedString_ctor_void();
  void BSFixedString_ctor_BSFixedString(const BSFixedString &);
  void BSFixedString_operator_assign_BSFixedString(const BSFixedString &);
  void BSFixedString_dtor();
};
struct Setting;
typedef Setting *Value;
struct TreeEntry {
  BSFixedString key;
  Value value;
  TreeEntry &operator=(const TreeEntry &other) {
    key = other.key;
    value = other.value;
    return *this;
  }
  TreeEntry() : key(), value(0) {}
  TreeEntry(const TreeEntry &rhs) : key(rhs.key), value(rhs.value) {}
};
struct Promotion;
struct TreePage {
  void putEntry(unsigned index, const Promotion &p);
  TreeEntry records[4];
  TreePage *children[5];
  unsigned count;
};
struct Tree;
struct Promotion {
  TreeEntry entry;
  TreePage *right;
  Promotion() : right(0) {}
};
struct InsertResult {
  TreeEntry *record;
  unsigned added;
};
extern void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSProcedureRange(Promotion *, TreePage *, unsigned);
extern void BSTBTreePolicy_MoveToNode_BGSProcedureRange(TreePage *, unsigned, TreePage *, unsigned, unsigned);
extern TreePage *BSTBTreePolicy_NewNode_BGSProcedureRange(Tree *);
inline void TreePage::putEntry(unsigned index, const Promotion &p) {
  new (records + index) TreeEntry(p.entry);
  children[index + 1] = p.right;
}
extern void BSTBTreePolicy_ShiftRight_BGSProcedureRange(TreePage *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool BSTBTreePolicy_InsertEntry_BGSProcedureRange(Tree *tree, TreePage *page, unsigned &split,
                   Promotion &promoted, const BSFixedString &key,
                   const Value &value, InsertResult &result, bool unique) {
  unsigned index = 0;
  unsigned count = page->count;
  unsigned first = 0, last = count;
  if (count) {
    do {
      unsigned mid = (first + last) / 2;
      const char *incoming = key.QString();
      if (incoming <= page->records[mid].key.QString())
        last = mid;
      else
        first = mid + 1;
    } while (first < last);
    if (last < count && page->records[last].key.entry == key.entry) {
      result.added = 0;
      if (!unique) {
        page->records[last].value = value;
        return true;
      }
      return false;
    }
  }
  TreePage *child = page->children[last];
  Promotion next;
  bool success;
  if (child) {
    success =
        BSTBTreePolicy_InsertEntry_BGSProcedureRange(tree, child, split, next, key, value, result, unique);
  } else {
    Value incoming = value;
    next.entry.key = key;
    next.entry.value = incoming;
    split = 1;
    success = true;
  }
  if (split) {
    if (count < 4) {
      BSTBTreePolicy_ShiftRight_BGSProcedureRange(page, last, count);
      page->putEntry(last, next);
      page->count = count + 1;
      split = 0;
    } else {
      TreePage *right = BSTBTreePolicy_NewNode_BGSProcedureRange(tree);
      if (last < 2) {
        BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSProcedureRange(&promoted, page, 1);
        unsigned move = 1 - last;
        if (move) {
          size_t bytes = move * sizeof(TreeEntry);
          memmove_s(page->records + last + 1, bytes, page->records + last,
                    bytes);
          bytes = move * sizeof(TreePage *);
          memmove_s(page->children + 2 + last, bytes, page->children + 1 + last,
                    bytes);
        }
        page->putEntry(last, next);
        memcpy_s(right->records, 2 * sizeof(TreeEntry), page->records + 2,
                 2 * sizeof(TreeEntry));
        memcpy_s(right->children + 1, 2 * sizeof(TreePage *),
                 page->children + 3, 2 * sizeof(TreePage *));
      } else {
        unsigned distance = last - 2;
        if (distance) {
          BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSProcedureRange(&promoted, page, 2);
          BSTBTreePolicy_MoveToNode_BGSProcedureRange(right, 0, page, 3, distance - 1);
          right->putEntry(distance - 1, next);
          index = distance;
        } else
          promoted = next;
        if (index < 2)
          BSTBTreePolicy_MoveToNode_BGSProcedureRange(right, index, page, 2 + index, 2 - index);
      }
      page->count = 2;
      right->count = 2;
      right->children[0] = promoted.right;
      promoted.right = right;
    }
    success = true;
  }
  return success;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_BGSProcedureRange

// @f4 0x14001d750
namespace ns_BSTBTreePolicy_InsertEntry_BGSProcedureRange_2 {
class BSFixedString;
extern BSFixedString* BSFixedString_ctor_void(BSFixedString*);
extern BSFixedString* BSFixedString_ctor_BSFixedString(BSFixedString*, const BSFixedString&);
extern void BSFixedString_dtor(BSFixedString*);
class BSFixedString {
    const char* data;
public:
    BSFixedString() { BSFixedString_ctor_void(this); }
    BSFixedString(const BSFixedString& key) { BSFixedString_ctor_BSFixedString(this, key); }
    ~BSFixedString() { BSFixedString_dtor(this); }
};

struct SettingMapEntry {
    BSFixedString key;
    Setting* value;
    SettingMapEntry() : value(0) {}
};
struct BSTObjectArenaHeapAlloc {};
extern bool BSTBTreePolicy_InsertEntry_BGSProcedureRange(void *self, void * apNode, unsigned int & aruiHeightModified, void * arAccum, class BSFixedString const & arKey, class Setting * const & arValue, void * arPreviousValue, bool abRequireUnique);
extern void * BSTObjectArenaHeapAlloc_Allocate(BSTObjectArenaHeapAlloc const *self, unsigned int auiSize);
template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<BSFixedString, Setting*, SettingMapEntry,
                       BSTObjectArenaHeapAlloc, 128, false> SettingTree;
template <>
class BSTBTreePolicy<BSFixedString, Setting*, SettingMapEntry,
                     BSTObjectArenaHeapAlloc, 128, false> : public BSTObjectArenaHeapAlloc {
    typedef SettingMapEntry Entry;
    struct Node;
    struct EntryAccum { Entry entry; Node *right; EntryAccum() : right(0) {} };
    struct Node {
        Entry keys[4];
        Node *children[5];
        unsigned size;
        void SetFromAccum(unsigned auiIndex, const EntryAccum& arAccum) {
            new (keys + auiIndex) Entry(arAccum.entry);
            children[auiIndex + 1] = arAccum.right;
        }
    };
    struct NoOpFunctor {};
    template <class Visitor> struct PreviousValueInvokedDetect {
        Visitor &visitor;
        unsigned countAdded;
        PreviousValueInvokedDetect(Visitor& previous) : visitor(previous), countAdded(1) {}
    };
    unsigned uiActiveEntry, uiAllocatedSize;
    Node *pRoot, *pAvailNodes;
    Node* NewNode() {
        Node *root = pAvailNodes;
        if (root) {
            pAvailNodes = root->children[0];
        } else {
            root = static_cast<Node*>(BSTObjectArenaHeapAlloc_Allocate(this, 128));
            uiAllocatedSize += 4;
        }
        root->children[0] = 0;
        root->size = 0;
        return root;
    }
    template <class Visitor>
    bool InsertEntry(Node *&arpNode, const BSFixedString &arKey, Setting* const &arValue,
                     Visitor &arPreviousValue, bool abRequireUnique);
};

template <>
// src: PC_PDB_2019 0x14001d750
bool SettingTree::InsertEntry(Node *&arpNode, const BSFixedString &arKey, Setting* const &arValue,
                          NoOpFunctor &arPreviousValue, bool abRequireUnique)
{
    EntryAccum accum;
    Node *oldRoot = arpNode;
    unsigned uiheightModified = 0;
    PreviousValueInvokedDetect<NoOpFunctor> pvhid(arPreviousValue);
    bool inserted = BSTBTreePolicy_InsertEntry_BGSProcedureRange(this, oldRoot, uiheightModified, &accum,
                                  arKey, arValue, &pvhid, abRequireUnique);
    if (uiheightModified) {
        Node* root = NewNode();
        ++root->size;
        root->children[0] = oldRoot;
        root->SetFromAccum(0, accum);
        arpNode = root;
    }
    uiActiveEntry += pvhid.countAdded;
    return inserted;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_BGSProcedureRange_2

// @f4 0x140022920
namespace ns_BSTDerivedCreator_BGSProcedureRange_IProcedure_Create {
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct UnkArray
{
    UnkArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct UnkList
{
    UnkList() { unk18 = false; }

    UnkArray unk00;
    bool unk18;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    UnkList unk08;
    uint32_t unk28;
    uint64_t unk30;
};

class BGSProcedureRange : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureRange();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedureRange_IProcedure_Create()
{
    return new BGSProcedureRange();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureRange_IProcedure_Create

// @f4 0x140023f30
#pragma push_macro("ENGINE_LOCKS_H")
namespace ns_ExtraDataList_HasExtra {
// engine-locks.h: the engine's scoped locks, written as the inline helpers the game's compiler expanded.
// Our own code, written to the layouts and names in the 2019 PC development build's symbols.
//
// What each part gives under VC2012 x64 /O2:
//   BSAutoLock<BSSpinLock>              lea rbx,[obj+off]; mov rcx,rbx; xor edx,edx; call 1400244d0 ... test rbx,rbx; je;
//                                       then BSSpinLock::Unlock inline (mov e?x,[rbx+4]; lea e?x,[r?x-1]; ... lock dec)
//   BSAutoReadLock / BSAutoWriteLock    call 141b10930 / 141b109b0 ... test reg,reg; je; call 141b10bf0 / 141b10c00
//   BSAutoLock<BSNonReentrantSpinLock>  CAS 0->1, Sleep(0) for up to 0x2710 tries then Sleep(1), mfence ...
//                                       test reg,reg; je; mfence; xchg [reg],zero
//   LockWord / UnlockWord               the bool try-lock spin (lock cmpxchg; sete cl; test cl,cl; je back), mfence ...
//                                       mfence; xor edx,edx; mov eax,1; lock cmpxchg [l],edx
// The `test reg,reg; je` before every unlock is BSAutoLock's destructor testing its pointer. Keep the guard a local
// object; a hand-written Lock()/Unlock() pair loses that test.
//
// Spelling rules found while proving it:
//   - BSSpinLock comes from the shared BSSpinLock.h (standards Q5); its inline Unlock is the release.
//   - Construct the guard from the lock object (reference): there is no null test before the lock call.
//   - When the lock is the first member (offset 0), read the guarded data through an inline accessor, as the game's
//     code did (map.size(), not map.capacity - map.free): read field by field in the same function, the compiler
//     proves the pointer non-null and drops the destructor's test.
//   - A try-lock must keep its result in a named bool (bool got = CAS == 0; return got;) to keep the game's sete.
//   - BSReadWriteLock is a class; the policies are struct templates over the mutex, and BSAutoLock takes the policy
//     as a template template argument, so BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> mangles as the
//     symbols' ?$BSAutoLock@VBSReadWriteLock@@UBSAutoLockReadLockPolicy@@.
#ifndef ENGINE_LOCKS_H
#define ENGINE_LOCKS_H


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);   // __imp_Sleep 0x142c175b8

// 8 bytes: the writing thread's id, then the reader count with the write flag 0x80000000. All four are calls.
class BSReadWriteLock {
public:
    void LockForRead();     // 0x141b10930
    void LockForWrite();    // 0x141b109b0
    void UnlockRead();      // 0x141b10bf0
    void UnlockWrite();     // 0x141b10c00

    uint32_t writerThread;
    uint32_t lockState;
};

// 4 bytes, one word: 0 free, 1 taken. Both halves are inline in the game; Lock below is byte for byte the
// out-of-line copy at 0x140004c90.
class BSNonReentrantSpinLock {
public:
    void Lock() {
        uint32_t tries = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&word), 1, 0) != 0) {
            if (tries < 10000) {
                ++tries;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&word), 0);
    }

    uint32_t word;
};

// The scoped guard BSAutoLock<T, Policy> and its BSAutoLockDefaultPolicy come from the shared BSSpinLock.h (kit
// 2026-11-23.3; Q5 refuses private copies). Its reference constructor locks without a test, its pointer constructor
// locks only a non-null lock, and its destructor unlocks only a non-null lock: the `test reg,reg; je` before every
// unlock. Construct from the lock object (reference) where the game shows no test before the lock call.
//
// The read and write policies over BSReadWriteLock (BSAutoLock*Policy<M>::Lock in the symbols) are ours.
template <class M>
struct BSAutoLockReadLockPolicy {
    static void Lock(M& m) { m.LockForRead(); }
    static void Unlock(M& m) { m.UnlockRead(); }
};

template <class M>
struct BSAutoLockWriteLockPolicy {
    static void Lock(M& m) { m.LockForWrite(); }
    static void Unlock(M& m) { m.UnlockWrite(); }
};

typedef BSAutoLock<BSSpinLock> BSSpinLockGuard;
typedef BSAutoLock<BSNonReentrantSpinLock> BSNonReentrantSpinLockGuard;
typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> BSAutoReadLock;
typedef BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> BSAutoWriteLock;

// A plain lock word spun on through a bool try (BSTCommonMessageQueue<T>'s lock at +8). The named bool is what
// keeps the game's `sete cl; test cl,cl`: `return CAS(...) == 0;` folds into a jne and moves the base register.
inline bool TryLockWord(uint32_t& word) {
    bool got = _InterlockedCompareExchange(reinterpret_cast<long*>(&word), 1, 0) == 0;
    return got;
}
inline void LockWord(uint32_t& word) {
    while (!TryLockWord(word)) {
    }
    _mm_mfence();
}
inline void UnlockWord(uint32_t& word) {
    _mm_mfence();
    _InterlockedCompareExchange(reinterpret_cast<long*>(&word), 0, 1);
}

#endif

// ExtraDataList (2019 PC symbols): BSIntrusiveRefCounted at +0, BaseExtraList at +8, BSReadWriteLock at +0x20.
class BaseExtraList {
public:
    bool HasExtra(uint8_t type) const;      // 0x140080710
    bool RemoveExtra(uint8_t type);         // 0x1400804c0

    void* head;
    void* tail;
    uint8_t* presence;
};

class ExtraDataList {
public:
    bool HasExtra(uint8_t acType) const;
    bool RemoveExtra(uint8_t acType);

    uint32_t refCount;
    BaseExtraList ExtraData;
    mutable BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 0x140023f30
bool ExtraDataList::HasExtra(uint8_t acType) const
{
    BSAutoReadLock lock(ExtraRWLock);
    return ExtraData.HasExtra(acType);
}
}   // namespace ns_ExtraDataList_HasExtra
#pragma pop_macro("ENGINE_LOCKS_H")

// @f4 0x140023f90
namespace ns_TESObjectREFR_HasInteraction {
struct BSReadWriteLock {
    uint32_t writerThread;
    uint32_t lock;
};

struct BaseExtraList {
    void* head;
    void* tail;
    uint8_t* presenceBitfield;
};

struct ExtraDataList {
    uint64_t refCount;
    BaseExtraList baseExtraList;
    BSReadWriteLock extraRWLock;
};

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
extern bool BaseExtraList_HasExtra(BaseExtraList* list, uint8_t type);

struct BSAutoReadLock {
    BSReadWriteLock* lock;

    BSAutoReadLock(BSReadWriteLock* a_lock) : lock(a_lock) {
        BSReadWriteLock_LockForRead(lock);
    }

    ~BSAutoReadLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

class TESObjectREFR {
public:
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    ExtraDataList* extraList;

    // src: reasoned (acquires ExtraDataList read lock and checks BaseExtraList presence bitfield for type 0xA9)
    bool HasExtraDataA9();
};

bool TESObjectREFR::HasExtraDataA9() {
    ExtraDataList* list = this->extraList;
    BSAutoReadLock lock(&list->extraRWLock);
    return BaseExtraList_HasExtra(&list->baseExtraList, 0xA9);
}
}   // namespace ns_TESObjectREFR_HasInteraction

// @f4 0x140024ef0
namespace ns_SettingCollectionList_Setting_ReadSettings {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

struct Item;

struct ListNode
{
    Item* item;
    ListNode* next;
};

class Collection
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bool Validate(Item* item);

    bool SettingCollectionList_Setting_ReadSettings();

    char pad08[0x110 - 0x8];
    void* items;                // 0x110
    ListNode list;    // 0x118
};

bool Collection::SettingCollectionList_Setting_ReadSettings()
{
    ScopedMemoryContext scope(0x63);
    bool result = items != 0;
    if (result)
    {
        ListNode* node = &list;
        while (node)
        {
            if (node->item)
                result &= Validate(node->item);
            node = node->next;
        }
    }
    return result;
}
}   // namespace ns_SettingCollectionList_Setting_ReadSettings

// @f4 0x1400263f0
namespace ns_BSTBTreePolicy_Node_SetFromAccum_BGSProcedureRange {
// Stand-in for the engine string type: the function uses its copy constructor.
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);

private:
    const char* m_data;
};

// One 16-byte array slot: string + pointer.
struct Slot
{
    BSFixedString name; // +0x00
    void* field08;      // +0x08
};

// Source element: string + two pointers.
struct Element
{
    BSFixedString name; // +0x00
    void* field08;      // +0x08
    void* field10;      // +0x10
};

// Container: 16-byte slots at +0, parallel pointer array at +0x40
// (addressed one past the index, as in the original).
struct Container_1400263f0
{
    Slot slots[4]; // +0x00..+0x3f
    void* parallel[5];       // +0x40
};

void BSTBTreePolicy_Node_SetFromAccum_BGSProcedureRange(Container_1400263f0* self, unsigned int index,
                   const Element* src)
{
    if (&self->slots[index] != 0)
    {
        Slot* slot = &self->slots[index];
        new (&slot->name) BSFixedString(src->name);
        slot->field08 = src->field08;
    }

    self->parallel[index + 1] = src->field10;
}
}   // namespace ns_BSTBTreePolicy_Node_SetFromAccum_BGSProcedureRange

// @f4 0x1429a0d90
namespace ns_init_bUseNavmeshRaycastRange {
// src: PC_PDB_2019 0x1429a0d90: bUseNavmeshRaycastRange. One definition, two functions: its dynamic initializer 0x1429a0d90 and its atexit
// destructor 0x142b51dc0.
SettingT<INISettingCollection> bUseNavmeshRaycastRange("bUseNavmeshRaycastRange:Pathfinding", true);
}   // namespace ns_init_bUseNavmeshRaycastRange

// @f4 0x142b51dc0
namespace ns_atexit_bUseNavmeshRaycastRange {
// src: PC_PDB_2019 0x1429a0d90: bUseNavmeshRaycastRange. One definition, two functions: its dynamic initializer 0x1429a0d90 and its atexit
// destructor 0x142b51dc0.
SettingT<INISettingCollection> bUseNavmeshRaycastRange("bUseNavmeshRaycastRange:Pathfinding", true);
}   // namespace ns_atexit_bUseNavmeshRaycastRange
