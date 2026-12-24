// Functions of game/ai/movement/ActorMover in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "NiPoint3.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x140f1ee00
namespace ns_ActorMover_SetGoal_NiPoint3 {
class TESObjectCELL;
class TESWorldSpace;
class BSPathingAvoidNodeArray;

class MemoryManager
{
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

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}

    uint32_t uiHandle;
};

struct BSTSmartPointerIntrusiveRefCount;

class BSIntrusiveRefCounted
{
public:
    virtual void DeleteThis(uint32_t aFlags);

    void IncRef() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement((long*)&uiRefCount) == 0)
            DeleteThis(1);
    }

    uint32_t uiRefCount;
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            arOther.pPtr->IncRef();
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->DecRef();
    }
    template <class U>
    BSTSmartPointer& operator=(const BSTSmartPointer<U>& arOther)
    {
        T* pOld = pPtr;
        T* pNew = arOther.pPtr;
        if (pNew)
            pNew->IncRef();
        pPtr = pNew;
        if (pOld)
            pOld->DecRef();
        return *this;
    }
    BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOld = pPtr;
        if (apPtr != pOld)
        {
            if (apPtr)
                apPtr->IncRef();
            pPtr = apPtr;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
};

class TESObjectREFR;

class PathingRequest : public BSPathingRequest
{
public:
    PathingRequest();

    char pad10[0x140 - 0x10];
};

class PathingRequestFly : public PathingRequest
{
public:
    PathingRequestFly();

    BSPointerHandle<TESObjectREFR> hActor;
    char pad144[0x160 - 0x144];
};

class BSPathingLocation
{
public:
    ~BSPathingLocation();

    char data[0x30];
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const NiPoint3& arLocation, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace);
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;

class IMovementPlannerAgent
{
public:
    virtual ~IMovementPlannerAgent();
    virtual bool SetPathingRequest(const BSTSmartPointer<BSPathingRequest>& arRequest) = 0;
};

class MovementControllerNPC : public BSIntrusiveRefCounted
{
public:
    virtual void Unk01();
    virtual void Unk02();
    virtual IMovementPlannerAgent* QueryInterface(const void* apInterfaceID);
};

extern const char IMovementSetGoal_TypeString;

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR
{
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;

    uint32_t GetFlyState() const { return (uiActorStateFlags >> 14) & 7; }
    bool IsFlying() const
    {
        uint32_t uiState = GetFlyState();
        return uiState != 0 && uiState != 5;
    }

    char pad00[0x130];
    uint32_t uiActorStateFlags;
};

class ActorMover
{
public:
    virtual ~ActorMover();

    static void BuildRequest(Actor* apActor, const BSTSmartPointer<BSPathingRequest>& arspRequest, const BSPathingLocation& arLocation,
                             float afTargetRadius, BSPathingAvoidNodeArray* apAvoidNodes, bool abFlag);
    bool SetGoal(const NiPoint3& aGoalLocation, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace, float afTargetRadius,
                 BSPathingAvoidNodeArray* apAvoidNodes);
    BSTSmartPointer<PathingRequestFly> CreateFlyRequest();

    Actor* pActor;
};

inline void BuildRequestTo(Actor* apActor, const BSTSmartPointer<BSPathingRequest>& arspRequest, const NiPoint3& aGoalLocation,
                           TESObjectCELL* apCell, TESWorldSpace* apWorldSpace, float afTargetRadius, BSPathingAvoidNodeArray* apAvoidNodes)
{
    BSPathingLocation location(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(aGoalLocation, apCell, apWorldSpace));
    ActorMover::BuildRequest(apActor, arspRequest, location, afTargetRadius, apAvoidNodes, false);
}

inline bool SubmitRequest(Actor* apActor, const BSTSmartPointer<BSPathingRequest>& arspRequest)
{
    bool bresult = false;
    BSTSmartPointer<MovementControllerNPC> spcontroller(apActor->QMovementControllerNPC());
    if (spcontroller)
    {
        IMovementPlannerAgent* pagent = spcontroller->QueryInterface(&IMovementSetGoal_TypeString);
        if (pagent)
            bresult = pagent->SetPathingRequest(arspRequest);
    }
    return bresult;
}

