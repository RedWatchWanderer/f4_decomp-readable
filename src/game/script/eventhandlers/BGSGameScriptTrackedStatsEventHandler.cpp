// Functions of game/script/eventhandlers/BGSGameScriptTrackedStatsEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <cstring>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <string.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141474910
namespace ns_GameScript_TrackedStatsEventHandler_ctor {
// src: PC_PDB_2019 0x141474910
extern void* BSTScatterTableKernel_deadbeef_StatsEventList; // scatter table sentinel (0xdeadbeef)

class BSIntrusiveRefCounted
{
public:
    volatile long iRefCount;
};

namespace BSScript {
class IVirtualMachine : public BSIntrusiveRefCounted
{
public:
    virtual ~IVirtualMachine();
};
}

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        T* pNew = rhs.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                _InterlockedIncrement(&pNew->iRefCount);
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* pPtr;
};

class GameVM
{
public:
    char pad[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;
};
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM; // GameVM::pinstanceS

struct TESTrackedStatsEvent;
namespace BSEventNotifyControl { enum Type { kContinue }; }
template <class Event> class BSTEventSource;

template <class Event> class __declspec(novtable) BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl::Type ProcessEvent(const Event& arEvent, BSTEventSource<Event>* apSource) = 0;
};

struct BSTSingletonSDMOpStaticBuffer {};
namespace GameScript { class TrackedStatsEventHandler; }
extern GameScript::TrackedStatsEventHandler* BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler; // pinstanceS

template <class T, class Buffer> class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler = static_cast<T*>(this); }
    char cPad;
};

struct LocalBSSpinLock
{
    volatile unsigned int uiOwningThread;
    volatile unsigned int uiLockCount;
    LocalBSSpinLock() : uiOwningThread(0), uiLockCount(0) {}
};

struct ScatterTable
{
    char pad00[0x0c];
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    void* pSentinel;
    void* pAllocator;
    void* pEntries;
    ScatterTable() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(&BSTScatterTableKernel_deadbeef_StatsEventList), pEntries(0) {}
};

namespace GameScript {

class TrackedStatsEventHandler : public BSTEventSink<TESTrackedStatsEvent>, public BSTSingletonSDM<TrackedStatsEventHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    TrackedStatsEventHandler();
    virtual BSEventNotifyControl::Type ProcessEvent(const TESTrackedStatsEvent& arEvent, BSTEventSource<TESTrackedStatsEvent>* apSource);

    BSTSmartPointer<BSScript::IVirtualMachine> spVM; // +0x10
    LocalBSSpinLock kLock;                      // +0x18
    ScatterTable kTable;                   // +0x20
};

TrackedStatsEventHandler::TrackedStatsEventHandler()
{
    spVM = BSTSingletonSDMBase_pinstanceS_GameVM->spVM;
}

}
}   // namespace ns_GameScript_TrackedStatsEventHandler_ctor

// @f4 0x1414749b0
namespace ns_GameScript_TrackedStatsEventHandler_dtor {
struct ScriptVM;
struct StatBindings;
struct StatBinding;
typedef void (*ReleaseStatBinding)(StatBinding*, void**);

struct RefCounted
{
    virtual ~RefCounted();
    long referenceCount;
};

struct TrackedStatsEventHandler
{
    const void* const* dispatch;
    ScriptVM* vm;
    RefCounted* listener;
    void* eventSource;
    void* subscription;

    StatBindings* Bindings()
    {
        const size_t bindingsOffset = 0x28;
        return reinterpret_cast<StatBindings*>(reinterpret_cast<unsigned char*>(this) + bindingsOffset);
    }
};

extern ScriptVM* BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler;
extern const void* const GameScript_TrackedStatsEventHandler_vftable[];
extern const void* const BSTEventSink_TESTrackedStatsEvent_vftable[];

void BSTScatterTableKernel_NoOpFunctor_StatsEventList_address(StatBinding* binding, void** payload);
void BSTScatterTableBase_KillTable_StatsEventList(StatBindings* bindings, ReleaseStatBinding release, bool freeStorage);

void GameScript_TrackedStatsEventHandler_dtor(TrackedStatsEventHandler* handler)
{
    handler->dispatch = GameScript_TrackedStatsEventHandler_vftable;
    BSTScatterTableBase_KillTable_StatsEventList(handler->Bindings(), BSTScatterTableKernel_NoOpFunctor_StatsEventList_address, true);

    RefCounted* listener = handler->listener;
    if (listener && _InterlockedDecrement(&listener->referenceCount) == 0)
        delete listener;

    handler->dispatch = BSTEventSink_TESTrackedStatsEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler = 0;
}
}   // namespace ns_GameScript_TrackedStatsEventHandler_dtor

// @f4 0x141474a10
namespace ns_GameScript_TrackedStatsEventHandler_RegisterForAllGameEvents {
void TESObjectREFR_Events_RegisterForTrackedStatsEvent();

void GameScript_TrackedStatsEventHandler_RegisterForAllGameEvents(void)
{
    TESObjectREFR_Events_RegisterForTrackedStatsEvent();
    return;
}
}   // namespace ns_GameScript_TrackedStatsEventHandler_RegisterForAllGameEvents

// @f4 0x141474a20
namespace ns_GameScript_TrackedStatsEventHandler_UnregisterForAllGameEvents {
void TESObjectREFR_Events_UnregisterForTrackedStatsEvent();

void GameScript_TrackedStatsEventHandler_UnregisterForAllGameEvents(void)
{
    TESObjectREFR_Events_UnregisterForTrackedStatsEvent();
    return;
}
}   // namespace ns_GameScript_TrackedStatsEventHandler_UnregisterForAllGameEvents

// @f4 0x141474a30
namespace ns_GameScript_TrackedStatsEventHandler_DropAllRunningData {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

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

void BSTScatterTableKernel_NoOpFunctor_StatsEventList();   // callback passed to the table

struct Owner
{
    struct Table
    {
        void BSTScatterTableBase_KillTable_StatsEventList(void (*callback)(), void* argument) throw();
    };

    void GameScript_TrackedStatsEventHandler_DropAllRunningData();

    void* vtable;                   // 0x00
    char pad08[0x18 - 0x8];
    BSSpinLock lock;                // 0x18
    char pad20[0x28 - 0x20];
    Table table;                    // 0x28
};

// Under the lock and memory context 0x12, runs the table's BSTScatterTableBase_KillTable_StatsEventList with the BSTScatterTableKernel_NoOpFunctor_StatsEventList callback.
void Owner::GameScript_TrackedStatsEventHandler_DropAllRunningData()
{
    ScopedMemoryContext memoryContext(0x12);
    BSAutoLock guard(&lock);
    table.BSTScatterTableBase_KillTable_StatsEventList(BSTScatterTableKernel_NoOpFunctor_StatsEventList, 0);
}
}   // namespace ns_GameScript_TrackedStatsEventHandler_DropAllRunningData

// @f4 0x141474ad0
namespace ns_GameScript_TrackedStatsEventHandler_SaveGame {
extern "C" {
bool __fastcall GameScript_SaveMap_StatsEventList(const void* map, const void* cmp, const void* keyFn, const void* saveLoad, const void* rw, void* storage);
}

class TrackedStatsEventHandler {
public:
    void* sink;
    uint64_t singleton;
    void* spVM;
    BSSpinLock TrackedStatsLock;
    uint64_t RegisteredObjects[6];

    bool __fastcall SaveGame(const void* aSaveLoadInterface, const void* aHandleReaderWriter, void* arStorage) const;
};

struct CompareFunctor {};

// src: PC_PDB_2019 0x141474ad0
bool __fastcall TrackedStatsEventHandler::SaveGame(const void* aSaveLoadInterface, const void* aHandleReaderWriter, void* arStorage) const {
    BSAutoLock<BSSpinLock> guard((BSSpinLock&)TrackedStatsLock);
    CompareFunctor compareFunctor;
    void* saveKeyFunctor = arStorage;
    return GameScript_SaveMap_StatsEventList(RegisteredObjects, &compareFunctor, &saveKeyFunctor, aSaveLoadInterface, aHandleReaderWriter, arStorage);
}
}   // namespace ns_GameScript_TrackedStatsEventHandler_SaveGame

// @f4 0x141474c60
namespace ns_GameScript_TrackedStatsEventHandler_RegisterObjForEvent {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* l) throw() : lock(l) { lock->Lock(); }
    ~BSAutoLock() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

class BSFixedString;
class BSTSmartPointerObject;

bool MiscStatManager_GetValue(const BSFixedString& name, int& value) throw();            // MiscStatManager::GetValue
void DispatchTrackedStatsEvent(const BSTSmartPointerObject* object, const BSFixedString& stat, int value, void* vm) throw();

struct AddLambda
{
    const BSTSmartPointerObject* object;
    int threshold;
};

struct StatsTable
{
    void GameScript_AddToMapAndCall_StatsEventList(const BSFixedString& stat, AddLambda* fn) throw();
};

namespace GameScript {

class TrackedStatsEventHandler
{
public:
    bool RegisterObjForEvent(const BSTSmartPointerObject& aspObject, const BSFixedString& aStat, int aThreshold);

    void* vtable;                   // 0x00
    char pad08[8];
    void* spVM;                     // 0x10
    BSSpinLock TrackedStatsLock;    // 0x18
    StatsTable RegisteredObjects;   // 0x20
};

// src: PC_PDB_2019 0x141474c60
bool TrackedStatsEventHandler::RegisterObjForEvent(const BSTSmartPointerObject& aspObject, const BSFixedString& aStat, int aThreshold)
{
    ScopedMemoryContext memoryContext(0x12);
    BSAutoLock guard(&TrackedStatsLock);
    int currentValue = 0;
    bool found = MiscStatManager_GetValue(aStat, currentValue);
    if (found) {
        if (currentValue >= aThreshold) {
            DispatchTrackedStatsEvent(&aspObject, aStat, currentValue, spVM);
        } else {
            AddLambda fn = { &aspObject, aThreshold };
            RegisteredObjects.GameScript_AddToMapAndCall_StatsEventList(aStat, &fn);
        }
    }
    return found;
}

}
}   // namespace ns_GameScript_TrackedStatsEventHandler_RegisterObjForEvent

// @f4 0x141474d50
namespace ns_GameScript_TrackedStatsEventHandler_UnregisterObjForEvent {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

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
    void GameScript_GetFromMapCallAndClear_lambda_f42dd066(void* arg, void* context) throw();
};

class Handler
{
public:
    void GameScript_TrackedStatsEventHandler_UnregisterObjForEvent(void* event, void* arg);

    void* vtable;
    char pad08[0x18 - 0x8];
    BSSpinLock lock;
    Table table;
};

void Handler::GameScript_TrackedStatsEventHandler_UnregisterObjForEvent(void* event, void* arg)
{
    ScopedMemoryContext memoryContext(0x12);
    BSAutoLock guard(&lock);
    void* context = event;
    table.GameScript_GetFromMapCallAndClear_lambda_f42dd066(arg, &context);
}
}   // namespace ns_GameScript_TrackedStatsEventHandler_UnregisterObjForEvent

// @f4 0x141474e00
namespace ns_GameScript_TrackedStatsEventHandler_UnregisterForAllStatEvents {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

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
    void BSTScatterTableBase_ConditionalRemoveImpl_StatsEventList(void** arg) throw();
};

struct Handler
{
    void GameScript_TrackedStatsEventHandler_UnregisterForAllStatEvents(void* source);

    void* vtable;                   // 0x00
    char pad08[0x18 - 0x8];
    BSSpinLock lock;                // 0x18
    char pad20[0x28 - 0x20];
    Table table;          // 0x28
};

void Handler::GameScript_TrackedStatsEventHandler_UnregisterForAllStatEvents(void* source)
{
    ScopedMemoryContext memoryContext(0x12);
    BSAutoLock guard(&lock);
    void* arg = source;
    table.BSTScatterTableBase_ConditionalRemoveImpl_StatsEventList(&arg);
}
}   // namespace ns_GameScript_TrackedStatsEventHandler_UnregisterForAllStatEvents

// @f4 0x141474ea0
namespace ns_GameScript_TrackedStatsEventHandler_ProcessEvent {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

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

namespace GameScript
{

struct TrackedStatsEvent;

// src: RTTI (class name)
class TrackedStatsEventHandler
{
public:
    struct Context
    {
        const TrackedStatsEvent* event;
        TrackedStatsEventHandler* handler;
    };

    struct Table
    {
        void GameScript_GetFromMapCallAndClear_lambda_a46d6316(const TrackedStatsEvent* event, Context* context) throw();
    };

    uint32_t ProcessEvent(const TrackedStatsEvent* event, void* source);

    void* vtable;                   // 0x00
    char pad08[0x18 - 0x8];
    BSSpinLock lock;                // 0x18
    Table table;                    // 0x20
};

// Virtual slot 1 (ProcessEvent): under the lock and memory context 0x12, hands the event to the tracked-stat table.
uint32_t TrackedStatsEventHandler::ProcessEvent(const TrackedStatsEvent* event, void* source)
{
    ScopedMemoryContext memoryContext(0x12);
    BSAutoLock guard(&lock);
    Context context = { event, this };
    table.GameScript_GetFromMapCallAndClear_lambda_a46d6316(event, &context);
    return 0;
}

}
}   // namespace ns_GameScript_TrackedStatsEventHandler_ProcessEvent

