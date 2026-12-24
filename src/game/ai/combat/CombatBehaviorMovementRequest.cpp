// Functions of game/ai/combat/CombatBehaviorMovementRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <new>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x140882380
namespace ns_lambda_3763db3e_ctor_CombatBehaviorMovementRequest {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor_CombatBehaviorMovementRequest(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_lambda_3763db3e_ctor_CombatBehaviorMovementRequest

// @f4 0x1408823a0
namespace ns_lambda_3763db3e_operator_call_CombatBehaviorMovementRequest {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_operator_call_CombatBehaviorMovementRequest(void **item);
};

bool HolderStub::lambda_3763db3e_operator_call_CombatBehaviorMovementRequest(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_lambda_3763db3e_operator_call_CombatBehaviorMovementRequest

// @f4 0x1408823e0
namespace ns_lambda_3917b636_ctor_CombatBehaviorMovementRequest {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& lambda_3917b636_ctor_CombatBehaviorMovementRequest(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::lambda_3917b636_ctor_CombatBehaviorMovementRequest(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace ns_lambda_3917b636_ctor_CombatBehaviorMovementRequest

// @f4 0x1408823f0
namespace ns_lambda_3917b636_operator_call_CombatBehaviorMovementRequest {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_4;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_operator_call_CombatBehaviorMovementRequest(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_CombatBehaviorMovementRequest

// @f4 0x140882440
namespace ns_lambda_4b841932_operator_call_CombatBehaviorMovementRequest {
// A reference-counted engine object: the heap block, the count and the state
// bits packed above them.  src: reasoned name
struct RefObject {
    void* data;               // 0x00
    int32_t count;            // 0x08
    volatile uint32_t flags;  // 0x0c
};

extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
extern "C" void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* manager, RefObject* object);

// Returns the object to the manager when its state is ready.
// src: reasoned name (state transition and manager hand-off)
bool CombatObject_ReturnToManager(void* unused, RefObject** objectPtr)
{
    RefObject* object = *objectPtr;
    unsigned char* manager = BSTSingletonSDMBase_pinstanceS_4;
    uint32_t state = object->flags & 0x70000000;
    if ((state + 0xf0000000) & 0xefffffff)
        return true;
    BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, object);
    (void)object->flags;
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_CombatBehaviorMovementRequest

// @f4 0x1408824a0
namespace ns_CombatBehaviorContextMovementRequest_SetRequest {
// CombatBehaviorContextMovementRequest::SetRequest: a new request of no higher priority than an active one is
// marked as superseded; otherwise the current request is finished and replaced.
// src: symbol map (?SetRequest@CombatBehaviorContextMovementRequest@@QEAAXPEAVCombatMovementRequest@@@Z)

class CombatMovementRequest
{
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void Finish();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    // The state lives in the top three bits of the flags, the priority in the two below.
    int32_t GetState() const { return (flags >> 29) & 7; }
    void SetState(int32_t state)
    {
        flags &= 0x1fffffff;
        flags |= state << 29;
    }
    int32_t GetPriority() const { return flags & 0x18000000; }
    bool IsDone() const { return GetState() == 2 || GetState() == 3; }

    long refCount;
    uint32_t unk0c;
    int32_t flags;
};

class CombatBehaviorContextMovementRequest
{
public:
    void SetRequest(CombatMovementRequest* apRequest);

    CombatMovementRequest* spRequest;
};

void CombatBehaviorContextMovementRequest::SetRequest(CombatMovementRequest* apRequest)
{
    if (apRequest && spRequest && spRequest->GetState() == 1 && spRequest->GetPriority() >= apRequest->GetPriority())
    {
        apRequest->SetState(3);
        return;
    }
    if (spRequest)
    {
        spRequest->SetState(spRequest->IsDone() ? spRequest->GetState() : 3);
        spRequest->Finish();
    }
    CombatMovementRequest* old = spRequest;
    if (old != apRequest)
    {
        if (apRequest)
            apRequest->IncRefCount();
        spRequest = apRequest;
        if (old)
            old->DecRefCount();
    }
}
}   // namespace ns_CombatBehaviorContextMovementRequest_SetRequest

// @f4 0x140882570
namespace ns_CombatBehaviorContextMovementRequest_SaveGame {
struct Actor;
struct SaveBuffer;
struct CombatState
{
    Actor* owner;

    void CombatBehaviorContextMovementRequest_SaveGame(SaveBuffer* buffer);
};

void CombatStaticBlackboard_SaveGame_CombatBehaviorMovementRequest(CombatState* state, SaveBuffer* buffer);
void CombatObjectT_Save_BGSSaveGameBuffer_CombatSharedObject(SaveBuffer* buffer, Actor* actor);

void CombatState::CombatBehaviorContextMovementRequest_SaveGame(SaveBuffer* buffer)
{
    CombatStaticBlackboard_SaveGame_CombatBehaviorMovementRequest(this, buffer);
    return CombatObjectT_Save_BGSSaveGameBuffer_CombatSharedObject(buffer, owner);
}
}   // namespace ns_CombatBehaviorContextMovementRequest_SaveGame

// @f4 0x1408825a0
namespace ns_CombatBehaviorContextMovementRequest_LoadGame {
// A reference-counted object whose second virtual slot releases it.  src: reasoned name
struct RefCounted {
    virtual void slot0();
    virtual void Release();   // +0x08
    int32_t refCount;         // +0x08
};

// The owner holding one reference-counted slot.  src: reasoned name
struct Owner {
    RefCounted* object;       // +0x00
};

extern "C" void CombatStaticBlackboard_LoadGame_CombatBehaviorMovementRequest(Owner* self);
extern "C" void* CombatObjectT_Load_CombatObject_2(void* arg);

// Rebinds the owner's reference-counted object.  src: reasoned name
void CombatBehaviorContextMovementRequest_LoadGame(Owner* self, void* arg)
{
    CombatStaticBlackboard_LoadGame_CombatBehaviorMovementRequest(self);

    RefCounted* object = (RefCounted*)CombatObjectT_Load_CombatObject_2(arg);
    RefCounted* previous = self->object;
    if (previous != object) {
        if (object != NULL)
            _InterlockedIncrement((long*)&object->refCount);

        self->object = object;

        if (previous != NULL) {
            long count = _InterlockedDecrement((long*)&previous->refCount);
            if (count == 0)
                previous->Release();
        }
    }
}
}   // namespace ns_CombatBehaviorContextMovementRequest_LoadGame

// @f4 0x140882600
namespace ns_CombatBehaviorWaitForMovementRequest_ProcessEvent {
// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// The stack of behavior objects of one behavior thread.  src: PC_PDB_2019 CombatBehaviorStack
class CombatBehaviorStack {
public:
    unsigned char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

class CombatBehaviorTreeNode;

// A BSTTuple<const CombatBehaviorTreeNode*, unsigned int>: a node and the stack position of its object.
// src: PC_PDB_2019 BSTTuple
struct Unknown_FrameTuple {
    const CombatBehaviorTreeNode* first;
    uint32_t second;
};

// A BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>.  src: PC_PDB_2019 BSTSmallArray
class Unknown_FrameArray {
public:
    Unknown_FrameTuple* Data() { return (allocator.capacityAndFlag & 0x80000000) ? local : heap; }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        Unknown_FrameTuple* heap;
        Unknown_FrameTuple local[16];
    };
    BSTArrayBase base;
};

// A thread running a combat behavior tree.  src: PC_PDB_2019 CombatBehaviorThread
class CombatBehaviorThread {
public:
    // The thread and stack frame of a behavior object.  src: PC_PDB_2019 CombatBehaviorThread::ObjectPtr
    class ObjectPtr {
    public:
        template <class T>
        T* Get() const
        {
            return reinterpret_cast<T*>(pThread->Stack.pBuffer + pThread->StackFrameArray.Data()[uiStackIndex].second);
        }

        CombatBehaviorThread* pThread;
        uint32_t uiStackIndex;
    };

    void Resume();  // src: PC_PDB_2019 0x1410c7de0

    ObjectPtr GetContextPtr() const { return ContextPtr; }

    CombatBehaviorStack Stack;
    Unknown_FrameArray StackFrameArray;
    uint32_t uiStackPosition;
    ObjectPtr ContextPtr;
};

// The behavior thread of the current OS thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// Combat behavior flags.  src: PC_PDB_2019 (CombatFlagsT<int>)
struct Unknown_Flags {
    bool IsSet(int flag) const { return ((static_cast<uint32_t>(value) >> flag) & 1) != 0; }
    void Clear(int flag) { value &= ~(1 << flag); }

    int value;
};

class CombatMovementRequest;

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// Sent when a movement request is made.  src: PC_PDB_2019 (CombatMovementRequestEvent)
class CombatMovementRequestEvent {
public:
    NiPointer<CombatMovementRequest> spRequest;
};

// The behavior context that keeps the current movement request.  src: PC_PDB_2019 (CombatBehaviorContextMovementRequest)
class CombatBehaviorContextMovementRequest {
public:
    void SetRequest(CombatMovementRequest* apRequest);
};

// Waits for a movement request and hands it to the movement request context.
// src: PC_PDB_2019 (CombatBehaviorWaitForMovementRequest)
class CombatBehaviorWaitForMovementRequest {
public:
    void ProcessEvent(const CombatMovementRequestEvent& arEvent);

    uint32_t unk00;
    Unknown_Flags Flags;
};

// If the behavior is waiting, stops waiting and resumes the behavior thread; then hands the request to the context.
// src: PC_PDB_2019 0x140882600
void CombatBehaviorWaitForMovementRequest::ProcessEvent(const CombatMovementRequestEvent& arEvent)
{
    if (Flags.IsSet(2)) {
        Flags.Clear(2);
        CombatBehaviorController_pCurrentThread->Resume();
    }
    CombatBehaviorController_pCurrentThread->GetContextPtr().Get<CombatBehaviorContextMovementRequest>()->SetRequest(arEvent.spRequest);
}
}   // namespace ns_CombatBehaviorWaitForMovementRequest_ProcessEvent

// @f4 0x1408826a0
namespace ns_CombatBehaviorMovementRequest_Enter {
// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    // Takes a reference on the new object before the old one is let go.
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arPointer)
    {
        if (m_pObject != arPointer.m_pObject) {
            T* pOld = m_pObject;
            T* pNew = arPointer.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatMovementRequest: a counted object; its status in the top three bits of the flags at 10)
class CombatMovementRequest : public NiRefObject
{
public:
    // src: reasoned names (the request's state)
    enum STATUS
    {
        STATUS_COMPLETE = 2,
        STATUS_FAILED = 3,
        STATUS_STARTED = 4
    };

    virtual void Unk02() = 0;
    virtual void Unk03();
    virtual void Unk04();
    virtual void Start();   // 28  src: reasoned name (starts the request)

    // src: reasoned name (the status bits)
    STATUS GetStatus() const { return static_cast<STATUS>((iFlags >> 29) & 7); }
    // src: reasoned name (the request has finished, either way)
    bool IsFinished() const { return GetStatus() == STATUS_COMPLETE || GetStatus() == STATUS_FAILED; }

    int iFlags;   // 10
};

// One context on the behavior thread's stack: its offset in the stack's buffer at 0x8 (16 bytes).
struct CombatBehaviorStackEntry
{
    void* pBehavior;
    unsigned int uiOffset;
    unsigned int uiPad0C;
};

// The behavior thread's context stack: a buffer, and a small array of entries (local while bit 31 of the size is set).
struct CombatBehaviorStack
{
    char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiPad0C;
    unsigned int uiEntryAllocSize;
    unsigned int uiPad14;
    union
    {
        CombatBehaviorStackEntry* pEntries;
        CombatBehaviorStackEntry kLocalEntries[1];
    };

    template <class T>
    T* GetContext(unsigned int auiIndex) const
    {
        const CombatBehaviorStackEntry* pArray = (uiEntryAllocSize & 0x80000000) ? kLocalEntries : pEntries;
        return reinterpret_cast<T*>(pBuffer + pArray[auiIndex].uiOffset);
    }
};

// src: PC_PDB_2019 (CombatBehaviorThread: the context stack at 0x128, the current index at 0x130)
class CombatBehaviorThread
{
public:
    template <class T>
    T* GetCurrentContext() const { return pStack->GetContext<T>(uiStackIndex); }
    void SetFailed(bool abFailed);
    void Ascend();

    char cThreadData[0x128];
    CombatBehaviorStack* pStack;            // 0x128
    unsigned int uiStackIndex;              // 0x130
};

// src: reasoned name (the combat behavior thread running on this thread)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 (CombatBehaviorMovementRequest)
class CombatBehaviorMovementRequest
{
public:
    void Enter();

    NiPointer<CombatMovementRequest> spRequest;   // 00
};

// src: PC_PDB_2019 0x1408826a0
void CombatBehaviorMovementRequest::Enter()
{
    spRequest = *CombatBehaviorController_pCurrentThread->GetCurrentContext<NiPointer<CombatMovementRequest> >();
    if (spRequest && !spRequest->IsFinished()) {
        if (spRequest->GetStatus() != CombatMovementRequest::STATUS_STARTED)
            spRequest->Start();
    } else {
        const bool bFailed = spRequest && spRequest->GetStatus() == CombatMovementRequest::STATUS_FAILED;
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        pThread->SetFailed(bFailed);
        pThread->Ascend();
    }
}
}   // namespace ns_CombatBehaviorMovementRequest_Enter

// @f4 0x140882790
namespace ns_CombatBehaviorMovementRequest_Update {
// src: PC_PDB_2019 0x140882790

class CombatBehaviorThread;
class CombatMovementRequest;

class CombatMovementRequest : public NiRefObject
{
public:
    enum STATE
    {
        STATE_NONE = 0,
        STATE_RUNNING = 1,
        STATE_SUCCEEDED = 2,
        STATE_FAILED = 3,
        STATE_ABORTED = 4
    };

    virtual void GetObjectType() = 0;   // slot 2 (+0x10)
    virtual void SaveGame();            // slot 3 (+0x18)
    virtual void LoadGame();            // slot 4 (+0x20)
    virtual void Start();               // slot 5 (+0x28)
    virtual void Update();              // slot 6 (+0x30)
    virtual void Stop();                // slot 7 (+0x38)

    int32_t iFlags;                     // +0x10: priority in bits 27..28, state in bits 29..31

    int32_t GetState() const { return (iFlags >> 29) & 7; }
    bool IsFinished() const { return static_cast<uint32_t>(GetState() - STATE_SUCCEEDED) <= 1; }
};

struct CombatBehaviorStackEntry882790
{
    void* pNode;                        // +0x00
    uint32_t uiContextOffset;           // +0x08
    uint32_t unk0C;                     // +0x0C
};

struct CombatBehaviorNodeAlloc882790
{
    uint32_t uiCapacity : 31;           // +0x00
    uint32_t bLocal : 1;                // +0x00 (bit 31)
    uint32_t unk04;                     // +0x04
    union                               // +0x08
    {
        CombatBehaviorStackEntry882790 aLocal[16];
        CombatBehaviorStackEntry882790* pHeap;
    };

    CombatBehaviorStackEntry882790* QBuffer()
    {
        if (bLocal)
            return aLocal;
        return pHeap;
    }
};

struct CombatBehaviorContextRef882790
{
    CombatBehaviorThread* pThread;      // +0x00
    uint32_t uiIndex;                   // +0x08
};

class CombatBehaviorThread
{
public:
    void* pBuffer;                          // +0x00
    uint32_t uiCapacity;                    // +0x08
    uint32_t uiTop;                         // +0x0C
    CombatBehaviorNodeAlloc882790 nodes;    // +0x10
    uint32_t uiDepth;                       // +0x118
    uint32_t unk11C;                        // +0x11C
    uint32_t uiSavedIndex;                  // +0x120
    uint32_t unk124;                        // +0x124
    CombatBehaviorContextRef882790 context; // +0x128

    void Ascend();
    void Restart();
    void SetFailed(bool bFailed);
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorContextMovementRequest
{
public:
    CombatMovementRequest* spRequest;   // +0x00
};

template <class T>
class CombatBehaviorContextAction
{
public:
    T* GetContext() const
    {
        CombatBehaviorContextRef882790 ref = CombatBehaviorController_pCurrentThread->context;
        uint32_t uiOffset = ref.pThread->nodes.QBuffer()[ref.uiIndex].uiContextOffset;
        return reinterpret_cast<T*>(static_cast<char*>(ref.pThread->pBuffer) + uiOffset);
    }
};

class CombatBehaviorMovementRequest : public CombatBehaviorContextAction<CombatBehaviorContextMovementRequest>
{
public:
    CombatMovementRequest* spRequest;   // +0x00
    void Update();
};

// src: PC_PDB_2019 0x140882790
void CombatBehaviorMovementRequest::Update()
{
    if (!spRequest->IsFinished())
        spRequest->Update();

    CombatMovementRequest* pRequest = spRequest;
    if (!pRequest->IsFinished())
        return;

    if (GetContext()->spRequest && GetContext()->spRequest != pRequest)
    {
        CombatBehaviorController_pCurrentThread->Restart();
    }
    else
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        // Q14: reading via spRequest keeps the state reload after the context check
        pThread->SetFailed(spRequest->GetState() == CombatMovementRequest::STATE_FAILED);
        pThread->Ascend();
    }
}
}   // namespace ns_CombatBehaviorMovementRequest_Update

// @f4 0x140882880
namespace ns_CombatBehaviorMovementRequest_Exit {
// addr: 0x140882880
// src: reasoned from PC_PDB_2019 0x140882880 (CombatBehaviorMovementRequest::Exit)

class CombatMovementRequest {
public:
    void* pad00[2];
    int iFlags;
};

class CombatBehaviorContextMovementRequest140882880;
class CombatBehaviorMovementRequest140882880;

// CombatBehaviorContextChild<CombatBehaviorContextMovementRequest, CombatBehaviorAction>::GetContext
CombatBehaviorContextMovementRequest140882880* CombatBehaviorContextChild_GetContext_CombatBehaviorMovementRequest(const CombatBehaviorMovementRequest140882880* apThis);
// CombatBehaviorContextMovementRequest::ClearRequest
bool CombatBehaviorContextMovementRequest_ClearRequest(CombatBehaviorContextMovementRequest140882880* apThis);

struct CombatBehaviorStackEntry {
    void* pData;
    unsigned int uiOffset;
};

struct CombatBehaviorStack {
    char* pBase;
    void* pad08;
    unsigned int uiFlags;
    unsigned int pad14;
    union {
        CombatBehaviorStackEntry* pEntries;
        CombatBehaviorStackEntry kEntries[1];
    };
    CombatBehaviorStackEntry* GetEntries() { return (uiFlags & 0x80000000) ? kEntries : pEntries; }
};

struct CombatBehaviorStackRef {
    CombatBehaviorStack* pStack;
    unsigned int uiIndex;
};

struct CombatBehaviorThread {
    char pad000[0x128];
    CombatBehaviorStackRef kCurrent;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorMovementRequest140882880 {
public:
    CombatMovementRequest* spRequest;
    void CombatBehaviorMovementRequest_Exit();
};

void CombatBehaviorMovementRequest140882880::CombatBehaviorMovementRequest_Exit()
{
    CombatMovementRequest* pRequest = spRequest;
    if (pRequest && ((pRequest->iFlags >> 29) & 7) != 1) {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorStackRef kRef = pThread->kCurrent;
        if (*(CombatMovementRequest**)(kRef.pStack->pBase + kRef.pStack->GetEntries()[kRef.uiIndex].uiOffset) == pRequest) {
            CombatBehaviorContextMovementRequest_ClearRequest(CombatBehaviorContextChild_GetContext_CombatBehaviorMovementRequest(this));
        }
    }
}
}   // namespace ns_CombatBehaviorMovementRequest_Exit

// @f4 0x140882930
namespace ns_CombatBehaviorMovementRequest_LoadGame {
// The combat behavior thread that runs the current actor's behavior tree.  src: PC_PDB_2019 (CombatBehaviorThread)
class CombatBehaviorThread {
public:
    void Abort();
};

// The behavior thread of the current OS thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatSharedObject)
class CombatSharedObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatMovementRequest)
class CombatMovementRequest : public CombatSharedObject {
};

// src: PC_PDB_2019 (CombatObjectSharedSaveLoadManager)
class CombatObjectSharedSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// The behavior context action base of a movement request.  src: PC_PDB_2019 (CombatBehaviorContextAction<CombatBehaviorContextMovementRequest>)
class Unknown_ContextAction {
};

// A behavior that keeps a combat movement request.  src: PC_PDB_2019 CombatBehaviorMovementRequest
class CombatBehaviorMovementRequest : public Unknown_ContextAction {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatMovementRequest> spRequest;
};

// Reads the movement request from a save game; without one the behavior thread stops.  src: PC_PDB_2019 0x140882930
void CombatBehaviorMovementRequest::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    spRequest = static_cast<CombatMovementRequest*>(CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    if (!spRequest) {
        CombatBehaviorController_pCurrentThread->Abort();
    }
}
}   // namespace ns_CombatBehaviorMovementRequest_LoadGame

// @f4 0x1408829a0
namespace ns_CombatMovementRequest_SaveGame {
class SharedArgument;
class InnerPart;

// src: reasoned name. An object whose base part and inner part at +0x10 both receive the same argument.
class TwoPartObject {
public:
    void CombatObjectT_SaveGame_CombatObject_2(SharedArgument* argument);  // hands the argument to the base part
    void CombatMovementRequest_SaveGame(SharedArgument* argument);

    char unk00[0x10];
    char inner[1];  // 10
};

void CombatFlagsT_int_SaveGame(void* inner, SharedArgument* argument);  // hands the argument to the inner part

// Gives the argument to the base part, then to the inner part at +0x10.
void TwoPartObject::CombatMovementRequest_SaveGame(SharedArgument* argument)
{
    CombatObjectT_SaveGame_CombatObject_2(argument);
    CombatFlagsT_int_SaveGame(inner, argument);
}
}   // namespace ns_CombatMovementRequest_SaveGame

// @f4 0x1408829e0
namespace ns_CombatMovementRequest_LoadGame {
// CombatMovementRequest_LoadGame: hands the argument to the object itself, then to its member at +0x10.
// src: reasoned (name unknown)

struct Arg;

struct Member {
    uint64_t unk00;  // 00

    void CombatFlagsT_int_LoadGame(Arg* a_arg);
};

struct Object {
    uint64_t         unk00;   // 00
    uint64_t         unk08;   // 08
    Member member;  // 10

    void CombatObjectT_LoadGame_CombatObject_2(Arg* a_arg);
    void CombatMovementRequest_LoadGame(Arg* a_arg);
};

void Object::CombatMovementRequest_LoadGame(Arg* a_arg)
{
    CombatObjectT_LoadGame_CombatObject_2(a_arg);
    member.CombatFlagsT_int_LoadGame(a_arg);
}
}   // namespace ns_CombatMovementRequest_LoadGame

// @f4 0x140882a60
namespace ns_CombatMovementRequestFollowActor_ctor_CombatBehaviorMovementRequest {
extern uint8_t NiRefObject_vftable[];
extern uint8_t CombatMovementRequestFollowActor_vftable[];
extern uint32_t NiRefObject_ms_uiObjects;

uint64_t *
CombatMovementRequestFollowActor_ctor_CombatBehaviorMovementRequest(uint64_t *argument1,uint32_t *argument2,uint32_t *argument3,float argument4,
             int argument5)

{
  *argument1 = (uint64_t)NiRefObject_vftable;
  *(uint32_t *)(argument1 + 1) = 0;
  _InterlockedIncrement((long *)(&NiRefObject_ms_uiObjects));
  *(int *)(argument1 + 2) = argument5 << 0x1b;
  *argument1 = (uint64_t)CombatMovementRequestFollowActor_vftable;
  argument1[3] = 0;
  *(uint32_t *)(argument1 + 4) = *argument2;
  *(uint32_t *)((int64_t)argument1 + 0x24) = *argument3;
  *(float *)(argument1 + 5) = argument4;
  return argument1;
}
}   // namespace ns_CombatMovementRequestFollowActor_ctor_CombatBehaviorMovementRequest

// @f4 0x140882ab0
namespace ns_CombatMovementRequestFollowActor_ctor_CombatBehaviorMovementRequest_2 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern unsigned char NiRefObject_vftable[];
extern volatile long NiRefObject_ms_uiObjects;
extern unsigned char CombatMovementRequestFollowActor_vftable[];

uint64_t CombatMovementRequestFollowActor_ctor_CombatBehaviorMovementRequest_2(uint64_t arg1, uint64_t arg2, uint64_t arg3, float arg4, uint64_t arg5, uint64_t arg6)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(NiRefObject_vftable);
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (static_cast<uint32_t>(arg6) << 0x1b);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(CombatMovementRequestFollowActor_vftable);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg5;
    if (arg5 == 0) {
        const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2);
        *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value7;
        const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg3);
        *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value9;
        *reinterpret_cast<float*>(arg1 + 0x28) = arg4;
        return arg1;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg5)->value);
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value8;
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(arg3);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value10;
    *reinterpret_cast<float*>(arg1 + 0x28) = arg4;
    return arg1;
}
}   // namespace ns_CombatMovementRequestFollowActor_ctor_CombatBehaviorMovementRequest_2

// @f4 0x140882d70
namespace ns_CombatMovementRequestFollowActor_Clear {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class CountedObject {
public:
    virtual ~CountedObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. An object holding a counted reference at +0x18.
struct HolderAt18 {
    char unk00[0x18];
    CountedObject* object;  // 18
};

// src: reasoned name (a reset, written out). Forgets the reference at +0x18 and releases it.
void CombatMovementRequestFollowActor_Clear(HolderAt18* holder)
{
    CountedObject* held = holder->object;
    if (held) {
        holder->object = 0;
        if (_InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }
}
}   // namespace ns_CombatMovementRequestFollowActor_Clear

// @f4 0x140882da0
namespace ns_CombatMovementRequestFollowActor_SaveGame {
class BGSSaveGameBuffer;
class Actor;
class CombatPath;

struct BSPointerHandleBits {
    uint32_t bits;
};

struct NiPointerActor {
    Actor* ptr;
};

struct NiPointerActorWide {
    Actor* ptr;
    uint8_t padding[8];
};

struct NiRefObject {
    virtual void Destroy() = 0;     // vtable slot 0
    virtual void DeleteThis() = 0;  // vtable slot 1
    uint32_t refCount;              // 0x08
};

class BGSSaveGameBuffer {
public:
    void* vftable;             // 0x00
    void* Buffer;              // 0x08
    uint32_t iBufferSize;      // 0x10
    uint32_t iBufferPosition;  // 0x14
};

class CombatMovementRequestFollowActor {
public:
    void* vftable;       // 0x00
    uint8_t padding0[8]; // 0x08
    int Flags;           // 0x10
    uint8_t padding1[4]; // 0x14
    CombatPath* spPath;  // 0x18
    uint32_t hActor;     // 0x20
    uint32_t hTarget;    // 0x24
    float fDistance;     // 0x28

    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;  // src: PC_PDB_2019 0x140882da0
};

void CombatObjectT_SaveGame_CombatObject_2(void* self, BGSSaveGameBuffer* buffer);
void CombatFlagsT_int_SaveGame(const void* flags, BGSSaveGameBuffer* buffer);
void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(BGSSaveGameBuffer* buffer, void* object);
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const BSPointerHandleBits* handle, NiPointerActor* out);
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const BSPointerHandleBits* handle, NiPointerActorWide* out);
void BGSSaveGameBuffer_SaveFormID_TESForm_u_int(BGSSaveGameBuffer* buffer, const Actor* form, unsigned int flags);
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, unsigned int size);

void CombatMovementRequestFollowActor::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    union {
        Actor* actorPtr;
        uint32_t position;
    } scratch;

    CombatObjectT_SaveGame_CombatObject_2((void*)this, apSaveGameBuffer);
    CombatFlagsT_int_SaveGame(&Flags, apSaveGameBuffer);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(apSaveGameBuffer, spPath);

    BSPointerHandleBits handleActor;
    handleActor.bits = hActor;
    NiPointerActor actorOut;
    actorOut.ptr = nullptr;

    uint32_t reserved;
    if (&reserved == nullptr) {
        return;
    }

    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handleActor, &actorOut);
    scratch.actorPtr = actorOut.ptr;
    BGSSaveGameBuffer_SaveFormID_TESForm_u_int(apSaveGameBuffer, scratch.actorPtr, 0);
    if (scratch.actorPtr) {
        NiRefObject* refObject = (NiRefObject*)((char*)scratch.actorPtr + 0x20);
        if ((_InterlockedDecrement((long*)&refObject->refCount) & 0x3ff) == 0) {
            refObject->DeleteThis();
        }
    }

    BSPointerHandleBits handleTarget;
    handleTarget.bits = hTarget;
    NiPointerActorWide targetOut;
    targetOut.ptr = nullptr;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handleTarget, &targetOut);
    scratch.actorPtr = targetOut.ptr;
    BGSSaveGameBuffer_SaveFormID_TESForm_u_int(apSaveGameBuffer, scratch.actorPtr, 0);
    if (scratch.actorPtr) {
        NiRefObject* refObject = (NiRefObject*)((char*)scratch.actorPtr + 0x20);
        if ((_InterlockedDecrement((long*)&refObject->refCount) & 0x3ff) == 0) {
            refObject->DeleteThis();
        }
    }

