// Functions of game/misc/RadioManager in the original source (src: PDB 1.10.155).
#define BSSPINLOCK_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140cc6560
#pragma push_macro("BSSPINLOCK_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_RequestDeferredTeleportDoorDistance {
#define BSSPINLOCK_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class TESObjectREFR;
class BSNavmeshInfo;
class BSPathingCell;

// src: PC_PDB_2019 (reference counting kept in the object itself)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static __forceinline void Acquire(T* object) { object->IncRef(); }
    static __forceinline void Release(T* object) { if (object->DecRef() == 0) object->DeleteThis(); }
};

// src: PC_PDB_2019 (8 bytes: pPtr)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    explicit BSTSmartPointer(T* object) : pPtr(object) { if (pPtr) RefManager<T>::Acquire(pPtr); }
    template <class U> BSTSmartPointer(const BSTSmartPointer<U, RefManager>& other) : pPtr(other.pPtr) { if (pPtr) RefManager<T>::Acquire(pPtr); }
    ~BSTSmartPointer() { T* object = pPtr; if (object) RefManager<T>::Release(object); }
    __forceinline BSTSmartPointer& operator=(T* object)
    {
        T* old = pPtr;
        if (object != old)
        {
            if (object)
                RefManager<T>::Acquire(object);
            pPtr = object;
            if (old)
                RefManager<T>::Release(old);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (4 bytes)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : refCount(0) {}
    __forceinline long IncRef() { return _InterlockedIncrement(&refCount); }
    __forceinline long DecRef() { return _InterlockedDecrement(&refCount); }

    long refCount;
};

// src: PC_PDB_2019 (0x30 bytes)
class BSPathingLocation
{
public:
    BSPathingLocation(const BSPathingLocation& other);             // 0x142488de0
    ~BSPathingLocation();                                          // 0x1424891c0
    BSPathingLocation& operator=(const BSPathingLocation& other);  // 0x1424891f0

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const TESObjectREFR* refr);  // 0x140768620
};

class TESObjectREFR
{
public:
    TESObjectREFR* GetWorldLocationMarkerRef() const;  // 0x1403f7410
};

// src: PDB 1.10.155
struct BSPathingStart
{
    __forceinline void SetLocation(const BSPathingLocation& location)
    {
        const unsigned char clientData = Location.uiClientData;
        Location = location;
        Location.uiClientData = clientData;
    }

    BSPathingLocation Location;
    float Tangent;
};

// src: PDB 1.10.155
struct BSPathingGoal
{
    __forceinline void SetLocation(const BSPathingLocation& location)
    {
        const unsigned char clientData = Location.uiClientData;
        Location = location;
        Location.uiClientData = clientData;
    }

    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// src: PDB 1.10.155
struct BSPathingActorAttributes
{
    float fRadius;
    float fHeight;
    float fFloatHeight;
    void* spLockData;
    __forceinline void ClearFlags(unsigned int mask) { uiData &= ~mask; }
    __forceinline void SetFlags(unsigned int mask) { uiData |= mask; }
    unsigned int uiData;
    unsigned char ucTraversalFlags;
};

// src: PDB 1.10.155
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    __forceinline long IncRef() { return _InterlockedIncrement(&refCount); }
    __forceinline long DecRef() { return _InterlockedDecrement(&refCount); }
    __forceinline void DeleteThis() { delete this; }
    void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    long refCount;
    BSPathingStart Start;
    BSPathingGoal Goal;
    unsigned char pad98[0x28];
    BSPathingActorAttributes ActorAttributes;
};

// src: PDB 1.10.155 (0x190 bytes)
class QuestPathingRequest : public BSPathingRequest
{
public:
    QuestPathingRequest();                                                                             // 0x140288920
    virtual ~QuestPathingRequest();
    void SetFallbackStartAndEnd(BSPathingLocation& start, BSPathingLocation& end);          // 0x140288a60

    unsigned char padE0[0xb0];
};

// src: PDB 1.10.155 (heap allocator with inline elements)
struct PathingMessageAllocator
{
    PathingMessageAllocator() : capacity(0x80000000) {}