inline BSTSmartPointer<PathingRequestFly> ActorMover::CreateFlyRequest()
{
    BSTSmartPointer<PathingRequestFly> sp(new PathingRequestFly());
    sp->hActor = pActor->GetHandle();
    return sp;
}

// src: PC_PDB_2019 0x140f1ee00
bool ActorMover::SetGoal(const NiPoint3& aGoalLocation, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace, float afTargetRadius,
                         BSPathingAvoidNodeArray* apAvoidNodes)
{
    BSTSmartPointer<BSPathingRequest> sprequest;
    if (pActor->IsFlying())
        sprequest = CreateFlyRequest();
    else
        sprequest = new PathingRequest();

    BuildRequestTo(pActor, sprequest, aGoalLocation, apCell, apWorldSpace, afTargetRadius, apAvoidNodes);

    return SubmitRequest(pActor, sprequest);
}
}   // namespace ns_ActorMover_SetGoal_NiPoint3

// @f4 0x140f1f300
namespace ns_ActorMover_SetStaticPath {
// The reference count shared by the engine's intrusively counted classes.
class BSIntrusiveRefCounted
{
public:
    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager::Acquire(arOther.pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager::Release(pObject);
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSPathingRequest::SetActorAvoidanceParametersNoActor)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    void SetActorAvoidanceParametersNoActor();
};

class BSPathingSolution;

// src: PC_PDB_2019 (BSPathing::MakeSimpleRequestFromPath)
class BSPathing
{
public:
    bool MakeSimpleRequestFromPath(const BSTSmartPointer<BSPathingSolution>& aspPath, BSTSmartPointer<BSPathingRequest>& aspRequest) const;
};

// The path-following interface of the movement controller; slot 3 takes a precomputed path and its request.
class IMovementPathFollowing
{
public:
    virtual ~IMovementPathFollowing();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3(const BSTSmartPointer<BSPathingSolution>& aspPath, BSTSmartPointer<BSPathingRequest>& aspRequest);
};

// src: PC_PDB_2019 (MovementControllerNPC); slot 3 looks an interface up by the address of its id
class MovementControllerNPC : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementControllerNPC();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual IMovementPathFollowing* unresolved_vfunc_3(const void* apInterfaceID);
};

extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;     // BSPathing::pInstance
extern const char IMovementSetGoal_TypeString[];   // the path-following interface id

// src: PC_PDB_2019 (Actor::QMovementControllerNPC)
class Actor
{
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
};

// src: PC_PDB_2019 (ActorMover::SetStaticPath)
class ActorMover
{
public:
    bool SetStaticPath(const BSTSmartPointer<BSPathingSolution>& aspPath, BSTSmartPointer<BSPathingRequest>& aspRequest);

    void* pUnknown00;
    Actor* pActor;   // 0x08
};

// Starts a precomputed path through the actor's movement controller.
// src: PC_PDB_2019 0x140f1f300
bool ActorMover::SetStaticPath(const BSTSmartPointer<BSPathingSolution>& aspPath, BSTSmartPointer<BSPathingRequest>& aspRequest)
{
    bool bResult = false;
    BSTSmartPointer<MovementControllerNPC> spController(pActor->QMovementControllerNPC());
    if (spController)
    {
        IMovementPathFollowing* pPathFollowing = spController->unresolved_vfunc_3(IMovementSetGoal_TypeString);
        if (pPathFollowing)
        {
            BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->MakeSimpleRequestFromPath(aspPath, aspRequest);
            if (aspRequest)
            {
                aspRequest->SetActorAvoidanceParametersNoActor();
                pPathFollowing->unresolved_vfunc_3(aspPath, aspRequest);
                bResult = true;
            }
        }
    }
    return bResult;
}
}   // namespace ns_ActorMover_SetStaticPath

// @f4 0x140f20a70
namespace ns_ActorMover_IsRequestComplete {
// src: PC_PDB_2019 (class key)
class BSIntrusiveRefCounted {
public:
    void IncRef() { _InterlockedIncrement(&refCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&refCount); }

