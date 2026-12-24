// Functions of bspathfinding/MovementAgentPathFollowerVirtual in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x1425426b0
namespace ns_MovementAgentPathFollowerVirtual_ctor {
class MovementAgent {
public:
    MovementAgent() throw();
    virtual void Update() = 0;
private:
    unsigned char state[0x10];
};

class __declspec(novtable) IMovementPlannerAgent {
public:
    virtual void Plan() = 0;
};

class __declspec(novtable) IMovementPathManagerAgent {
public:
    virtual void UpdatePath() = 0;
};

class __declspec(novtable) IMovementQueryPathFollowing {
public:
    virtual void QueryFollowing() = 0;
};

class __declspec(novtable) IMovementSetPathFollowing {
public:
    virtual void SetFollowing() = 0;
};

// BSSpinLock constructed out of line (BSReadWriteLock_ctor).
struct BSSpinLock_BSReadWriteLock_ctor : BSSpinLock
{
    BSSpinLock_BSReadWriteLock_ctor() throw();
};

class MovementAgentPathFollowerVirtual : public MovementAgent, public IMovementPlannerAgent,
    public IMovementPathManagerAgent, public IMovementQueryPathFollowing, public IMovementSetPathFollowing { // src: named vtables
public:
    MovementAgentPathFollowerVirtual() throw();
    virtual void Update();
    virtual void Plan();
    virtual void UpdatePath();
    virtual void QueryFollowing();
    virtual void SetFollowing();

private:
    BSSpinLock_BSReadWriteLock_ctor lock;
    uint32_t field40;
    void* field48;
    void* field50;
    void* field58;
};

MovementAgentPathFollowerVirtual::MovementAgentPathFollowerVirtual() throw()
{
    field40 = 0;
    field48 = 0;
    field50 = 0;
    field58 = 0;
}
}   // namespace ns_MovementAgentPathFollowerVirtual_ctor

// @f4 0x142542720
namespace ns_MovementAgentPathFollowerVirtual_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    uint8_t pad38[0x10];
    Object4* m48; // +0x48
    Object3* m50; // +0x50
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*);
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char IMovementSetPathFollowing_vftable[];
extern unsigned char MovementAgentPathFollowerVirtual_vftable[];
extern unsigned char MovementAgentPathFollowerVirtual_vftable_2[];
extern unsigned char MovementAgentPathFollowerVirtual_vftable_3[];
extern unsigned char MovementAgentPathFollowerVirtual_vftable_4[];
extern unsigned char MovementAgentPathFollowerVirtual_vftable_5[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char IMovementSetPathFollowing_TypeString[];
extern unsigned char IMovementQueryPathFollowing_TypeString[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSPathingSolution_dtor(void*);
void MovementAgent_dtor(void*);
void* IMovementInterface_dtor(void*);
void* IPipelineStageInterface_dtor(void*);
void* IMovementQueryPathFollowing_dtor(void*);

void MovementAgentPathFollowerVirtual_dtor(Object* apArg1)
{
    apArg1->m0 = MovementAgentPathFollowerVirtual_vftable;
    apArg1->m18 = MovementAgentPathFollowerVirtual_vftable_2;
    apArg1->m20 = MovementAgentPathFollowerVirtual_vftable_3;
    apArg1->m28 = MovementAgentPathFollowerVirtual_vftable_4;
    apArg1->m30 = MovementAgentPathFollowerVirtual_vftable_5;
    if (apArg1->m58 != 0)
    {
        apArg1->m58->vf4(IMovementQueryPathFollowing_TypeString);
        apArg1->m58->vf4(IMovementSetPathFollowing_TypeString);
        apArg1->m58 = 0;
    }
    void* value7 = apArg1->m50;
    if (apArg1->m50 != 0)
    {
        void* value3 = apArg1->m50;
        if (_InterlockedDecrement((long*)&apArg1->m50->m0) == 0)
        {
            BSPathingSolution_dtor(value3);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value3, 0);
        }
        value7 = value3;
    }
    if (apArg1->m48 != 0)
    {
        Object4* value8 = apArg1->m48;
        if (_InterlockedDecrement((long*)&apArg1->m48->m8) == 0)
        {
            value8->vf0(1);
        }
    }
    apArg1->m30 = IMovementSetPathFollowing_vftable;
    IMovementInterface_dtor(&apArg1->m30);
    IMovementQueryPathFollowing_dtor(&apArg1->m28);
    IPipelineStageInterface_dtor(&apArg1->m20);
    IPipelineStageInterface_dtor(&apArg1->m18);
    MovementAgent_dtor(apArg1);
}
}   // namespace ns_MovementAgentPathFollowerVirtual_dtor

// @f4 0x142542860
namespace ns_MovementAgentPathFollowerVirtual_GetPipelineStageInterface {
class MovementAgentPathFollowerVirtual;

extern void* IMovementPathManagerAgent_StageString;  // an interface id
extern void* IMovementPlannerAgent_StageString;  // an interface id

// src: RTTI (slot 3 of MovementAgentPathFollowerVirtual's vtable); the function's name is not known. Returns the object's interface for the id
// it is asked for: +0x20 for IMovementPathManagerAgent_StageString, +0x18 for IMovementPlannerAgent_StageString, otherwise null.
void* MovementAgentPathFollowerVirtual_GetPipelineStageInterface(MovementAgentPathFollowerVirtual* object, void* const* id)
{
    void* key = *id;
    if (key == IMovementPathManagerAgent_StageString) {
        return object ? reinterpret_cast<char*>(object) + 0x20 : 0;
    }
    if (key == IMovementPlannerAgent_StageString) {
        return object ? reinterpret_cast<char*>(object) + 0x18 : 0;
    }
    return 0;
}
}   // namespace ns_MovementAgentPathFollowerVirtual_GetPipelineStageInterface