    float distance = fDistance;
    scratch.position = apSaveGameBuffer->iBufferPosition + 4;
    if (scratch.position > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, scratch.position);
    }
    *(float*)((char*)apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = distance;
    apSaveGameBuffer->iBufferPosition = scratch.position;
}
}   // namespace ns_CombatMovementRequestFollowActor_SaveGame

// @f4 0x140882ec0
namespace ns_CombatMovementRequestFollowActor_LoadGame {
// An untyped handle to a reference.  src: PC_PDB_2019 BSUntypedPointerHandle
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

// A typed handle to a reference.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

class Actor;

// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);

    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public NiRefObject {
public:
    virtual void LoadGame(LoadBuffer* apLoadGameBuffer);

    static Object* Load(LoadBuffer* apLoadGameBuffer);

    // CombatObjectT::LoadGame, called directly.  src: PC_PDB_2019 0x14108b4d0
    void CombatObjectT_LoadGame_CombatObject_2(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// src: PC_PDB_2019 (CombatObjectSharedSaveLoadManager)
class CombatObjectSharedSaveLoadManager;

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatSharedObject)
class CombatSharedObject : public CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
};

// A set of combat flags.  src: PC_PDB_2019 CombatFlagsT
template <class T>
class CombatFlagsT {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    T Flags;
};

// A request to move in combat.  src: PC_PDB_2019 CombatMovementRequest
class CombatMovementRequest : public CombatSharedObject {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatObjectT_LoadGame_CombatObject_2(apLoadGameBuffer);
        Flags.LoadGame(apLoadGameBuffer);
    }

    CombatFlagsT<int> Flags;
};

// A request to follow an actor.  src: PC_PDB_2019 CombatMovementRequestFollowActor
class CombatMovementRequestFollowActor : public CombatMovementRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    float fDistance;
};

// Reads the request, its path, the two actors and the distance from a save game.  src: PC_PDB_2019 0x140882ec0
void CombatMovementRequestFollowActor::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatMovementRequest::LoadGame(apLoadGameBuffer);
    spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    apLoadGameBuffer->LoadFormID(hActor);
    apLoadGameBuffer->LoadFormID(hTarget);
    apLoadGameBuffer->LoadDataEndian(&fDistance, sizeof(fDistance), sizeof(fDistance));
}
}   // namespace ns_CombatMovementRequestFollowActor_LoadGame

// @f4 0x140882f50
namespace ns_CombatMovementRequestFollowActor_GetObjectType {
extern uint32_t CombatMovementRequestFollowActor_GetClassType_local_static_guard;
extern const char string_527[];
extern uint32_t CombatMovementRequestFollowActor_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatMovementRequestFollowActor_GetObjectType()
{
    if ((CombatMovementRequestFollowActor_GetClassType_local_static_guard & 1) == 0) {
        CombatMovementRequestFollowActor_GetClassType_local_static_guard |= 1;
        CombatMovementRequestFollowActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_527);
    }
    return CombatMovementRequestFollowActor_GetClassType_uiclassType;
}
}   // namespace ns_CombatMovementRequestFollowActor_GetObjectType

// @f4 0x140882fd0
namespace ns_lambda_86ccd29d_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t lambda_86ccd29d_operator_call(NodeRef* a_this, Node* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace ns_lambda_86ccd29d_operator_call

// @f4 0x140883040
namespace ns_lambda_e1edc553_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t lambda_e1edc553_operator_call(NodeRef* a_this, Node* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace ns_lambda_e1edc553_operator_call

// @f4 0x1408830b0
namespace ns_lambda_845e2f59_operator_call {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** CombatMathUtilities_pCheckIntersectionFunctionArray;  // a collision pair dispatch table, indexed by the two shape types

// src: reasoned name. The head of a collision shape: its type index at +2 and flags at +3.
struct CollisionShapeHeader {
    uint16_t unk00;  // 00
    uint8_t type;    // 02
    uint8_t flags;   // 03
};

// src: reasoned name. A query holding the shape tested against.
struct CollisionPairQuery {
    CollisionShapeHeader* other;  // 00
};

// Looks up the pair handler for the two shape types and asks it about the pair.
inline bool Handle(CollisionShapeHeader* shape, CollisionShapeHeader* other)
{
    return reinterpret_cast<bool (*)(CollisionShapeHeader*, CollisionShapeHeader*)>(
        CombatMathUtilities_pCheckIntersectionFunctionArray[shape->type][other->type])(shape, other);
}

// src: reasoned name (one instance of a collision filter template). 1 unless the shape takes part (flag 0x80) and the pair handler disagrees with its expected answer (flag bit 0).
uint32_t lambda_845e2f59_operator_call(CollisionPairQuery* query, CollisionShapeHeader* shape)
{
    if (shape->flags & 0x80) {
        if (Handle(shape, query->other) != (shape->flags & 1)) {
            return 0;
        }
    }
    return 1;
}
}   // namespace ns_lambda_845e2f59_operator_call

// @f4 0x140883110
namespace ns_CombatBehaviorTreeMovementRequest_Initialize {
struct BehaviorTree;
struct MemoryManager;
struct FixedString { const char* text; };
struct TreeNode {
    const void* dispatch;
    FixedString name;
    TreeNode* parent;
    TreeNode** children;
    uint32_t count, capacity;
};
struct TreeBranch : BSTArrayHeapAllocator, BSTArrayBase {
    void Release();
};
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
void BSTArrayBase_dtor(BSTArrayBase*);
inline void TreeBranch::Release() {
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);
void CombatBehaviorTreeNode_ctor(TreeNode*);
TreeBranch* CombatBehaviorTree_AddNode(TreeBranch*, const char*, TreeNode*);
TreeBranch* CombatBehaviorTree_TreeBuilder_operator_comma(TreeBranch*, TreeBranch*);
TreeBranch* CombatBehaviorTree_TreeBuilder_operator_index(TreeBranch*, TreeBranch*);
TreeNode* CombatBehaviorTree_TreeBuilder_GetNode(TreeBranch*);
void CombatBehaviorTreeNode_AddChild(TreeNode*, TreeNode*);
void CombatBehaviorTree_CreateTree(BehaviorTree*, TreeNode*);
FixedString* BSFixedString_ctor_char(FixedString*, const char*);
void BSFixedString_operator_assign_BSFixedString_2(FixedString*, const FixedString*);
void BSFixedString_dtor(FixedString*);
int FormatTextBuffer(char*, size_t, const char*, ...);

template<class T>
inline T* AllocateNode() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return static_cast<T*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(T), 0, false));
}


extern const char CombatBehaviorTreeNodeObject_CombatBehaviorMovementRequest_vftable;
extern const char CombatBehaviorTreeNodeObject2_vftable_3;
extern const char CombatBehaviorTreeNodeEvaluateFunction_vftable;
extern const char CombatBehaviorTreeConditionalNode_vftable_5;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorSequence_vftable;
extern const char CombatBehaviorTreeNodeObject_vftable_3;
extern const char CombatBehaviorTreeCreateContextNode_vftable_2;
struct MovementContext;
struct Blackboard;
struct Flag;
bool CombatBehaviorContextMovementRequest_ClearRequest(MovementContext*);
bool CombatBlackboard_CheckFlag(const Blackboard*, const Flag*);
extern Flag CombatBlackboardDisableMovementRequestFlag;
extern FixedString CombatMovementResource;
void BSFixedString_ctor_BSFixedString(FixedString*,const FixedString*);
struct ResourceNode : TreeNode { FixedString resource; unsigned priority; };
struct EvaluateNode : TreeNode { bool (*evaluate)(MovementContext*); };
struct Expression { bool (*test)(const Blackboard*,const Flag*); const Flag* flag; };
struct ConditionNode : TreeNode { Expression predicate; bool inverted; };

void CombatBehaviorTreeMovementRequest_Initialize(BehaviorTree* tree) {
    TreeNode* movement;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorMovementRequest_vftable;
        movement=storage;
    } else {
        movement=0;
    }
    ResourceNode* resource;
    if (ResourceNode* storage=AllocateNode<ResourceNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject2_vftable_3;
        BSFixedString_ctor_BSFixedString(&storage->resource,&CombatMovementResource);
        storage->priority=5;
        resource=storage;
    } else {
        resource=0;
    }
    EvaluateNode* evaluate;
    if (EvaluateNode* storage=AllocateNode<EvaluateNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeEvaluateFunction_vftable;
        storage->evaluate=CombatBehaviorContextMovementRequest_ClearRequest;
        evaluate=storage;
    } else {
        evaluate=0;
    }
    Expression predicate={CombatBlackboard_CheckFlag,&CombatBlackboardDisableMovementRequestFlag};
    ConditionNode* condition;
    if (ConditionNode* storage=AllocateNode<ConditionNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeConditionalNode_vftable_5;
        storage->predicate=predicate;
        storage->inverted=false;
        condition=storage;
    } else {
        condition=0;
    }

    char label[260];
    FormatTextBuffer(label,sizeof(label),"ConditionalNode - %s","Check Movement Request Disabled");
    FixedString text;
    BSFixedString_operator_assign_BSFixedString_2(&condition->name,BSFixedString_ctor_char(&text,label));
    BSFixedString_dtor(&text);
    CombatBehaviorTreeNode_AddChild(condition,evaluate);
    TreeBranch checked;
    CombatBehaviorTree_AddNode(&checked,"Check Movement Request Disabled",evaluate);
    TreeNode* sequence;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorSequence_vftable;
        sequence=storage;
    } else {
        sequence=0;
    }
    TreeNode* wait;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_vftable_3;
        wait=storage;
    } else {
        wait=0;
    }
    TreeNode* context;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeCreateContextNode_vftable_2;
        context=storage;
    } else {
        context=0;
    }

    TreeBranch movementBranch,resourceBranch,sequenceBranch,waitBranch,contextBranch;
    TreeBranch* children=CombatBehaviorTree_AddNode(&movementBranch,"Movement Request",movement);
    children=CombatBehaviorTree_TreeBuilder_operator_index(CombatBehaviorTree_AddNode(&resourceBranch,"Acquire Movement Resource",resource),children);
    children=CombatBehaviorTree_TreeBuilder_operator_comma(&checked,children);
    children=CombatBehaviorTree_TreeBuilder_operator_index(CombatBehaviorTree_AddNode(&sequenceBranch,"Acquire Movement Resource Sequence",sequence),children);
    children=CombatBehaviorTree_TreeBuilder_operator_index(CombatBehaviorTree_AddNode(&waitBranch,"Wait For Movement Request",wait),children);
    children=CombatBehaviorTree_TreeBuilder_operator_index(CombatBehaviorTree_AddNode(&contextBranch,"Movement Request Context",context),children);
    CombatBehaviorTree_CreateTree(tree,CombatBehaviorTree_TreeBuilder_GetNode(children));
    contextBranch.Release();
    waitBranch.Release();
    sequenceBranch.Release();
    checked.Release();
    resourceBranch.Release();
    movementBranch.Release();
}
}   // namespace ns_CombatBehaviorTreeMovementRequest_Initialize

// @f4 0x140883600
namespace ns_lambda_c8cafc33_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_2;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_c8cafc33_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_c8cafc33_operator_call

// @f4 0x140883680
namespace ns_lambda_b173648e_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_b173648e_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_b173648e_operator_call

// @f4 0x140883710
namespace ns_lambda_78739313_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_78739313_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_78739313_operator_call

// @f4 0x140883730
namespace ns_lambda_78739313_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_78739313_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_78739313_helper_func_cdecl

// @f4 0x140883780
namespace ns_lambda_435c43ed_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_435c43ed_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_435c43ed_operator_call

// @f4 0x1408837d0
namespace ns_lambda_435c43ed_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_435c43ed_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_435c43ed_helper_func_cdecl

// @f4 0x140883870
namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorMovementRequest {
struct CallbackContext;
struct Callback
{
    void (*invoke)(CallbackContext* context, void* payload);
    void* payload;
};

CallbackContext* CombatBehaviorController_GetCurrentCombatBlackboard();

void CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorMovementRequest(const Callback* callback)
{
    CallbackContext* context = CombatBehaviorController_GetCurrentCombatBlackboard();
    return callback->invoke(context, callback->payload);
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorMovementRequest

// @f4 0x1408838e0
namespace ns_CombatBehaviorMemberFunc1_operator_cast_bool_bool_CombatBehaviorMovementRequest {
struct Callback {
    void* (*fn)(void*, void*);
    void* arg;
    void* CombatBehaviorMemberFunc1_operator_cast_bool_bool_CombatBehaviorMovementRequest();
};

void* CombatBehaviorController_GetCurrentCombatBlackboard();

void* Callback::CombatBehaviorMemberFunc1_operator_cast_bool_bool_CombatBehaviorMovementRequest()
{
    void* r = CombatBehaviorController_GetCurrentCombatBlackboard();
    return fn(r, arg);
}
}   // namespace ns_CombatBehaviorMemberFunc1_operator_cast_bool_bool_CombatBehaviorMovementRequest

// @f4 0x140883a00
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAcquireResource {
// class key unknown (no RTTI)
class CombatBehaviorAcquireResource {
public:
    // CombatBehaviorAcquireResource::CombatBehaviorAcquireResource  // src: modding community (Buffout 4 PDB)
    CombatBehaviorAcquireResource* CombatBehaviorAcquireResource_ctor_void();

    uint8_t data[0x18];  // src: reasoned (the size the code reserves)
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object sits on the stack.  src: reasoned
    struct Handle {
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    template <class T>
    Handle Allocate();

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// Pushes a new T (its size rounded up to 4 bytes) and returns where it is.  src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::Handle CombatBehaviorStack::Allocate<CombatBehaviorAcquireResource>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorAcquireResource) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    Handle handle;
    handle.stack = this;
    handle.offset = size;
    size = newSize;
    CombatBehaviorAcquireResource* object = reinterpret_cast<CombatBehaviorAcquireResource*>(buffer + handle.offset);
    if (object) {
        object->CombatBehaviorAcquireResource_ctor_void();
    }
    return handle;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAcquireResource

// @f4 0x140883a50
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorMovementRequest_2 {
// Appends a 0x18-byte record to the byte buffer: makes room (CombatBehaviorStack_CheckBuffer), returns a reference (buffer, offset) to
// the new record and constructs it in place from `source` and `value` (CombatBehaviorAcquireResource_ctor_BSFixedString_u_int_CombatFlagsT_int with a trailing 0, skipped for
// a null address like a placement new). Real names unknown.

struct Source;

struct Record
{
    void CombatBehaviorAcquireResource_ctor_BSFixedString_u_int_CombatFlagsT_int(Source* source, uint32_t value, uint32_t flags);   // constructor

    char data[0x18];
};

struct ByteBuffer;

struct RecordRef
{
    ByteBuffer* buffer;   // 00
    uint32_t offset;               // 08
};

struct ByteBuffer
{
    RecordRef Append(Source* source, const uint32_t& value);
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // reserves `size` bytes

    char* data;         // 00
    uint32_t unk08;     // 08
    uint32_t size;      // 0c
};

RecordRef ByteBuffer::Append(Source* source, const uint32_t& value)
{
    uint32_t newSize = size + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordRef ref;
    ref.buffer = this;
    ref.offset = size;
    size = newSize;
    Record* record = (Record*)(data + ref.offset);
    if (record)
        record->CombatBehaviorAcquireResource_ctor_BSFixedString_u_int_CombatFlagsT_int(source, value, 0);
    return ref;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorMovementRequest_2

// @f4 0x140883ad0
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextMovementRequest {
// Stand-in for the descriptor returned by the element-info query.
struct ItemInfo {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t itemSize;
};

// Stand-in for the growable container stored at the first argument.
struct Container {
    void* data;
    uint32_t unk08;
    uint32_t count;
};

struct RangeOut {
    Container* container;
    uint32_t start;
};

ItemInfo* BSTSingletonImplicit_QInstance_CombatBehaviorMovementRequest(Container* container);
void CombatBehaviorStack_CheckBuffer(Container* container, uint32_t size);
void CombatStaticBlackboard_ctor_CombatBehaviorMovementRequest(void* block);

RangeOut* CombatBehaviorStack_Allocate_CombatBehaviorContextMovementRequest(Container* container, RangeOut* out) {
    ItemInfo* info = BSTSingletonImplicit_QInstance_CombatBehaviorMovementRequest(container);
    uint32_t size = (info->itemSize + 3) & ~3u;
    size = (size + 8) & ~3u;
    size += container->count;

    CombatBehaviorStack_CheckBuffer(container, size);

    uint32_t start = container->count;
    container->count = size;

    out->container = container;
    out->start = start;

    void* oldBlock = (char*)container->data + start;
    if (oldBlock) {
        CombatStaticBlackboard_ctor_CombatBehaviorMovementRequest(oldBlock);
        *(void**)oldBlock = 0;
    }
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextMovementRequest

// @f4 0x140883b40
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorMovementRequest {
struct Elem8 { uint64_t unk00_64; };

struct Iter {
    void* arr;
    uint32_t off;
    Iter(void* a, uint32_t o) : arr(a), off(o) {}
};

struct Arr {
    uint8_t* data;
    uint32_t cap;
    uint32_t sizeBytes;

    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    Iter CombatBehaviorStack_Allocate_CombatBehaviorMovementRequest();
};

// src: reasoned name (reserve 8 bytes, append element, return iterator)
Iter Arr::CombatBehaviorStack_Allocate_CombatBehaviorMovementRequest() {
    uint32_t newSize = sizeBytes + 8;
    CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t oldSize = sizeBytes;
    Iter it(this, oldSize);
    sizeBytes = newSize;
    Elem8* p = reinterpret_cast<Elem8*>(data + oldSize);
    if (p) {
        p->unk00_64 = 0;
    }
    return it;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorMovementRequest

// @f4 0x140883b90
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorWaitForMovementRequest {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorEventSink_ctor_CombatBehaviorMovementRequest(void* ptr);

struct Cls {
    void* data;
    uint32_t unk08;
    uint32_t offset;
};

struct Out {
    Cls* owner;
    uint32_t offset;
};

extern "C" Out* CombatBehaviorStack_Allocate_CombatBehaviorWaitForMovementRequest(Cls* self, Out* out)
{
    uint32_t newOffset = self->offset + 8;
    CombatBehaviorStack_CheckBuffer(self, newOffset);
    uint32_t oldOffset = self->offset;
    self->offset = newOffset;
    out->owner = self;
    out->offset = oldOffset;
    uint8_t* p = static_cast<uint8_t*>(self->data) + oldOffset;
    if (p != nullptr) {
        CombatBehaviorEventSink_ctor_CombatBehaviorMovementRequest(p + 1);
        *reinterpret_cast<uint32_t*>(p + 4) = 3;
    }
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorWaitForMovementRequest

// @f4 0x140883bf0
namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorMovementRequest {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is CombatBehaviorTreeNode_ctor.
class CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor
{
public:
    CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor() throw();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x28 - 0x8];
};

class CombatBlackboardFlag
{
};

class CombatBlackboard
{
};

template <class Context, class Function, class Argument>
class CombatBehaviorMemberFunc1
{
public:
    Function function;
    Argument argument;
};

template <class Expression>
class CombatBehaviorExpression
{
public:
    Expression expression;
};

template <class Expression>
class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor
{
public:
    CombatBehaviorTreeConditionalNode(const Expression& expression, bool negate) throw() : expression(expression), negate(negate) {}
    virtual ~CombatBehaviorTreeConditionalNode();

    Expression expression;   // 0x28
    bool negate;             // 0x38
};

typedef CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(const CombatBlackboardFlag*) const, CombatBlackboardFlag*> > FlagExpression;

// Allocates a conditional node for the flag expression.
CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorMovementRequest(const FlagExpression* expression, bool negate)
{
    return new CombatBehaviorTreeConditionalNode<FlagExpression>(*expression, negate);
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorMovementRequest

// @f4 0x140883c90
namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextMovementRequest {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI

// src: RTTI
class CombatBehaviorContextMovementRequest;

// src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeCreateContextNode();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node that creates the combat context)
template <class Context>
CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<Context>::Create()
{
    return new CombatBehaviorTreeCreateContextNode<Context>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>::Create();
}   // namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextMovementRequest

// @f4 0x140883d20
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorMovementRequest_2 {
extern uint8_t CombatBehaviorTreeNodeObject2_vftable_3[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatBehaviorTreeNode_ctor(uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint32_t, uint64_t, uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void BSFixedString_ctor_BSFixedString(uint64_t, uint64_t);

uint64_t * CombatBehaviorTree_CreateObject_CombatBehaviorMovementRequest(uint64_t arg1,uint32_t *arg2)
{
  uint64_t *value1;

  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)((uint64_t)&MemoryManager_Instance_uiinitFence));
  }
  value1 = (uint64_t *)MemoryManager_Allocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint32_t)(0x38), (uint64_t)(0), (uint64_t)(0));
  if (value1 != (uint64_t *)0x0) {
    CombatBehaviorTreeNode_ctor((uint64_t)(value1));
    *value1 = (uint64_t)CombatBehaviorTreeNodeObject2_vftable_3;
    BSFixedString_ctor_BSFixedString((uint64_t)(value1 + 5), (uint64_t)(arg1));
    *(uint32_t *)(value1 + 6) = *arg2;
    return value1;
  }
  return (uint64_t *)0x0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorMovementRequest_2

// @f4 0x140883dc0
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorMovementRequest {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorMovementRequest;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorMovementRequest>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorMovementRequest

// @f4 0x140883e30
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorWaitForMovementRequest {
struct MemoryManager;
class CombatBehaviorWaitForMovementRequest;
class CombatBehaviorTreeNode;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* node) throw();

class __declspec(novtable) CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNode() throw() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode() {}

private:
    const char* name;
    CombatBehaviorTreeNode* child;
    CombatBehaviorTreeNode* sibling;
    uint32_t state;
};

template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNodeObject() throw() {}
    virtual ~CombatBehaviorTreeNodeObject() {}
};

CombatBehaviorTreeNode* CombatBehaviorTree_CreateObject_CombatBehaviorWaitForMovementRequest()
{
    typedef CombatBehaviorTreeNodeObject<CombatBehaviorWaitForMovementRequest> WaitNode;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(WaitNode), 0, false);
    return memory ? new (memory) WaitNode : 0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorWaitForMovementRequest

// @f4 0x140883ea0
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorAcquireResource {
// src: reasoned name. A 0x18-byte element of a byte stack; 0x1410c6370 destroys one.
struct StackElement {
    char bytes[0x18];

    void CombatBehaviorAcquireResource_dtor();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct ByteStack {
    char* block;     // 00
    uint32_t unk08;  // 08
    uint32_t used;   // 0c
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x18-byte element and pops it.
void CombatBehaviorStack_Deallocate_CombatBehaviorAcquireResource(ByteStack* stack)
{
    reinterpret_cast<StackElement*>(stack->block + (stack->used - 0x18))->CombatBehaviorAcquireResource_dtor();
    stack->used -= 0x18;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorAcquireResource

// @f4 0x140883ed0
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextMovementRequest {
// Global block allocator returned by the shared accessor.
struct BlockAllocator {
    uint32_t unknown0;
    uint32_t unknown4;
    uint32_t unknown8;
    uint32_t unknownC;
    uint32_t unknown10;
    uint32_t unknown14;
    uint32_t overhead;   // +0x18
};

BlockAllocator* BSTSingletonImplicit_QInstance_CombatBehaviorMovementRequest();
void CombatBehaviorContextMovementRequest_dtor(void* block);

// A bump allocator working downwards through its buffer.  src: reasoned name
struct BlockPool {
    char* base;            // +0x0
    uint32_t unknown8;     // +0x8
    uint32_t remaining;    // +0xc

    void Release();
};

void BlockPool::Release()
{
    uint32_t size = ((BSTSingletonImplicit_QInstance_CombatBehaviorMovementRequest()->overhead + 3) & ~3u) + 8;
    CombatBehaviorContextMovementRequest_dtor(base + (remaining - size));
    remaining -= (size + 3) & ~3u;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextMovementRequest

// @f4 0x140883f10
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorMovementRequest {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class RefCountedStackObject {
public:
    virtual ~RefCountedStackObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct EntryByteStackTop {
    char* data;      // 00
    uint32_t unk08;  // 08
    uint32_t top;    // 0C  byte offset past the top entry
};

// src: reasoned name. A stack entry whose first field holds a reference to an object; destroying it releases that
// reference.
struct ObjectStackEntry {
    ~ObjectStackEntry()
    {
        RefCountedStackObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }

    RefCountedStackObject* object;  // 00
};

// src: reasoned name (one instance of a template). Destroys the top 0x8-byte entry, which releases the object it
// holds, then pops it.
void CombatBehaviorStack_Deallocate_CombatBehaviorMovementRequest(EntryByteStackTop* stack)
{
    reinterpret_cast<ObjectStackEntry*>(stack->data + (stack->top - 0x8))->~ObjectStackEntry();
    stack->top -= 0x8;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorMovementRequest

// @f4 0x140883f40
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorWaitForMovementRequest {
// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct EntryByteStackTop {
    char* data;      // 00
    uint32_t unk08;  // 08
    uint32_t top;    // 0C  byte offset past the top entry
};

void CombatBehaviorWaitForMovementRequest_scalar_deleting_dtor(void* entry, uint32_t unk);  // destroys one 0x8-byte entry

// src: reasoned name (one instance of a template). Destroys the top 0x8-byte entry and pops it.
void CombatBehaviorStack_Deallocate_CombatBehaviorWaitForMovementRequest(EntryByteStackTop* stack)
{
    CombatBehaviorWaitForMovementRequest_scalar_deleting_dtor(stack->data + (stack->top - 0x8), 0);
    stack->top -= 0x8;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorWaitForMovementRequest

// @f4 0x140883f70
namespace ns_CombatBehaviorTree_EvaluateFunction_CombatBehaviorMovementRequest {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeNodeEvaluateFunction_vftable;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_EvaluateFunction_CombatBehaviorMovementRequest(uint64_t* source)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeNodeEvaluateFunction_vftable;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_EvaluateFunction_CombatBehaviorMovementRequest

// @f4 0x140883ff0
namespace ns_Find_CombatBehaviorMovementRequest {
class CombatBlackboardMemberBase {};
class CombatStaticBlackboardMemberBase : public CombatBlackboardMemberBase {};
class BSFixedString;
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};

template<class T, class Predicate, class Allocator, class Value>
unsigned Find(const BSTArray<T, Allocator>&, const Value&, unsigned, Predicate&);

typedef bool MemberPredicate(const CombatBlackboardMemberBase*, const BSFixedString&);

template<>
// src: PC_PDB_2019 0x140883ff0
unsigned Find<const CombatStaticBlackboardMemberBase*, MemberPredicate, BSTArrayHeapAllocator, BSFixedString>(
    const BSTArray<const CombatStaticBlackboardMemberBase*, BSTArrayHeapAllocator>& arArray, const BSFixedString& arValue,
    unsigned aiStartIndex, MemberPredicate& arFunctor)
{
    unsigned found = ~0u;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        const CombatStaticBlackboardMemberBase* const* entries = static_cast<const CombatStaticBlackboardMemberBase* const*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}
}   // namespace ns_Find_CombatBehaviorMovementRequest

// @f4 0x1408841a0
namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextMovementRequest {
class SizedSource;

// src: reasoned name. A description whose 32-bit size is at +0x18.
struct SizedInfo {
    char unk00[0x18];
    uint32_t size;  // 18
};

SizedInfo* BSTSingletonImplicit_QInstance_CombatBehaviorMovementRequest(SizedSource* source);  // the description of the source

// src: reasoned name. Returns the source's size rounded up to a multiple of 4, plus an 8-byte header.
uint32_t CombatBehaviorStack_GetObjectSize_CombatBehaviorContextMovementRequest(SizedSource* source)
{
    return ((BSTSingletonImplicit_QInstance_CombatBehaviorMovementRequest(source)->size + 3) & ~3u) + 8;
}
}   // namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextMovementRequest

// @f4 0x1408841c0
namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorMovementRequest {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorMovementRequest();

extern "C" uint32_t CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorMovementRequest()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorMovementRequest();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 8;
    return val;
}
}   // namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorMovementRequest

// @f4 0x140884220
namespace ns_CombatObjectT_Load_BGSLoadGameBuffer_NiPointer_CombatMovementRequest {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

CountedRefObject* CombatObjectT_Load_CombatObject_2(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void CombatObjectT_Load_BGSLoadGameBuffer_NiPointer_CombatMovementRequest(void* owner, CountedRefHolder* result)
{
    CountedRefObject* object = CombatObjectT_Load_CombatObject_2(owner);
    CountedRefObject* old = result->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace ns_CombatObjectT_Load_BGSLoadGameBuffer_NiPointer_CombatMovementRequest

// @f4 0x140884280
namespace ns_AutoRegisterCombatObject_CombatMovementRequestFollowActor_ctor {
struct CombatFactoryRegistration
{
    const void* vtable;
};
struct FactoryEntry
{
    uint32_t key;
    CombatFactoryRegistration* creator;
    FactoryEntry* next;
};

struct FactoryTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const FactoryEntry* chainEnd;
    FactoryEntry inlineEntries[512];
    FactoryEntry* entries;
};

struct FactoryManager
{
    const void* vtable;
    FactoryTable table;
};

struct FactoryKeyPolicy {};

extern const char AutoRegisterFactory_vftable_132;
extern const char AutoRegisterCombatObject_CombatMovementRequestFollowActor_vftable;
extern uint32_t CombatMovementRequestFollowActor_GetClassType_uiclassType;
extern uint32_t CombatMovementRequestFollowActor_GetClassType_local_static_guard;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryTable* table, FactoryEntry* entries, uint32_t hash,
                   const uint32_t* key, CombatFactoryRegistration* const* creator, const FactoryKeyPolicy* policy);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryTable* table);

__forceinline void RegisterCreator(CombatFactoryRegistration* registration, const uint32_t& key,
                            CombatFactoryRegistration* registrationCreator)
{
    uint32_t keyEntry = key;
    uint32_t hash;
    CombatFactoryRegistration* creator = registrationCreator;
    registration->vtable = &AutoRegisterFactory_vftable_132;
    FactoryTable* table = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->table;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    const uint32_t creatorHash = hash;
    FactoryKeyPolicy policy;
    if (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(table, table->entries, creatorHash, &keyEntry, &creator, &policy))
    {
        do
        {
            BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(table);
        } while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(table, table->entries, creatorHash, &keyEntry, &creator, &policy));
    }
}

CombatFactoryRegistration* AutoRegisterCombatObject_CombatMovementRequestFollowActor_ctor(CombatFactoryRegistration* registration)
{
    uint32_t key;
    if (!(CombatMovementRequestFollowActor_GetClassType_local_static_guard & 1))
    {
        CombatMovementRequestFollowActor_GetClassType_local_static_guard |= 1;
        key = CombatObjectBase_GenerateClassType("CombatMovementRequestFollowActor");
        CombatMovementRequestFollowActor_GetClassType_uiclassType = key;
    }
    else
    {
        key = CombatMovementRequestFollowActor_GetClassType_uiclassType;
    }

    RegisterCreator(registration, key, registration);
    registration->vtable = &AutoRegisterCombatObject_CombatMovementRequestFollowActor_vftable;
    return registration;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMovementRequestFollowActor_ctor

// @f4 0x140884370
namespace ns_AutoRegisterCreator_ctor_CombatBehaviorMovementRequest {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMovementRequestFollowActor;
class CombatObjectBase;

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
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMovementRequestFollowActor, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMovementRequestFollowActor, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMovementRequestFollowActor, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMovementRequestFollowActor, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMovementRequestFollowActor, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMovementRequestFollowActor, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatBehaviorMovementRequest

// @f4 0x1408843c0
namespace ns_AutoRegisterFactory_ctor_CombatBehaviorMovementRequest {
// Registers the CombatMovementRequestFollowActor creator with the combat
// object factory on construction.  src: RTTI (AutoRegisterFactory vftable)

extern "C" char AutoRegisterFactory_vftable_132[];

extern "C" void* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement(void* self);
extern "C" void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(void* manager, void* key, void** creatorOut);

void* CombatMovementRequestFollowActorFactoryAutoRegisterCtor(void* self, void* key)
{
    *(void**)self = &AutoRegisterFactory_vftable_132;
    void* local = self;
    void* manager = BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement(self);
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase((void*)((uintptr_t)manager + 8), key, &local);
    return self;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatBehaviorMovementRequest

// @f4 0x140884430
namespace ns_CombatBehaviorContext_CombatBehaviorContextMovementRequest_ctor {
void CombatStaticBlackboard_ctor_CombatBehaviorMovementRequest(void* apThis);

void* CombatBehaviorContext_CombatBehaviorContextMovementRequest_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorMovementRequest(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextMovementRequest_ctor

// @f4 0x140884450
namespace ns_CombatBehaviorContextChild_ctor {
void CombatBehaviorEventSink_ctor_CombatBehaviorMovementRequest(char* part);  // sets up the part

// src: reasoned name. An object with a set-up part at +1 and a kind at +4.
struct KindedPart {
    char unk00[4];
    uint32_t kind;  // 04
};

// src: reasoned name (a constructor, written out). Sets up the part, makes the kind 3 and returns the object.
KindedPart* CombatBehaviorContextChild_ctor(KindedPart* object)
{
    CombatBehaviorEventSink_ctor_CombatBehaviorMovementRequest(reinterpret_cast<char*>(object) + 1);
    object->kind = 3;
    return object;
}
}   // namespace ns_CombatBehaviorContextChild_ctor

// @f4 0x140884480
namespace ns_CombatBehaviorEventSink_ctor_CombatBehaviorMovementRequest {
struct Target;

struct Manager {
    char field_000[0x68];
    Target* target;
};

struct Context {
    char field_000[0x158];
    Manager* manager;
};

struct Request {
    void* field_00;
    void* field_08;
    void* callback;
};

extern __declspec(thread) Context* CombatBehaviorController_pCurrentThread;
extern int CombatEventT_CombatMovementRequestEvent_uiEventID;

void CombatPtr_ctor_CombatBehaviorThread_void(Request* request, Context* context, char* item);
void CombatBehaviorEventSink_EvalBehaviorFunction_CombatPtr_CombatMovementRequestEvent();
void CombatEventSource_Register(Target* target, int id, Request* request);

// Builds a request for an item and its context and hands it to the context's target.
char* CombatBehaviorEventSink_ctor_CombatBehaviorMovementRequest(char* object)
{
    Context* context = CombatBehaviorController_pCurrentThread;
    Request request;
    CombatPtr_ctor_CombatBehaviorThread_void(&request, context, object ? object - 1 : 0);
    request.callback = CombatBehaviorEventSink_EvalBehaviorFunction_CombatPtr_CombatMovementRequestEvent;
    CombatEventSource_Register(context->manager->target, CombatEventT_CombatMovementRequestEvent_uiEventID, &request);
    return object;
}
}   // namespace ns_CombatBehaviorEventSink_ctor_CombatBehaviorMovementRequest

// @f4 0x140884550
namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorMovementRequest {
void CombatStaticBlackboard_ctor_CombatBehaviorMovementRequest(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor_CombatBehaviorMovementRequest(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorMovementRequest(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorMovementRequest

// @f4 0x140884570
namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorMovementRequest {
extern void* CombatBehaviorTreeConditionalNode_vftable_5[];  // the vtable of CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc1@VCombatBlackboard@@P81@EBA_NPEBVCombatBlackboardFlag@@@ZPEAV2@@@@@@@) (src: RTTI)

// src: reasoned name. The 2 words copied into the object.
struct CopiedWords2 {
    void* words[2];
};

// src: RTTI (CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc1@VCombatBlackboard@@P81@EBA_NPEBVCombatBlackboardFlag@@@ZPEAV2@@@@@@@)), seen as its vtable, the copied words and the flag.
struct CombatBehaviorTreeConditionalNodeView {
    void** vtable;  // 00
    char unk08[0x20];
    void* copied0;  // 28
    void* copied1;  // 30
    bool flag;  // 38
};

void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeConditionalNodeView* object);  // the base part's constructor

// src: RTTI (CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc1@VCombatBlackboard@@P81@EBA_NPEBVCombatBlackboardFlag@@@ZPEAV2@@@@@@@)'s constructor, written out as a free function). Builds the base part, sets the vtable,
// copies the 2 words and stores the flag; returns the object.
CombatBehaviorTreeConditionalNodeView* CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorMovementRequest(CombatBehaviorTreeConditionalNodeView* object, const CopiedWords2* words, bool flag)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = CombatBehaviorTreeConditionalNode_vftable_5;
    object->copied0 = words->words[0];
    object->copied1 = words->words[1];
    object->flag = flag;
    return object;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorMovementRequest

// @f4 0x1408845c0
namespace ns_CombatBehaviorTreeCreateContextNode_ctor_CombatBehaviorMovementRequest {
extern char CombatBehaviorTreeCreateContextNode_vftable_2;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeCreateContextNode_ctor_CombatBehaviorMovementRequest(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeCreateContextNode_vftable_2;
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_ctor_CombatBehaviorMovementRequest

// @f4 0x1408845f0
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_ctor_CombatBehaviorMovementRequest {
extern void* CombatBehaviorTreeNodeEvaluateFunction_vftable[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeNodeEvaluateFunction_ctor_CombatBehaviorMovementRequest(void** apThis, void* const* apFunc)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = CombatBehaviorTreeNodeEvaluateFunction_vftable;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_ctor_CombatBehaviorMovementRequest

// @f4 0x140884630
namespace ns_CombatBehaviorTreeNodeObject2_ctor_CombatBehaviorMovementRequest {
extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" void BSFixedString_ctor_BSFixedString(void* self, void* src);
extern "C" void* CombatBehaviorTreeNodeObject2_vftable_3;

struct Cls {
    void* vtable;
    uint8_t unk08[0x20];
    uint64_t unk28;
    uint32_t unk30;
};

extern "C" Cls* CombatBehaviorTreeNodeObject2_ctor_CombatBehaviorMovementRequest(Cls* self, void* src, uint32_t* priority)
{
    CombatBehaviorTreeNode_ctor(self);
    self->vtable = &CombatBehaviorTreeNodeObject2_vftable_3;
    BSFixedString_ctor_BSFixedString(&self->unk28, src);
    self->unk30 = *priority;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject2_ctor_CombatBehaviorMovementRequest

// @f4 0x140884680
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorMovementRequest_ctor {
extern char CombatBehaviorTreeNodeObject_CombatBehaviorMovementRequest_vftable;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_CombatBehaviorMovementRequest_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorMovementRequest_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorMovementRequest_ctor

// @f4 0x1408846b0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorWaitForMovementRequest_ctor {
extern char CombatBehaviorTreeNodeObject_vftable_3;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_CombatBehaviorWaitForMovementRequest_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_vftable_3;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorWaitForMovementRequest_ctor

// @f4 0x1408846e0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_ctor {
extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_vftable;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_ctor

// @f4 0x140884710
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_ctor {
class CombatBehaviorMovementRequest;
class CombatBehaviorTreeNode;

CombatBehaviorTreeNode* CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* node);

class __declspec(novtable) CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode() {}
};

template <class Behavior>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNodeObjectBase() {}
    virtual ~CombatBehaviorTreeNodeObjectBase() {}

    CombatBehaviorTreeNodeObjectBase* CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_ctor()
    {
        this->CombatBehaviorTreeNodeObjectBase::CombatBehaviorTreeNodeObjectBase();
        return this;
    }
};

template class CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementRequest>;
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_ctor

// @f4 0x140884740
namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorMovementRequest {
extern char CombatBehaviorTreeNodeObjectBase_vftable_4;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorMovementRequest(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_vftable_4;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorMovementRequest

// @f4 0x140884770
namespace ns_CombatBehaviorWaitForEventBase_ctor_CombatBehaviorMovementRequest {
// src: reasoned name. The part built at +1.
struct BytePart3 {
    char unk[3];
};

void CombatBehaviorEventSink_ctor_CombatBehaviorMovementRequest(BytePart3* part);  // builds the part

// src: reasoned name. A 32-bit value passed as a struct.
struct WordValue {
    uint32_t value;  // 00
};

// src: reasoned name. A byte, a three-byte part and a 32-bit value.
struct PartAndValue {
    char unk00;        // 00
    BytePart3 part;    // 01
    WordValue value;   // 04
};

// src: reasoned name. Builds the part, then stores the value.
PartAndValue* CombatBehaviorWaitForEventBase_ctor_CombatBehaviorMovementRequest(PartAndValue* object, WordValue value)
{
    CombatBehaviorEventSink_ctor_CombatBehaviorMovementRequest(&object->part);
    object->value = value;
    return object;
}
}   // namespace ns_CombatBehaviorWaitForEventBase_ctor_CombatBehaviorMovementRequest

// @f4 0x1408847a0
namespace ns_CombatDelegate_void_cdecl_CombatMovementRequestEvent_ctor {
extern "C" {
    void CombatPtr_ctor_CombatBehaviorThread_void(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
};

TargetObject* CombatDelegate_void_cdecl_CombatMovementRequestEvent_ctor(TargetObject* self, void* unk_arg1, void* unk_arg2, void* unk_arg3) {
    void* arg_r9 = unk_arg3;

    CombatPtr_ctor_CombatBehaviorThread_void(self);

    self->unk_field_2 = arg_r9;

    return self;
}
}   // namespace ns_CombatDelegate_void_cdecl_CombatMovementRequestEvent_ctor

// @f4 0x140884800
namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorMovementRequest {
// src: reasoned name. One field of a data layout: it constructs its part of the block (virtual slot 3).
class LayoutField {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Construct(void* part);  // 03 (reasoned name)

    char unk08[8];
    uint32_t offset;  // 10
};

// src: reasoned name. A data layout: its fields and the size of the block they describe.
struct DataLayout {
    LayoutField** fields;  // 00
    uint32_t capacity;     // 08
    char unk0C[4];
    uint32_t count;        // 10
    char unk14[4];
    uint32_t size;         // 18
};

// src: reasoned name. An object whose data block at +0x8 is described by a layout.
struct LayoutData8 {
    char unk00[0x8];
    char block[1];  // 8
};

DataLayout* BSTSingletonImplicit_QInstance_CombatBehaviorMovementRequest();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData8* CombatStaticBlackboard_ctor_CombatBehaviorMovementRequest(LayoutData8* object)
{
    DataLayout* layout = BSTSingletonImplicit_QInstance_CombatBehaviorMovementRequest();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorMovementRequest

// @f4 0x140884880
namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorMovementRequest {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* CombatStaticBlackboardMemberArray_ctor_CombatBehaviorMovementRequest(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorMovementRequest

// @f4 0x1408848c0
namespace ns_CombatBehaviorContextMovementRequest_ctor {
void CombatStaticBlackboard_ctor_CombatBehaviorMovementRequest(void* object);  // tears the object's contents down

// src: reasoned name. A holder cleared after its contents are torn down.
struct ClearedHolder {
    void* pointer;  // 00
};

// src: reasoned name. Tears the contents down, clears the pointer and returns the holder.
ClearedHolder* CombatBehaviorContextMovementRequest_ctor(ClearedHolder* holder)
{
    CombatStaticBlackboard_ctor_CombatBehaviorMovementRequest(holder);
    holder->pointer = 0;
    return holder;
}
}   // namespace ns_CombatBehaviorContextMovementRequest_ctor

// @f4 0x1408848f0
namespace ns_CombatBehaviorTreeMovementRequest_ctor {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeMovementRequest {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeMovementRequest (src: RTTI)
extern const void* const CombatBehaviorTreeMovementRequest_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "MovementRequest": constructor of CombatBehaviorTreeMovementRequest
CombatBehaviorTreeMovementRequest* ConstructCombatBehaviorTreeMovementRequest(CombatBehaviorTreeMovementRequest* tree)
{
    CombatBehaviorTree_ctor(tree, "MovementRequest");
    tree->vtable = CombatBehaviorTreeMovementRequest_vftable;
    return tree;
}
}   // namespace ns_CombatBehaviorTreeMovementRequest_ctor

// @f4 0x140884920
namespace ns_CombatBehaviorWaitForMovementRequest_ctor {
struct CombatObjectRegistration {};

void CombatBehaviorEventSink_ctor_CombatBehaviorMovementRequest(CombatObjectRegistration* registration);

struct CombatActionFactory
{
    bool enabled;
    CombatObjectRegistration registration;
    int32_t actionType;

    CombatActionFactory* CombatBehaviorWaitForMovementRequest_ctor();
};

CombatActionFactory* CombatActionFactory::CombatBehaviorWaitForMovementRequest_ctor()
{
    CombatBehaviorEventSink_ctor_CombatBehaviorMovementRequest(&registration);
    actionType = 3;
    return this;
}
}   // namespace ns_CombatBehaviorWaitForMovementRequest_ctor

// @f4 0x140884a00
namespace ns_CombatBehaviorContext_CombatBehaviorContextMovementRequest_dtor {
// Runs every registered field handler on this object: each handler gets the address of its field, found at the
// handler's offset from the start of the object.


class FieldHandler
{
public:
    // Slots 0-3 are not used here and their purpose is not known.
    virtual void FirstFunction();
    virtual void SecondFunction();
    virtual void ThirdFunction();
    virtual void FourthFunction();
    virtual void Handle(void* field);

    unsigned char unknown008[8];
    uint32_t offset;
};

// A BSTArray of handler pointers; a private stand-in until include/ has the BSTArray template.
struct HandlerArray
{
    FieldHandler* operator[](uint32_t index) const { return static_cast<FieldHandler**>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase items;
};

HandlerArray* BSTSingletonImplicit_QInstance_CombatBehaviorMovementRequest();  // the registered handlers

class HandledObject
{
public:
    void CombatBehaviorContext_CombatBehaviorContextMovementRequest_dtor();
};

void HandledObject::CombatBehaviorContext_CombatBehaviorContextMovementRequest_dtor()
{
    HandlerArray* handlers = BSTSingletonImplicit_QInstance_CombatBehaviorMovementRequest();
    if (handlers->items.size != 0)
    {
        for (uint32_t index = 0; index < handlers->items.size; ++index)
        {
            FieldHandler* handler = (*handlers)[index];
            handler->Handle(reinterpret_cast<char*>(this) + handler->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextMovementRequest_dtor

// @f4 0x140884a60
namespace ns_CombatBehaviorContextChild_dtor {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectHeldPart {
    char unk;

    EventObjectHeldPart* Part()
    {
        return this;
    }
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct HeldEventObject1 : public EventObjectFront1, public EventObjectHeldPart {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* CombatPtr_ctor_CombatBehaviorThread_void(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_CombatMovementRequestEvent_uiEventID;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorContextChild_dtor(HeldEventObject1* whole)
{
    EventObjectHeldPart* part = whole->Part();
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    HeldEventObject1* object = static_cast<HeldEventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_CombatMovementRequestEvent_uiEventID, CombatPtr_ctor_CombatBehaviorThread_void(&handle, state, object));
}
}   // namespace ns_CombatBehaviorContextChild_dtor

// @f4 0x140884ac0
namespace ns_CombatBehaviorEventSink_dtor_CombatBehaviorMovementRequest {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject1 : public EventObjectFront1, public EventObjectBack {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* CombatPtr_ctor_CombatBehaviorThread_void(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_CombatMovementRequestEvent_uiEventID;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorEventSink_dtor_CombatBehaviorMovementRequest(EventObjectBack* part)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    EventObject1* object = static_cast<EventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_CombatMovementRequestEvent_uiEventID, CombatPtr_ctor_CombatBehaviorThread_void(&handle, state, object));
}
}   // namespace ns_CombatBehaviorEventSink_dtor_CombatBehaviorMovementRequest

// @f4 0x140884b20
namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorMovementRequest {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorMovementRequest(void* object);

void CombatBehaviorStaticBlackboard_dtor_CombatBehaviorMovementRequest(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorMovementRequest(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorMovementRequest

// @f4 0x140884bb0
namespace ns_CombatBehaviorTreeNodeObject2_dtor_CombatBehaviorMovementRequest {
struct Object {
    uint8_t pad0[0x28];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);
void CombatBehaviorTreeNode_dtor(Object* obj);

void CombatBehaviorTreeNodeObject2_dtor_CombatBehaviorMovementRequest(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    CombatBehaviorTreeNode_dtor(obj);
}
}   // namespace ns_CombatBehaviorTreeNodeObject2_dtor_CombatBehaviorMovementRequest

// @f4 0x140884c20
namespace ns_CombatBehaviorWaitForEventBase_dtor_CombatBehaviorMovementRequest {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectHeldPart {
    char unk;

    EventObjectHeldPart* Part()
    {
        return this;
    }
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct HeldEventObject1 : public EventObjectFront1, public EventObjectHeldPart {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* CombatPtr_ctor_CombatBehaviorThread_void(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_CombatMovementRequestEvent_uiEventID;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorWaitForEventBase_dtor_CombatBehaviorMovementRequest(HeldEventObject1* whole)
{
    EventObjectHeldPart* part = whole->Part();
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    HeldEventObject1* object = static_cast<HeldEventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_CombatMovementRequestEvent_uiEventID, CombatPtr_ctor_CombatBehaviorThread_void(&handle, state, object));
}
}   // namespace ns_CombatBehaviorWaitForEventBase_dtor_CombatBehaviorMovementRequest

// @f4 0x140884c90
namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorMovementRequest {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorMovementRequest(void* object);

void CombatStaticBlackboard_dtor_CombatBehaviorMovementRequest(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorMovementRequest(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorMovementRequest

// @f4 0x140884cf0
namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorMovementRequest {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CombatStaticBlackboardMemberArray_dtor_CombatBehaviorMovementRequest(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorMovementRequest

// @f4 0x140884d30
namespace ns_CombatBehaviorContextMovementRequest_dtor {
class Counted {
public:
    virtual void V00();
    virtual void DeleteThis();
    int32_t refCount;
};

class Listener {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void Apply(void* target);

    uint64_t unk08;
    uint32_t offset;
};

struct SingletonArray {
    Listener** data;
    uint64_t capacity;
    uint32_t size;
};

SingletonArray* GetSingletonArray();

class CombatBehaviorContextMovementRequest {
public:
    Counted* owner;
    ~CombatBehaviorContextMovementRequest();
};

// src: PC_PDB_2019 0x140884d30
CombatBehaviorContextMovementRequest::~CombatBehaviorContextMovementRequest()
{
    CombatBehaviorContextMovementRequest* self = this;
    Counted* old = self->owner;
    if (old) {
        uint32_t remaining = _InterlockedDecrement((long*)&old->refCount);
        if (remaining == 0)
            old->DeleteThis();
    }
    SingletonArray* array = GetSingletonArray();
    uint32_t count = array->size;
    if (count) {
        uint32_t i = 0;
        while (i < array->size) {
            {
                Listener* l = array->data[i];
                l->Apply((uint8_t*)self + l->offset);
                ++i;
            }
        }
    }
}
}   // namespace ns_CombatBehaviorContextMovementRequest_dtor

// @f4 0x140884dd0
namespace ns_CombatBehaviorWaitForMovementRequest_dtor {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectHeldPart {
    char unk;

    EventObjectHeldPart* Part()
    {
        return this;
    }
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct HeldEventObject1 : public EventObjectFront1, public EventObjectHeldPart {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* CombatPtr_ctor_CombatBehaviorThread_void(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_CombatMovementRequestEvent_uiEventID;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorWaitForMovementRequest_dtor(HeldEventObject1* whole)
{
    EventObjectHeldPart* part = whole->Part();
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    HeldEventObject1* object = static_cast<HeldEventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_CombatMovementRequestEvent_uiEventID, CombatPtr_ctor_CombatBehaviorThread_void(&handle, state, object));
}
}   // namespace ns_CombatBehaviorWaitForMovementRequest_dtor

// @f4 0x140884e40
namespace ns_CombatMovementRequestFollowActor_dtor {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class RefCountedHeldObject {
public:
    virtual ~RefCountedHeldObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. An object that holds a counted reference at +0x18.
struct RefHolder18 {
    char pad00[0x18];               // 00
    RefCountedHeldObject* object;  // 18
};

void CombatObjectBase_dtor(RefHolder18* holder);  // the rest of the teardown

// src: reasoned name (one instance of a teardown, written out as a free function). Releases the reference held at
// +0x18, then hands the object on to 0x14108a530.
void CombatMovementRequestFollowActor_dtor(RefHolder18* holder)
{
    RefCountedHeldObject* held = holder->object;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        held->DeleteThis();
    }
    CombatObjectBase_dtor(holder);
}
}   // namespace ns_CombatMovementRequestFollowActor_dtor

// @f4 0x140884e80
namespace ns_NiPointer_CombatMovementRequest_operator_assign_NiPointer_CombatMovementRequest {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_CombatMovementRequest_operator_assign_NiPointer_CombatMovementRequest(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace ns_NiPointer_CombatMovementRequest_operator_assign_NiPointer_CombatMovementRequest

// @f4 0x140884ef0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatBehaviorMovementRequest {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCombatObject_scalar_deleting_dtor_CombatBehaviorMovementRequest(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatBehaviorMovementRequest

// @f4 0x140884f40
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatBehaviorMovementRequest {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_CombatBehaviorMovementRequest(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatBehaviorMovementRequest

// @f4 0x140884f90
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatBehaviorMovementRequest {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_CombatBehaviorMovementRequest(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatBehaviorMovementRequest

// @f4 0x140884fe0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatBehaviorMovementRequest {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* pool, int* initFlag);
void MemoryManager_Deallocate(MemoryManager* pool, void* block, int flags);

class CombatObjectBase;

template <class T> class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual T* Create() = 0;
};

// src: RTTI IBSTCreator<CombatObjectBase> (scalar deleting destructor)
IBSTCreator<CombatObjectBase>* IBSTCreator_CombatObjectBase_ScalarDelete(IBSTCreator<CombatObjectBase>* creator,
                                                                         unsigned int flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatBehaviorMovementRequest

// @f4 0x140885030
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorMovementRequest {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorMovementRequest(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorMovementRequest

// @f4 0x140885090
namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorMovementRequest {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorMovementRequest(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorMovementRequest

// @f4 0x1408850f0
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_scalar_deleting_dtor_CombatBehaviorMovementRequest {
// Owner per the pack: CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<
// CombatBehaviorMemberFunc<CombatBehaviorContextMovementRequest>>>, virtual slot 0. The
// node's block is handed back to the engine heap when the caller asks for it.

// The engine heap object and its init-state word (2 once ready).
extern unsigned char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void CombatBehaviorTreeNode_dtor(void* a1, int a2);
void MemoryManager_UpdateInitState(unsigned char* heap, int* state);
void MemoryManager_Deallocate(unsigned char* heap, void* block, bool a3);

// Notifies the node's helper first, then releases the block back to the engine heap when
// the caller asks, initializing the heap first if needed; the pointer is returned either way.
void* CombatBehaviorTreeNodeEvaluateFunction_scalar_deleting_dtor_CombatBehaviorMovementRequest(void* a1, int freeIt) {
    CombatBehaviorTreeNode_dtor(a1, freeIt);
    if ((freeIt & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, a1, false);
    }
    return a1;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_scalar_deleting_dtor_CombatBehaviorMovementRequest

// @f4 0x140885150
namespace ns_CombatBehaviorTreeNodeObject2_scalar_deleting_dtor_CombatBehaviorMovementRequest {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSFixedString_dtor(void* ptr);
void CombatBehaviorTreeNode_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* CombatBehaviorTreeNodeObject2_scalar_deleting_dtor_CombatBehaviorMovementRequest(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 40);
    CombatBehaviorTreeNode_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject2_scalar_deleting_dtor_CombatBehaviorMovementRequest

// @f4 0x1408851c0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorMovementRequest {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorMovementRequest(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorMovementRequest

// @f4 0x140885220
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorMovementRequest_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorMovementRequest_2(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorMovementRequest_2

// @f4 0x140885280
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorMovementRequest {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorMovementRequest(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorMovementRequest

// @f4 0x1408852e0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorMovementRequest_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorMovementRequest_2(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorMovementRequest_2

// @f4 0x140885340
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorMovementRequest_3 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorMovementRequest_3(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorMovementRequest_3

// @f4 0x1408853a0
namespace ns_CombatObjectT_scalar_deleting_dtor_CombatBehaviorMovementRequest {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatObjectBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatObjectT_scalar_deleting_dtor_CombatBehaviorMovementRequest(void* apArg1, int apArg2)
{
    CombatObjectBase_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatObjectT_scalar_deleting_dtor_CombatBehaviorMovementRequest

// @f4 0x140885400
namespace ns_CombatBehaviorAcquireResource_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorAcquireResource_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorAcquireResource_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorAcquireResource_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorAcquireResource_scalar_deleting_dtor

// @f4 0x140885460
namespace ns_CombatBehaviorContextMovementRequest_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorContextMovementRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextMovementRequest_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorContextMovementRequest_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorContextMovementRequest_scalar_deleting_dtor

// @f4 0x1408854c0
namespace ns_CombatBehaviorMovementRequest_scalar_deleting_dtor {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one counted reference,
// written out). Drops the reference, deleting the object when it was the last, and returns the holder's memory to
// the engine heap when bit 0 of flags is set.
CountedRefHolder* CombatBehaviorMovementRequest_scalar_deleting_dtor(CountedRefHolder* holder, uint32_t flags)
{
    CountedRefObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_CombatBehaviorMovementRequest_scalar_deleting_dtor

// @f4 0x140885530
namespace ns_CombatBehaviorWaitForMovementRequest_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned int CombatEventT_CombatMovementRequestEvent_uiEventID;

class MemoryManager
{
public:
    friend class CombatBehaviorWaitForMovementRequest;
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class CombatBehaviorThread;
struct MovementRequestListener;

class CombatPtr
{
public:
    void* thread;
    void* behavior;
};

class CombatEventSource
{
protected:
    friend struct MovementRequestListener;
    void Unregister(unsigned int event, const CombatPtr& listener);
};

struct CombatEventState
{
    unsigned char state[0x68];
    CombatEventSource* source;
};

class CombatBehaviorThread
{
public:
    unsigned char threadState[0x158];
    CombatEventState* events;
};

struct MovementRequestContext {};
struct MovementRequestListener
{
    ~MovementRequestListener();
};

class CombatBehaviorWaitForMovementRequest : public MovementRequestContext, public MovementRequestListener
{
public:
    void* CombatBehaviorWaitForMovementRequest_scalar_deleting_dtor(unsigned int flags);
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
const CombatPtr& CombatPtr_ctor_CombatBehaviorThread_void(CombatPtr* listener, CombatBehaviorThread* thread, CombatBehaviorWaitForMovementRequest* behavior);

inline MovementRequestListener::~MovementRequestListener()
{
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorWaitForMovementRequest* behavior = static_cast<CombatBehaviorWaitForMovementRequest*>(this);
    CombatEventSource* source = thread->events->source;
    CombatPtr listener;
    const CombatPtr& listenerPtr = CombatPtr_ctor_CombatBehaviorThread_void(&listener, thread, behavior);
    source->Unregister(CombatEventT_CombatMovementRequestEvent_uiEventID, listenerPtr);
}

// src: PC_PDB_2019 0x140885530 (scalar deleting destructor)
void* CombatBehaviorWaitForMovementRequest::CombatBehaviorWaitForMovementRequest_scalar_deleting_dtor(unsigned int flags)
{
    this->~CombatBehaviorWaitForMovementRequest();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_CombatBehaviorWaitForMovementRequest_scalar_deleting_dtor

// @f4 0x1408855e0
namespace ns_CombatMovementRequest_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatObjectBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatMovementRequest_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatObjectBase_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatMovementRequest_scalar_deleting_dtor

// @f4 0x140885640
namespace ns_CombatMovementRequestFollowActor_scalar_deleting_dtor {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name. An object that holds a counted reference at +0x18 on top of its base part.
struct CountedRefMemberHolder18 {
    char base[0x18];          // 00 (destroyed by the base destructor)
    CountedRefObject* member;  // 18
};

void CombatObjectBase_dtor(void* object);  // the base part's destructor

// src: reasoned name (the scalar deleting destructor of such an object, written out). Drops the counted
// reference, runs the base destructor, and returns the memory to the engine heap when bit 0 of flags is set.
CountedRefMemberHolder18* CombatMovementRequestFollowActor_scalar_deleting_dtor(CountedRefMemberHolder18* object, uint32_t flags)
{
    CountedRefObject* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    CombatObjectBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatMovementRequestFollowActor_scalar_deleting_dtor

// @f4 0x1408856b0
namespace ns_CombatSharedObject_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatObjectBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatSharedObject_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatObjectBase_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatSharedObject_scalar_deleting_dtor

// @f4 0x140885710
namespace ns_CombatBehaviorContext_CombatBehaviorContextMovementRequest_Abort {
struct CombatBehaviorContext;
struct CombatBehaviorContextData
{
    uint8_t behaviorState[0x148];
    int32_t movementState;
    int32_t requestState;
    uint32_t flags;
    uint8_t childLinkState[0xc];
    CombatBehaviorContextData* child;
};

extern __declspec(thread) CombatBehaviorContextData* CombatBehaviorController_pCurrentThread;
void CombatBehaviorContext_CombatBehaviorContextMovementRequest_Fail(CombatBehaviorContext* context);

inline bool HasPendingMovement(uint32_t flags)
{
    return (flags >> 3) & 1;
}

void CombatBehaviorContext_CombatBehaviorContextMovementRequest_Abort(CombatBehaviorContext* context)
{
    CombatBehaviorContextData* active = CombatBehaviorController_pCurrentThread;
    if (active->movementState == 2)
    {
        const uint32_t flags = active->flags;
        if (HasPendingMovement(flags))
        {
            const CombatBehaviorContextData* child = active->child;
            if (!child || child->movementState != 2)
            {
                active->movementState = 0;
                active->flags = flags & ~8u;
            }
        }
    }
    CombatBehaviorContext_CombatBehaviorContextMovementRequest_Fail(context);
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextMovementRequest_Abort

// @f4 0x140885780
namespace ns_CombatBehaviorTreeCreateContextNode_Abort_CombatBehaviorMovementRequest {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_CombatBehaviorContextMovementRequest_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeCreateContextNode_Abort_CombatBehaviorMovementRequest(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeCreateContextNode_Abort_CombatBehaviorMovementRequest(BehaviorThread* thread)
{
    CombatBehaviorContext_CombatBehaviorContextMovementRequest_Abort(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Abort_CombatBehaviorMovementRequest

// @f4 0x140885790
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_Abort {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorAcquireResource_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_Abort(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_Abort(BehaviorThread* thread)
{
    CombatBehaviorAcquireResource_Abort(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_Abort

// @f4 0x1408857a0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_Abort {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend_void(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_Abort()
{
    CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_Abort

// @f4 0x1408857d0
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorMovementRequest {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend_void(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorMovementRequest()
{
    CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorMovementRequest

// @f4 0x140885800
namespace ns_BGSLoadGameBuffer_AdvanceBuffer {
// Struct: stand-in for an unknown 0x28-byte structure with a
// 32-bit field at 0x24.
// BGSLoadGameBuffer_AdvanceBuffer stores the sum of two 32-bit values in that field.

struct Struct
{
    void BGSLoadGameBuffer_AdvanceBuffer(int a, int b);

    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
};

static_assert(offsetof(Struct, unk24) == 0x24, "");

void Struct::BGSLoadGameBuffer_AdvanceBuffer(int a, int b)
{
    unk24 = a + b;
}
}   // namespace ns_BGSLoadGameBuffer_AdvanceBuffer

// @f4 0x140885810
namespace ns_CombatBehaviorStaticBlackboardBase_AllocateBuffer_CombatBehaviorMovementRequest {
struct Obj {
    char m_pad_0[0x8];
    char m_arr[1];
};

extern "C" void memset_2(void*, int, int);
void CombatBehaviorStaticBlackboardBase_AllocateBuffer_CombatBehaviorMovementRequest(Obj* self, int a) { memset_2(self->m_arr, 0, a); }
}   // namespace ns_CombatBehaviorStaticBlackboardBase_AllocateBuffer_CombatBehaviorMovementRequest

// @f4 0x140885820
namespace ns_CombatBlackboard_CheckFlag {
// src: reasoned name. The fields this function touches.
struct Record {
    char unk0[0x48];
    uint32_t mask;  // 48
};

// src: reasoned name. What is tested against the mask.
struct MaskedThing {
    char unk00[8];
    uint32_t bits;  // 08
};

// src: reasoned name. Whether the thing has any of the record's mask bits.
bool CombatBlackboard_CheckFlag(const Record* record, const MaskedThing* thing)
{
    if (thing && (thing->bits & record->mask) > 0) {
        return true;
    }
    return false;
}
}   // namespace ns_CombatBlackboard_CheckFlag

// @f4 0x140885840
namespace ns_CombatMovementRequest_Clear {
// Does nothing (an empty override or callback).
void CombatMovementRequest_Clear()
{
}
}   // namespace ns_CombatMovementRequest_Clear

// @f4 0x140885850
namespace ns_CombatBehaviorContextMovementRequest_ClearRequest {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x140885850 (declaration types; members are read and written at byte offsets)

struct Vol_10_uint32_t
{
    uint8_t pad0[0x10];
    uint32_t volatile f;
};

bool CombatBehaviorContextMovementRequest_ClearRequest(uint8_t* self)
{
    uint32_t v0;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    t0 = *(uint64_t*)(self);
    if ((t0 != (uint64_t)0)) {
        if (((((uint32_t)((int32_t)((Vol_10_uint32_t*)((uint8_t*)(uint8_t*)t0))->f >> (int8_t)0x1d) & 7) - 2) <= 1)) {
            v0 = ((uint32_t)((int32_t)*(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x10) >> (int8_t)0x1d) & 7);
        } else {
            v0 = 3;
        }
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x10) = (*(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x10) & 0x1fffffff);
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x10) = (*(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x10) | (v0 << (uint8_t)0x1d));
        ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self)) + 0x38))(*(uint64_t*)(self));
    }
    t1 = *(uint64_t*)(self);
    if ((t1 != (uint64_t)0)) {
        *(uint64_t*)(self) = (uint64_t)0;
        r2 = _InterlockedExchangeAdd((long*)((uint8_t*)(uint8_t*)t1 + 0x8), -1);
        if ((((uint32_t)r2 - 1) == 0)) {
            ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))(t1);
        }
    }
    return false;
}
}   // namespace ns_CombatBehaviorContextMovementRequest_ClearRequest

// @f4 0x1408858d0
namespace ns_BSTDerivedCreator_Create_CombatBehaviorMovementRequest {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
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

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile NiRefObject_ms_uiObjects;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

// A counted pointer to a NiRefObject.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T>
struct NiPointer {
    NiPointer() : object(0) {}

    T* object;
};

// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// The base of this kind of combat object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatMovementRequest : public CombatObjectBase {
public:
    CombatMovementRequest() : flags(0) {}
    virtual ~CombatMovementRequest();

    uint32_t flags;
};

// A combat movement request to follow an actor.  src: RTTI (vtable name); layout src: reasoned
class CombatMovementRequestFollowActor : public CombatMovementRequest {
public:
    CombatMovementRequestFollowActor()
    {
    }
    ~CombatMovementRequestFollowActor();

    NiPointer<void> actor;
    NiPointer<void> path;
    Counter state;
};

// Allocates and constructs a new CombatMovementRequestFollowActor.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatMovementRequestFollowActor, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().Allocate(0x30, 0, false);  // sizeof(CombatMovementRequestFollowActor)
    return memory ? new (memory) CombatMovementRequestFollowActor : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatBehaviorMovementRequest

// @f4 0x140885960
namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorMovementRequest {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy_CombatBehaviorMovementRequest(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy_CombatBehaviorMovementRequest(DeletableObject* object) const
{
    delete object;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorMovementRequest

// @f4 0x140885980
namespace ns_CombatBehaviorContext_CombatBehaviorContextMovementRequest_Enter {
// Does nothing (an empty override or callback).
void CombatBehaviorContext_CombatBehaviorContextMovementRequest_Enter()
{
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextMovementRequest_Enter

// @f4 0x140885990
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorMovementRequest {
// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is CombatBehaviorTreeNode_ctor.
class CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor
{
public:
    CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor();

    char pad08[0x28 - 0x8];
};

class CombatBlackboardFlag
{
};

class CombatBlackboard
{
};

struct NodeContext
{
    char pad[0x148];
    int state;
};

CombatBlackboard* CombatBehaviorController_GetCurrentCombatBlackboard();
void CombatBehaviorThread_Descend_u_int(NodeContext* ctx, int arg);
void CombatBehaviorThread_Ascend_void(NodeContext* ctx);

template <class Context, class Function, class Argument>
class CombatBehaviorMemberFunc1
{
public:
    Function function;
    Argument argument;
};

template <class Expression>
class CombatBehaviorExpression
{
public:
    Expression expression;
};

template <class Expression>
class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor
{
public:
    CombatBehaviorTreeConditionalNode(const Expression& expression, bool negate);
    virtual ~CombatBehaviorTreeConditionalNode();
    virtual void Slot1();
    virtual void Enter(NodeContext* ctx);

    Expression expression;   // 0x28
    bool negate;             // 0x38
};

typedef CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(const CombatBlackboardFlag*) const, const CombatBlackboardFlag*> > FlagExpression;

template <>
void CombatBehaviorTreeConditionalNode<FlagExpression>::Enter(NodeContext* ctx)
{
    CombatBlackboard* bb = CombatBehaviorController_GetCurrentCombatBlackboard();
    if ((bb->*expression.expression.function)(expression.expression.argument)) {
        CombatBehaviorThread_Descend_u_int(ctx, 0);
        return;
    }
    if (negate)
        ctx->state = 1;
    CombatBehaviorThread_Ascend_void(ctx);
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorMovementRequest

// @f4 0x140885ab0
namespace ns_CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorMovementRequest {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x28];
	Member28_Object k28;
	unsigned int u30;
};

void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void CombatBehaviorAcquireResource_ctor_BSFixedString_u_int_CombatFlagsT_int(unsigned __int64, void*, unsigned int, unsigned int);
void CombatBehaviorAcquireResource_Enter(unsigned __int64);

void CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorMovementRequest(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apArg1->uc + 0x18;
	CombatBehaviorStack_CheckBuffer(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	unsigned __int64 v2 = (unsigned __int64)v1 + apArg1->u0;
	if ((v2))
	{
	CombatBehaviorAcquireResource_ctor_BSFixedString_u_int_CombatFlagsT_int(v2, &apThis->k28, apThis->u30, 0);
	}
	CombatBehaviorAcquireResource_Enter((unsigned __int64)apArg1->u120 + apArg1->u0);
}
}   // namespace ns_CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorMovementRequest

// @f4 0x140885b10
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorMovementRequest_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorMovementRequest_Enter(void* self);

struct Target {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_CombatBehaviorMovementRequest_Enter(void* unused_rcx, Target* self)
{
    uint32_t newSize = self->size + 8;
    CombatBehaviorStack_CheckBuffer(self, newSize);
    uint32_t oldSize = self->size;
    self->size = newSize;
    uint8_t* slot = self->data + oldSize;
    if (slot != nullptr) {
        *reinterpret_cast<uint64_t*>(slot) = 0;
    }
    void* tail = self->data + self->unk120;
    CombatBehaviorMovementRequest_Enter(tail);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorMovementRequest_Enter

// @f4 0x140885b60
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorWaitForMovementRequest_Enter {
struct Stream
{
    uint8_t* data;              // 0x00
    char pad08[4];
    uint32_t size;              // 0x0c
    char pad10[0x120 - 0x10];
    uint32_t headerOffset;      // 0x120
};

struct Chunk
{
    char pad00;
    char body[3];               // 0x01
    uint32_t type;              // 0x04
};

struct ThreadCtx
{
    char pad00[0x150];
    uint32_t flags;             // 0x150
};

extern __declspec(thread) ThreadCtx* CombatBehaviorController_pCurrentThread;

void CombatBehaviorStack_CheckBuffer(Stream* stream, uint32_t newSize);
void CombatBehaviorEventSink_ctor_CombatBehaviorMovementRequest(void* chunk) throw();

class CombatBehaviorWaitForMovementRequest;

template <class Behavior>
class CombatBehaviorTreeNodeObject
{
public:
    virtual void v0() {}
    virtual void v1() {}
    virtual void Enter(Stream* stream);
};

template <class Behavior>
void CombatBehaviorTreeNodeObject<Behavior>::Enter(Stream* stream)
{
    uint32_t newSize = stream->size + 8;
    CombatBehaviorStack_CheckBuffer(stream, newSize);
    uint32_t oldSize = stream->size;
    stream->size = newSize;
    Chunk* chunk = (Chunk*)(stream->data + oldSize);
    if (chunk)
    {
        CombatBehaviorEventSink_ctor_CombatBehaviorMovementRequest(chunk->body);
        chunk->type = 3;
    }
    *(uint32_t*)(stream->data + stream->headerOffset + 4) |= 4;
    CombatBehaviorController_pCurrentThread->flags |= 1;
}

template class CombatBehaviorTreeNodeObject<CombatBehaviorWaitForMovementRequest>;
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorWaitForMovementRequest_Enter

// @f4 0x140885c10
namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorMovementRequest {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_u_int(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    void* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
};

// The context CombatBehaviorContextMovementRequest behaviors run in.  src: RTTI
class CombatBehaviorContextMovementRequest {
public:
    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
    // Nothing to do here for this context.  src: reasoned
    void Update() {}
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Saves the thread's context and makes the newest stack object the context. The context starts; unless that changed
// the thread's node, it updates once and the thread enters the first child.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextMovementRequest* context = object.Get<CombatBehaviorContextMovementRequest>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->CombatBehaviorThread_Descend_u_int(0);
        }
    }
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorMovementRequest

// @f4 0x140885c90
namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatPtr_CombatMovementRequestEvent {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void AutoSetCurrentCombatBehaviorThread_ctor(ObjectCallGuard* guard, void* target);  // takes the guard
void AutoSetCurrentCombatBehaviorThread_dtor(ObjectCallGuard* guard);                // releases the guard
void* CombatPtr_GetObjectA(void* owner);                          // the object to call
void CombatBehaviorWaitForMovementRequest_ProcessEvent(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct GuardedCallOwner {
    void* target;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void CombatBehaviorEventSink_EvalBehaviorFunction_CombatPtr_CombatMovementRequestEvent(GuardedCallOwner* owner, void* argument)
{
    ObjectCallGuard guard;
    AutoSetCurrentCombatBehaviorThread_ctor(&guard, owner->target);
    CombatBehaviorWaitForMovementRequest_ProcessEvent(CombatPtr_GetObjectA(owner), argument);
    AutoSetCurrentCombatBehaviorThread_dtor(&guard);
}
}   // namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatPtr_CombatMovementRequestEvent

// @f4 0x140885ce0
namespace ns_CombatBehaviorTreeCreateContextNode_Exit_CombatBehaviorMovementRequest {
class CombatBehaviorContextBase;
class CombatBehaviorTreeNode;
template <class T, class Base> class CombatBehaviorStaticBlackboardBase;

class CombatBehaviorContextMovementRequest
{
public:
    bool ClearRequest();
    ~CombatBehaviorContextMovementRequest();
};

template <class T>
class CombatStaticBlackboardMemberArray
{
public:
    char pad00[0x18];
    uint32_t uiSize;            // 0x18
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

class CombatBehaviorStack
{
public:
    template <class T>
    void Pop(T& arValue)
    {
        const T* p = (const T*)(pBuffer + (uint32_t)(uiSize - sizeof(T)));
        arValue = *p;
        uiSize -= sizeof(T);
    }

    template <class T>
    void Deallocate()
    {
        uint32_t size = ((BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> > >::QInstance().uiSize + 3) & ~3u) + 8;
        ((T*)(pBuffer + (uiSize - size)))->~T();
        uiSize -= (size + 3) & ~3u;
    }

    unsigned char* pBuffer;     // 0x00
    uint32_t uiBufferSize;      // 0x08
    uint32_t uiSize;            // 0x0c
};

// BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
struct StackFrameArray_140885ce0
{
    typedef BSTTuple<const CombatBehaviorTreeNode*, unsigned int> Frame;

    Frame* GetData() const { return (uiCapacity & 0x80000000) ? (Frame*)&pHeap : pHeap; }

    uint32_t uiCapacity;        // 0x00 (flag 0x80000000: local storage)
    uint32_t pad04;
    Frame* pHeap;               // 0x08 (or the first local element)
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        template <class T>
        T* Get() const
        {
            return (T*)(pThread->Stack.pBuffer + pThread->StackFrameArray.GetData()[uiFrame].second);
        }

        CombatBehaviorThread* pThread;  // 0x00
        uint32_t uiFrame;               // 0x08
    };

    CombatBehaviorStack Stack;                  // 0x000
    StackFrameArray_140885ce0 StackFrameArray;  // 0x010
    char pad020[0x128 - 0x20];
    ObjectPtr ContextPtr;                       // 0x128
};

class CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    char pad08[0x28 - 0x8];
};

template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

// src: PC_PDB_2019 0x140885ce0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorThread::ObjectPtr contextPtr;
    apThread->Stack.Pop(contextPtr);
    apThread->ContextPtr.Get<CombatBehaviorContextMovementRequest>()->ClearRequest();
    apThread->Stack.Deallocate<CombatBehaviorContextMovementRequest>();
    apThread->ContextPtr = contextPtr;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Exit_CombatBehaviorMovementRequest

// @f4 0x140885d90
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_Exit {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void CombatBehaviorAcquireResource_Exit(void* entry);  // called on the marked entry
void CombatBehaviorAcquireResource_dtor(void* entry);  // destroys one 0x18-byte entry

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Handles the marked
// entry, then destroys the top 0x18-byte entry and pops it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_Exit(void* owner, EntryByteStack* stack)
{
    CombatBehaviorAcquireResource_Exit(stack->data + stack->markOffset);
    CombatBehaviorAcquireResource_dtor(stack->data + (stack->top - 0x18));
    stack->top -= 0x18;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_Exit

// @f4 0x140885dc0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_Exit {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorMovementRequest {
public:
    // The data it keeps on the behavior stack (8 bytes).  src: reasoned
    struct Context {
        NiPointer<NiRefObject> object00;
    };

    // CombatBehaviorMovementRequest::Exit  // src: modding community (Buffout 4 PDB)
    void Exit();
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementRequest>::Exit(CombatBehaviorThread* thread)
{
    thread->GetObject<CombatBehaviorMovementRequest>()->Exit();
    CombatBehaviorStack& stack = thread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorMovementRequest::Context) + 3) & ~3u;
    CombatBehaviorMovementRequest::Context* context = reinterpret_cast<CombatBehaviorMovementRequest::Context*>(stack.buffer + (stack.size - popped));
    context->~Context();
    stack.size -= popped;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_Exit

// @f4 0x140885e00
namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorMovementRequest {
// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct EntryByteStackTop {
    char* data;      // 00
    uint32_t unk08;  // 08
    uint32_t top;    // 0C  byte offset past the top entry
};

void CombatBehaviorWaitForMovementRequest_scalar_deleting_dtor(void* entry, uint32_t unk);  // destroys one 0x8-byte entry

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Destroys the top 0x8-byte entry and pops it.
void CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorMovementRequest(void* owner, EntryByteStackTop* stack)
{
    CombatBehaviorWaitForMovementRequest_scalar_deleting_dtor(stack->data + (stack->top - 0x8), 0);
    stack->top -= 0x8;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorMovementRequest

// @f4 0x140885e30
namespace ns_CombatBehaviorContext_CombatBehaviorContextMovementRequest_Fail {
struct ScrapStackEntry
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry* heap;
        ScrapStackEntry local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray entries; // 010
};

__declspec(thread) extern ScrapStack* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(ScrapStack* stack, bool flag);
void CombatBehaviorThread_Ascend_void(ScrapStack* stack);
void CombatBehaviorThread_Abort(ScrapStack* stack);

void CombatBehaviorContext_CombatBehaviorContextMovementRequest_Fail(void* address)
{
    ScrapStack* stack = CombatBehaviorController_pCurrentThread;
    unsigned int index = stack->entries.size - 1;
    if (stack->base + stack->entries[index].offset == address)
    {
        CombatBehaviorThread_SetFailed(stack, true);
        CombatBehaviorThread_Ascend_void(stack);
    }
    else
    {
        CombatBehaviorThread_Abort(stack);
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextMovementRequest_Fail

// @f4 0x140885ea0
namespace ns_FindCombatBlackboardMember {
// src: reasoned name. An object with a pointer at +0x8.
struct KeyAt8 {
    char unk00[0x8];
    void* key;  // 8
};

// src: reasoned name (one instance of a comparison template). Whether the object's pointer at +0x8 is the one
// the handle holds.
bool FindCombatBlackboardMember(const KeyAt8* object, void* const* key)
{
    return object->key == *key;
}
}   // namespace ns_FindCombatBlackboardMember

// @f4 0x140885eb0
namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorMovementRequest {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FindCombatBlackboardMember(Entry* entry, void* key);

Entry* CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorMovementRequest(EntryArray* array, void* key)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        Entry** entries = static_cast<Entry**>(array->storage.data);
        if (FindCombatBlackboardMember(entries[i], key)) {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Entry**>(array->storage.data)[found] : 0;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorMovementRequest

// @f4 0x140885f30
namespace ns_CombatBehaviorAccessors_Finish {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

void CombatBehaviorThread_SetFailed(ThreadState* state, bool flag);  // the first step
void CombatBehaviorThread_Ascend_void(ThreadState* state);  // the second step

// src: reasoned name (one instance of a template). Runs both steps on this thread's state object, the first with
// the flag.
void CombatBehaviorAccessors_Finish(bool flag)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    CombatBehaviorThread_SetFailed(state, flag);
    CombatBehaviorThread_Ascend_void(state);
}
}   // namespace ns_CombatBehaviorAccessors_Finish

// @f4 0x140885fb0
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorMovementRequest {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_5;
extern unsigned char CombatBehaviorTreeConditionalNode_type_5[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMovementRequest();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorMovementRequest()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_5 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_5 = CombatBehaviorTreeConditionalNode_local_static_guard_5 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_5, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMovementRequest);
    }
    return CombatBehaviorTreeConditionalNode_type_5;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorMovementRequest

// @f4 0x142a71360
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMovementRequest {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMovementRequest();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMovementRequest() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMovementRequest);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMovementRequest

// @f4 0x142a71390
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorMovementRequest {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorMovementRequest()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorMovementRequest

// @f4 0x142a713a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMovementRequest {
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMovementRequest();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMovementRequest()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMovementRequest);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMovementRequest

// @f4 0x142a713b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMovementRequest_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMovementRequest_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMovementRequest_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMovementRequest_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMovementRequest_2

// @f4 0x142a713c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMovementRequest_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMovementRequest_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMovementRequest_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMovementRequest_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMovementRequest_3

// @f4 0x142a713d0
namespace ns_init_CombatEventT_CombatMovementRequestEvent_uiEventID_CombatBehaviorMovementRequest {
extern uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern uint32_t CombatEventT_CombatMovementRequestEvent_uiEventID;

void init_CombatEventT_CombatMovementRequestEvent_uiEventID_CombatBehaviorMovementRequest()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatMovementRequestEvent_uiEventID = value;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value + 1;
}
}   // namespace ns_init_CombatEventT_CombatMovementRequestEvent_uiEventID_CombatBehaviorMovementRequest

// @f4 0x142a713f0
namespace ns_init_CombatBlackboardDisableMovementRequestFlag {
extern unsigned char CombatBlackboardDisableMovementRequestFlag[];
void CombatBlackboardFlag_ctor(void*, const char*, int);
void atexit_atonexit(void (*)());
void atexit_CombatBlackboardDisableMovementRequestFlag();

void init_CombatBlackboardDisableMovementRequestFlag()
{
    CombatBlackboardFlag_ctor(CombatBlackboardDisableMovementRequestFlag, "Disable Movement Request", 3);
    atexit_atonexit(atexit_CombatBlackboardDisableMovementRequestFlag);
}
}   // namespace ns_init_CombatBlackboardDisableMovementRequestFlag

// @f4 0x142a71420
namespace ns_init_DEG_15_CombatBehaviorMovementRequest {
extern float DEG_1_CombatBehaviorMovementRequest;
extern float real_41700000;
extern float DEG_15_CombatBehaviorMovementRequest;

void init_DEG_15_CombatBehaviorMovementRequest()
{
	DEG_15_CombatBehaviorMovementRequest = real_41700000 * DEG_1_CombatBehaviorMovementRequest;
}
}   // namespace ns_init_DEG_15_CombatBehaviorMovementRequest

// @f4 0x142a71440
namespace ns_init_DEG_1_CombatBehaviorMovementRequest {
extern float DEG_TO_RAD_CombatBehaviorMovementRequest;
extern float DEG_1_CombatBehaviorMovementRequest;

void init_DEG_1_CombatBehaviorMovementRequest()
{
    DEG_1_CombatBehaviorMovementRequest = DEG_TO_RAD_CombatBehaviorMovementRequest;
}
}   // namespace ns_init_DEG_1_CombatBehaviorMovementRequest

// @f4 0x142a71460
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorMovementRequest {
extern unsigned char EmptyIdentifierSC_CombatBehaviorMovementRequest[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorMovementRequest()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_CombatBehaviorMovementRequest, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorMovementRequest

// @f4 0x142a71470
namespace ns_init_MovementRequestTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeMovementRequest {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeMovementRequest MovementRequestTree;
// vtable of CombatBehaviorTreeMovementRequest (src: RTTI)
extern const void* const CombatBehaviorTreeMovementRequest_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_MovementRequestTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "MovementRequest": dynamic initializer of the global CombatBehaviorTreeMovementRequest
void InitCombatBehaviorTreeMovementRequest()
{
    CombatBehaviorTree_ctor(&MovementRequestTree, "MovementRequest");
    MovementRequestTree.vtable = CombatBehaviorTreeMovementRequest_vftable;
    atexit_atonexit(atexit_MovementRequestTree);
}
}   // namespace ns_init_MovementRequestTree

// @f4 0x142a714b0
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorMovementRequest {
extern float fHk2BSScaleSC_CombatBehaviorMovementRequest;
extern float fBS2HkScaleSC_CombatBehaviorMovementRequest;

float init_bhkConvert_fBS2HkScaleSC_CombatBehaviorMovementRequest()
{
    fBS2HkScaleSC_CombatBehaviorMovementRequest = 1.0f / fHk2BSScaleSC_CombatBehaviorMovementRequest;
    return 1.0f / fHk2BSScaleSC_CombatBehaviorMovementRequest;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorMovementRequest

// @f4 0x142a714d0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorMovementRequest {
extern float DEG_15_CombatBehaviorMovementRequest;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorMovementRequest;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorMovementRequest()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorMovementRequest = DEG_15_CombatBehaviorMovementRequest;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorMovementRequest

// @f4 0x142a714f0
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorMovementRequest {
extern float DEG_1_CombatBehaviorMovementRequest;
extern float fSmallAngleS_CombatBehaviorMovementRequest;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorMovementRequest()
{
    fSmallAngleS_CombatBehaviorMovementRequest = DEG_1_CombatBehaviorMovementRequest;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorMovementRequest

// @f4 0x142a71510
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorMovementRequest {
extern float DEG_1_CombatBehaviorMovementRequest;
extern float fSmallAngleSpeedS_CombatBehaviorMovementRequest;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorMovementRequest()
{
    fSmallAngleSpeedS_CombatBehaviorMovementRequest = DEG_1_CombatBehaviorMovementRequest;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorMovementRequest

// @f4 0x142a71530
namespace ns_init_registerCombatMovementRequestFollowActor {
extern unsigned char registerCombatMovementRequestFollowActor[];
void AutoRegisterCombatObject_CombatMovementRequestFollowActor_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_registerCombatMovementRequestFollowActor();

void init_registerCombatMovementRequestFollowActor()
{
    AutoRegisterCombatObject_CombatMovementRequestFollowActor_ctor(registerCombatMovementRequestFollowActor);
    atexit_atonexit(atexit_registerCombatMovementRequestFollowActor);
}
}   // namespace ns_init_registerCombatMovementRequestFollowActor

// @f4 0x142a71550
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorMovementRequest {
extern float fBS2HkScaleSC_CombatBehaviorMovementRequest;
extern float vBS2HkScaleSC_CombatBehaviorMovementRequest;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorMovementRequest;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorMovementRequest;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorMovementRequest()
{
	vBS2HkScaleSC_CombatBehaviorMovementRequest = fBS2HkScaleSC_CombatBehaviorMovementRequest;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorMovementRequest = fBS2HkScaleSC_CombatBehaviorMovementRequest;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorMovementRequest = fBS2HkScaleSC_CombatBehaviorMovementRequest;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorMovementRequest

// @f4 0x142a71580
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorMovementRequest {
extern float fHk2BSScaleSC_CombatBehaviorMovementRequest;
extern float vHk2BSScaleSC_CombatBehaviorMovementRequest;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorMovementRequest;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorMovementRequest;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorMovementRequest()
{
	vHk2BSScaleSC_CombatBehaviorMovementRequest = fHk2BSScaleSC_CombatBehaviorMovementRequest;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorMovementRequest = fHk2BSScaleSC_CombatBehaviorMovementRequest;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorMovementRequest = fHk2BSScaleSC_CombatBehaviorMovementRequest;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorMovementRequest

// @f4 0x142bc50d0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMovementRequest {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMovementRequest

// @f4 0x142bc5130
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMovementRequest {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMovementRequest()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMovementRequest

// @f4 0x142bc5140
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMovementRequest_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMovementRequest_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMovementRequest_2

// @f4 0x142bc5150
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMovementRequest_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMovementRequest_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMovementRequest_3

// @f4 0x142bc5160
namespace ns_atexit_CombatBlackboardDisableMovementRequestFlag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBlackboardDisableMovementRequestFlag;
void BSFixedString_dtor(void *object);

void atexit_CombatBlackboardDisableMovementRequestFlag() { BSFixedString_dtor(&CombatBlackboardDisableMovementRequestFlag); }
}   // namespace ns_atexit_CombatBlackboardDisableMovementRequestFlag

// @f4 0x142bc5170
namespace ns_atexit_MovementRequestTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MovementRequestTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_MovementRequestTree() { CombatBehaviorTree_dtor(&MovementRequestTree); }
}   // namespace ns_atexit_MovementRequestTree

// @f4 0x142bc5180
namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorMovementRequest {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSTSingletonImplicit_instance_20;
void BSTArray_DestructItems_CombatBehaviorChargingMovement_2(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSTSingletonImplicit_instance_CombatBehaviorMovementRequest()
{
    if (BSTSingletonImplicit_instance_20.heap.data) {
        BSTArray_DestructItems_CombatBehaviorChargingMovement_2(&BSTSingletonImplicit_instance_20, 0, BSTSingletonImplicit_instance_20.base.size);
        BSTSingletonImplicit_instance_20.heap.Deallocate();
        BSTSingletonImplicit_instance_20.base.size = 0;
    }
    BSTArrayBase_dtor(&BSTSingletonImplicit_instance_20.base);
    BSTArrayHeapAllocator_dtor(&BSTSingletonImplicit_instance_20.heap);
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorMovementRequest

// @f4 0x142bc51e0
namespace ns_atexit_registerCombatMovementRequestFollowActor {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatMovementRequestFollowActor;

void atexit_registerCombatMovementRequestFollowActor()
{
    registerCombatMovementRequestFollowActor = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMovementRequestFollowActor

// @f4 0x142bc51f0
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMovementRequest {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_5;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMovementRequest() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_5); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMovementRequest

// @f4 0x142bc5200
namespace ns_atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorMovementRequest {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeEvaluateFunction_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorMovementRequest() { BSFixedString_dtor(&CombatBehaviorTreeNodeEvaluateFunction_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorMovementRequest

// @f4 0x142bc5210
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_17;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_17); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest

// @f4 0x142bc5220
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_18;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest_2() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_18); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest_2

// @f4 0x142bc5230
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest_3 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_16;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest_3() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_16); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest_3