// @f4 0x141474f60
namespace ns_GameScript_TrackedStatsEventHandler_DumpEventInformationToLog {
struct BSString {
    char buf[0x40];
    char* data;
    uint32_t size;
    uint32_t cap;
};

struct Functor {
    void* vft;
    void** pArg;
    uint64_t f10;
};

struct Args {
    uint64_t a3;
    uint64_t a4;
    void* a5;
    BSString* str;
};

extern "C" {
extern void* str_s_7;
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_1a42f860_vftable;
void __fastcall BSStringT_char_64_FixedLengthMemoryManagementPol_SPrintF(BSString* s, void* fmt, void* a2);
void __fastcall BSScript_ICachedErrorMessage_ctor(Functor* fn);
void __fastcall BSFixedString_ctor(uint64_t* s);
void __fastcall BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* a5, Functor* fn, uint32_t z);
void __fastcall BSFixedString_dtor(uint64_t* s);
void __fastcall BSScript_ICachedErrorMessage_dtor(Functor* fn);
void __fastcall BSTScatterTableBase_ForEachImpl_lambda_0fa7dd75(void* map, Args* args);
}

class TrackedStatsEventHandler {
public:
    uint64_t f00[3];
    BSSpinLock lock;
    uint64_t f20;
    uint64_t map[4];

    void __fastcall DumpEventInformationToLog(void* a2, uint64_t a3, uint64_t a4, void* a5);
};

// src: PC_PDB_2019 0x141474f60
void __fastcall TrackedStatsEventHandler::DumpEventInformationToLog(void* a2, uint64_t a3, uint64_t a4, void* a5) {
    BSString str;
    str.data = 0;
    str.size = 0;
    BSStringT_char_64_FixedLengthMemoryManagementPol_SPrintF(&str, &str_s_7, a2);
    {
        void* argCopy = a2;
        Functor fn;
        BSScript_ICachedErrorMessage_ctor(&fn);
        fn.vft = &BSScript_Internal_CachedErrorMessageImpl_lambda_1a42f860_vftable;
        fn.pArg = &argCopy;
        BSFixedString_ctor(&fn.f10);
        BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(a5, &fn, 0);
        BSFixedString_dtor(&fn.f10);
        BSScript_ICachedErrorMessage_dtor(&fn);
    }
    BSAutoLock<BSSpinLock> guard(lock);
    Args args;
    args.a3 = a3;
    args.a4 = a4;
    args.a5 = a5;
    args.str = &str;
    BSTScatterTableBase_ForEachImpl_lambda_0fa7dd75(map, &args);
}
}   // namespace ns_GameScript_TrackedStatsEventHandler_DumpEventInformationToLog

// @f4 0x1414751b0
namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_1591a3a9_operator_call {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
void __fastcall BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(void* arr, uint32_t newSize);
void __fastcall BSScript_Variable_Cleanup(void* var);
void __fastcall BSScript_Variable_FromString(void* var, const void* str);
uint32_t __fastcall BSScript_TypeInfo_GetRawType(const void* var);
}

struct MemCtx {
    uint32_t saved;
    MemCtx(uint32_t ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemCtx() { etMemContextS = saved; }
};

struct TypeInfo {
    uint64_t raw;
    TypeInfo() {}
    TypeInfo(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable {
    TypeInfo type;
    uint64_t value;
    Variable() {}
    Variable(TypeInfo ty) : type(ty), value(0) {}
    ~Variable() { BSScript_Variable_Cleanup(this); }
    void Swap(Variable& other) {
        TypeInfo ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray {
    uint64_t pad;
    Variable* data;
};

struct Src {
    const void* f0;
    uint32_t f1;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x1414751b0
bool PackStruct(const Src& src, VarArray& outArr) {
    MemCtx ctx(0x12);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(&outArr, 2);
    {
        Variable tmp(TypeInfo(2));
        BSScript_Variable_FromString(&tmp, src.f0);
        tmp.Swap(outArr.data[0]);
    }
    {
        uint32_t v1 = src.f1;
        Variable tmp(TypeInfo(3));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 3) {
            tmp.value = v1;
        }
        tmp.Swap(outArr.data[1]);
    }
    return true;
}
}   // namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_1591a3a9_operator_call

// @f4 0x141475400
namespace ns_GameScript_Internal_StatsEventList_Unregister {
// src: reasoned layout: the container passed on sits at +8
struct Owner {
    void* unk00;   // 00
    char list[8];  // 08
};

void* BSTArray_ConditionalRemove_lambda_ef217828(void* list, void** item, bool flag);

// src: reasoned; passes the address of its second argument to BSTArray_ConditionalRemove_lambda_ef217828 for the list at +8. Name unknown.
void* GameScript_Internal_StatsEventList_Unregister(Owner* owner, void* item)
{
    void* local = item;
    return BSTArray_ConditionalRemove_lambda_ef217828(owner->list, &local, true);
}
}   // namespace ns_GameScript_Internal_StatsEventList_Unregister

// @f4 0x141475430
namespace ns_GameScript_Internal_StatsEventList_DispatchEvents {
// src: reasoned; a three-field item passed by reference
struct Item {
    void* first;   // 00
    int second;    // 08
    void* third;   // 10
    Item(void* first, int second, void* third) : first(first), second(second), third(third) {}
};

void* BSTArray_ConditionalRemove_lambda_1c5c8b85(void* list, const Item& item, bool flag);

struct Owner {
    void* unk00;   // 00
    char list[8];  // 08
};

// src: reasoned; adds an item built from the three values to the +8 list. Name unknown.
void* GameScript_Internal_StatsEventList_DispatchEvents(Owner* owner, void* first, int second, void* third)
{
    return BSTArray_ConditionalRemove_lambda_1c5c8b85(owner->list, Item(first, second, third), true);
}
}   // namespace ns_GameScript_Internal_StatsEventList_DispatchEvents

// @f4 0x141475460
namespace ns_GameScript_Internal_StatsEventList_Save {
namespace BSStorageDefs
{
    enum ErrorCode { kSuccess = 0 };
    struct StreamBuffer
    {
        char pad00[0x10];
        char* pCurrent;
    };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const void* apBuffer);

    template <class T>
    BSStorageDefs::ErrorCode WriteData(T aData)
    {
        BSStorageDefs::ErrorCode e;
        if (UseStreamBuffer && upStreamBuffer)
        {
            e = PrepareStreamBuffer(sizeof(T));
            if (e == BSStorageDefs::kSuccess)
            {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pCurrent) = aData;
                pBuffer->pCurrent += sizeof(T);
            }
        }
        else
        {
            e = Write(sizeof(T), &aData);
        }
        return e;
    }

    unsigned int uiRefCount;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);
};

namespace BSScript
{
    class IVMSaveLoadInterface { public: virtual ~IVMSaveLoadInterface(); };
    struct IHandleReaderWriter { virtual ~IHandleReaderWriter(); };
}

struct Entry
{
    void* pObject;
    int iValue;
};

namespace GameScript
{
namespace Internal
{
    struct SaveLambda
    {
        const BSScript::IVMSaveLoadInterface& aSaveLoadInterface;
        BSStorage& arStorage;
        bool& retVal;
        int BGSGameScriptTrackedStatsEventHandler_lambda_3bccc65c_operator_call(const Entry& e) const;
    };

    class StatsEventList
    {
    public:
        bool Save(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter&, BSStorage& arStorage) const;

        unsigned int uiRefCount;
        struct Array
        {
            Entry* data;
            unsigned int capacity;
            unsigned int pad;
            unsigned int size;
            const Entry* begin() const { return !size ? 0 : data; }
            const Entry* end() const { return !size ? 0 : data + size; }
        } Objects;
    };

    // src: PC_PDB_2019 0x141475460
    bool StatsEventList::Save(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter&, BSStorage& arStorage) const
    {
        bool retVal = arStorage.WriteData(Objects.size) == BSStorageDefs::kSuccess;
        SaveLambda f = { aSaveLoadInterface, arStorage, retVal };
        for (const Entry* it = Objects.begin(), *e = Objects.end(); it != e; ++it)
        {
            if (f.BGSGameScriptTrackedStatsEventHandler_lambda_3bccc65c_operator_call(*it) != 1)
                break;
        }
        return retVal;
    }
}
}
}   // namespace ns_GameScript_Internal_StatsEventList_Save

// @f4 0x141475550
namespace ns_GameScript_Internal_StatsEventList_SaveEmpty {
struct WriteBuffer
{
    uint8_t unknown000[0x10];
    int* writePointer;
};

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int unknown028(int count, int* value);

    uint8_t unknown008Bytes[0x8];
    WriteBuffer* buffer;
    uint8_t flag;
};

int BSStorage_PrepareStreamBuffer(Object* object, int count);

bool GameScript_Internal_StatsEventList_SaveEmpty(Object* object)
{
    int value = 0;
    if (object->flag == 0 || object->buffer == 0)
        return object->unknown028(4, &value) == 0;

    int result = BSStorage_PrepareStreamBuffer(object, 4);
    if (result == 0)
    {
        WriteBuffer* buffer = object->buffer;
        *buffer->writePointer = value;
        ++buffer->writePointer;
    }
    return result == 0;
}
}   // namespace ns_GameScript_Internal_StatsEventList_SaveEmpty

// @f4 0x141475890
namespace ns_GameScript_Internal_StatsEventList_DumpEventInformationToLog {
struct StatsEventList
{
    void* refCount;
    void* Objects;
    uint8_t pad10[0x8];
    int count;
};

struct Entry
{
    void* object;
    int value;
};

struct CachedErrorMessage
{
    void* vtable;
    void* capture;
    void* fixedString;
    void* linePrefix;
    void* event;
    Entry* entry;
    int value;
};

extern unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_cfe91902_vftable[];
void BSFixedString_ctor(void*);
void BSFixedString_dtor(void*);
int BSFixedString_QLength(void*);
void* BSScript_Object_GetHandle(void*);
void BSScript_ICachedErrorMessage_ctor(void*) throw();
void BSScript_ICachedErrorMessage_dtor(void*);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void*, void*, unsigned int);
bool BSScript_IsTypeOrParentType(void*, void*);

void GameScript_Internal_StatsEventList_DumpEventInformationToLog(StatsEventList* apThis, void* apLinePrefix, void* apEvent, void* aObject, void* aScriptName, void* arLogger)
{
    CachedErrorMessage msg;
    void* value = 0;
    void* value2 = 0;
    int count = apThis->count;
    int index = 0;
    if (count != 0)
    {
        value2 = apThis->Objects;
        index = count;
        value = (uint8_t*)value2 + (((unsigned __int64)(uint32_t)index) << 4);
    }
    Entry* cur = (Entry*)value2;
    if ((void*)cur != (void*)value)
    {
        do
        {
            if ((&cur->object)[0] != 0 && (void*)BSScript_Object_GetHandle(cur->object) == (void*)aObject)
            {
                if (BSFixedString_QLength(aScriptName) == 0 || (BSScript_IsTypeOrParentType(aScriptName, cur->object)) != false)
                {
                    int value5 = cur->value;
                    msg.linePrefix = apLinePrefix;
                    msg.event = apEvent;
                    msg.entry = cur;
                    msg.value = value5;
                    BSScript_ICachedErrorMessage_ctor(&msg);
                    msg.capture = &msg.linePrefix;
                    msg.vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_cfe91902_vftable;
                    BSFixedString_ctor(&msg.fixedString);
                    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(arLogger, &msg, 0);
                    BSFixedString_dtor(&msg.fixedString);
                    BSScript_ICachedErrorMessage_dtor(&msg);
                }
            }
            cur = (Entry*)((uint8_t*)cur + 16);
        } while (((void*)(cur)) != (void*)value);
    }
}
}   // namespace ns_GameScript_Internal_StatsEventList_DumpEventInformationToLog

// @f4 0x141475a50
namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_1c5c8b85_operator_call {
extern "C" void DispatchTrackedStatsEvent(void* self, void* data, uint32_t count, void* items);

struct BGSGameScriptTrackedStatsEventHandler_lambda_1c5c8b85_operator_call_Arg1 {
    void* data;
    uint32_t size;
    uint32_t pad0c;
    void* items;
};

struct BGSGameScriptTrackedStatsEventHandler_lambda_1c5c8b85_operator_call_Arg2 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t size;
};

extern "C" int BGSGameScriptTrackedStatsEventHandler_lambda_1c5c8b85_operator_call(BGSGameScriptTrackedStatsEventHandler_lambda_1c5c8b85_operator_call_Arg1* self, BGSGameScriptTrackedStatsEventHandler_lambda_1c5c8b85_operator_call_Arg2* other, uint8_t* out)
{
    int32_t a = static_cast<int32_t>(self->size);
    int32_t b = static_cast<int32_t>(other->size);
    uint8_t result = static_cast<uint8_t>(a >= b);
    *out = result;
    if (result != 0) {
        DispatchTrackedStatsEvent(other, self->data, self->size, self->items);
    }
    return 1;
}
}   // namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_1c5c8b85_operator_call

// @f4 0x141475ab0
namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_3bccc65c_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kNoError = 0
    };
}