// @f4 0x1425428a0
namespace ns_MovementAgentPathFollowerVirtual_Activate {
class MovementAgentPathFollowerVirtual;

void MovementAgentPathFollowerVirtual_Activate(MovementAgentPathFollowerVirtual*)
{
}
}   // namespace ns_MovementAgentPathFollowerVirtual_Activate

// @f4 0x1425428b0
namespace ns_MovementAgentPathFollowerVirtual_Init {
class MovementAgentPathFollowerVirtual;

void MovementAgentPathFollowerVirtual_Init(MovementAgentPathFollowerVirtual*)
{
}
}   // namespace ns_MovementAgentPathFollowerVirtual_Init

// @f4 0x1425428c0
namespace ns_MovementAgentPathFollowerVirtual_RegisterWithController {
class MovementAgentPathFollowerVirtual;

extern const void* IMovementQueryPathFollowing_TypeString;  // an interface id
extern const void* IMovementSetPathFollowing_TypeString;  // an interface id

struct Registry {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementAgentPathFollowerVirtual's vtable); the function's name is not known. Keeps the
// registry at +0x58 and asks it for its two interfaces, stored at +0x28 and +0x30.
void MovementAgentPathFollowerVirtual_RegisterWithController(MovementAgentPathFollowerVirtual* object, Registry* registry)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<Registry**>(bytes + 0x58) = registry;
    registry->Find(&IMovementQueryPathFollowing_TypeString, bytes + 0x28);
    (*reinterpret_cast<Registry**>(bytes + 0x58))->Find(&IMovementSetPathFollowing_TypeString, bytes + 0x30);
}
}   // namespace ns_MovementAgentPathFollowerVirtual_RegisterWithController