    long refCount;
};

// The reference-count policy of BSTSmartPointer.  src: PC_PDB_2019 (class key)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object)
    {
        object->IncRef();
    }

    template <class T>
    static void Release(T* object)
    {
        if (object->DecRef() == 0) {
            object->DeleteThis(1);
        }
    }
};

// src: PC_PDB_2019 (class key)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}

    BSTSmartPointer(const BSTSmartPointer& other) : pObject(other.pObject)
    {
        if (other.pObject) {
            RefManager::Acquire(other.pObject);
        }
    }

    ~BSTSmartPointer()
    {
        if (pObject) {
            RefManager::Release(pObject);
        }
    }

    T* pObject;
};

// src: PC_PDB_2019 (class key)
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    // Slot 0, the deleting destructor; called with 1 to destroy and free.  src: reasoned name
    virtual void DeleteThis(uint32_t flags);
};

// The movement interface the controller hands out for the pathing query; slots named by use.  src: reasoned name
class UnkPathingInterface {
public:
    virtual ~UnkPathingInterface();
    virtual void GetCurrentRequest(BSTSmartPointer<BSPathingRequest>& request) = 0;
    virtual void Unk10() = 0;
    virtual int GetRequestState(BSTSmartPointer<BSPathingRequest>& request) = 0;
    virtual int GetRequestResult(BSTSmartPointer<BSPathingRequest>& request) = 0;
};

struct UnkInterfaceID;
extern UnkInterfaceID IMovementQueryPathingState_TypeString;

// src: PC_PDB_2019 (class key)
class MovementControllerNPC : public BSIntrusiveRefCounted {
public:
    // Slot 0, the deleting destructor; called with 1 to destroy and free.  src: reasoned name
    virtual void DeleteThis(uint32_t flags);
    virtual void Unk08();
    virtual void Unk10();
    // Returns the controller's interface registered under the given id, or null.  src: reasoned name
    virtual UnkPathingInterface* QueryInterface(const UnkInterfaceID& id);
};

// src: PC_PDB_2019 (class key)
class Actor {
public:
    // src: PC_PDB_2019 0x140dadbf0
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
};

// src: PC_PDB_2019 (class key)
class ActorMover {
public:
    virtual ~ActorMover();

    bool IsRequestComplete(BSTSmartPointer<BSPathingRequest>& request, bool* succeeded) const;

    Actor* actor;  // 08
};

// src: PC_PDB_2019 0x140f20a70
bool ActorMover::IsRequestComplete(BSTSmartPointer<BSPathingRequest>& request, bool* succeeded) const
{
    bool complete = true;
    bool success = true;
    BSTSmartPointer<MovementControllerNPC> controller(actor->QMovementControllerNPC());
    if (controller.pObject) {
        UnkPathingInterface* pathing = controller.pObject->QueryInterface(IMovementQueryPathingState_TypeString);
        if (pathing) {
            BSTSmartPointer<BSPathingRequest> current;
            pathing->GetCurrentRequest(current);
            if (current.pObject && request.pObject == current.pObject) {
                complete = pathing->GetRequestState(current) == 1;
                success = pathing->GetRequestResult(current) == 1;
            } else {
                complete = false;
                success = false;
            }
        }
    }
    if (succeeded) {
        *succeeded = success;
    }
    return complete;
}
}   // namespace ns_ActorMover_IsRequestComplete

// @f4 0x140f20f60
namespace ns_ActorMover_GetCurrentGoal_NiPoint3 {
// The reference count shared by the engine's intrusively counted classes.
class BSIntrusiveRefCounted
{
public:
    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager::Acquire(arOther.pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager::Release(pObject);
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSPathingRequest); the goal and flag offsets are read from the game code
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    char cRequestData0C[0x4c];
    NiPoint3 kGoalLocation;          // 0x58
    char cRequestData64[0x1e];
    unsigned char cRequestFlags;     // 0x82
    // bit 1 of the request flags
    bool IsFlag1Set() const { return (cRequestFlags & 2u) > 0u; }
};

// The path-following interface of the movement controller (slot 1 gives the current request).
class IMovementPathFollowing
{
public:
    virtual ~IMovementPathFollowing();
    virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest>& arspRequest) const;
};

// src: PC_PDB_2019 (MovementControllerNPC; slot 3 looks an interface up by its id)
class MovementControllerNPC : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementControllerNPC();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual IMovementPathFollowing* QueryInterface(const void* apInterfaceID);
};

extern const char IMovementQueryPathingState_TypeString[];   // the path-following interface id

// src: PC_PDB_2019 (Actor::QMovementControllerNPC)
class Actor
{
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
};

// src: PC_PDB_2019 (ActorMover::GetCurrentGoal)
class ActorMover
{
public:
    bool GetCurrentGoal(NiPoint3& arRetLocation) const;

    void* pUnknown00;
    Actor* pActor;   // 0x08
};

// The goal of the path the actor is following, if it has one.
// src: PC_PDB_2019 0x140f20f60
bool ActorMover::GetCurrentGoal(NiPoint3& arRetLocation) const
{
    bool bResult = false;
    BSTSmartPointer<MovementControllerNPC> spController(pActor->QMovementControllerNPC());
    if (spController)
    {
        IMovementPathFollowing* pPathFollowing = spController->QueryInterface(IMovementQueryPathingState_TypeString);
        if (pPathFollowing)
        {
            BSTSmartPointer<BSPathingRequest> spRequest;
            if (pPathFollowing->GetCurrentRequest(spRequest) && !spRequest->IsFlag1Set())
            {
                arRetLocation = spRequest->kGoalLocation;
                bResult = true;
            }
        }
    }
    return bResult;
}
}   // namespace ns_ActorMover_GetCurrentGoal_NiPoint3

// @f4 0x140f21050
namespace ns_ActorMover_GetCurrentGoal_BSPathingLocation {
// The reference count shared by the engine's intrusively counted classes.
class BSIntrusiveRefCounted
{
public:
    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager::Acquire(arOther.pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager::Release(pObject);
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

class BSNavmeshInfo;
class BSPathingCell;

// src: PC_PDB_2019 (BSPathingLocation layout and operator=)
class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation& arOther);

    NiPoint3 Location;                                   // 0x00
    const BSNavmeshInfo* pNavMesh;                       // 0x10
    const void* pNavMeshes;                              // 0x18: const BSTArray<const BSNavmeshInfo*>*
    BSTSmartPointer<BSPathingCell> spCell;               // 0x20
    unsigned short usTriangle;                           // 0x28
    unsigned char uiFlags;                               // 0x2a
    unsigned char uiClientData;                          // 0x2b
    unsigned int uiPad2C;

    // bit 1 of the location flags
    bool IsFlag1Set() const { return (uiFlags & 2u) > 0u; }
};

// src: PC_PDB_2019 (BSPathingRequest); the goal and flag offsets are read from the game code
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    char cRequestData0C[0x4c];
    BSPathingLocation kGoalLocation; // 0x58
};

// The path-following interface of the movement controller (slot 1 gives the current request).
class IMovementPathFollowing
{
public:
    virtual ~IMovementPathFollowing();
    virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest>& arspRequest) const;
};

// src: PC_PDB_2019 (MovementControllerNPC; slot 3 looks an interface up by its id)
class MovementControllerNPC : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementControllerNPC();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual IMovementPathFollowing* QueryInterface(const void* apInterfaceID);
};

extern const char IMovementQueryPathingState_TypeString[];   // the path-following interface id

// src: PC_PDB_2019 (Actor::QMovementControllerNPC)
class Actor
{
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
};

// src: PC_PDB_2019 (ActorMover::GetCurrentGoal)
class ActorMover
{
public:
    bool GetCurrentGoal(BSPathingLocation& arRetLocation) const;

    void* pUnknown00;
    Actor* pActor;   // 0x08
};

// The goal of the path the actor is following, if it has one.
// src: PC_PDB_2019 0x140f21050
bool ActorMover::GetCurrentGoal(BSPathingLocation& arRetLocation) const
{
    bool bResult = false;
    BSTSmartPointer<MovementControllerNPC> spController(pActor->QMovementControllerNPC());
    if (spController)
    {
        IMovementPathFollowing* pPathFollowing = spController->QueryInterface(IMovementQueryPathingState_TypeString);
        if (pPathFollowing)
        {
            BSTSmartPointer<BSPathingRequest> spRequest;
            if (pPathFollowing->GetCurrentRequest(spRequest) && !spRequest->kGoalLocation.IsFlag1Set())
            {
                arRetLocation = spRequest->kGoalLocation;
                bResult = true;
            }
        }
    }
    return bResult;
}
}   // namespace ns_ActorMover_GetCurrentGoal_BSPathingLocation

// @f4 0x140f21130
namespace ns_ActorMover_GetCurrentRequest {
class BSPathingRequest
{
public:
    virtual void DeleteThis(unsigned int);
    volatile long uiRefCount;
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRef()
    {
        if (_InterlockedExchangeAdd(&uiRefCount, -1) - 1 == 0)
            DeleteThis(1);
    }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RP>
class BSTSmartPointer
{
public:
    T* pPtr;
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(rhs.pPtr)
    {
        if (rhs.pPtr)
            rhs.pPtr->IncRef();
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->DecRef();
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        T* pOld = pPtr;
        if (rhs.pPtr != pOld)
        {
            T* pNew = rhs.pPtr;
            if (pNew)
                pNew->IncRef();
            pPtr = pNew;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }
    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }
};

class IMovementQueryPathingRequest
{
public:
    virtual void Slot00();
    virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest) = 0;
};

class MovementControllerNPC
{
public:
    virtual void DeleteThis(unsigned int);
    virtual void Slot08();
    virtual void Slot10();
    virtual IMovementQueryPathingRequest* QueryInterface(void* apType);
    volatile long uiRefCount;
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            DeleteThis(1);
    }
};

class Actor
{
public:
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
};

extern uint8_t IMovementQueryPathingState_TypeString;

class ActorMover
{
public:
    virtual ~ActorMover();
    bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRetPathingRequest) const;
    Actor* pActor;
};

// src: PC_PDB_2019 0x140f21130
bool ActorMover::GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRetPathingRequest) const
{
    bool bResult = false;
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spController(pActor->QMovementControllerNPC());
    if (spController)
    {
        IMovementQueryPathingRequest* pQuery = spController->QueryInterface(&IMovementQueryPathingState_TypeString);
        if (pQuery)
        {
            BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> sprequest;
            if (pQuery->GetCurrentRequest(sprequest))
            {
                aspRetPathingRequest = sprequest;
                bResult = true;
            }
        }
    }
    return bResult;
}
}   // namespace ns_ActorMover_GetCurrentRequest

// @f4 0x140f213a0
namespace ns_ActorMover_ComputeDistanceFromPathAndGoal {
// The reference count shared by the engine's intrusively counted classes.
class BSIntrusiveRefCounted
{
public:
    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager::Acquire(arOther.pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager::Release(pObject);
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

class BSNavmeshInfo;
class BSPathingCell;

// src: PC_PDB_2019 (BSPathingLocation layout and operator=)
class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation& arOther);

    NiPoint3 Location;                                   // 0x00
    const BSNavmeshInfo* pNavMesh;                       // 0x10
    const void* pNavMeshes;                              // 0x18: const BSTArray<const BSNavmeshInfo*>*
    BSTSmartPointer<BSPathingCell> spCell;               // 0x20
    unsigned short usTriangle;                           // 0x28
    unsigned char uiFlags;                               // 0x2a
    unsigned char uiClientData;                          // 0x2b
    unsigned int uiPad2C;