struct BSStorageStream
{
    void* unk00;
    void* unk08;
    char* pWritePos;
};

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual BSStorageDefs::ErrorCode Write(uint64_t aNumBytes, const char* apBytes);

    template <class T>
    BSStorageDefs::ErrorCode WriteValue(T aValue)
    {
        BSStorageDefs::ErrorCode err;
        if (bUseStream && pStream)
        {
            err = PrepareStreamBuffer(sizeof(T));
            if (err == BSStorageDefs::kNoError)
            {
                BSStorageStream* pS = pStream;
                *(T*)pS->pWritePos = aValue;
                pS->pWritePos += sizeof(T);
            }
        }
        else
        {
            err = Write(sizeof(T), (const char*)&aValue);
        }
        return err;
    }

    void* unk08;
    BSStorageStream* pStream;
    bool bUseStream;

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t aNumBytes);
};

class TESForm;

namespace BSScript
{
    // Turns game objects into the handles the script save stores.
    class IHandleReaderWriter
    {
    public:
        virtual void v00();
        virtual void v08();
        virtual void v10();
        virtual void v18();
        virtual void v20();
        virtual void v28();
        virtual void v30();
        virtual void v38();
        virtual uint64_t GetHandle(const TESForm* apForm) const;
    };
}

// One tracked stat: the form and its value.
struct TrackedStatEntry
{
    const TESForm* pForm;
    uint32_t uiValue;
};

// The per-entry save lambda: writes the form's handle, then the value.
struct SaveTrackedStatFunctor
{
    const BSScript::IHandleReaderWriter& aHandleReaderWriter;
    BSStorage& arStorage;
    bool& bResult;

    BSContainer::ForEachResult BGSGameScriptTrackedStatsEventHandler_lambda_3bccc65c_operator_call(const TrackedStatEntry& aObj) const;
};

BSContainer::ForEachResult SaveTrackedStatFunctor::BGSGameScriptTrackedStatsEventHandler_lambda_3bccc65c_operator_call(const TrackedStatEntry& aObj) const
{
    bResult = arStorage.WriteValue(aHandleReaderWriter.GetHandle(aObj.pForm)) == BSStorageDefs::kNoError;
    bResult = bResult && arStorage.WriteValue(aObj.uiValue) == BSStorageDefs::kNoError;
    return bResult ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_3bccc65c_operator_call

// @f4 0x141475be0
namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_256019cf_operator_call {
extern "C" {
    extern const char str_Object_with_save_ID_0x_016I64X_is_missin_11[];
    extern const char str_empty[];
    void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* buf, const char* fmt, void* arg);
    void BSFixedString_operator_shl(void* dst, const char* s);
}

struct FmtBuf {
    char buf[0x400];
    const char* ptr;
    uint32_t f408;
    FmtBuf() : ptr(0), f408(0) {}
    const char* CStr() const { return ptr ? ptr : str_empty; }
};

// Formats the object tag string into a stack buffer and assigns the destination string.
// src: reasoned name
void FormatLabel(void*** a, void* dst) {
    FmtBuf b;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&b, str_Object_with_save_ID_0x_016I64X_is_missin_11, **a);
    BSFixedString_operator_shl(dst, b.CStr());
}
}   // namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_256019cf_operator_call

// @f4 0x141475c70
namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_cfe91902_operator_call {
namespace BSScript {
class Object;
}
void BGSGameScriptTrackedStatsEventHandler_lambda_cfe91902_operator_call(uint64_t *a1,uint8_t *a2);
namespace BSScript {
class Object {
public:
    void CastToString(char *, unsigned int, bool) const;
};
}

int BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(uint8_t *, char *, uint64_t, char *, uint64_t, uint32_t, ...);
uint8_t * BSFixedString_operator_shl(uint8_t *, char *);

void BGSGameScriptTrackedStatsEventHandler_lambda_cfe91902_operator_call(uint64_t *a1,uint8_t *a2)
{
    char *v1;
    struct { uint8_t f0[1024]; char *f1; uint32_t f2; } m_s818;
    char s408 [1024];

    ((BSScript::Object *)(*(uint8_t **)a1[2]))->CastToString(s408, 0x400, false);
    m_s818.f1 = (char *)0x0;
    m_s818.f2 = 0;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(m_s818.f0,"%s%s registered for tracked stat \"%s\" at threshold %d",*a1,s408, a1[1],*(uint32_t *)(a1 + 3));
    v1 = "";
    if (m_s818.f1 != (char *)0x0) {
        v1 = m_s818.f1;
    }
    BSFixedString_operator_shl(a2,v1);
    return;
}
}   // namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_cfe91902_operator_call

// @f4 0x141475d20
namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_968bfb38_operator_call {
const char* BSFixedString_QString(void*);

int BGSGameScriptTrackedStatsEventHandler_lambda_968bfb38_operator_call(void*, void* object, void* object2)
{
    return _stricmp(BSFixedString_QString(object), BSFixedString_QString(object2));
}
}   // namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_968bfb38_operator_call

// @f4 0x141475d60
namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_968bfb38_helper_func_cdecl {
const char* BSFixedString_QString(void*);

int BGSGameScriptTrackedStatsEventHandler_lambda_968bfb38_helper_func_cdecl(void* object, void* object2)
{
    return _stricmp(BSFixedString_QString(object), BSFixedString_QString(object2));
}
}   // namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_968bfb38_helper_func_cdecl

// @f4 0x141475dc0
namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_da361e62_operator_call {
class BSFixedString {
public:
    const char* QString() const;
    const char* m_data;
};

namespace BSStorageDefs {
    enum ErrorCode {
        kError_None = 0
    };
}

struct BSStorageStreamBuffer {
    char* m_start;
    size_t m_size;
    char* m_current;

    template <class T>
    void WriteValue(T aValue) {
        *reinterpret_cast<T*>(m_current) = aValue;
        m_current += sizeof(T);
    }
};

class BSStorage {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual BSStorageDefs::ErrorCode WriteRaw(size_t aLength, const void* apData);

    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue);

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t aSize);

    friend struct TrackedStatWriter;

public:
    uint64_t m_field08;
    BSStorageStreamBuffer* m_buffer;
    bool m_useBuffer;
};

struct TrackedStatWriter {
    BSStorage* m_storage;

    bool BGSGameScriptTrackedStatsEventHandler_lambda_da361e62_operator_call(const BSFixedString& aString) const;
};

bool TrackedStatWriter::BGSGameScriptTrackedStatsEventHandler_lambda_da361e62_operator_call(const BSFixedString& aString) const {
    const char* str = aString.QString();
    BSStorage* storage = m_storage;
    uint32_t length = str ? static_cast<uint32_t>(strlen(str)) : 0;
    BSStorageDefs::ErrorCode err;
    if (storage->m_useBuffer && storage->m_buffer) {
        err = storage->PrepareStreamBuffer(static_cast<size_t>(length) + sizeof(uint32_t));
        if (err == BSStorageDefs::kError_None) {
            BSStorageStreamBuffer* buf = storage->m_buffer;
            uint32_t strLen = str ? static_cast<uint32_t>(strlen(str)) : 0;
            buf->WriteValue<uint32_t>(strLen);
            if (strLen != 0) {
                memcpy_s(buf->m_current, buf->m_size - (buf->m_current - buf->m_start), str, strLen);
                buf->m_current += strLen;
            }
        }
    } else {
        err = storage->Write<uint32_t>(length);
        if (err == BSStorageDefs::kError_None && length != 0) {
            err = storage->WriteRaw(length, str);
        }
    }
    return err == BSStorageDefs::kError_None;
}
}   // namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_da361e62_operator_call

// @f4 0x141475ef0
namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_fc3b54f9_operator_call {
// src: reasoned layout: a pointer held at +0
struct Holder {
    void* object;  // 00
};

int BSStorage_ReadString_BSFixedString(void* object, void* value, void* extra);

// src: reasoned; sets *done, then true when BSStorage_ReadString_BSFixedString returns 0. Name unknown.
bool BGSGameScriptTrackedStatsEventHandler_lambda_fc3b54f9_operator_call(Holder* holder, void* value, bool* done)
{
    *done = true;
    return BSStorage_ReadString_BSFixedString(holder->object, value, 0) == 0;
}
}   // namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_fc3b54f9_operator_call

// @f4 0x141475f70
namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_f42dd066_operator_call {
void* BSTArray_ConditionalRemove_lambda_ef217828(void* list, void** item, bool flag);

struct Target {
    void* unk00;   // 00
    char list[8];  // 08
};

// src: reasoned; passes a copy of the first argument value to BSTArray_ConditionalRemove_lambda_ef217828 for the target +8 list. Name unknown.
void* BGSGameScriptTrackedStatsEventHandler_lambda_f42dd066_operator_call(void* const* item, Target* const* target)
{
    void* local = *item;
    return BSTArray_ConditionalRemove_lambda_ef217828((*target)->list, &local, true);
}
}   // namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_f42dd066_operator_call

// @f4 0x141475fb0
namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_81cde729_operator_call {
extern "C" void BSTArray_ConditionalRemove_lambda_ef217828(void* self, void* out, uint8_t flag);

extern "C" int BGSGameScriptTrackedStatsEventHandler_lambda_81cde729_operator_call(void* a1, void* a2, void** a3, uint8_t* a4)
{
    uint8_t flag = (*a3 == nullptr);
    *a4 = flag;
    if (!flag) {
        void* v = *reinterpret_cast<void**>(a1);
        uint8_t* p = static_cast<uint8_t*>(*a3) + 8;
        void* local = v;
        BSTArray_ConditionalRemove_lambda_ef217828(p, &local, 1);
        *a4 = (*reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(*a3) + 0x18) == 0);
    }
    return 1;
}
}   // namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_81cde729_operator_call

// @f4 0x141476030
namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_a46d6316_operator_call {
extern "C" void BSTArray_ConditionalRemove_lambda_1c5c8b85(void* self, void* desc, uint8_t flag);

struct Desc {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

extern "C" void BGSGameScriptTrackedStatsEventHandler_lambda_a46d6316_operator_call(void* self, void* arg)
{
    Desc desc;
    void* a = *reinterpret_cast<void**>(self);
    desc.unk00 = a;
    desc.unk08 = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(a) + 8);
    void* b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
    desc.unk10 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x10);
    void* target = *reinterpret_cast<void**>(arg);
    BSTArray_ConditionalRemove_lambda_1c5c8b85(reinterpret_cast<uint8_t*>(target) + 8, &desc, 1);
}
}   // namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_a46d6316_operator_call

// @f4 0x141476080
namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_1a42f860_operator_call {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* a_string);
};

// Fixed 1 KB text buffer filled by a printf-style formatter.
struct FormatBuffer
{
    char        text[0x400];
    const char* result;
    int         length;

    FormatBuffer() : result(0), length(0) {}
};

void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormatBuffer* a_buffer, const char* a_format, ...);

// Builds the "Animation Events:" header line, prefixed by the owner's indent string.
void BGSGameScriptTrackedStatsEventHandler_lambda_1a42f860_operator_call(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, "%sTracked stat events:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_1a42f860_operator_call

// @f4 0x141476110
namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_0fa7dd75_operator_call {
uint64_t BSFixedString_QString(uint64_t);
uint64_t GameScript_Internal_StatsEventList_DumpEventInformationToLog(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

extern unsigned char str_empty[];

uint32_t BGSGameScriptTrackedStatsEventHandler_lambda_0fa7dd75_operator_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    if (!(value1 == 0)) {
        const uint64_t callResult1 = BSFixedString_QString(arg2);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3 + 0x40);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg3);
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1);
        GameScript_Internal_StatsEventList_DumpEventInformationToLog(value7, (value5 != 0) ? value5 : reinterpret_cast<uintptr_t>(str_empty), callResult1, value8, value6, value4);
        return 1;
    }
    return 1;
}
}   // namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_0fa7dd75_operator_call

// @f4 0x141476190
namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_f7b3ad90_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptTrackedStatsEventHandler_lambda_f7b3ad90_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_f7b3ad90_operator_call

// @f4 0x141476210
namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_feeb2cc8_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptTrackedStatsEventHandler_lambda_feeb2cc8_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_feeb2cc8_operator_call

// @f4 0x1414762a0
namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_456fb9f1_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptTrackedStatsEventHandler_lambda_456fb9f1_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_456fb9f1_operator_call

// @f4 0x1414762f0
namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_456fb9f1_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptTrackedStatsEventHandler_lambda_456fb9f1_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_456fb9f1_helper_func_cdecl

// @f4 0x141476370
namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_52f8a00d_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSGameScriptTrackedStatsEventHandler_lambda_52f8a00d_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_52f8a00d_operator_call

// @f4 0x141476390
namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_52f8a00d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSGameScriptTrackedStatsEventHandler_lambda_52f8a00d_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}
}   // namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_52f8a00d_helper_func_cdecl