    unsigned int capacity;
    void* local[3];
};

// src: PDB 1.10.155
struct PathingMessageArray : public PathingMessageAllocator, public BSTArrayBase
{
};

class BSActorPathingMessageQueue;
void BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue* queue, int flags);

// src: PDB 1.10.155 (0x38 bytes)
class BSActorPathingMessageQueue : public BSIntrusiveRefCounted
{
public:
    __forceinline BSActorPathingMessageQueue() {}
    __forceinline void DeleteThis() { BSActorPathingMessageQueue_scalar_deleting_dtor(this, 1); }  // the scalar deleting destructor
    void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    PathingMessageArray messages;
    BSSpinLock messagesLock;
};

class BSPathManager
{
public:
    BSPathManager();                                                                                    // 0x1424a4830
    bool BuildPath(const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSActorPathingMessageQueue>& queue, bool background);  // 0x1424a4ab0
};

// src: PDB 1.10.155
struct RangeInfo
{
    NiPoint3 LastTransLoc;
    NiPoint3 LastRcvrLoc;
    BSTSmartPointer<BSActorPathingMessageQueue> spPathMessageQueue;
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_3;
extern unsigned char BSPathManager_QInstance_instance[];
extern unsigned int BSPathManager_QInstance_local_static_guard;
void BSPathManager_ctor(void* instance);
void atexit_BSPathManager_QInstance_instance();
int atexit_atonexit(void (*fn)());

// Q14: the first-use guard is written out; the function static, its guard and its exit destructor have no names in the shared map.
static __forceinline BSPathManager& PathManager()
{
    if ((BSPathManager_QInstance_local_static_guard & 1) == 0)
    {
        BSPathManager_QInstance_local_static_guard |= 1;
        BSPathManager_ctor(BSPathManager_QInstance_instance);
        atexit_atonexit(&atexit_BSPathManager_QInstance_instance);
    }
    return *reinterpret_cast<BSPathManager*>(BSPathManager_QInstance_instance);
}

// src: PC_PDB_2019 0x140cc6560
void RequestDeferredTeleportDoorDistance(const TESObjectREFR& arTransmitter, const TESObjectREFR& arReceiver, RangeInfo* apCurrRange)
{
    if (apCurrRange && !apCurrRange->spPathMessageQueue.pPtr)
    {
        BSPathingLocation transmitterPathingLoc(BSTSingletonSDMBase_pinstanceS_3->MakePathingLocation(&arTransmitter));
        BSPathingLocation receiverPathingLoc(BSTSingletonSDMBase_pinstanceS_3->MakePathingLocation(&arReceiver));

        apCurrRange->spPathMessageQueue = new BSActorPathingMessageQueue;

        BSTSmartPointer<QuestPathingRequest> spRequest(new QuestPathingRequest);
        spRequest->ActorAttributes.ClearFlags(8);
        spRequest->ActorAttributes.SetFlags(4);
        spRequest->Start.SetLocation(transmitterPathingLoc);
        spRequest->Goal.SetLocation(receiverPathingLoc);

        const TESObjectREFR* pReceiverMarker = arReceiver.GetWorldLocationMarkerRef();
        const TESObjectREFR* pTransmitterMarker = arTransmitter.GetWorldLocationMarkerRef();
        if (pReceiverMarker || pTransmitterMarker)
        {
            BSPathingLocation altReceiverPathingLoc(pReceiverMarker ? BSTSingletonSDMBase_pinstanceS_3->MakePathingLocation(pReceiverMarker) : receiverPathingLoc);
            BSPathingLocation altTransmitterPathingLoc(pTransmitterMarker ? BSTSingletonSDMBase_pinstanceS_3->MakePathingLocation(pTransmitterMarker) : transmitterPathingLoc);
            spRequest->SetFallbackStartAndEnd(altTransmitterPathingLoc, altReceiverPathingLoc);
        }

        PathManager().BuildPath(spRequest, apCurrRange->spPathMessageQueue, true);
    }
}
}   // namespace ns_RequestDeferredTeleportDoorDistance
#pragma pop_macro("BSSPINLOCK_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