    // bit 1 of the location flags
    bool IsFlag1Set() const { return (uiFlags & 2u) > 0u; }
};

struct DistanceFromPointToPathInfo;

// src: PC_PDB_2019 (BSPathingSolution: intrusive count first, ~BSPathingSolution, ComputeDistanceFromPathAndGoal)
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    bool ComputeDistanceFromPathAndGoal(const BSPathingLocation& arLocation, DistanceFromPointToPathInfo& arInfo);
};

// The path-following interface of the movement controller (slot 1 gives the current request).
class IMovementPathFollowing
{
public:
    virtual ~IMovementPathFollowing();
    virtual bool unresolved_vfunc_1(void* apRequest) const;
    virtual bool unresolved_vfunc_2(BSTSmartPointer<BSPathingSolution>& arspPath) const;   // fills the current path
};

// src: PC_PDB_2019 (MovementControllerNPC; slot 3 looks an interface up by its id)
class MovementControllerNPC : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementControllerNPC();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual IMovementPathFollowing* unresolved_vfunc_3(const void* apInterfaceID);   // looks an interface up by its id
};

extern const char IMovementQueryPathingState_TypeString[];   // the path-following interface id

// src: PC_PDB_2019 (Actor::QMovementControllerNPC)
class Actor
{
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
};

// src: PC_PDB_2019 (ActorMover::ComputeDistanceFromPathAndGoal)
class ActorMover
{
public:
    bool ComputeDistanceFromPathAndGoal(const BSPathingLocation& arLocation, DistanceFromPointToPathInfo& arRetDistanceInfo) const;

    void* pUnknown00;
    Actor* pActor;   // 0x08
};

// Measures how far a location is from the path the actor is following and from its goal.
// src: PC_PDB_2019 0x140f213a0
bool ActorMover::ComputeDistanceFromPathAndGoal(const BSPathingLocation& arLocation, DistanceFromPointToPathInfo& arRetDistanceInfo) const
{
    bool bResult = false;
    BSTSmartPointer<MovementControllerNPC> spController(pActor->QMovementControllerNPC());
    if (spController)
    {
        IMovementPathFollowing* pPathFollowing = spController->unresolved_vfunc_3(IMovementQueryPathingState_TypeString);
        if (pPathFollowing)
        {
            BSTSmartPointer<BSPathingSolution> spPath;
            if (pPathFollowing->unresolved_vfunc_2(spPath))
                bResult = spPath->ComputeDistanceFromPathAndGoal(arLocation, arRetDistanceInfo);
        }
    }
    return bResult;
}
}   // namespace ns_ActorMover_ComputeDistanceFromPathAndGoal

// @f4 0x140f214a0
namespace ns_ActorMover_GetNextTeleportDoorOnLoadedPath {
class TESObjectREFR;

template <unsigned int N, unsigned int I>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class H>
class BSPointerHandle : public H {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther);
    BSPointerHandle& operator=(const BSPointerHandle& arOther) { this->uiHandle = arOther.uiHandle; return *this; }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedExchangeAdd(&p->refCount, -1) - 1 == 0)
            delete p;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    volatile long refCount;
};

class PathingDoor {
public:
    virtual ~PathingDoor();
    virtual uint32_t GetType() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QDoor() const;

    volatile long refCount;
};

class MovementMessage {
public:
    virtual ~MovementMessage();
    virtual void Unk08();
    virtual uint32_t GetType() const;

    volatile long refCount;
};

class MovementMessageActivateDoor : public MovementMessage {
public:

    BSTSmartPointer<PathingDoor> spDoor;
};

class BSPathingLocation {
public:
    BSPathingLocation();
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arOther);

    char data[0x30];
};


class IMovementPlayActionInterface {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual bool GetNextAction(BSTSmartPointer<MovementMessage>& arspAction, float& arfIgnore, BSPathingLocation& arLocation);
};

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void Unk08();
    virtual void Unk10();
    virtual IMovementPlayActionInterface* FindInterface(const char* apInterfaceName);

    volatile long refCount;
};

class Actor {
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
};

class ActorMover {
public:
    virtual ~ActorMover();
    bool GetNextTeleportDoorOnLoadedPath(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arhOutDoor, BSPathingLocation& arOutMarkerLocation) const;

    Actor* pActor;
};

extern char IMovementQueryPathFollowing_TypeString[];
extern "C" uint32_t MovementMessageActivateDoor_GetClassType();
extern "C" uint32_t PathingDoor_GetClassType();

bool ActorMover::GetNextTeleportDoorOnLoadedPath(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arhOutDoor, BSPathingLocation& arOutMarkerLocation) const
{
    bool bResult = pActor != 0;
    if (bResult) {
        const BSTSmartPointer<MovementControllerNPC>& src = pActor->QMovementControllerNPC();
        MovementControllerNPC* controller = src.pPtr;
        if (src.pPtr)
            _InterlockedIncrement(&src.pPtr->refCount);
        if (controller) {
            IMovementPlayActionInterface* pinterface = controller->FindInterface(IMovementQueryPathFollowing_TypeString);
            if (pinterface) {
                BSTSmartPointer<MovementMessage> spaction;
                BSPathingLocation actionLocation;
                float fignore = 0.0f;
                if (pinterface->GetNextAction(spaction, fignore, actionLocation) && spaction->GetType() == MovementMessageActivateDoor_GetClassType()) {
                    const BSTSmartPointer<PathingDoor>& srcDoor = static_cast<MovementMessageActivateDoor*>(spaction.pPtr)->spDoor;
                    PathingDoor* door = srcDoor.pPtr;
                    if (srcDoor.pPtr)
                        _InterlockedIncrement(&srcDoor.pPtr->refCount);
                    if (door && door->GetType() == PathingDoor_GetClassType()) {
                        bResult = true;
                        arhOutDoor = door->QDoor();
                        arOutMarkerLocation = actionLocation;
                    } else {
                        bResult = false;
                    }
                    if (door && _InterlockedExchangeAdd(&door->refCount, -1) - 1 == 0)
                        delete door;
                } else {
                    bResult = false;
                }
            }
            if (_InterlockedDecrement(&controller->refCount) == 0)
                delete controller;
        }
    }
    return bResult;
}
}   // namespace ns_ActorMover_GetNextTeleportDoorOnLoadedPath

// @f4 0x142be4e20
namespace ns_atexit_fINICombatTurnSpeedScale {
// src: PC_PDB_2019 0x142aae180: fINICombatTurnSpeedScale. One definition, two functions: its dynamic initializer 0x142aae180 and its atexit
// destructor 0x142be4e20.
SettingT<INISettingCollection> fINICombatTurnSpeedScale("fAICombatTurnSpeedScale:Pathfinding", 2.5f);
}   // namespace ns_atexit_fINICombatTurnSpeedScale

// @f4 0x142be4e60
namespace ns_atexit_fINITurnSpeedScale {
// src: PC_PDB_2019 0x142aae1f0: fINITurnSpeedScale. One definition, two functions: its dynamic initializer 0x142aae1f0 and its atexit
// destructor 0x142be4e60.
SettingT<INISettingCollection> fINITurnSpeedScale("fAITurnSpeedScale:Pathfinding", 1.5f);
}   // namespace ns_atexit_fINITurnSpeedScale

// @f4 0x142be4ea0
namespace ns_atexit_fPathPointTurningSpeed {
// src: PC_PDB_2019 0x142aae2a0: fPathPointTurningSpeed. One definition, two functions: its dynamic initializer 0x142aae2a0 and its atexit
// destructor 0x142be4ea0.
SettingT<GameSettingCollection> fPathPointTurningSpeed("fPathPointTurningSpeed", 10.0f);
}   // namespace ns_atexit_fPathPointTurningSpeed

// @f4 0x142be4ee0
namespace ns_atexit_fPathPointZDistanceAllowance {
// src: PC_PDB_2019 0x142aae310: fPathPointZDistanceAllowance. One definition, two functions: its dynamic initializer 0x142aae310 and its atexit
// destructor 0x142be4ee0.
SettingT<GameSettingCollection> fPathPointZDistanceAllowance("fPathPointZDistanceAllowance", 10.0f);
}   // namespace ns_atexit_fPathPointZDistanceAllowance