// @f4 0x142542910
namespace ns_MovementAgentPathFollowerVirtual_UnregisterWithController {
class MovementAgentPathFollowerVirtual;

extern const void* IMovementQueryPathFollowing_TypeString;  // an interface id
extern const void* IMovementSetPathFollowing_TypeString;  // an interface id

struct Registry {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 10 of MovementAgentPathFollowerVirtual's vtable); the function's name is not known. Withdraws its
// two interfaces from the registry kept at +0x58 and forgets the registry.
void MovementAgentPathFollowerVirtual_UnregisterWithController(MovementAgentPathFollowerVirtual* object)
{
    Registry*& registry = *reinterpret_cast<Registry**>(reinterpret_cast<char*>(object) + 0x58);
    if (registry) {
        registry->Remove(&IMovementQueryPathFollowing_TypeString);
        registry->Remove(&IMovementSetPathFollowing_TypeString);
        registry = 0;
    }
}
}   // namespace ns_MovementAgentPathFollowerVirtual_UnregisterWithController

// @f4 0x142542960
namespace ns_MovementAgentPathFollowerVirtual_GetAgentType {
extern int S4_MovementAgentPathFollowerVirtual;
extern unsigned char typeString_MovementAgentPathFollowerVirtual[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementAgentPathFollowerVirtual_QClassAgentType_typeString();

void* MovementAgentPathFollowerVirtual_GetAgentType()
{
    if ((S4_MovementAgentPathFollowerVirtual & 1) == 0)
    {
        S4_MovementAgentPathFollowerVirtual = S4_MovementAgentPathFollowerVirtual | 1;
        BSFixedString_ctor_char(typeString_MovementAgentPathFollowerVirtual, "Virtual Path Follower");
        atexit_atonexit(atexit_MovementAgentPathFollowerVirtual_QClassAgentType_typeString);
    }
    return typeString_MovementAgentPathFollowerVirtual;
}
}   // namespace ns_MovementAgentPathFollowerVirtual_GetAgentType

// @f4 0x1425429c0
namespace ns_MovementAgentPathFollowerVirtual_QClassAgentType {
extern int S4_MovementAgentPathFollowerVirtual;
extern unsigned char typeString_MovementAgentPathFollowerVirtual[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementAgentPathFollowerVirtual_QClassAgentType_typeString();

void* MovementAgentPathFollowerVirtual_QClassAgentType()
{
    if ((S4_MovementAgentPathFollowerVirtual & 1) == 0)
    {
        S4_MovementAgentPathFollowerVirtual = S4_MovementAgentPathFollowerVirtual | 1;
        BSFixedString_ctor_char(typeString_MovementAgentPathFollowerVirtual, "Virtual Path Follower");
        atexit_atonexit(atexit_MovementAgentPathFollowerVirtual_QClassAgentType_typeString);
    }
    return typeString_MovementAgentPathFollowerVirtual;
}
}   // namespace ns_MovementAgentPathFollowerVirtual_QClassAgentType

// @f4 0x142542a20
namespace ns_MovementAgentPathFollowerVirtual_GetAgentSaveType {
// Returns a fixed byte-sized constant.
unsigned char MovementAgentPathFollowerVirtual_GetAgentSaveType() { return 14; }
}   // namespace ns_MovementAgentPathFollowerVirtual_GetAgentSaveType

// @f4 0x142542a30
namespace ns_MovementAgentPathFollowerVirtual_QClassAgentSaveType {
// Returns a fixed byte-sized constant.
unsigned char MovementAgentPathFollowerVirtual_QClassAgentSaveType() { return 14; }
}   // namespace ns_MovementAgentPathFollowerVirtual_QClassAgentSaveType

// @f4 0x142542a40
namespace ns_MovementAgentPathFollowerVirtual_GetPlannerAgentType {
struct Virtual2
{
	virtual void F0();
	virtual void F1();
};

void MovementAgentPathFollowerVirtual_GetPlannerAgentType(char* apThis)
{
	reinterpret_cast<Virtual2*>(apThis - 0x18)->F1();
}
}   // namespace ns_MovementAgentPathFollowerVirtual_GetPlannerAgentType

// @f4 0x142542a60
namespace ns_MovementAgentPathFollowerVirtual_GetPathManagerAgentType {
struct BSTArray
{
    void* vftable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

void MovementAgentPathFollowerVirtual_GetPathManagerAgentType(BSTArray* self)
{
    BSTArray* other = (BSTArray*)((uint8_t*)self - 0x20);
    ((void (**)(BSTArray*))other->vftable)[1](other);
}
}   // namespace ns_MovementAgentPathFollowerVirtual_GetPathManagerAgentType

// @f4 0x142542a80
namespace ns_MovementAgentPathFollowerVirtual_UpdateSmallDelta {
class MovementAgentPathFollowerVirtual;

void MovementAgentPathFollowerVirtual_UpdateSmallDelta(MovementAgentPathFollowerVirtual*)
{
}
}   // namespace ns_MovementAgentPathFollowerVirtual_UpdateSmallDelta

// @f4 0x142542a90
namespace ns_MovementAgentPathFollowerVirtual_UpdateLargeDelta {
struct MovementPlannerUpdateDataLargeDelta
{
    float fTimeDelta;
};

class MovementAgent {
public:
    virtual void Update() = 0;
private:
    unsigned char state[0x10];
};

class __declspec(novtable) IMovementPlannerAgent {
public:
    virtual void UpdateLargeDelta(const MovementPlannerUpdateDataLargeDelta& arUpdateData) = 0;
};

class __declspec(novtable) IMovementPathManagerAgent {
public:
    virtual void UpdatePath() = 0;
};

class __declspec(novtable) IMovementQueryPathFollowing {
public:
    virtual void QueryFollowing() = 0;
};

class __declspec(novtable) IMovementSetPathFollowing {
public:
    virtual void SetFollowing() = 0;
};

class MovementAgentPathFollowerVirtual : public MovementAgent, public IMovementPlannerAgent,
    public IMovementPathManagerAgent, public IMovementQueryPathFollowing, public IMovementSetPathFollowing {
public:
    enum PATH_FOLLOWER_STATE { STATE_IDLE = 0, STATE_FOLLOWING = 1 };
    enum PROCESS_STATE_RESULT { RESULT_NONE = -1 };

    virtual void Update();
    virtual void UpdateLargeDelta(const MovementPlannerUpdateDataLargeDelta& arUpdateData);
    virtual void UpdatePath();
    virtual void QueryFollowing();
    virtual void SetFollowing();

private:
    PROCESS_STATE_RESULT ProcessFollowingVirtualPath(const MovementPlannerUpdateDataLargeDelta& arUpdateData);

    BSSpinLock lock;
    uint32_t eState;
    void* spRequest;
    void* spPath;
    void* pRegisterInterface;
};

// src: PC_PDB_2019 0x142542a90
void MovementAgentPathFollowerVirtual::UpdateLargeDelta(const MovementPlannerUpdateDataLargeDelta& arUpdateData)
{
    int result = -1;
    do
    {
        switch (eState)
        {
        case 0:
        case 2:
        case 3:
            return;
        case 1:
            result = ProcessFollowingVirtualPath(arUpdateData);
            break;
        }
    } while (result == 1);
}
}   // namespace ns_MovementAgentPathFollowerVirtual_UpdateLargeDelta

// @f4 0x142542ae0
namespace ns_MovementAgentPathFollowerVirtual_SetNewPath {
struct BSPathingRequest;
struct BSPathingSolution;
struct IMovementParameters;

template <class T>
struct BSTSmartPointer
{
    T* pPtr;
};

struct BSReadWriteLock
{
    uint32_t writerThread;
    uint32_t lock;
};

struct LockHolder { BSReadWriteLock* p; };

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
extern "C" void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);
extern "C" void BSTSmartPointer_operator_assign_BGSDeferredPathHelper_2(BSTSmartPointer<BSPathingSolution>* dst, const BSTSmartPointer<BSPathingSolution>* src);

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

struct IMovementState
{
    void** __vftable;
};

struct BSPathingRequest
{
    void** __vftable;
    long uiRefCount;
    char pad0c[0xf4];
    BSTSmartPointer<IMovementParameters> spDefaultParameters;
};

struct IMovementParameters
{
    void** __vftable;
    long uiRefCount;
};

struct MovementAgent : BSIntrusiveRefCounted
{
    virtual ~MovementAgent();
    IMovementState* pMovementState;
};

struct IPipelineStageInterface
{
    virtual ~IPipelineStageInterface();
};

struct IMovementPlannerAgent : IPipelineStageInterface
{
    virtual void GetPlannerAgentType();
    virtual void UpdateSmallDelta();
    virtual void UpdateLargeDelta();
};

struct IMovementPathManagerAgent : IPipelineStageInterface
{
    virtual void GetPathManagerAgentType();
    virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest>* aspRequest, const BSTSmartPointer<BSPathingSolution>* aspSolution);
    virtual void PathManagerUpdate();
    virtual void ClearPath();
    virtual void AddRestrictionsForRepath();
    virtual void UpdateRestrictions();
};

struct IMovementInterface
{
    virtual ~IMovementInterface();
};

struct IMovementQueryPathFollowing : IMovementInterface
{
    virtual void QLastGoalReached();
    virtual void QLastPathInterrupted();
    virtual void QCurrentPathParameter();
    virtual void IsPathing();
    virtual void IsMoving();
    virtual void GetCurrentRequest();
    virtual void GetCurrentPath();
    virtual void GetCurrentGoalAndRadius();
};

struct IMovementSetPathFollowing : IMovementInterface
{
    virtual void StopMoving();
};

struct MovementAgentPathFollowerVirtual : MovementAgent, IMovementPlannerAgent, IMovementPathManagerAgent, IMovementQueryPathFollowing, IMovementSetPathFollowing
{
    BSReadWriteLock Lock;
    uint32_t eState;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spPath;
    void* pRegisterInterface;

    virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest>* aspRequest, const BSTSmartPointer<BSPathingSolution>* aspSolution) override;
};

// src: PC_PDB_2019 0x142542ae0
void MovementAgentPathFollowerVirtual::SetNewPath(
    const BSTSmartPointer<BSPathingRequest>* aspRequest,
    const BSTSmartPointer<BSPathingSolution>* aspSolution)
{
    LockHolder lh;
    lh.p = &Lock;
    BSReadWriteLock_LockForWrite(lh.p);

    if (aspSolution->pPtr != spPath.pPtr)
    {
        BSPathingRequest* newRequest = aspRequest->pPtr;
        BSPathingRequest* oldRequest = spRequest.pPtr;
        if (newRequest != oldRequest)
        {
            if (newRequest != nullptr)
                _InterlockedIncrement(&newRequest->uiRefCount);
            spRequest.pPtr = newRequest;
            if (oldRequest != nullptr && _InterlockedDecrement(&oldRequest->uiRefCount) == 0)
                ((void (__fastcall*)(BSPathingRequest*, __int64))oldRequest->__vftable[0])(oldRequest, 1);
        }
        BSTSmartPointer_operator_assign_BGSDeferredPathHelper_2(&spPath, aspSolution);

        if (spRequest.pPtr->spDefaultParameters.pPtr == nullptr)
        {
            IMovementState* controller = ((MovementAgent*)this)->pMovementState;
            BSTSmartPointer<IMovementParameters> spmovementParameters;
            spmovementParameters.pPtr = nullptr;
            ((void (__fastcall*)(IMovementState*, BSTSmartPointer<IMovementParameters>*))controller->__vftable[0x90 / 8])(
                controller, &spmovementParameters);

            BSPathingRequest* request = spRequest.pPtr;
            uintptr_t newParams = (uintptr_t)spmovementParameters.pPtr;
            IMovementParameters* oldParams = request->spDefaultParameters.pPtr;
            if (newParams != (uintptr_t)oldParams)
            {
                IMovementParameters* newPtr = (IMovementParameters*)newParams;
                if (newPtr != nullptr)
                    _InterlockedIncrement(&newPtr->uiRefCount);
                request->spDefaultParameters.pPtr = newPtr;
                if (oldParams != nullptr && _InterlockedDecrement(&oldParams->uiRefCount) == 0)
                    ((void (__fastcall*)(IMovementParameters*, __int64))oldParams->__vftable[0])(oldParams, 1);
                newParams = (uintptr_t)spmovementParameters.pPtr;
            }
            IMovementParameters* newPtr = (IMovementParameters*)newParams;
            if (newPtr != nullptr && _InterlockedDecrement(&newPtr->uiRefCount) == 0)
                ((void (__fastcall*)(IMovementParameters*, __int64))newPtr->__vftable[0])(newPtr, 1);
        }
        eState = 1;
    }

    if (lh.p != nullptr)
        BSReadWriteLock_UnlockWrite(lh.p);
}
}   // namespace ns_MovementAgentPathFollowerVirtual_SetNewPath

// @f4 0x142542c00
namespace ns_MovementAgentPathFollowerVirtual_PathManagerUpdate {
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

struct ScopedLock
{
    ScopedLock(void* lock) : held(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~ScopedLock()
    {
        if (held != 0)
            BSReadWriteLock_UnlockRead(held);
    }

    void* held;
};

struct Owner
{
    char pad00[0x18];
    void* lock;
    uint32_t unk20;
    uint32_t unk24;
};

void MovementAgentPathFollowerVirtual_PathManagerUpdate(Owner* self, uint32_t* result, uint32_t* out)
{
    ScopedLock guard(&self->lock);

    *out = 0;
    if (self->unk20 == 3)
        *out = 4;
}
}   // namespace ns_MovementAgentPathFollowerVirtual_PathManagerUpdate

// @f4 0x142542c60
namespace ns_MovementAgentPathFollowerVirtual_AddRestrictionsForRepath {
class MovementAgentPathFollowerVirtual;

void MovementAgentPathFollowerVirtual_AddRestrictionsForRepath(MovementAgentPathFollowerVirtual*)
{
}
}   // namespace ns_MovementAgentPathFollowerVirtual_AddRestrictionsForRepath

// @f4 0x142542c70
namespace ns_MovementAgentPathFollowerVirtual_ClearPath {
struct BSReadWriteLock
{
    void LockForWrite() throw();
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* l) throw() : lock(l) { lock->LockForWrite(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

class MemoryManager {
public:
    void Deallocate(void*, bool) throw();
protected:
    static void UpdateInitState(char*, unsigned int*) throw();
    friend struct SmartPtrSolution;
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

class BSPathingRequest
{
public:
    virtual void* Delete(uint32_t) throw();
    volatile long refCount;
};

class BSPathingSolution
{
public:
    ~BSPathingSolution() throw();
    volatile long refCount;
};

// BSTSmartPointer<BSPathingRequest>
struct SmartPtrRequest
{
    BSPathingRequest* p;
    void Reset() throw()
    {
        BSPathingRequest* o = p;
        if (o)
        {
            p = 0;
            if (_InterlockedDecrement(&o->refCount) == 0)
                o->Delete(1);
        }
    }
};

// BSTSmartPointer<BSPathingSolution>
struct SmartPtrSolution
{
    BSPathingSolution* p;
    void Reset() throw()
    {
        BSPathingSolution* o = p;
        if (o)
        {
            p = 0;
            if (_InterlockedDecrement(&o->refCount) == 0)
            {
                o->~BSPathingSolution();
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Instance_cbuffer.Deallocate(o, false);
            }
        }
    }
};

class MovementAgentPathFollowerVirtual
{
public:
    enum PATH_FOLLOWER_STATE { STATE_IDLE = 0, STATE_A = 1, STATE_B = 2, STATE_C = 3 };
    virtual void ClearPath();

    char pad08[0x10];
    BSReadWriteLock Lock;           // 0x18
    PATH_FOLLOWER_STATE eState;     // 0x20
    char pad24[4];
    SmartPtrRequest spRequest;      // 0x28
    SmartPtrSolution spPath;        // 0x30
};

// src: PC_PDB_2019 0x142542c70
void MovementAgentPathFollowerVirtual::ClearPath()
{
    BSAutoWriteLock guard(&Lock);
    spRequest.Reset();
    spPath.Reset();
    switch (eState)
    {
    case STATE_IDLE:
        return;
    case STATE_A:
        eState = STATE_C;
        break;
    case STATE_B:
        eState = STATE_IDLE;
        break;
    }
}
}   // namespace ns_MovementAgentPathFollowerVirtual_ClearPath

// @f4 0x142542d50
namespace ns_MovementAgentPathFollowerVirtual_QLastGoalReached {
class MovementAgentPathFollowerVirtual;

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: RTTI (slot 1 of MovementAgentPathFollowerVirtual's vtable); the function's name is not known. Under the read
// lock at +0x10, answers whether the state at +0x18 is 0 or 2.
bool MovementAgentPathFollowerVirtual_QLastGoalReached(MovementAgentPathFollowerVirtual* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    BSAutoReadLock locker(reinterpret_cast<BSReadWriteLock*>(bytes + 0x10));
    uint32_t state = *reinterpret_cast<uint32_t*>(bytes + 0x18);
    return state == 0 || state == 2;
}
}   // namespace ns_MovementAgentPathFollowerVirtual_QLastGoalReached

// @f4 0x142542da0
namespace ns_MovementAgentPathFollowerVirtual_QLastPathInterrupted {
class MovementAgentPathFollowerVirtual;

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: RTTI (slot 2 of MovementAgentPathFollowerVirtual's vtable); the function's name is not known. Under the read lock at +0x10,
// answers whether the state at +0x18 is 3.
bool MovementAgentPathFollowerVirtual_QLastPathInterrupted(MovementAgentPathFollowerVirtual* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    BSAutoReadLock locker(reinterpret_cast<BSReadWriteLock*>(bytes + 0x10));
    return *reinterpret_cast<uint32_t*>(bytes + 0x18) == 3;
}
}   // namespace ns_MovementAgentPathFollowerVirtual_QLastPathInterrupted

// @f4 0x142542df0
namespace ns_MovementAgentPathFollowerVirtual_QCurrentPathParameter {
float MovementAgentPathFollowerVirtual_QCurrentPathParameter()
{
    return 0.0f;
}
}   // namespace ns_MovementAgentPathFollowerVirtual_QCurrentPathParameter

// @f4 0x142542e00
namespace ns_MovementAgentPathFollowerVirtual_IsPathing {
class MovementAgentPathFollowerVirtual;

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: RTTI (slot 4 of MovementAgentPathFollowerVirtual's vtable); the function's name is not known. Under the read lock at +0x10,
// answers whether the state at +0x18 is 1.
bool MovementAgentPathFollowerVirtual_IsPathing(MovementAgentPathFollowerVirtual* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    BSAutoReadLock locker(reinterpret_cast<BSReadWriteLock*>(bytes + 0x10));
    return *reinterpret_cast<uint32_t*>(bytes + 0x18) == 1;
}
}   // namespace ns_MovementAgentPathFollowerVirtual_IsPathing

// @f4 0x142542e50
namespace ns_MovementAgentPathFollowerVirtual_IsMoving {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};


void MovementAgentPathFollowerVirtual_IsMoving(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s4();
    return;
}
}   // namespace ns_MovementAgentPathFollowerVirtual_IsMoving

// @f4 0x142542e60
namespace ns_MovementAgentPathFollowerVirtual_GetCurrentRequest {
extern "C" long _InterlockedIncrement(volatile long* addend);
extern "C" long _InterlockedDecrement(volatile long* addend);

void BSReadWriteLock_LockForRead(BSSpinLock* lock);  // BSReadWriteLock::LockForRead  // src: PDB 1.10.155
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);  // BSReadWriteLock::UnlockRead  // src: PDB 1.10.155

// BSPathingRequest as this unit uses it: vftable, then the intrusive reference count.  // src: PDB 1.10.155
struct BSPathingRequest {
    virtual ~BSPathingRequest();
    long refCount;  // +0x08
};

// The members of MovementAgentPathFollowerVirtual this function touches.  // src: PDB 1.10.155
struct MovementAgentPathFollowerVirtual {
    char pad0[0x10];
    BSSpinLock Lock;                // +0x10
    char pad18[0x8];                // eState
    BSPathingRequest* spRequest;    // +0x20
};

// Takes the lock for reading and keeps its address for the matching unlock.
struct ReadLockScope {
    BSSpinLock* lock;
    ReadLockScope(BSSpinLock* l) : lock(l) { BSReadWriteLock_LockForRead(l); }
};

// MovementAgentPathFollowerVirtual::GetCurrentRequest  // src: PDB 1.10.155
// Copies the current pathing request into the caller's smart pointer under a read lock and
// reports whether one is set.
bool MovementAgentPathFollowerVirtual_GetCurrentRequest(MovementAgentPathFollowerVirtual* thisPtr, BSPathingRequest** arspRetRequest)
{
    ReadLockScope guard(&thisPtr->Lock);
    BSPathingRequest* pRequest = thisPtr->spRequest;
    BSPathingRequest* pPrevious = *arspRetRequest;
    if (pRequest != pPrevious) {
        if (pRequest != nullptr) {
            _InterlockedIncrement(&pRequest->refCount);
        }
        *arspRetRequest = pRequest;
        if (pPrevious != nullptr && _InterlockedDecrement(&pPrevious->refCount) == 0) {
            delete pPrevious;
        }
    }
    bool bHasRequest = thisPtr->spRequest != nullptr;
    if (guard.lock != nullptr) {
        BSReadWriteLock_UnlockRead(guard.lock);
    }
    return bHasRequest;
}
}   // namespace ns_MovementAgentPathFollowerVirtual_GetCurrentRequest

// @f4 0x142542ef0
namespace ns_MovementAgentPathFollowerVirtual_GetCurrentPath {
struct BSReadWriteLock
{
	void BSReadWriteLock_LockForRead() throw();  // lock for read
	void BSReadWriteLock_UnlockRead() throw();  // unlock read

	uint32_t writerThread;  // 00
	uint32_t lockCount;     // 04
};

struct BSAutoReadLock
{
	explicit BSAutoReadLock(BSReadWriteLock* a_lock) : lock(a_lock) { lock->BSReadWriteLock_LockForRead(); }
	~BSAutoReadLock()
	{
		if (lock)
			lock->BSReadWriteLock_UnlockRead();
	}

	BSReadWriteLock* lock;
};

struct SharedHandle
{
	void* ptr;  // 00
};

struct HandleOut
{
	void BSTSmartPointer_operator_assign_BGSDeferredPathHelper_2(const SharedHandle* a_source) throw();  // assign
};

class LockedHandleOwner
{
public:
	bool MovementAgentPathFollowerVirtual_GetCurrentPath(HandleOut& a_out);

	uint8_t         unk00[0x10];
	BSReadWriteLock lock;    // 10
	uint8_t         unk18[0x10];
	SharedHandle    handle;  // 28
};

bool LockedHandleOwner::MovementAgentPathFollowerVirtual_GetCurrentPath(HandleOut& a_out)
{
	BSAutoReadLock guard(&lock);
	a_out.BSTSmartPointer_operator_assign_BGSDeferredPathHelper_2(&handle);
	return handle.ptr != 0;
}
}   // namespace ns_MovementAgentPathFollowerVirtual_GetCurrentPath

// @f4 0x142542f50
namespace ns_MovementAgentPathFollowerVirtual_GetCurrentGoalAndRadius {
class MovementAgentPathFollowerVirtual;

bool MovementAgentPathFollowerVirtual_GetCurrentGoalAndRadius(const MovementAgentPathFollowerVirtual*)
{
    return false;
}
}   // namespace ns_MovementAgentPathFollowerVirtual_GetCurrentGoalAndRadius

// @f4 0x142542f60
namespace ns_MovementAgentPathFollowerVirtual_GetDistanceToCurrentGoal {
class MovementAgentPathFollowerVirtual;

bool MovementAgentPathFollowerVirtual_GetDistanceToCurrentGoal(const MovementAgentPathFollowerVirtual*)
{
    return false;
}
}   // namespace ns_MovementAgentPathFollowerVirtual_GetDistanceToCurrentGoal

// @f4 0x142543040
namespace ns_MovementAgentPathFollowerVirtual_SaveGame {
class MovementAgentPathFollowerVirtual;

struct Stream {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void WriteUInt32(uint32_t value);
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void WriteFirst(void* value);
    virtual void WriteSecond(void* value);
};

// src: RTTI (slot 11 of MovementAgentPathFollowerVirtual's vtable); the function's name is not known. Writes the 32-bit
// value at +0x40 and the members at +0x48 and +0x50 to the stream.
void MovementAgentPathFollowerVirtual_SaveGame(MovementAgentPathFollowerVirtual* object, Stream* stream)
{
    char* bytes = reinterpret_cast<char*>(object);
    stream->WriteUInt32(*reinterpret_cast<uint32_t*>(bytes + 0x40));
    stream->WriteFirst(bytes + 0x48);
    stream->WriteSecond(bytes + 0x50);
}
}   // namespace ns_MovementAgentPathFollowerVirtual_SaveGame

// @f4 0x142543090
namespace ns_MovementAgentPathFollowerVirtual_LoadGame {
class DispatchInterface_20 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_34 {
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
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_41 {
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
uint64_t BSPathingSolution_IsValid(uint64_t);
typedef uint64_t (*MemberCallback_5e)(uint64_t);

uint64_t MovementAgentPathFollowerVirtual_LoadGame(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    reinterpret_cast<DispatchInterface_20*>(arg2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value351 = outputValue1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x40) = value351;
    reinterpret_cast<DispatchInterface_34*>(arg2)->Invoke(arg1 + 0x48);
    const uint64_t callResult651 = reinterpret_cast<DispatchInterface_41*>(arg2)->Invoke(arg1 + 0x50);
    const uint64_t value681 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    if (value681 == 0) {
        return callResult651;
    } else {
        const uint64_t callResult771 = BSPathingSolution_IsValid(value681);
        if (static_cast<uint8_t>(callResult771) != 0) {
            return callResult771;
        } else {
            const uint64_t value861 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
            const uint64_t callResult941 = (*reinterpret_cast<const MemberCallback_5e*>(value861 + 0x30))(arg1 + 0x20);
            return callResult941;
        }
    }
}
}   // namespace ns_MovementAgentPathFollowerVirtual_LoadGame

// @f4 0x142543760
namespace ns_BSPathingStreamRead_ReadEnum_MovementAgentPathFollowerVirtual_PATH_FOLLOWER_STATE {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum_MovementAgentPathFollowerVirtual_PATH_FOLLOWER_STATE(Source* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace ns_BSPathingStreamRead_ReadEnum_MovementAgentPathFollowerVirtual_PATH_FOLLOWER_STATE

// @f4 0x142543790
namespace ns_AutoRegisterCreator_ctor_MovementAgentPathFollowerVirtual {
extern const unsigned char AutoRegisterFactory_vftable_585[];
extern const unsigned char AutoRegisterCreator_vftable_257[];

extern "C" void* BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven();
extern "C" void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(void* table, const void* key, void** value);

// src: PDB 1.10.155
struct AutoRegisterCreator {
    const void* vftable;
};

// src: PDB 1.10.155
struct FactoryManager {
    char reserved[8];
    void* factories;
};

// AutoRegisterCreator<MovementAgentPathFollowerVirtual,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> > constructor // src: PDB 1.10.155
AutoRegisterCreator* AutoRegisterCreator_ctor_MovementAgentPathFollowerVirtual(AutoRegisterCreator* thisPtr, const void* arIdentifier)
{
    thisPtr->vftable = AutoRegisterFactory_vftable_585;
    AutoRegisterCreator* thisa = thisPtr;
    FactoryManager* manager = (FactoryManager*)BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven();
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(&manager->factories, arIdentifier, (void**)&thisa);
    thisPtr->vftable = AutoRegisterCreator_vftable_257;
    return thisPtr;
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementAgentPathFollowerVirtual

// @f4 0x1425437e0
namespace ns_AutoRegisterFactory_ctor_MovementAgentPathFollowerVirtual {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementAgentPathFollowerVirtual;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerVirtual, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven()->creators.BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementAgentPathFollowerVirtual

// @f4 0x142543830
namespace ns_AutoRegisterMovementAgentCreator_MovementAgentPathFollowerVirtual_ctor {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_585;
extern void* AutoRegisterMovementAgentCreator_vftable_18;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_MovementAgentPathFollowerVirtual_ctor(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &AutoRegisterFactory_vftable_585;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(&base->field_08, manager, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_vftable_18;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_MovementAgentPathFollowerVirtual_ctor

// @f4 0x142543920
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementAgentPathFollowerVirtual {
class MovementAgent;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<MovementAgentPathFollowerVirtual, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementAgentPathFollowerVirtual_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
{
    object->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementAgentPathFollowerVirtual

// @f4 0x142543970
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementAgentPathFollowerVirtual {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementAgentPathFollowerVirtual(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_dtor_MovementAgentPathFollowerVirtual(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementAgentPathFollowerVirtual

// @f4 0x1425439c0
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementAgentPathFollowerVirtual {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementAgentPathFollowerVirtual(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementAgentPathFollowerVirtual(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementAgentPathFollowerVirtual

// @f4 0x142543a10
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementAgentPathFollowerVirtual {
class MovementAgent;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementAgentPathFollowerVirtual, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementAgentPathFollowerVirtual_MovementAgent_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
{
    object->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementAgentPathFollowerVirtual

// @f4 0x142543a60
namespace ns_MovementAgentPathFollowerVirtual_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementAgentPathFollowerVirtual_dtor(void*, int);

void* MovementAgentPathFollowerVirtual_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementAgentPathFollowerVirtual_dtor(apArg1, apArg2);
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
}   // namespace ns_MovementAgentPathFollowerVirtual_scalar_deleting_dtor

// @f4 0x142543ac0
namespace ns_BSTDerivedCreator_MovementAgentPathFollowerVirtual_MovementAgent_Create {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementAgent;

class MovementAgentPathFollowerVirtual;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* MovementAgentPathFollowerVirtual_ctor(void* memory);  // MovementAgentPathFollowerVirtual's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementAgentPathFollowerVirtual, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementAgentPathFollowerVirtual on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementAgentPathFollowerVirtual, MovementAgent>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x60, 0, false);
    if (memory) {
        return MovementAgentPathFollowerVirtual_ctor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_MovementAgentPathFollowerVirtual_MovementAgent_Create

// @f4 0x142543b10
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_MovementAgentPathFollowerVirtual_MovementAgent_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void BSTDerivedCreator_MovementAgentPathFollowerVirtual_MovementAgent_Destroy(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_MovementAgentPathFollowerVirtual_MovementAgent_Destroy
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142543b30
namespace ns_BSPathingRequest_GetWaitIfPlayerWaits {
struct Obj {
    char m_pad_0x0[0xd8];
    unsigned m_value;
};

unsigned BSPathingRequest_GetWaitIfPlayerWaits(Obj* self) { return (self->m_value >> 7) & 1; }
}   // namespace ns_BSPathingRequest_GetWaitIfPlayerWaits

// @f4 0x142543b40
namespace ns_BSPathingActorAttributes_QFlag {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
};
bool BSPathingActorAttributes_QFlag(const Record* record, unsigned int mask)
{
    return (record->unk18 & mask) != 0;
}
}   // namespace ns_BSPathingActorAttributes_QFlag

// @f4 0x142b3d640
namespace ns_init_DEG_15_MovementAgentPathFollowerVirtual {
extern float DEG_1_MovementAgentPathFollowerVirtual;
extern float real_41700000;
extern float DEG_15_MovementAgentPathFollowerVirtual;

void init_DEG_15_MovementAgentPathFollowerVirtual()
{
	DEG_15_MovementAgentPathFollowerVirtual = real_41700000 * DEG_1_MovementAgentPathFollowerVirtual;
}
}   // namespace ns_init_DEG_15_MovementAgentPathFollowerVirtual

// @f4 0x142b3d660
namespace ns_init_DEG_1_MovementAgentPathFollowerVirtual {
extern float DEG_TO_RAD_MovementAgentPathFollowerVirtual;
extern float DEG_1_MovementAgentPathFollowerVirtual;

void init_DEG_1_MovementAgentPathFollowerVirtual()
{
    DEG_1_MovementAgentPathFollowerVirtual = DEG_TO_RAD_MovementAgentPathFollowerVirtual;
}
}   // namespace ns_init_DEG_1_MovementAgentPathFollowerVirtual

// @f4 0x142b3d7a0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementAgentPathFollowerVirtual {
extern float DEG_15_MovementAgentPathFollowerVirtual;
extern float fMaxAngleToConsiderForwardC_MovementAgentPathFollowerVirtual;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementAgentPathFollowerVirtual()
{
    fMaxAngleToConsiderForwardC_MovementAgentPathFollowerVirtual = DEG_15_MovementAgentPathFollowerVirtual;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementAgentPathFollowerVirtual

// @f4 0x142b3d7c0
namespace ns_init_Movement_Constants_fSmallAngleS_MovementAgentPathFollowerVirtual {
extern float DEG_1_MovementAgentPathFollowerVirtual;
extern float fSmallAngleS_MovementAgentPathFollowerVirtual;

void init_Movement_Constants_fSmallAngleS_MovementAgentPathFollowerVirtual()
{
    fSmallAngleS_MovementAgentPathFollowerVirtual = DEG_1_MovementAgentPathFollowerVirtual;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementAgentPathFollowerVirtual

// @f4 0x142b3d7e0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementAgentPathFollowerVirtual {
extern float DEG_1_MovementAgentPathFollowerVirtual;
extern float fSmallAngleSpeedS_MovementAgentPathFollowerVirtual;

void init_Movement_Constants_fSmallAngleSpeedS_MovementAgentPathFollowerVirtual()
{
    fSmallAngleSpeedS_MovementAgentPathFollowerVirtual = DEG_1_MovementAgentPathFollowerVirtual;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementAgentPathFollowerVirtual

// @f4 0x142c03630
namespace ns_atexit_autoRegisterMovementAgentPathFollowerVirtual {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementAgentPathFollowerVirtual;

void atexit_autoRegisterMovementAgentPathFollowerVirtual()
{
    autoRegisterMovementAgentPathFollowerVirtual = &IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementAgentPathFollowerVirtual

// @f4 0x142c03640
namespace ns_atexit_MovementAgentPathFollowerVirtual_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementAgentPathFollowerVirtual;
void BSFixedString_dtor(void *object);

void atexit_MovementAgentPathFollowerVirtual_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementAgentPathFollowerVirtual); }
}   // namespace ns_atexit_MovementAgentPathFollowerVirtual_QClassAgentType_typeString