// @f4 0x1414763f0
namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_6b907b9b_operator_call {
bool BGSGameScriptTrackedStatsEventHandler_lambda_da361e62_operator_call(void* a);
bool GameScript_Internal_StatsEventList_Save(void* a, void* b, void* c, void* d);
bool GameScript_Internal_StatsEventList_SaveEmpty(void* a);

struct ValidationVisitor
{
    uint8_t* result;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

uint32_t BGSGameScriptTrackedStatsEventHandler_lambda_6b907b9b_operator_call(ValidationVisitor* visitor, void* unused, void** item)
{
    *visitor->result = (*visitor->result != 0 && BGSGameScriptTrackedStatsEventHandler_lambda_da361e62_operator_call(visitor->unk08)) ? 1 : 0;
    if (*item) {
        *visitor->result = (*visitor->result != 0 && GameScript_Internal_StatsEventList_Save(*item, visitor->unk10, visitor->unk18, visitor->unk20)) ? 1 : 0;
    } else {
        *visitor->result = (*visitor->result != 0 && GameScript_Internal_StatsEventList_SaveEmpty(visitor->unk20)) ? 1 : 0;
    }
    return *visitor->result != 0;
}
}   // namespace ns_BGSGameScriptTrackedStatsEventHandler_lambda_6b907b9b_operator_call

// @f4 0x141476a40
namespace ns_BSTArray_ConditionalRemove_lambda_ef217828 {
// Removes the first entry of a keyed list whose object matches, keeping the order or swapping the last entry in.

// A reference-counted object; the class is not identified yet.
class Unknown_Object;

int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

struct Unknown_Entry
{
    Unknown_Ref key;
    uint64_t value;
};

struct Unknown_Iterator
{
    Unknown_Iterator(Unknown_Entry* data, uint32_t size, uint32_t index) : ptr(size == 0 ? 0 : data + index) {}
    ~Unknown_Iterator() {}

    bool operator!=(const Unknown_Iterator& other) const { return ptr != other.ptr; }
    Unknown_Iterator& operator++()
    {
        ++ptr;
        return *this;
    }

    Unknown_Entry* ptr;
};

class Unknown_List
{
public:
    void BSTArray_ConditionalRemove_lambda_ef217828(const Unknown_Ref* const& key, bool unordered);

    Unknown_Entry* Data() { return static_cast<Unknown_Entry*>(allocator.data); }

    void BSTArray_Remove_Object_int(uint32_t index, uint32_t count);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void Unknown_List::BSTArray_ConditionalRemove_lambda_ef217828(const Unknown_Ref* const& key, bool unordered)
{
    Unknown_Iterator it(Data(), base.size, 0);
    int searching = 1;
    for (; it != Unknown_Iterator(Data(), base.size, base.size) && searching == 1;) {
        bool found = it.ptr->key.object == key->object;
        searching = !found;
        if (found) {
            if (unordered) {
                uint32_t index = (uint32_t)(it.ptr - Data());
                uint32_t count = base.size - index - 1;
                uint32_t moved = count < 1 ? count : 1;
                Data()[index].~Unknown_Entry();
                base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(Unknown_Entry));
                --base.size;
                it = Unknown_Iterator(Data(), base.size, index);
            } else {
                uint32_t index = (uint32_t)(it.ptr - Data());
                BSTArray_Remove_Object_int(index, 1);
                it = Unknown_Iterator(Data(), base.size, index);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_ef217828

// @f4 0x141476d30
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_StatsEventList {
namespace GameScript {
namespace Internal {
struct StatsEventList {
  long references;
  unsigned pad04;
  char registrations[0x10];
  unsigned size;
};
} // namespace Internal
} // namespace GameScript
using GameScript::Internal::StatsEventList;
struct Entry {
  BSFixedString key;
  StatsEventList *value;
  Entry *next;
};
extern void BSTArray_ConditionalRemove_lambda_ef217828(void *, const unsigned __int64 &, bool);
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned);
extern void BSFixedString_operator_assign(BSFixedString *, const BSFixedString &);
extern void BSFixedString_dtor(BSFixedString *);
extern void BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(StatsEventList *);
struct UnregisterFilter {
  unsigned __int64 handle;
  bool Unregister(StatsEventList *const &aspList) const {
    unsigned __int64 uiHandle = handle;
    BSTArray_ConditionalRemove_lambda_ef217828(aspList->registrations, uiHandle, true);
    return aspList->size == 0;
  }
  bool operator()(const BSFixedString &, StatsEventList *const &aspList) const {
    bool bremove = !aspList;
    if (!bremove)
      bremove = Unregister(aspList);
    return bremove;
  }
};
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
class StatsEventTable {
public:
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
};
// src: PC_PDB_2019 0x141476d30
void BSTScatterTableBase_ConditionalRemoveImpl_StatsEventList(StatsEventTable *table, const UnregisterFilter &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (table->pTable) {
    bound = table->pTable + table->capacity;
    first = Seek(table->pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = table->pTable ? table->pTable + table->capacity : 0;
  while (curr != end) {
    if (aFunctor(curr->key, curr->value)) {
      Entry *following = curr;
      if (curr) {
        Entry *next = curr->next;
        if (next) {
          Entry *removed;
          if (next == table->sentinel) {
            unsigned hash;
            BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(curr->key.pData), 0);
            Entry *chain = table->pTable + (hash & (table->capacity - 1));
            if (chain != curr) {
              while (chain->next != curr)
                chain = chain->next;
              chain->next = table->sentinel;
            }
            removed = curr;
          } else {
            BSFixedString_operator_assign(&curr->key, next->key);
            StatsEventList *replacement = next->value;
            StatsEventList *old = curr->value;
            if (replacement != old) {
              if (replacement)
                _InterlockedIncrement(&replacement->references);
              curr->value = replacement;
              BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(old);
            }
            curr->next = next->next;
            removed = next;
            if (next >= curr)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->next = 0;
          BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(removed->value);
          BSFixedString_dtor(&removed->key);
          ++table->freeCount;
        }
        following = Seek(following, limit);
      }
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_StatsEventList

// @f4 0x141476fd0
namespace ns_Find_lambda_0f8299e0 {
struct SearchEntry
{
    void* value;
    uint8_t unknown008[0x8];
};

struct SearchArray
{
    SearchEntry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

int Find_lambda_0f8299e0(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].value == target->value)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace ns_Find_lambda_0f8299e0

// @f4 0x141477030
namespace ns_BSTArray_ForEach_int {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t BGSGameScriptTrackedStatsEventHandler_lambda_3bccc65c_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_int(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = BGSGameScriptTrackedStatsEventHandler_lambda_3bccc65c_operator_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_int

// @f4 0x1414770b0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_0fa7dd75 {
// src: PC_PDB_2019 0x1414770b0

struct BSFixedString {
    uint64_t data;
    const char* QString() const;
};

struct Entry {
    BSFixedString key;
    void* val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

struct Holder {
    uint8_t pad00[0x40];
    const char* name;
};

struct Visitor {
    uint64_t f00;
    void* f08;
    void* f10;
    Holder* f18;
};

extern "C" {
const char* __fastcall BSFixedString_QString(const BSFixedString* s);
void __fastcall GameScript_Internal_StatsEventList_DumpEventInformationToLog(void* obj, const char* name, const char* keyStr, uint64_t f00, void* f08, void* f10);
}

void BSTScatterTableBase_ForEachImpl_lambda_0fa7dd75(Table* table, Visitor* vis) {
    Iter it = table->Begin();
    Entry* end = table->End();
    while (it.cur != end) {
        if (it.cur->val) {
            const char* keyStr = BSFixedString_QString(&it.cur->key);
            const char* name = vis->f18->name ? vis->f18->name : "";
            GameScript_Internal_StatsEventList_DumpEventInformationToLog(it.cur->val, name, keyStr, vis->f00, vis->f08, vis->f10);
        }
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_0fa7dd75

// @f4 0x141477190
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_6b907b9b {
int BGSGameScriptTrackedStatsEventHandler_lambda_6b907b9b_operator_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_lambda_6b907b9b(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = BGSGameScriptTrackedStatsEventHandler_lambda_6b907b9b_operator_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_6b907b9b

// @f4 0x141477230
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptTrackedStatsEventHandler {
struct Obj { volatile long refCount; };

struct Entry
{
    uint64_t key;                     // 0x00
    Obj* value;             // 0x08
    Entry* next;            // 0x10: null when the slot is empty
};

struct Table
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    char pad08[0x8];
    Entry* sentinel;        // 0x10
};

void BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(Obj* old);

bool BSTScatterTableKernel_GetAt_BGSGameScriptTrackedStatsEventHandler(Table* table, Entry* entries, uint32_t hash, const uint64_t* key, Obj** out)
{
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    bool found = result != 0;
    if (found)
    {
        Obj* value = result->value;
        Obj* old = *out;
        if (value != old)
        {
            if (value)
                _InterlockedIncrement(&value->refCount);
            *out = value;
            BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(old);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptTrackedStatsEventHandler

// @f4 0x141477500
namespace ns_BSTScatterTableBase_KillTable_StatsEventList {
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,
//     BSTSmartPointer<GameScript::Internal::StatsEventList,...>, ...>>::KillTable
// src: PC_PDB_2019 0x141477500

extern unsigned char MemoryManager_Instance_cbuffer[]; // MemoryManager instance buffer // src: PDB 1.10.155
extern unsigned MemoryManager_Instance_uiinitFence;        // MemoryManager instance init fence // src: PDB 1.10.155

void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* initFence); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void MemoryManager_Deallocate(unsigned char* cbuffer, void* block, bool aligned); // MemoryManager::Deallocate // src: PDB 1.10.155
void BSTArrayBase_dtor(BSTArrayBase* base);                           // BSTArrayBase::~BSTArrayBase // src: PDB 1.10.155
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);             // BSTArrayHeapAllocator::~BSTArrayHeapAllocator // src: PDB 1.10.155
void BSTArray_Clear_Object_int(void* array, bool abFreeMemory);               // BSTArray<...>::Clear // src: PDB 1.10.155
void BSFixedString_dtor(void* str);                                    // BSFixedString::~BSFixedString // src: PDB 1.10.155

// BSFixedString holds a reference-counted string pool entry. // src: PDB 1.10.155
struct FixedString
{
    const char* data;
};

// BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object,...>,int>,BSTArrayHeapAllocator> // src: PDB 1.10.155
struct StatsObjectArray
{
    BSTArrayHeapAllocator allocator; // +0
    BSTArrayBase count;              // +0x10
};

// GameScript::Internal::StatsEventList: an intrusive refcount followed by its objects. // src: PDB 1.10.155
struct StatsEventList
{
    volatile long m_uiRefCount; // +0
    StatsObjectArray Objects;   // +8
};

// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<StatsEventList,...>,...> // src: PDB 1.10.155
struct TableEntry
{
    FixedString Key;          // +0
    StatsEventList* pValue;   // +8
    TableEntry* pNext;        // +0x10
};

// The scatter table base for this instantiation. // src: PDB 1.10.155
struct ScatterTable
{
    char pad0;               // +0
    unsigned int uiSize;     // +4
    unsigned int uiFree;     // +8
    unsigned int uiLastFree; // +0xC
    char pad10[0x10];
    TableEntry* pTable;      // +0x20
};

typedef void (*KillTableFunctor)(const FixedString* key, StatsEventList* const* value);

void BSTScatterTableBase_KillTable_StatsEventList(ScatterTable* table, KillTableFunctor aFunctor, bool abFreeMemory)
{
    TableEntry* pTable = table->pTable;
    if (pTable != nullptr)
    {
        unsigned int i = table->uiSize;
        for (; i != 0; ++pTable)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                aFunctor(&pTable->Key, &pTable->pValue);
                StatsEventList* pValue = pTable->pValue;
                pTable->pNext = nullptr;
                if (pValue != nullptr && _InterlockedDecrement(&pValue->m_uiRefCount) == 0)
                {
                    BSTArray_Clear_Object_int(&pValue->Objects, true);
                    BSTArrayBase_dtor(&pValue->Objects.count);
                    BSTArrayHeapAllocator_dtor(&pValue->Objects.allocator);
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pValue, false);
                }
                BSFixedString_dtor(&pTable->Key);
            }
        }
        if (abFreeMemory)
        {
            TableEntry* pEntries = table->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pEntries, false);
            table->uiSize = 0;
            table->pTable = nullptr;
        }
    }
    else
    {
        table->uiSize = 0;
    }
    unsigned int uiSize = table->uiSize;
    table->uiFree = uiSize;
    table->uiLastFree = uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_StatsEventList

// @f4 0x141477930
namespace ns_BSScript_ErrorLogger_PostError_lambda_1a42f860 {
// The message object the engine keeps for a cached script error: a vtable
// pointer and the text the error was built from.  src: RTTI (the vtable this
// function installs is a CachedErrorMessageImpl instantiation).
struct CachedErrorMessage
{
    void* vtable;
    const char* text;
};

extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_1a42f860_vftable[];

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* runtime, CachedErrorMessage* message, int kind);
void BSFixedString_ctor(uint64_t* reference);
void BSFixedString_dtor(uint64_t* reference);

// src: reasoned name - builds a cached script error message for a piece of
// text and kind, then reports it to the script runtime on the current thread.
void ReportCachedScriptError(void* runtime, const char* text, int kind)
{
    CachedErrorMessage message;
    uint64_t reference[2];

    BSScript_ICachedErrorMessage_ctor(&message);
    message.text = text;
    message.vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_1a42f860_vftable;
    BSFixedString_ctor(reference);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(runtime, &message, kind);
    BSFixedString_dtor(reference);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_1a42f860

// @f4 0x1414779b0
namespace ns_BSScript_ErrorLogger_PostError_lambda_cfe91902 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_cfe91902_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_cfe91902(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_cfe91902_vftable;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_cfe91902

// @f4 0x141477a30
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_256019cf {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_256019cf_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_lambda_256019cf(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_256019cf_vftable;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_256019cf

// @f4 0x141477ab0
namespace ns_GameScript_SaveMap_StatsEventList {
// src: PC_PDB_2019 0x141477ab0

namespace BSContainer {
enum ForEachResult {
	kStop = 0,
	kContinue = 1
};
}

namespace BSStorageDefs {
enum ErrorCode {
	kNoError = 0
};
}

struct BSStorageStream {
	void* unk00;
	void* unk08;
	char* pWritePos;
};

class BSStorage {
public:
	virtual ~BSStorage();
	virtual void v08();
	virtual void v10();
	virtual void v18();
	virtual void v20();
	virtual BSStorageDefs::ErrorCode Write(uint64_t aNumBytes, const char* apBytes);


	template <class T>
	BSStorageDefs::ErrorCode WriteValue(const T& aValue)
	{
		BSStorageDefs::ErrorCode err;
		if (bUseStream && pStream) {
			err = PrepareStreamBuffer(sizeof(T));
			if (err == BSStorageDefs::kNoError) {
				BSStorageStream* pS = pStream;
				*(T*)pS->pWritePos = aValue;
				pS->pWritePos += sizeof(T);
			}
		} else {
			err = Write(sizeof(T), (const char*)&aValue);
		}
		return err;
	}

	void* unk08;
	BSStorageStream* pStream;
	bool bUseStream;

protected:
	BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t aNumBytes);
};

namespace BSScript {
class IVMSaveLoadInterface;
struct IHandleReaderWriter;
}

class BSFixedString {
public:
	void* pData;
};

namespace GameScript {
namespace Internal {
class StatsEventList {
public:
	bool Save(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage) const;
};
}
}

template <class T>
class BSTSmartPointer {
public:
	T* pObject;
	T* get() const { return pObject; }
};

struct StatsEntry {
	BSFixedString key;
	BSTSmartPointer<GameScript::Internal::StatsEventList> value;
	StatsEntry* pNext;
};

class StatsMap {
public:
	uint32_t unk00;
	uint32_t unk04;
	uint32_t unk08;
	uint32_t uiCapacity;
	uint32_t uiFree;
	uint32_t unk14;
	void* unk18;
	void* unk20;
	StatsEntry* pEntries;

	uint32_t size() const { return uiCapacity - uiFree; }

	class const_iterator {
	public:
		const StatsEntry* pCur;
		const StatsEntry* pEnd;
		const_iterator(const StatsEntry* apEntries, uint32_t auiCapacity) : pCur(0), pEnd(0)
		{
			if (apEntries) {
				pCur = apEntries;
				pEnd = apEntries + auiCapacity;
				while (AtEmpty())
					++pCur;
			}
		}
		bool AtEmpty() const { return pCur < pEnd && !pCur->pNext; }
		const StatsEntry& operator*() const { return *pCur; }
		const_iterator& operator++()
		{
			do {
				++pCur;
			} while (pCur < pEnd && !pCur->pNext);
			return *this;
		}
	};

	const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
	const StatsEntry* end() const { return pEntries ? pEntries + uiCapacity : 0; }

	template <class F>
	__forceinline BSContainer::ForEachResult ForEach(F& arFunctor) const
	{
		const_iterator it = begin();
		const StatsEntry* pEnd = end();
		BSContainer::ForEachResult result = BSContainer::kContinue;
		for (; it.pCur != pEnd && result == BSContainer::kContinue; ++it)
			result = arFunctor(*it);
		return result;
	}
};

struct CompareFunctor {
	char unk00;
};

struct SaveKeyFunctor {
	bool BGSGameScriptTrackedStatsEventHandler_lambda_da361e62_operator_call(const StatsEntry& arEntry) const;
};

struct SaveEntryFunctor {
	bool& bResult;
	const SaveKeyFunctor& aSaveKeyFunctor;
	const BSScript::IVMSaveLoadInterface& aSaveLoadInterface;
	const BSScript::IHandleReaderWriter& aHandleReaderWriter;
	BSStorage& arStorage;

	__forceinline BSContainer::ForEachResult operator()(const StatsEntry& arEntry)
	{
		bResult = bResult && aSaveKeyFunctor.BGSGameScriptTrackedStatsEventHandler_lambda_da361e62_operator_call(arEntry);
		if (arEntry.value.get()) {
			bResult = bResult && arEntry.value.get()->Save(aSaveLoadInterface, aHandleReaderWriter, arStorage);
		} else {
			bResult = bResult && arStorage.WriteValue<uint32_t>(0) == BSStorageDefs::kNoError;
		}
		return bResult ? BSContainer::kContinue : BSContainer::kStop;
	}
};

bool GameScript_SaveMap_StatsEventList(const StatsMap& aMapToSave, const CompareFunctor& aCompareFunctor, const SaveKeyFunctor& aSaveKeyFunctor, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage)
{
	uint32_t uiCount = aMapToSave.size();
	bool bResult = arStorage.WriteValue(uiCount) == BSStorageDefs::kNoError;
	if (bResult) {
		SaveEntryFunctor functor = { bResult, aSaveKeyFunctor, aSaveLoadInterface, aHandleReaderWriter, arStorage };
		aMapToSave.ForEach(functor);
	}
	return bResult;
}
}   // namespace ns_GameScript_SaveMap_StatsEventList

// @f4 0x141477ca0
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptTrackedStatsEventHandler {
struct FixedStr;
extern "C" void BSFixedString_ctor_2(FixedStr* dst, const FixedStr* src);

struct FixedStr {
    void* pData;
    __forceinline FixedStr(const FixedStr& o) { BSFixedString_ctor_2(this, &o); }
};

struct RefObj {
    volatile long refCount;
};

extern "C" {
void BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(RefObj* obj);
}

struct SmartPtr {
    RefObj* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        RefObj* p = other.ptr;
        RefObj* old = ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(old);
        }
        return *this;
    }

    __forceinline SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_StatsEventList(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const SmartPtr* value);

struct ScatterEntry {
    FixedStr key;
    SmartPtr value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const SmartPtr& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_StatsEventList(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x141477ca0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const SmartPtr* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_StatsEventList(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_StatsEventList(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_StatsEventList(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptTrackedStatsEventHandler

// @f4 0x141477e40
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptTrackedStatsEventHandler {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_StatsEventList(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSGameScriptTrackedStatsEventHandler(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSGameScriptTrackedStatsEventHandler(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptTrackedStatsEventHandler(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_StatsEventList(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptTrackedStatsEventHandler

// @f4 0x141477f80
namespace ns_std_Func_class_Reset_alloc_lambda_1591a3a9 {
struct ScrapHeap;
struct MemoryManager;

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
// The vtable of the std::function implementation that holds this callback (RTTI: _Func_impl over a lambda, with a
// BSTThreadScrapSTLAllocator, taking a BSScrapArray<BSScript::Variable>&).
extern const void* const std_Func_impl_vftable_lambda_1591a3a9;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void* ScrapHeap_Allocate(ScrapHeap* heap, unsigned int size, unsigned int alignment);

// The state captured by the callable the function object wraps.
struct ScriptArrayCallback
{
    void* first;
    void* second;
    void* third;
};

// The thread scrap allocator the implementation is created with.
struct ScrapAllocator
{
    ScrapAllocator()
    {
    }

    ~ScrapAllocator()
    {
    }
};

// The heap-allocated implementation a function object points to when its callable does not fit inline.
struct ScriptArrayCallbackImpl
{
    const void* vtable;
    ScriptArrayCallback callable;
    ScrapAllocator allocator;

    ScriptArrayCallbackImpl(const ScriptArrayCallback& source, const ScrapAllocator& sourceAllocator)
        : vtable(&std_Func_impl_vftable_lambda_1591a3a9), callable(source), allocator(sourceAllocator)
    {
    }
};

// A function object taking a script variable array: inline callable storage, then the implementation pointer.
struct ScriptArrayFunction
{
    void* space0;
    void* space1;
    void* space2;
    ScriptArrayCallbackImpl* impl;
};

// Stores a copy of the callback in a new implementation allocated from the thread's scrap heap.
void std_Func_class_Reset_alloc_lambda_1591a3a9(ScriptArrayFunction* function, const ScriptArrayCallback& callback)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    void* memory = ScrapHeap_Allocate(heap, sizeof(ScriptArrayCallbackImpl), 8);
    function->impl = new (memory) ScriptArrayCallbackImpl(callback, ScrapAllocator());
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_1591a3a9

// @f4 0x141478090
namespace ns_BSTArray_ctor_Object_int {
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
RecordArray* BSTArray_ctor_Object_int(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_Object_int

// @f4 0x141478190
namespace ns_BSTScatterTableDefaultKVStorage_ctor_StatsEventList {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void BSFixedString_ctor_2(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* BSTScatterTableDefaultKVStorage_ctor_StatsEventList(TargetObject* object, void* context, void** source)
{
    BSFixedString_ctor_2(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_StatsEventList

// @f4 0x1414781d0
namespace ns_BSTScatterTableEntry_ctor_StatsEventList {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct BSFixedString {
    void* data;
};

struct RefCounted {
    volatile long refCount;
};

struct Result {
    BSFixedString str;
    RefCounted* ref;
    void* unk10;
};

extern "C" Result* BSTScatterTableEntry_ctor_StatsEventList(Result* self, void* param_rdx, const void* param_r8, RefCounted** param_r9)
{
    BSFixedString_ctor_2(&self->str, param_r8);
    self->ref = *param_r9;
    RefCounted* ref = *param_r9;
    if (ref != nullptr) {
        _InterlockedIncrement(&ref->refCount);
    }
    self->unk10 = param_rdx;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_StatsEventList

// @f4 0x141478340
namespace ns_BSTTuple_ctor_BSScript {
void BSScript_Object_IncRef(void* object);

struct Record {
    void* object;        // 00
    unsigned int value;  // 08
};

// src: reasoned; copies the object (with a reference, BSScript_Object_IncRef) and the value into the record. Name unknown.
Record* BSTTuple_ctor_BSScript(Record* record, void* const* object, const unsigned int* value)
{
    record->object = *object;
    if (*object) {
        BSScript_Object_IncRef(*object);
    }
    record->value = *value;
    return record;
}
}   // namespace ns_BSTTuple_ctor_BSScript

// @f4 0x141478380
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1a42f860_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_1a42f860_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_1a42f860_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_1a42f860_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1a42f860_ctor

// @f4 0x1414783c0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_256019cf_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_256019cf_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_256019cf_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_256019cf_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_256019cf_ctor

// @f4 0x141478400
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cfe91902_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_cfe91902_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_cfe91902_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_cfe91902_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cfe91902_ctor

// @f4 0x1414784c0
namespace ns_GameScript_Internal_StatsEventList_ctor {
// The BSTArray constructors, called by placeholder as BSTArray.h says (not declared there yet).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);
void BSTArrayBase_ctor(BSTArrayBase* a_array);

// A BSTArray: its heap block and its count, each built by its own constructor.
struct Array
{
	BSTArrayHeapAllocator m_allocator;  // 00
	BSTArrayBase          m_base;       // 10

	Array* Init()
	{
		BSTArrayHeapAllocator_ctor(&m_allocator);
		BSTArrayBase_ctor(&m_base);
		return this;
	}
};

// A 32-bit value followed by a BSTArray.
struct CountedArray
{
	int32_t         m_value;  // 00
	Array m_array;  // 08

	CountedArray* GameScript_Internal_StatsEventList_ctor();
};

// Constructor: the value cleared, then the empty array.
CountedArray* CountedArray::GameScript_Internal_StatsEventList_ctor()
{
	m_value = 0;
	m_array.Init();
	return this;
}
}   // namespace ns_GameScript_Internal_StatsEventList_ctor

// @f4 0x141478500
namespace ns_BSTArray_dtor_Object_int {
void BSTArray_Clear_Object_int(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_Object_int(void* apArg1)
{
    BSTArray_Clear_Object_int(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_dtor_Object_int

// @f4 0x1414785c0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_StatsEventList {
// src: reasoned layout: a pointer member at +8 released first
struct Owner {
    void* unk00;   // 00
    void* member;  // 08
};

void BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(void* member);
void BSFixedString_dtor(Owner* owner);

// src: reasoned; BSTSmartPointerIntrusiveRefCount_Release_StatsEventList on the +8 member, then BSFixedString_dtor on the object. Name unknown.
void BSTScatterTableDefaultKVStorage_dtor_StatsEventList(Owner* owner)
{
    BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(owner->member);
    BSFixedString_dtor(owner);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_StatsEventList

// @f4 0x1414785e0
namespace ns_BSTScatterTableEntry_dtor_StatsEventList {
extern "C" {
    void BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(void* param);
    void BSFixedString_dtor(void* self);
}

struct BSFixedStringTarget {
    uint64_t unk_field_0;
    void* unk_field_8;
    uint64_t unk_field_10;
};

void BSTScatterTableEntry_dtor_StatsEventList(BSFixedStringTarget* self) {
    self->unk_field_10 = 0;

    void* arg_rcx = self->unk_field_8;
    BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(arg_rcx);

    BSFixedString_dtor(self);
}
}   // namespace ns_BSTScatterTableEntry_dtor_StatsEventList

// @f4 0x141478680
namespace ns_BSTTuple_dtor_BSScript {
extern "C" int BSScript_Object_DecRef(void* self);
extern "C" void BSScript_Object_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct GameScript_CleanupListFunctor_dtor_Struct
{
    void* unk00;
};

extern "C" void BSTTuple_dtor_BSScript(GameScript_CleanupListFunctor_dtor_Struct* self)
{
    void* ptr = self->unk00;
    if (ptr == nullptr) {
        return;
    }
    if (BSScript_Object_DecRef(ptr) != 0) {
        return;
    }
    BSScript_Object_dtor(ptr);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
}
}   // namespace ns_BSTTuple_dtor_BSScript

// @f4 0x1414786e0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1a42f860_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_1a42f860_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_1a42f860_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1a42f860_dtor

// @f4 0x141478700
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_256019cf_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_256019cf_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_256019cf_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_256019cf_dtor

// @f4 0x141478720
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cfe91902_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_cfe91902_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_cfe91902_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cfe91902_dtor

// @f4 0x141478770
namespace ns_GameScript_Internal_StatsEventList_dtor {
void BSTArray_Clear_Object_int(void* array, bool flag);
void BSTArrayBase_dtor(void* base);       // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(void* allocator);  // BSTArrayHeapAllocator's destructor

struct Array {
    char allocator[0x10];  // 00
    char base[8];          // 10
};

struct Object {
    void* unk00;            // 00
    Array array;  // 08
};

// src: reasoned; clears the +8 array (BSTArray_Clear_Object_int), then destroys its parts. Name unknown.
void GameScript_Internal_StatsEventList_dtor(Object* object)
{
    Array* array = &object->array;
    BSTArray_Clear_Object_int(array, true);
    BSTArrayBase_dtor(array->base);
    BSTArrayHeapAllocator_dtor(array);
}
}   // namespace ns_GameScript_Internal_StatsEventList_dtor

// @f4 0x1414787b0
namespace ns_BSTScatterTableEntry_operator_assign_StatsEventList {
uint64_t BSFixedString_operator_assign();
uint64_t BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(uint64_t);
struct InterlockedWord4At0 {
    volatile long value;
};

uint64_t BSTScatterTableEntry_operator_assign_StatsEventList(uint64_t arg1, uint64_t arg2)
{
    BSFixedString_operator_assign();
    const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    const uint64_t value251 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value211 == value251)) {
        if (!(value211 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At0*>(value211)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value211;
        BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(value251);
    }
    const uint64_t value511 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value511;
    return arg1;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_StatsEventList

// @f4 0x141478800
namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_StatsEventList_BGSGameScriptTrackedStatsEventHandler {
struct Counted {
    volatile long refCount;  // 00
};

void BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(void* member);

struct Pointer {
    Counted* object;  // 00
};

// src: reasoned; assigns the other pointer (taking a reference, releasing the old one through BSTSmartPointerIntrusiveRefCount_Release_StatsEventList). Name unknown.
Pointer* BSTSmartPointer_operator_assign_GameScript_Internal_StatsEventList_BGSGameScriptTrackedStatsEventHandler(Pointer* pointer, const Pointer* other)
{
    Counted* incoming = other->object;
    Counted* old = pointer->object;
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        pointer->object = incoming;
        BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(old);
    }
    return pointer;
}
}   // namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_StatsEventList_BGSGameScriptTrackedStatsEventHandler

// @f4 0x141478830
namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_StatsEventList_BGSGameScriptTrackedStatsEventHandler_2 {
struct RefObject
{
    long refCount;
};

struct RefPtr
{
    RefObject* object;
};

void BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(RefObject* object);

RefPtr* BSTSmartPointer_operator_assign_GameScript_Internal_StatsEventList_BGSGameScriptTrackedStatsEventHandler_2(RefPtr* self, RefObject* source)
{
    RefObject* previous = self->object;
    if (source != previous)
    {
        if (source != NULL)
            _InterlockedIncrement(&source->refCount);
        self->object = source;
        BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(previous);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_StatsEventList_BGSGameScriptTrackedStatsEventHandler_2

// @f4 0x141478990
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_StatsEventList {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_StatsEventList(Object* apArg1, int apArg2)
{
    apArg1->m10 = 0;
    BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(apArg1->m8, apArg2);
    BSFixedString_dtor(apArg1);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_StatsEventList

// @f4 0x141478a00
namespace ns_BSTTuple_scalar_deleting_dtor_BSScript {
extern "C" int BSScript_Object_DecRef(void* self);
extern "C" void BSScript_Object_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct Cls {
    void* ptr;
};

extern "C" Cls* BSTTuple_scalar_deleting_dtor_BSScript(Cls* self, uint32_t flags)
{
    void* p = self->ptr;
    if (p != nullptr) {
        if (BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTTuple_scalar_deleting_dtor_BSScript

// @f4 0x141478ab0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_1a42f860 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_1a42f860 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_1a42f860* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_1a42f860* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_1a42f860* CachedErrorMessageImpl_1a42f860::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_1a42f860

// @f4 0x141478b20
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_256019cf {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_256019cf {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_256019cf* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_256019cf* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_256019cf* CachedErrorMessageImpl_256019cf::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_256019cf

// @f4 0x141478b90
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_cfe91902 {
// Scalar deleting destructor of CachedErrorMessageImpl<lambda>.  // src: PDB 1.10.155
// Layout of the cached error message object.  // src: PDB 1.10.155
struct CachedErrorMessage
{
    const void* vftable;      // +0x00
    const char* Message;      // +0x08
    void* sCachedValue;       // +0x10 - BSFixedString is one pointer wide
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern "C" {
void BSFixedString_dtor(void* self);                        // BSFixedString destructor  // src: PDB 1.10.155
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* self);          // ICachedErrorMessage destructor  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);     // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* buffer, void* p, bool free);  // MemoryManager::Deallocate  // src: PDB 1.10.155
}

CachedErrorMessage* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_cfe91902(CachedErrorMessage* self, int flags)
{
    BSFixedString_dtor(&self->sCachedValue);
    BSScript_ICachedErrorMessage_dtor(self);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_cfe91902

// @f4 0x141478c00
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_1591a3a9 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_1591a3a9(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_1591a3a9

// @f4 0x141478c50
namespace ns_GameScript_Internal_StatsEventList_scalar_deleting_dtor {
extern "C" void BSTArray_Clear_Object_int(void* self, uint8_t flag);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, uint8_t flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" void* GameScript_Internal_StatsEventList_scalar_deleting_dtor(void* self, uint32_t flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSTArray_Clear_Object_int(p + 8, 1);
    BSTArrayBase_dtor(p + 0x18);
    BSTArrayHeapAllocator_dtor(p + 8);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_GameScript_Internal_StatsEventList_scalar_deleting_dtor

// @f4 0x141478cd0
namespace ns_GameScript_TrackedStatsEventHandler_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
    uint8_t pad18[0x10];
    unsigned char m28; // +0x28
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTEventSink_TESTrackedStatsEvent_vftable[];
extern unsigned char GameScript_TrackedStatsEventHandler_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler;
void* BSTScatterTableBase_KillTable_StatsEventList(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_NoOpFunctor_StatsEventList();
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* GameScript_TrackedStatsEventHandler_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = GameScript_TrackedStatsEventHandler_vftable;
    BSTScatterTableBase_KillTable_StatsEventList(&apArg1->m28, BSTScatterTableKernel_NoOpFunctor_StatsEventList, 1);
    if (apArg1->m10 != 0)
    {
        Object2* value2 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value2->vf0(1);
        }
    }
    apArg1->m0 = BSTEventSink_TESTrackedStatsEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler = 0;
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
}   // namespace ns_GameScript_TrackedStatsEventHandler_scalar_deleting_dtor

// @f4 0x141478d80
namespace ns_BSTArray_Add_Object_int {
// src: reasoned name (BSTArray<T, BSTArrayHeapAllocator>::push_back(T&&) shape): appends a 16-byte entry by moving
// it out of the source (its owning pointer is cleared; the 32-bit value is copied).

struct OwnedObject;

// An owning pointer that moves (the source is cleared).
struct OwnedPtr
{
    OwnedPtr(OwnedPtr&& rhs) : ptr(rhs.ptr) { rhs.ptr = 0; }

    OwnedObject* ptr;
};

struct Entry
{
    Entry(Entry&& rhs)
        : object(static_cast<OwnedPtr&&>(rhs.object)), value(rhs.value) {}

    OwnedPtr object;   // 00
    uint32_t value;             // 08
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t push_back(Entry&& entry);
};

uint32_t EntryArray::push_back(Entry&& entry)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(Entry));
    ::new ((void*)&((Entry*)data)[index]) Entry(static_cast<Entry&&>(entry));
    return index;
}
}   // namespace ns_BSTArray_Add_Object_int

// @f4 0x141478df0
namespace ns_BSTArray_AddUninitialized_Object_int {
struct BSTTupleBSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountInt;  // BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>

// BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>, BSTArrayHeapAllocator>
struct BSTTupleBSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountIntArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountIntArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_Object_int

// @f4 0x141478e30
namespace ns_BSTScatterTableHeapAllocator_Allocate_StatsEventList {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct EntryAllocator
{
    void* BSTScatterTableHeapAllocator_Allocate_StatsEventList(uint32_t count);
};

void* EntryAllocator::BSTScatterTableHeapAllocator_Allocate_StatsEventList(uint32_t count)
{
    const size_t entrySize = 24;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * entrySize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_StatsEventList

// @f4 0x141478f00
namespace ns_BSTArray_Clear_Object_int {
struct Entry {
    void* ptr;
    uint64_t unk08;
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_Clear_Object_int(bool freeMem);
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);

static inline void FreeMemory(void* ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(ptr, false);
}

void EntryArray::BSTArray_Clear_Object_int(bool freeMem)
{
    Entry* e = (Entry*)data;
    if (e) {
        uint32_t count = size;
        if (count) {
            uint64_t n = count;
            do {
                void* p = e->ptr;
                if (p) {
                    if (BSScript_Object_DecRef(p) == 0) {
                        BSScript_Object_dtor(p);
                        FreeMemory(p);
                    }
                }
                ++e;
                --n;
            } while (n != 0);
        }
        if (freeMem) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_Object_int

// @f4 0x141478ff0
namespace ns_BSTScatterTableKernel_ConstructEntry_StatsEventList {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_2(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry_StatsEventList(TargetObject* object, void* value, void* context, void** source)
{
    if (object == NULL)
        return;
    BSFixedString_ctor_2(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    object->unknown010 = value;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_StatsEventList

// @f4 0x141479040
namespace ns_BSTScatterTableHeapAllocator_Deallocate_StatsEventList {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_StatsEventList(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_StatsEventList

// @f4 0x141479080
namespace ns_BSTScatterTableKernel_DestructEntry_StatsEventList {
extern "C" {
    void BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(void* param);
    void BSFixedString_dtor(void* self);
}

struct BSFixedStringTarget {
    uint64_t unk_field_0;
    void* unk_field_8;
    uint64_t unk_field_10;
};

void BSTScatterTableKernel_DestructEntry_StatsEventList(BSFixedStringTarget* self) {
    self->unk_field_10 = 0;

    void* arg_rcx = self->unk_field_8;
    BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(arg_rcx);

    BSFixedString_dtor(self);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_StatsEventList

// @f4 0x1414790b0
namespace ns_BSTArray_DestructItems_int {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
int BSScript_Object_DecRef(void* block);
void BSScript_Object_dtor(void* block);

struct Entry {
    void* block;
    void* extra;
};

struct Table {
    Entry* entries;
};

void BSTArray_DestructItems_int(Table* table, uint32_t start, uint32_t count)
{
    Entry* e = table->entries + start;
    for (uint32_t i = 0; i < count; ++i, ++e) {
            void* block = e->block;
            if (block && !BSScript_Object_DecRef(block)) {
                BSScript_Object_dtor(block);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(block, false);
            }
    }
}
}   // namespace ns_BSTArray_DestructItems_int

// @f4 0x1414791a0
namespace ns_BSTHashMapBase_GetAt_StatsEventList {
struct FixedString
{
    const char* entry;
};

struct RegistryEntry;
struct RegisteredValue;

struct ValueHandle
{
    RegisteredValue* value;
};

struct RegistryMap
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    RegistryEntry* endOfChain;
    void* allocator;
    RegistryEntry* entries;
};

struct Registry
{
    const void* dispatch;
    RegistryMap map;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);
bool BSTScatterTableKernel_GetAt_BGSGameScriptTrackedStatsEventHandler(RegistryMap* map, RegistryEntry* entries, uint32_t hash,
                   const FixedString& key, ValueHandle& result);

bool BSTHashMapBase_GetAt_StatsEventList(Registry* registry, const FixedString& key, ValueHandle& result)
{
    RegistryMap& map = registry->map;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key.entry, 0);
    return BSTScatterTableKernel_GetAt_BGSGameScriptTrackedStatsEventHandler(&map, map.entries, hash, key, result);
}
}   // namespace ns_BSTHashMapBase_GetAt_StatsEventList

// @f4 0x141479200
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptTrackedStatsEventHandler_2 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSGameScriptTrackedStatsEventHandler_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSGameScriptTrackedStatsEventHandler_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptTrackedStatsEventHandler_2

// @f4 0x141479260
namespace ns_BSTScatterTableBase_GetAtImpl_StatsEventList {
// BSTScatterTableBase_GetAtImpl_StatsEventList: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BGSGameScriptTrackedStatsEventHandler(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_StatsEventList(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_StatsEventList(void* const& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_BGSGameScriptTrackedStatsEventHandler(t->entries, hash, a_key, a_value);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_StatsEventList

// @f4 0x1414792c0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1a42f860_GetErrorMsg {
struct LocalBSFixedString {
    const char* data;
    bool operator==(const LocalBSFixedString& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t BSFixedString_QEmptyString_local_static_guard;
    extern LocalBSFixedString BSFixedString_QEmptyString_empty;
    extern const char str_empty[];
    extern const char str_sTracked_stat_events[];
    void atexit_BSFixedString_QEmptyString_empty();
    int atexit(void (*fn)());
    LocalBSFixedString* BSFixedString_ctor_char(LocalBSFixedString* self, const char* s);
    void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* buf, const char* fmt, const char* arg);
    LocalBSFixedString* BSFixedString_operator_shl(LocalBSFixedString* self, const char* s);
    LocalBSFixedString* BSFixedString_operator_assign(LocalBSFixedString* self, const LocalBSFixedString& rhs);
}

struct BSStringT {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : str_empty; }
};

struct CachedErrorMessageImpl {
    void* vtbl;
    const char** pStr;
    LocalBSFixedString cachedMsg;

    // Formats and caches the error message string on first query.
    // src: PC_PDB_2019 0x1414792c0
    void GetErrorMsg(LocalBSFixedString* arMessage) const;
};

void CachedErrorMessageImpl::GetErrorMsg(LocalBSFixedString* arMessage) const {
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cachedMsg == BSFixedString_QEmptyString_empty) {
        const char* s = *pStr;
        {
            BSStringT b;
            BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&b, str_sTracked_stat_events, s);
            const char* c = b.CStr();
            BSFixedString_operator_shl(const_cast<LocalBSFixedString*>(&cachedMsg), c);
        }
    }
    BSFixedString_operator_assign(arMessage, cachedMsg);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1a42f860_GetErrorMsg

// @f4 0x141479390
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_256019cf_GetErrorMsg {
// src: RTTI CachedErrorMessageImpl@Internal@BSScript, virtual function slot 1.

extern "C" int BSFixedString_QEmptyString_local_static_guard;
extern "C" BSFixedString BSFixedString_QEmptyString_empty;
extern "C" const char str_empty[];
extern "C" char atexit_BSFixedString_QEmptyString_empty_address[];
extern "C" const char str_Object_with_save_ID_0x_016I64X_is_missin_11[];

extern "C" void BSFixedString_ctor_char(BSFixedString* self, const char* text);
extern "C" void BSFixedString_operator_shl(BSFixedString* self, const char* text);
extern "C" void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* message, const char* format, void* value);
extern "C" void atexit_atonexit(void* cleanup);
extern "C" void BSFixedString_operator_assign(void* out, BSFixedString* message);

struct FormattedMessage {
    char buffer[0x400];
    const char* text;
    unsigned short length;
    unsigned short capacity;
};

class CachedErrorMessage {
    void* unk00;
    void*** unk08;
    BSFixedString cachedMessage;

public:
    void GetCachedMessage(void* out);  // src: RTTI CachedErrorMessageImpl@Internal@BSScript, virtual slot 1
};

void CachedErrorMessage::GetCachedMessage(void* out) {
    int guard = BSFixedString_QEmptyString_local_static_guard;
    const char* defaultText = str_empty;
    if (!(guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard = guard | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, defaultText);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (this->cachedMessage.pData == BSFixedString_QEmptyString_empty.pData) {
        FormattedMessage message;
        message.text = nullptr;
        message.length = 0;
        message.capacity = 0;
        BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&message, str_Object_with_save_ID_0x_016I64X_is_missin_11, **this->unk08);
        const char* formatted = message.text;
        BSFixedString_operator_shl(&this->cachedMessage, formatted ? formatted : defaultText);
    }
    BSFixedString_operator_assign(out, &this->cachedMessage);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_256019cf_GetErrorMsg

// @f4 0x141479460
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cfe91902_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptTrackedStatsEventHandler_lambda_cfe91902_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_cfe91902_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptTrackedStatsEventHandler_lambda_cfe91902_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cfe91902_GetErrorMsg

// @f4 0x1414794f0
namespace ns_BSTScatterTableKernel_GetNewEntry_StatsEventList {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerGameScript_Internal_StatsEventListBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerGameScript_Internal_StatsEventListBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerGameScript_Internal_StatsEventListBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerGameScript_Internal_StatsEventListBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerGameScript_Internal_StatsEventListBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerGameScript_Internal_StatsEventListBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerGameScript_Internal_StatsEventListBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerGameScript_Internal_StatsEventListBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerGameScript_Internal_StatsEventListBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_StatsEventList

// @f4 0x1414795e0
namespace ns_BSTArray_MoveItems_Object_int {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize10(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, dest, source, count, 0x10);
}
}   // namespace ns_BSTArray_MoveItems_Object_int

// @f4 0x141479610
namespace ns_BSTScatterTableKernel_NoOpFunctor_StatsEventList {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_StatsEventList()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_StatsEventList

// @f4 0x1414796a0
namespace ns_BSTScatterTableBase_Rehash_StatsEventList {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BGSGameScriptTrackedStatsEventHandler_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_StatsEventList(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BGSGameScriptTrackedStatsEventHandler_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_StatsEventList

// @f4 0x1414797b0
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_StatsEventList {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct SharedList;
void BSTArray_Clear_Object_int(BSTArrayHeapAllocator* array, bool freeMemory);

struct SharedList {
    volatile long refCount;
    uint32_t unk04;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Drops a reference to the shared list, destroying and freeing it on the last one.
void BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(SharedList* list) {
    if (list && _InterlockedDecrement(&list->refCount) == 0) {
        BSTArray_Clear_Object_int(&list->allocator, true);
        BSTArrayBase_dtor(&list->base);
        BSTArrayHeapAllocator_dtor(&list->allocator);
        GetMemoryManager().Deallocate(list, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_StatsEventList

// @f4 0x141479820
namespace ns_BSTArray_Remove_Object_int {
struct Entry { void* ptr; void* value; };
struct Array { BSTArrayHeapAllocator allocator; BSTArrayBase base; };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void*, void*);
int BSScript_Object_DecRef(void*);
void BSScript_Object_dtor(void*);
void BSTArray_DestructItems_int(Array*, uint32_t, uint32_t);
void BSTArray_Remove_Object_int(Array* array, uint32_t start, uint32_t count)
{
    if (count == array->base.size) {
        Entry* items = static_cast<Entry*>(array->allocator.data);
        if (items) {
            if (array->base.size) {
                uint64_t remaining = array->base.size;
                do {
                void* item = items->ptr;
                if (item && BSScript_Object_DecRef(item) == 0) {
                    BSScript_Object_dtor(item);
                    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Instance_cbuffer.Deallocate(item, false);
                }
                ++items;
                } while (--remaining);
            }
            array->base.size = 0;
        }
    } else {
        BSTArray_DestructItems_int(array, start, count);
        array->base.MoveItems(array->allocator.data, start, start + count, array->base.size - start - count, sizeof(Entry));
        array->base.size -= count;
    }
}
}   // namespace ns_BSTArray_Remove_Object_int

// @f4 0x141479900
namespace ns_BSTHashMapBase_Remove_StatsEventList {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_StatsEventList(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_StatsEventList(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_StatsEventList(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_StatsEventList

// @f4 0x141479950
namespace ns_BSTScatterTableKernel_Remove_StatsEventList {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_StatsEventList(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_StatsEventList(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_StatsEventList(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_StatsEventList

// @f4 0x141479970
namespace ns_BSTArray_RemoveAt_BSScript {
struct Entry {
    void* key;
    void* value;
};

struct Iterator {
    Iterator(Entry* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    Entry* ptr;
};

struct EntryArray {
    Iterator BSTArray_RemoveAt_BSScript(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void BSTArray_Remove_Object_int(uint32_t index, uint32_t count);

    Entry* Data() { return static_cast<Entry*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator EntryArray::BSTArray_RemoveAt_BSScript(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    BSTArray_Remove_Object_int(index, 1);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_RemoveAt_BSScript

// @f4 0x1414799e0
namespace ns_BSTScatterTableBase_RemoveAtImpl_StatsEventList {
// src: PC_PDB_2019 0x1414799e0
// BSTScatterTableBase<...>::RemoveAtImpl - erase the entry an iterator points at,
// then move the iterator forward over following empty slots.

struct Entry
{
    void* key;      // 0x00  BSFixedString data pointer
    void* value;    // 0x08  intrusive smart pointer target
    Entry* next;    // 0x10  next entry in the hash chain, null when the slot is empty
};

struct Iterator
{
    Entry* first;   // 0x00  entry the iterator points at
    Entry* second;  // 0x08  one past the end of the table
};

// A cursor over the slot array that knows whether the slot it sits on is empty.
struct Cursor
{
    Entry* cur;
    Entry* end;

    bool AtEmpty() const { return cur < end && cur->next == 0; }
};

struct Table
{
    unsigned int unk00;     // 0x00
    unsigned int capacity;  // 0x04  slot count, a power of two
    unsigned int freeCount; // 0x08
    unsigned int unk0c;     // 0x0c
    Entry* chainEnd;        // 0x10  value a hash chain's last entry points at
    unsigned __int64 unk18; // 0x18
    Entry* table;           // 0x20  slot array

    Iterator BSTScatterTableBase_RemoveAtImpl_StatsEventList(const Iterator& where);
};

void BSTScatterTableEntry_operator_assign_StatsEventList(Entry* dst, const Entry* src);
void BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(void* value);
void BSCRC32_GenerateCRC_uint64(unsigned int& crc, unsigned __int64 data, unsigned int length);
void BSFixedString_dtor(void* key);

Iterator Table::BSTScatterTableBase_RemoveAtImpl_StatsEventList(const Iterator& where)
{
    Entry* entry = where.first;
    if (entry)
    {
        Entry* next = entry->next;
        if (next)
        {
            Entry* removed;
            if (next == chainEnd)
            {
                unsigned int crc;
                BSCRC32_GenerateCRC_uint64(crc, (unsigned __int64)entry->key, 0);
                Entry* slot = table + ((unsigned __int64)crc & (unsigned __int64)(capacity - 1));
                if (slot != entry)
                {
                    Entry* prev = slot;
                    while (prev->next != entry)
                        prev = prev->next;
                    prev->next = chainEnd;
                }
                removed = entry;
                entry += 1;
            }
            else
            {
                BSTScatterTableEntry_operator_assign_StatsEventList(entry, next);
                if (next < entry)
                    entry += 1;
                removed = next;
            }

            void* value = removed->value;
            removed->next = 0;
            BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(value);
            BSFixedString_dtor(removed);
            freeCount += 1;
        }

        Cursor cursor;
        cursor.cur = entry;
        cursor.end = where.second;
        while (cursor.AtEmpty())
            cursor.cur += 1;
        entry = cursor.cur;
    }

    Iterator result;
    result.first = entry;
    result.second = where.second;
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_StatsEventList

// @f4 0x141479ae0
namespace ns_BSTArray_RemoveFast_BSTTuple_BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_int_BSTArrayIterator {
struct Entry {
    void* key;
    void* value;
};

struct Iterator {
    Iterator(Entry* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    Entry* ptr;
};

struct EntryArray {
    Iterator BSTArray_RemoveFast_BSTTuple_BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_int_BSTArrayIterator(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void BSTArray_RemoveFast_BSTTuple_BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_int_uint(uint32_t index, uint32_t count);

    Entry* Data() { return static_cast<Entry*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator EntryArray::BSTArray_RemoveFast_BSTTuple_BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_int_BSTArrayIterator(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    BSTArray_RemoveFast_BSTTuple_BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_int_uint(index, 1);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_RemoveFast_BSTTuple_BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_int_BSTArrayIterator

// @f4 0x141479b50
namespace ns_BSTArray_RemoveFast_BSTTuple_BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_int_uint {
// Stand-in for the array owner (Q5 flagged until include/ has the class).
class Array {
public:
    void* items;         // +0x00
    uint64_t unk08;      // +0x08
    BSTArrayBase base;   // +0x10

    void BSTArray_RemoveFast_BSTTuple_BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_int_uint(int a2, int a3);
};

extern void BSTArray_DestructItems_int(Array*, int, int);

void Array::BSTArray_RemoveFast_BSTTuple_BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_int_uint(int a2, int a3)
{
    uint32_t t = base.size;
    uint32_t n = (uint32_t)a3;
    t = t - (uint32_t)a2 - (uint32_t)a3;
    if (t < (uint32_t)a3) {
        n = t;
    }
    BSTArray_DestructItems_int(this, a2, a3);
    base.MoveItems(items, a2, base.size - n, n, 0x10);
    base.size -= a3;
}
}   // namespace ns_BSTArray_RemoveFast_BSTTuple_BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_int_uint

// @f4 0x141479bd0
namespace ns_BSTScatterTableBase_RemoveImpl_StatsEventList {
struct HashMap
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_StatsEventList(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_StatsEventList(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_StatsEventList(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_StatsEventList

// @f4 0x141479c30
namespace ns_BSTScatterTableBase_ReserveImpl_StatsEventList {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

__forceinline void* AllocateBuckets(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

struct Bucket
{
    uint64_t key;
    uint64_t value;
    Bucket* next;
};

struct HashTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t available;
    uint32_t freeHint;
    Bucket* sentinel;
    void* allocator;
    Bucket* buckets;
};

void BSTScatterTableBase_ReserveImpl_StatsEventList(HashTable* table, uint32_t requested)
{
    if (requested && !table->buckets && !table->capacity)
    {
        uint32_t capacity = 1;
        uint32_t doublings = 31;
        while (capacity < requested && doublings--)
            capacity *= 2;

        Bucket* buckets = static_cast<Bucket*>(AllocateBuckets(capacity * sizeof(Bucket)));
        table->buckets = buckets;
        if (buckets)
        {
            table->capacity = capacity;
            table->available = capacity;
            table->freeHint = capacity;
            for (Bucket* bucket = buckets; capacity; ++bucket, --capacity)
                bucket->next = 0;
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ReserveImpl_StatsEventList

// @f4 0x141479d20
namespace ns_BSTScatterTableDefaultKVStorage_Set_BSFixedString_BSTSmartPointer_GameScript_BGSGameScriptTrackedStatsEventHan {
struct Counted {
    volatile long refCount;  // 00
};

void BSFixedString_operator_assign(void* target, void* source);
void BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(void* member);

struct Object {
    void* unk00;                  // 00
    Counted* object;    // 08
};

// src: reasoned; copies the base part (BSFixedString_operator_assign), then the +8 reference. Name unknown.
void BSTScatterTableDefaultKVStorage_Set_BSFixedString_BSTSmartPointer_GameScript_BGSGameScriptTrackedStatsEventHan(Object* target, Object* source)
{
    BSFixedString_operator_assign(target, source);
    Counted* incoming = source->object;
    Counted* old = target->object;
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        target->object = incoming;
        BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(old);
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_BSFixedString_BSTSmartPointer_GameScript_BGSGameScriptTrackedStatsEventHan

// @f4 0x141479d60
namespace ns_BSTScatterTableDefaultKVStorage_Set_BSFixedString_BSTSmartPointer_GameScript_BGSGameScriptTrackedStatsEventHan_2 {
struct Counted {
    volatile long refCount;  // 00
};

void BSFixedString_operator_assign(void* target, void* source);
void BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(void* member);

struct Object {
    void* unk00;                  // 00
    Counted* object;    // 08
};

// src: reasoned; copies the base part (BSFixedString_operator_assign), then takes the third argument reference into +8. Name unknown.
void BSTScatterTableDefaultKVStorage_Set_BSFixedString_BSTSmartPointer_GameScript_BGSGameScriptTrackedStatsEventHan_2(Object* target, void* source, Counted* const* reference)
{
    BSFixedString_operator_assign(target, source);
    Counted* incoming = *reference;
    Counted* old = target->object;
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        target->object = incoming;
        BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(old);
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_BSFixedString_BSTSmartPointer_GameScript_BGSGameScriptTrackedStatsEventHan_2

// @f4 0x141479db0
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptTrackedStatsEventHandler_2 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_StatsEventList(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSGameScriptTrackedStatsEventHandler_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_StatsEventList(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptTrackedStatsEventHandler_2

// @f4 0x141479f00
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptTrackedStatsEventHandler_2 {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSGameScriptTrackedStatsEventHandler(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_StatsEventList(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSGameScriptTrackedStatsEventHandler_2(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptTrackedStatsEventHandler(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_StatsEventList(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptTrackedStatsEventHandler_2

// @f4 0x14147a000
namespace ns_std_Func_impl_Copy_lambda_1591a3a9 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_1591a3a9;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_1591a3a9b6a71b0468163ee32c1d0231>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_1591a3a9_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_1591a3a9;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_1591a3a9

// @f4 0x14147a090
namespace ns_std_Func_impl_Delete_this_lambda_1591a3a9 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_1591a3a9...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda1591a3a9FuncImpl
{
    virtual Lambda1591a3a9FuncImpl* _Copy(void* where) = 0;
    virtual Lambda1591a3a9FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda1591a3a9FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda1591a3a9FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_1591a3a9

// @f4 0x14147a0f0
namespace ns_std_Func_impl_Do_call_lambda_1591a3a9 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptTrackedStatsEventHandler_lambda_1591a3a9_operator_call(void*);

void std_Func_impl_Do_call_lambda_1591a3a9(Object* apArg1)
{
    BGSGameScriptTrackedStatsEventHandler_lambda_1591a3a9_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_1591a3a9

// @f4 0x14147a100
namespace ns_std_Callable_base_lambda_1591a3a9_0_Get_BGSGameScriptTrackedStatsEventHandler {
void* std_Callable_base_lambda_1591a3a9_0_Get_BGSGameScriptTrackedStatsEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_1591a3a9_0_Get_BGSGameScriptTrackedStatsEventHandler

// @f4 0x14147a110
namespace ns_std_Callable_base_lambda_1591a3a9_0_Get_BGSGameScriptTrackedStatsEventHandler_2 {
void* std_Callable_base_lambda_1591a3a9_0_Get_BGSGameScriptTrackedStatsEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_1591a3a9_0_Get_BGSGameScriptTrackedStatsEventHandler_2

// @f4 0x14147a120
namespace ns_std_Func_impl_Get_lambda_1591a3a9 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_1591a3a9(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_1591a3a9

// @f4 0x14147a130
namespace ns_std_Func_impl_Move_lambda_1591a3a9 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_1591a3a9;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_1591a3a9b6a71b0468163ee32c1d0231>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_1591a3a9_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_1591a3a9;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_1591a3a9

// @f4 0x14147a1c0
namespace ns_std_Func_impl_Target_type_lambda_1591a3a9 {
// src: reasoned name

extern unsigned char lambda_1591a3a9_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_1591a3a9()
{
    return lambda_1591a3a9_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_lambda_1591a3a9

// @f4 0x14147a1d0
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_1591a3a9 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_1591a3a9(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_1591a3a9

// @f4 0x14147a260
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_1591a3a9 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_1591a3a9(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_1591a3a9

// @f4 0x142aded70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptTrackedStatsEventHandler {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptTrackedStatsEventHandler();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptTrackedStatsEventHandler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptTrackedStatsEventHandler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptTrackedStatsEventHandler

// @f4 0x142aded80
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptTrackedStatsEventHandler {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptTrackedStatsEventHandler();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptTrackedStatsEventHandler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptTrackedStatsEventHandler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptTrackedStatsEventHandler

// @f4 0x142aded90
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptTrackedStatsEventHandler {
extern unsigned char EmptyIdentifierSC_BGSGameScriptTrackedStatsEventHandler[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptTrackedStatsEventHandler()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSGameScriptTrackedStatsEventHandler, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptTrackedStatsEventHandler

// @f4 0x142adeda0
namespace ns_init_OnTrackedStatsEventC {
class BSFixedString;
extern BSFixedString OnTrackedStatsEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_OnTrackedStatsEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnTrackedStatsEvent" event literal.
void InitializeOnTrackedStatsEventFixedString()
{
    BSFixedString_ctor_char(&OnTrackedStatsEventC, "OnTrackedStatsEvent");
    atexit_atonexit(atexit_OnTrackedStatsEventC);
}
}   // namespace ns_init_OnTrackedStatsEventC

// @f4 0x142adedd0
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptTrackedStatsEventHandler {
extern float fHk2BSScaleSC_BGSGameScriptTrackedStatsEventHandler;
extern float fBS2HkScaleSC_BGSGameScriptTrackedStatsEventHandler;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSGameScriptTrackedStatsEventHandler()
{
    fBS2HkScaleSC_BGSGameScriptTrackedStatsEventHandler = 1.0f / fHk2BSScaleSC_BGSGameScriptTrackedStatsEventHandler;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptTrackedStatsEventHandler

// @f4 0x142adedf0
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptTrackedStatsEventHandler {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSGameScriptTrackedStatsEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptTrackedStatsEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptTrackedStatsEventHandler()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptTrackedStatsEventHandler, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptTrackedStatsEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptTrackedStatsEventHandler

// @f4 0x142adee20
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptTrackedStatsEventHandler {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSGameScriptTrackedStatsEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptTrackedStatsEventHandler();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptTrackedStatsEventHandler()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptTrackedStatsEventHandler, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptTrackedStatsEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptTrackedStatsEventHandler

// @f4 0x142adee50
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptTrackedStatsEventHandler {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSGameScriptTrackedStatsEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptTrackedStatsEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptTrackedStatsEventHandler()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptTrackedStatsEventHandler, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptTrackedStatsEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptTrackedStatsEventHandler

// @f4 0x142adee80
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptTrackedStatsEventHandler {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSGameScriptTrackedStatsEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptTrackedStatsEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptTrackedStatsEventHandler()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptTrackedStatsEventHandler, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptTrackedStatsEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptTrackedStatsEventHandler

// @f4 0x142adeeb0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptTrackedStatsEventHandler {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptTrackedStatsEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptTrackedStatsEventHandler();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptTrackedStatsEventHandler()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptTrackedStatsEventHandler, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptTrackedStatsEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptTrackedStatsEventHandler

// @f4 0x142adeee0
namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptTrackedStatsEventHandler {
class BSFixedString;

extern BSFixedString sUserFlagConditional_BGSGameScriptTrackedStatsEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptTrackedStatsEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSGameScriptTrackedStatsEventHandler()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSGameScriptTrackedStatsEventHandler, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSGameScriptTrackedStatsEventHandler);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptTrackedStatsEventHandler

// @f4 0x142adef10
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptTrackedStatsEventHandler {
extern float fBS2HkScaleSC_BGSGameScriptTrackedStatsEventHandler;
extern float vBS2HkScaleSC_BGSGameScriptTrackedStatsEventHandler;
extern float vBS2HkScaleSC_m128_f32_1_BGSGameScriptTrackedStatsEventHandler;
extern float vBS2HkScaleSC_m128_f32_2_BGSGameScriptTrackedStatsEventHandler;

// src: reasoned name (static initializer: fills a three-component global from a scalar constant)
void init_bhkConvert_vBS2HkScaleSC_BGSGameScriptTrackedStatsEventHandler()
{
    vBS2HkScaleSC_BGSGameScriptTrackedStatsEventHandler = fBS2HkScaleSC_BGSGameScriptTrackedStatsEventHandler;
    vBS2HkScaleSC_m128_f32_1_BGSGameScriptTrackedStatsEventHandler = fBS2HkScaleSC_BGSGameScriptTrackedStatsEventHandler;
    vBS2HkScaleSC_m128_f32_2_BGSGameScriptTrackedStatsEventHandler = fBS2HkScaleSC_BGSGameScriptTrackedStatsEventHandler;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptTrackedStatsEventHandler

// @f4 0x142adef40
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptTrackedStatsEventHandler {
extern float fHk2BSScaleSC_BGSGameScriptTrackedStatsEventHandler;
extern float vHk2BSScaleSC_BGSGameScriptTrackedStatsEventHandler;
extern float vHk2BSScaleSC_m128_f32_1_BGSGameScriptTrackedStatsEventHandler;
extern float vHk2BSScaleSC_m128_f32_2_BGSGameScriptTrackedStatsEventHandler;

void init_bhkConvert_vHk2BSScaleSC_BGSGameScriptTrackedStatsEventHandler()
{
	vHk2BSScaleSC_BGSGameScriptTrackedStatsEventHandler = fHk2BSScaleSC_BGSGameScriptTrackedStatsEventHandler;
	vHk2BSScaleSC_m128_f32_1_BGSGameScriptTrackedStatsEventHandler = fHk2BSScaleSC_BGSGameScriptTrackedStatsEventHandler;
	vHk2BSScaleSC_m128_f32_2_BGSGameScriptTrackedStatsEventHandler = fHk2BSScaleSC_BGSGameScriptTrackedStatsEventHandler;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptTrackedStatsEventHandler

// @f4 0x142bfbb60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptTrackedStatsEventHandler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptTrackedStatsEventHandler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptTrackedStatsEventHandler

// @f4 0x142bfbb70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptTrackedStatsEventHandler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptTrackedStatsEventHandler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptTrackedStatsEventHandler

// @f4 0x142bfbb80
namespace ns_atexit_OnTrackedStatsEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnTrackedStatsEventC;
void BSFixedString_dtor(void *object);

void atexit_OnTrackedStatsEventC() { BSFixedString_dtor(&OnTrackedStatsEventC); }
}   // namespace ns_atexit_OnTrackedStatsEventC

// @f4 0x142bfbb90
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptTrackedStatsEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSGameScriptTrackedStatsEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptTrackedStatsEventHandler() { BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptTrackedStatsEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptTrackedStatsEventHandler

// @f4 0x142bfbba0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptTrackedStatsEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSGameScriptTrackedStatsEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptTrackedStatsEventHandler() { BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptTrackedStatsEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptTrackedStatsEventHandler

// @f4 0x142bfbbb0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptTrackedStatsEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSGameScriptTrackedStatsEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptTrackedStatsEventHandler() { BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptTrackedStatsEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptTrackedStatsEventHandler

// @f4 0x142bfbbc0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptTrackedStatsEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSGameScriptTrackedStatsEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptTrackedStatsEventHandler() { BSFixedString_dtor(&sStateVarNameC_BGSGameScriptTrackedStatsEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptTrackedStatsEventHandler

// @f4 0x142bfbbd0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptTrackedStatsEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSGameScriptTrackedStatsEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptTrackedStatsEventHandler() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptTrackedStatsEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptTrackedStatsEventHandler

// @f4 0x142bfbbe0
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptTrackedStatsEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSGameScriptTrackedStatsEventHandler;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptTrackedStatsEventHandler() { BSFixedString_dtor(&sUserFlagConditional_BGSGameScriptTrackedStatsEventHandler); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptTrackedStatsEventHandler
