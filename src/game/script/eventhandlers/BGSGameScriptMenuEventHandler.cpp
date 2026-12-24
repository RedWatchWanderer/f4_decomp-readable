// Functions of game/script/eventhandlers/BGSGameScriptMenuEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "Setting.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x141336580
namespace ns_lambda_3917b636_operator_call_BGSGameScriptMenuEventHandler {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_BGSGameScriptMenuEventHandler(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BGSGameScriptMenuEventHandler

// @f4 0x1413365d0
namespace ns_lambda_4b841932_operator_call_BGSGameScriptMenuEventHandler {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_BGSGameScriptMenuEventHandler(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_BGSGameScriptMenuEventHandler

// @f4 0x141336620
namespace ns_GameScript_MenuEventHandler_ctor {
extern "C" void* BSTSingletonSDMBase_pinstanceS_315;
extern "C" void* BSTSingletonSDMBase_pinstanceS_45;
extern "C" char BSTScatterTableKernel_deadbeef_290[];
extern "C" void BSTArrayBase_ctor(void*);
extern "C" void BSTArrayHeapAllocator_ctor(void*);

class MenuOpenCloseEvent {};
class LooksMenuEvent {};
class TutorialEvent {};

template <class T>
struct __declspec(novtable) BSTEventSink {
    virtual void ReceiveEvent(T const*) = 0;
};

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class U>
struct BSTSingletonSDM {
    char pad;
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_315 = static_cast<T*>(this); }
};

struct EventLock : BSSpinLock {
    EventLock() { owningThread = 0; lockCount = 0; }
};

struct EventMap {
    char pad0[0xc];
    unsigned int first;
    unsigned int firstPad;
    unsigned int second;
    void* sentinel;
    char pad1[8];
    void* tail;

    EventMap() : first(0), firstPad(0), second(0), sentinel(BSTScatterTableKernel_deadbeef_290), tail(0) {}
};

struct ListenerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ListenerArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

struct RefBase {
    void** vtable;
    volatile long refCount;
};

struct VMPtr {
    RefBase* value;
    VMPtr() : value(0) {}
};

struct VMHolder {
    char pad[0xb0];
    RefBase* pVM;
};

namespace GameScript {
class MenuEventHandler
    : public BSTEventSink<MenuOpenCloseEvent>
    , public BSTEventSink<LooksMenuEvent>
    , public BSTEventSink<TutorialEvent>
    , public BSTSingletonSDM<MenuEventHandler, BSTSingletonSDMOpStaticBuffer> {
public:
    VMPtr pVM;
    EventLock MenuOpenCloseLock;
    EventMap MenuOpenCloseEvents;
    EventLock LooksMenuEventLock;
    ListenerArray LooksMenuEventListeners;
    EventLock TutorialEventLock;
    EventMap TutorialEventListeners;

    MenuEventHandler();
};

MenuEventHandler::MenuEventHandler() {
    RefBase* next = reinterpret_cast<VMHolder*>(BSTSingletonSDMBase_pinstanceS_45)->pVM;
    RefBase* current = pVM.value;
    if (next != current) {
        if (next) {
            _InterlockedIncrement(&next->refCount);
        }
        pVM.value = next;
        if (current) {
            if (_InterlockedDecrement(&current->refCount) == 0)
                reinterpret_cast<void (*)(RefBase*, unsigned int)>(current->vtable[0])(current, 1);
        }
    }
}
}

// src: PC_PDB_2019 0x141336620
}   // namespace ns_GameScript_MenuEventHandler_ctor

// @f4 0x141336740
namespace ns_GameScript_MenuEventHandler_dtor {
// Forward declarations for callees
void BSTScatterTableBase_KillTable_BGSGameScriptMenuEventHandler(void* a1, void* a2, char a3);
void BSTArray_Clear_BGSGameScriptBroadcastEventMgr(void* a1, char a2);
void BSTArrayBase_dtor(void* a1);
void BSTArrayHeapAllocator_dtor(void* a1);

// Data symbols (vtables) - arrays so the name decays to the address
extern const void* BSTEventSink_MenuOpenCloseEvent_vftable[];
extern const void* BSTEventSink_LooksMenuEvent_vftable[];
extern const void* BSTEventSink_TutorialEvent_vftable[];
extern const void* GameScript_MenuEventHandler_vftable[];
extern const void* GameScript_MenuEventHandler_vftable_2[];
extern const void* GameScript_MenuEventHandler_vftable_3[];
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_315;

// The NoOpFunctor static struct
extern void* BSTScatterTableKernel_NoOpFunctor_BGSGameScriptMenuEventHandler[];

struct BSIntrusiveRefCounted {
    void** vtable;
    volatile long refCount;
};

// MenuEventHandler destructor // src: PDB 1.10.155
void __fastcall GameScript_MenuEventHandler_dtor(void* thisptr)
{
    // Set vtable for MenuOpenCloseEvent subobject
    *(const void**)thisptr = GameScript_MenuEventHandler_vftable;

    // Set vtables for LooksMenuEvent and TutorialEvent subobjects
    *(const void**)((char*)thisptr + 8) = GameScript_MenuEventHandler_vftable_2;
    *(const void**)((char*)thisptr + 0x10) = GameScript_MenuEventHandler_vftable_3;

    // Kill TutorialEventListeners scatter table at offset 0x90
    BSTScatterTableBase_KillTable_BGSGameScriptMenuEventHandler((char*)thisptr + 0x90, BSTScatterTableKernel_NoOpFunctor_BGSGameScriptMenuEventHandler, 1);

    // Clear LooksMenuEventListeners BSTArray at offset 0x68
    BSTArray_Clear_BGSGameScriptBroadcastEventMgr((char*)thisptr + 0x68, 1);

    // Destroy BSTArrayBase at offset 0x78
    BSTArrayBase_dtor((char*)thisptr + 0x78);

    // Destroy BSTArrayHeapAllocator at offset 0x68
    BSTArrayHeapAllocator_dtor((char*)thisptr + 0x68);

    // Kill MenuOpenCloseEvents scatter table at offset 0x38
    BSTScatterTableBase_KillTable_BGSGameScriptMenuEventHandler((char*)thisptr + 0x38, BSTScatterTableKernel_NoOpFunctor_BGSGameScriptMenuEventHandler, 1);

    // Release pVM reference at offset 0x20
    BSIntrusiveRefCounted* pVM = *(BSIntrusiveRefCounted**)((char*)thisptr + 0x20);
    if (pVM != nullptr) {
        if (_InterlockedDecrement(&pVM->refCount) == 0) {
            ((void(__fastcall*)(BSIntrusiveRefCounted*, int))pVM->vtable[0])(pVM, 1);
        }
    }

    // Restore remaining vtables
    *(const void**)((char*)thisptr + 0x10) = BSTEventSink_TutorialEvent_vftable;
    *(const void**)((char*)thisptr + 8) = BSTEventSink_LooksMenuEvent_vftable;
    *(const void**)thisptr = BSTEventSink_MenuOpenCloseEvent_vftable;

    // Clear singleton pointer
    BSTSingletonSDMBase_pinstanceS_315 = 0;
}
}   // namespace ns_GameScript_MenuEventHandler_dtor

// @f4 0x141336810
namespace ns_GameScript_MenuEventHandler_RegisterForAllGameEvents {
struct GameScript_MenuEventHandler_RegisterForAllGameEvents_Base {
    char unknown0[8];
};

struct GameScript_MenuEventHandler_RegisterForAllGameEvents_Object {
    char unknown0[8];
    GameScript_MenuEventHandler_RegisterForAllGameEvents_Base sinkA;
    GameScript_MenuEventHandler_RegisterForAllGameEvents_Base sinkB;

    void GameScript_MenuEventHandler_RegisterForAllGameEvents();
};

struct GameScript_MenuEventHandler_RegisterForAllGameEvents_Manager {
    char unknown0[0x18];
    char registry[0x108];
    char listeners[8];
};

struct GameScript_MenuEventHandler_RegisterForAllGameEvents_Other {
    char unknown0[8];
    char listeners[8];
};

void BSTEventSource_MenuOpenCloseEvent_RegisterSink(void* registry, GameScript_MenuEventHandler_RegisterForAllGameEvents_Object* object);
void BSTEventSource_TutorialEvent_RegisterSink(void* listeners, GameScript_MenuEventHandler_RegisterForAllGameEvents_Base* sink);
void BSTEventSource_LooksMenuEvent_RegisterSink(void* listeners, GameScript_MenuEventHandler_RegisterForAllGameEvents_Base* sink);

extern GameScript_MenuEventHandler_RegisterForAllGameEvents_Manager* BSTSingletonSDMBase_pinstanceS_26;
extern GameScript_MenuEventHandler_RegisterForAllGameEvents_Other* BSTSingletonSDMBase_pinstanceS_255;

// Removes the object from the manager's registry and from both listener lists.
void GameScript_MenuEventHandler_RegisterForAllGameEvents_Object::GameScript_MenuEventHandler_RegisterForAllGameEvents()
{
    GameScript_MenuEventHandler_RegisterForAllGameEvents_Base* sink = 0;
    if (BSTSingletonSDMBase_pinstanceS_26) {
        BSTEventSource_MenuOpenCloseEvent_RegisterSink(BSTSingletonSDMBase_pinstanceS_26->registry, this);
        BSTEventSource_TutorialEvent_RegisterSink(BSTSingletonSDMBase_pinstanceS_26->listeners, this ? &sinkB : 0);
    }
    if (BSTSingletonSDMBase_pinstanceS_255) {
        if (this) {
            sink = &sinkA;
        }
        BSTEventSource_LooksMenuEvent_RegisterSink(BSTSingletonSDMBase_pinstanceS_255->listeners, sink);
    }
}
}   // namespace ns_GameScript_MenuEventHandler_RegisterForAllGameEvents

// @f4 0x141336890
namespace ns_GameScript_MenuEventHandler_UnregisterForAllGameEvents {
extern void* BSTSingletonSDMBase_pinstanceS_26;
extern void* BSTSingletonSDMBase_pinstanceS_255;
extern "C" void BSTEventSource_MenuOpenCloseEvent_UnregisterSink(void*, void*);
extern "C" void BSTEventSource_TutorialEvent_UnregisterSink(void*, void*);
extern "C" void BSTEventSource_LooksMenuEvent_UnregisterSink(void*, void*);
void GameScript_MenuEventHandler_UnregisterForAllGameEvents(const void* self) {

    if (BSTSingletonSDMBase_pinstanceS_26) {
        BSTEventSource_MenuOpenCloseEvent_UnregisterSink((char*)BSTSingletonSDMBase_pinstanceS_26 + 0x18, (void*)self);
        void* sink = self ? (void*)((const char*)self + 0x10) : 0;
        BSTEventSource_TutorialEvent_UnregisterSink((char*)BSTSingletonSDMBase_pinstanceS_26 + 0x120, sink);
    }
    if (BSTSingletonSDMBase_pinstanceS_255) {
        void* sink = self ? (void*)((const char*)self + 8) : 0;
        BSTEventSource_LooksMenuEvent_UnregisterSink((char*)BSTSingletonSDMBase_pinstanceS_255 + 8, sink);
    }
}
}   // namespace ns_GameScript_MenuEventHandler_UnregisterForAllGameEvents

// @f4 0x141336f50
namespace ns_GameScript_MenuEventHandler_RegisterForMenuOpenCloseEvent {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Context
{
    void* source;
};

struct Table
{
    void GameScript_AddToMapAndCall_BGSGameScriptMenuEventHandler_2(void* arg, Context* context) throw();
};

struct Dispatcher
{
    char pad00[0x28];
    BSSpinLock lock;                  // 0x28
    Table table;            // 0x30

    void GameScript_MenuEventHandler_RegisterForMenuOpenCloseEvent(void** source, void* arg);
};

void Dispatcher::GameScript_MenuEventHandler_RegisterForMenuOpenCloseEvent(void** source, void* arg)
{
    if (*source)
    {
        ScopedMemoryContext memoryContext(0x12);
        BSAutoLock guard(&lock);
        Context context = { source };
        table.GameScript_AddToMapAndCall_BGSGameScriptMenuEventHandler_2(arg, &context);
    }
}
}   // namespace ns_GameScript_MenuEventHandler_RegisterForMenuOpenCloseEvent

// @f4 0x1413370d0
namespace ns_GameScript_MenuEventHandler_UnregisterForAllMenuOpenCloseEvents {
extern unsigned tls_index;                // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS_2;  // thread-local load marker

// BSSpinLock::Lock  // src: PDB 1.10.155
extern void BSSpinLock_Lock(BSSpinLock* apLock, const char* apId);

extern void GameScript_UnregisterForAllEvents_BGSGameScriptMenuEventHandler(void* apObject, const void* pEmptyString, void* pMenuOpenCloseEvents);
extern void BSFixedString_ctor_char(void* dst, const void* src);
extern __int64 atexit_atonexit(void (*destructor)(void*));
extern void atexit_BSFixedString_QEmptyString_empty(void* p);

extern unsigned BSFixedString_QEmptyString_local_static_guard;
extern unsigned char BSFixedString_QEmptyString_empty[];
extern const unsigned char string_2[];

// src: PDB 1.10.155
struct MenuEventHandler
{
    char pad0[0x28];
    BSSpinLock MenuOpenCloseLock;    // 0x28
    void* MenuOpenCloseEvents;       // 0x30
};

// src: PDB 1.10.155
struct BSTSmartPointer
{
    void* pPtr;
};

// Saves the thread-local load marker on entry.
struct GuardHolder
{
    int saved;
    GuardHolder() : saved(etMemContextS_2) { etMemContextS_2 = 18; }
};

// Holds the spin lock pointer.
struct LockHolder
{
    BSSpinLock* lock;
    LockHolder(MenuEventHandler* apHandler) : lock(&apHandler->MenuOpenCloseLock) {}
};

// GameScript::MenuEventHandler::UnregisterForAllMenuOpenCloseEvents  // src: PDB 1.10.155
void GameScript_MenuEventHandler_UnregisterForAllMenuOpenCloseEvents(MenuEventHandler* apHandler, BSTSmartPointer* apObject)
{
    if (apObject->pPtr != nullptr)
    {
        GuardHolder guard;
        LockHolder holder(apHandler);

        BSSpinLock_Lock(holder.lock, nullptr);

        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard |= 1u;
            BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, string_2);
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }

        GameScript_UnregisterForAllEvents_BGSGameScriptMenuEventHandler(apObject, BSFixedString_QEmptyString_empty, &apHandler->MenuOpenCloseEvents);

        if (holder.lock != nullptr)
        {
            holder.lock->Unlock();
        }

        etMemContextS_2 = guard.saved;
    }
}
}   // namespace ns_GameScript_MenuEventHandler_UnregisterForAllMenuOpenCloseEvents

// @f4 0x141337270
namespace ns_GameScript_MenuEventHandler_UnregisterForLooksMenuEvent {
// The interlocked intrinsics take a pointer to a volatile long.
typedef volatile long InterlockedLong;

extern __declspec(thread) uint32_t etMemContextS_2;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    int Find(const T& item) const
    {
        int index = -1;
        for (uint32_t i = 0; i < size && index == -1; ++i) {
            if (static_cast<T*>(data)[i] == item)
                index = i;
        }
        return index;
    }
};

void BSTArray_Remove_BGSGameScriptMenuEventHandler(BSTArray<void*>* array, uint32_t index, uint32_t count) throw();

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            if (count - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((InterlockedLong*)&lock->lockCount, 0, count);
            } else {
                _InterlockedDecrement((InterlockedLong*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

// Sets the thread's current context id for the lifetime of the scope.
struct ScopedThreadContext {
    ScopedThreadContext(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedThreadContext() { etMemContextS_2 = saved; }
    uint32_t saved;
};

struct ListenerRegistry {
    char pad[0x60];
    BSSpinLock lock;
    BSTArray<void*> listeners;
};

// src: reasoned name (removes an entry from a lock-guarded pointer array)
void RemoveRegisteredListener(ListenerRegistry* registry, void** item)
{
    if (*item) {
        ScopedThreadContext context(0x12);
        BSAutoLock guard(&registry->lock);
        int index = registry->listeners.Find(*item);
        if (index != -1)
            BSTArray_Remove_BGSGameScriptMenuEventHandler(&registry->listeners, index, 1);
    }
}
}   // namespace ns_GameScript_MenuEventHandler_UnregisterForLooksMenuEvent

// @f4 0x141337360
namespace ns_GameScript_MenuEventHandler_RegisterForTutorialEvent {
extern __declspec(thread) int etMemContextS_2;

void BSSpinLock_Lock(BSSpinLock* lock, int unk) throw();
void GameScript_AddToMapAndCall_BGSGameScriptMenuEventHandler(void* a, void* c, void* const& b) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS_2; etMemContextS_2 = value; }
    ~ContextGuard() { etMemContextS_2 = saved; }
};

struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() {
        if (lock) {
            uint32_t expected = lock->lockCount;
            uint32_t desired = expected - 1;
            if (desired == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, desired, expected);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct A {
    uint8_t pad0[0x80];
    BSSpinLock lock;
};

struct B {
    void* ptr;
};

void GameScript_MenuEventHandler_RegisterForTutorialEvent(A* a, B* b, void* c)
{
    if (b->ptr != 0)
    {
        ContextGuard guard(0x12);
        AutoLock lock(&a->lock);
        GameScript_AddToMapAndCall_BGSGameScriptMenuEventHandler((uint8_t*)a + 0x88, c, b);
    }
}
}   // namespace ns_GameScript_MenuEventHandler_RegisterForTutorialEvent

// @f4 0x1413374e0
namespace ns_GameScript_MenuEventHandler_UnregisterForAllTutorialEvents {
// src: PC_PDB_2019 0x1413374e0
// GameScript::MenuEventHandler::UnregisterForAllTutorialEvents (Game/Script/EventHandlers/BGSGameScriptMenuEventHandler.cpp):
// drops every tutorial-event registration of a script object, under the tutorial lock and the script memory context.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString();

    const char* pData;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    operator T*() const { return pPtr; }

    T* pPtr;
};

namespace BSScript
{
    class Object;
    class IVirtualMachine;
}

class MenuOpenCloseEvent;
class LooksMenuEvent;
class TutorialEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class T>
struct BSTSDMTraits
{
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, template <class> class Buffer>
struct BSTSingletonSDM : public BSTSDMTraits<T>, public Buffer<T>
{
};

namespace GameScript
{
    namespace Internal
    {
        class EventRegistrationObjectList;
    }

    // BSTHashMap<BSFixedString, BSTSmartPointer<Internal::EventRegistrationObjectList>> (scatter table).
    struct EventRegistrationMap
    {
        uint64_t uiHashPad;
        uint32_t uiPad08;
        uint32_t uiCapacity;
        uint32_t uiFree;
        uint32_t uiGood;
        void* pSentinel;
        uint64_t uiAllocatorPad;
        void* pEntries;
    };

    class MenuEventHandler : public BSTEventSink<MenuOpenCloseEvent>,
                             public BSTEventSink<LooksMenuEvent>,
                             public BSTEventSink<TutorialEvent>,
                             public BSTSingletonSDM<MenuEventHandler, BSTSingletonSDMOpStaticBuffer>
    {
    public:
        void UnregisterForAllTutorialEvents(const BSTSmartPointer<BSScript::Object>& apObject) throw();

        BSTSmartPointer<BSScript::IVirtualMachine> pVM;
        BSSpinLock MenuOpenCloseLock;
        EventRegistrationMap MenuOpenCloseEvents;
        BSSpinLock LooksMenuEventLock;
        BSTArray<BSTSmartPointer<BSScript::Object> > LooksMenuEventListeners;
        BSSpinLock TutorialEventLock;
        EventRegistrationMap TutorialEvents;
    };
}

// The function-local `static BSFixedString empty("")` of UnregisterForAllTutorialEvents, its init guard and its
// atexit destructor thunk (spelled out so they bind to the game's data).
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
void atexit_BSFixedString_QEmptyString_empty();

// GameScript::`anonymous namespace'::UnregisterForAllEvents<GameScript::Internal::EventRegistrationObjectList>
void GameScript_UnregisterForAllEvents_BGSGameScriptMenuEventHandler(const BSTSmartPointer<BSScript::Object>& apObject, const BSFixedString& aEventName,
                   GameScript::EventRegistrationMap& arEvents) throw();

void GameScript::MenuEventHandler::UnregisterForAllTutorialEvents(const BSTSmartPointer<BSScript::Object>& apObject) throw()
{
    if (apObject)
    {
        MemoryContextScope context(0x12);
        BSAutoLock<BSSpinLock> locker(TutorialEventLock);
        if (!(BSFixedString_QEmptyString_local_static_guard & 1))
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            new (&BSFixedString_QEmptyString_empty) BSFixedString("");
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        GameScript_UnregisterForAllEvents_BGSGameScriptMenuEventHandler(apObject, BSFixedString_QEmptyString_empty, TutorialEvents);
    }
}
}   // namespace ns_GameScript_MenuEventHandler_UnregisterForAllTutorialEvents

// @f4 0x1413375d0
namespace ns_GameScript_MenuEventHandler_ValidMenuName {
extern void* BSTSingletonSDMBase_pinstanceS_26;

uint8_t UI_IsMenuRegistered(void*);

bool GameScript_MenuEventHandler_ValidMenuName()
{
    if (BSTSingletonSDMBase_pinstanceS_26 != 0) {
        if (UI_IsMenuRegistered(BSTSingletonSDMBase_pinstanceS_26) != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_GameScript_MenuEventHandler_ValidMenuName

// @f4 0x1413377a0
namespace ns_GameScript_MenuEventHandler_ProcessEvent_TutorialEvent_BSTEventSource_TutorialEvent {
extern __declspec(thread) int etMemContextS_2;

void BSSpinLock_Lock(BSSpinLock* lock, int unk) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS_2; etMemContextS_2 = value; }
    ~ContextGuard() { etMemContextS_2 = saved; }
};

struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() {
        if (lock) {
            uint32_t expected = lock->lockCount;
            uint32_t desired = expected - 1;
            if (desired == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, desired, expected);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct TutorialEvent {
    uint64_t unk0;
    void* msg;
};

struct DispatchFunctor {
    void* handler;
    const TutorialEvent* arEvent;
    void** passocMessage;
};

void GameScript_GetFromMapCallAndClear_BGSGameScriptMenuEventHandler_3(void* listeners, const TutorialEvent& arEvent, DispatchFunctor& dispatchFunctor) throw();

uint32_t GameScript_MenuEventHandler_ProcessEvent_TutorialEvent_BSTEventSource_TutorialEvent(uint8_t* self, const TutorialEvent& arEvent, void* __formal)
{
    ContextGuard guard(0x12);
    void* passocMessage = arEvent.msg;
    DispatchFunctor dispatchFunctor;
    dispatchFunctor.handler = self - 0x10;
    dispatchFunctor.arEvent = &arEvent;
    dispatchFunctor.passocMessage = &passocMessage;
    AutoLock lock((BSSpinLock*)(self + 0x70));
    GameScript_GetFromMapCallAndClear_BGSGameScriptMenuEventHandler_3(self + 0x78, arEvent, dispatchFunctor);
    return 0;
}
}   // namespace ns_GameScript_MenuEventHandler_ProcessEvent_TutorialEvent_BSTEventSource_TutorialEvent

// @f4 0x141337ae0
namespace ns_GameScript_Internal_EventRegistrationObjectList_RemoveRegistration {
struct TableEntry;

// A hash table keyed by 64-bit values.
struct Table
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    uint64_t unk10;                  // 0x10
    uint64_t unk18;                  // 0x18
    TableEntry* entries;   // 0x20
};

// Owns the table at 0x10.
struct TableOwner
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    Table table;           // 0x10
};

// Hashes a 64-bit key.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
// Removes the entry for key; removed receives a one-byte result.
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler(Table* table, TableEntry* entries, uint32_t hash, const uint64_t* key,
                   uint8_t* removed);

// Removes key from the owner's table.
bool GameScript_Internal_EventRegistrationObjectList_RemoveRegistration(TableOwner* owner, const uint64_t* key)
{
    Table* table = &owner->table;
    uint8_t removed;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler(table, table->entries, hash, key, &removed);
}
}   // namespace ns_GameScript_Internal_EventRegistrationObjectList_RemoveRegistration

// @f4 0x141337b30
namespace ns_GameScript_Internal_EventRegistrationObjectList_HandleEvent_BSScript_IVirtualMachine_BSFixedString_bool {
class BSFixedString;
namespace BSScript {
class IVirtualMachine;
class Object;
}

class BSIntrusiveRefCounted {
    uint32_t refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
struct BSTScatterTableDefaultHashPolicy;

template <class T, class RefCountPolicy>
class BSTSmartPointer {
    T* ptr;
};

// src: reasoned names for the hash table's slot metadata and storage.
template <class T, class HashPolicy>
struct BSTSet {
    struct Entry {
        T value;
        Entry* next;
    };

    class const_iterator {
    public:
        const_iterator(const BSTSet& table, bool atEnd)
            : current(nullptr), limit(nullptr)
        {
            const Entry* entries = table.allocator.entries;
            if (entries) {
                limit = entries + table.capacity;
                if (atEnd) {
                    current = limit;
                } else {
                    current = entries;
                    while (CanSkipEntry())
                        ++current;
                }
            }
        }

        const T& operator*() const { return current->value; }
        bool operator!=(const const_iterator& rhs) const { return current != rhs.current; }

        const_iterator& operator++()
        {
            do {
                ++current;
            } while (CanSkipEntry());
            return *this;
        }

    private:
        bool CanSkipEntry() const { return current < limit ? current->next == nullptr : false; }

        const Entry* current;
        const Entry* limit;
    };

    const_iterator begin() const { return const_iterator(*this, false); }
    const_iterator end() const { return const_iterator(*this, true); }

    uint64_t hashState;
    uint32_t tableSize;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    const Entry* sentinel;

    struct {
        uint64_t allocatorState;
        Entry* entries;
    } allocator;
};

namespace GameScript {
namespace Internal {

class EventRegistrationObjectList : public BSIntrusiveRefCounted {
public:
    void HandleEvent(BSScript::IVirtualMachine& aVM, const BSFixedString& arMenuName, bool abOpening);

private:
    BSTSet<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
           BSTScatterTableDefaultHashPolicy> RegistrationSet;
};

}
}

namespace {

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> RegisteredObject;
typedef BSTSet<RegisteredObject, BSTScatterTableDefaultHashPolicy> RegistrationTable;

// src: reasoned names for the event dispatch captures and visitation results.
struct MenuEventDispatch {
    BSScript::IVirtualMachine& vm;
    const BSFixedString& menuName;
    bool& opening;
};

enum VisitResult { Stop, Continue };
const uint32_t MenuEventMemoryContext = 18;

// src: reasoned name for the scoped thread allocation context override.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t context) : previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    ~ScopedMemoryContext() { etMemContextS_2 = previousContext; }

private:
    uint32_t previousContext;
};

}

extern "C" VisitResult lambda_5fa9d02a_operator_call(const MenuEventDispatch* dispatch, const RegisteredObject& object);

// src: PC_PDB_2019 0x141337b30
void GameScript::Internal::EventRegistrationObjectList::HandleEvent(
    BSScript::IVirtualMachine& aVM, const BSFixedString& arMenuName, bool abOpening)
{
    ScopedMemoryContext memoryContext(MenuEventMemoryContext);
    const MenuEventDispatch dispatch = {aVM, arMenuName, abOpening};

    RegistrationTable::const_iterator current = RegistrationSet.begin();
    const RegistrationTable::const_iterator end = RegistrationSet.end();
    VisitResult result = Continue;
    for (; current != end && result == Continue; ++current)
        result = lambda_5fa9d02a_operator_call(&dispatch, *current);
}
}   // namespace ns_GameScript_Internal_EventRegistrationObjectList_HandleEvent_BSScript_IVirtualMachine_BSFixedString_bool

// @f4 0x141337da0
namespace ns_GameScript_Internal_EventRegistrationObjectList_Save {
// src: reasoned (buffered write cursor used by BSStorage)
struct BSStorageBuffer
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cursor; // 0x10
};

// src: reasoned (BSStorage stream with optional write buffer and virtual Write at slot 5)
class BSStorageStream
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual int32_t Write(uint32_t numBytes, const void* data); // slot 5

    uint64_t unk08;
    BSStorageBuffer* buffer; // 0x10
    bool useBuffer;          // 0x18
};

int32_t BSStorage_PrepareStreamBuffer(BSStorageStream* stream, uint32_t numBytes);

// Writes a 32-bit value to the stream, using the direct buffer when enabled.
inline int32_t WriteUInt32(BSStorageStream* stream, const uint32_t& value)
{
    int32_t error;
    if (stream->useBuffer && stream->buffer)
    {
        error = BSStorage_PrepareStreamBuffer(stream, 4);
        if (error == 0)
        {
            BSStorageBuffer* buf = stream->buffer;
            memcpy(buf->cursor, &value, 4);
            buf->cursor += 4;
        }
    }
    else
    {
        error = stream->Write(4, &value);
    }
    return error;
}

// src: reasoned (serialization context passed to the entry writer)
struct ScriptEventSaveContext
{
    BSStorageStream* stream;
    void* owner;
};

// src: reasoned (counted entry range stored at +0x10)
struct ScriptEventEntryList
{
    uint32_t unk00;
    uint32_t end;   // 0x04
    uint32_t begin; // 0x08
};

void BSTScatterTableBase_ForEachImpl_BGSGameScriptMenuEventHandler_2(ScriptEventEntryList* list, ScriptEventSaveContext** context);

// src: reasoned (GameScript event list owner that serializes its entry count and items)
struct ScriptEventListOwner
{
    bool SaveEventList(void* owner, void*, BSStorageStream* stream); // src: reasoned

    uint64_t unk00;
    uint64_t unk08;
    ScriptEventEntryList list; // 0x10
};

// src: reasoned (writes the entry count to the stream and serializes each entry on success)
bool ScriptEventListOwner::SaveEventList(void* owner, void*, BSStorageStream* stream)
{
    ScriptEventSaveContext context;
    context.stream = stream;
    context.owner = owner;
    ScriptEventEntryList* entries = &list;
    uint32_t count = entries->end - entries->begin;
    bool ok = WriteUInt32(stream, count) == 0;
    if (ok)
    {
        ScriptEventSaveContext* contextPtr = &context;
        BSTScatterTableBase_ForEachImpl_BGSGameScriptMenuEventHandler_2(entries, &contextPtr);
    }
    return ok;
}
}   // namespace ns_GameScript_Internal_EventRegistrationObjectList_Save

// @f4 0x141337e50
namespace ns_GameScript_Internal_EventRegistrationObjectList_Load {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

struct Args
{
    void* second;
    void* first;
};

struct Owner
{
    uint8_t pad00[8];
    uint8_t sub[1];             // 0x08

    void GameScript_Internal_EventRegistrationObjectList_Load(void* a, void* unused, void* b, void* c);
};

void GameScript_LoadSet_BGSGameScriptMenuEventHandler(void* sub, Args* args, void* b, void* c) throw();

void Owner::GameScript_Internal_EventRegistrationObjectList_Load(void* a, void* unused, void* b, void* c)
{
    ScopedMemoryContext context(0x12);
    Args args;
    args.second = b;
    args.first = a;
    GameScript_LoadSet_BGSGameScriptMenuEventHandler(sub, &args, b, c);
}
}   // namespace ns_GameScript_Internal_EventRegistrationObjectList_Load

// @f4 0x141337ec0
namespace ns_GameScript_Internal_EventRegistrationObjectList_DumpEventInformationToLog {
struct BSTSmartPointerIntrusiveRefCount
{
};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};
class BSIntrusiveRefCounted
{
public:
    unsigned int uiRefCount;
};


namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

// A set stores only the key.
struct BSTSetKeyValuePolicy
{
};
template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    Key kKey;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
    typedef Key key_type;
    typedef BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>, Allocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >, 8> table_traits;
};

// The scatter table sits at +8 (two empty bases before it).
template <class Traits>
class BSTSetBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTSetKeyValuePolicy,
                   public BSTScatterTableBase<typename Traits::table_traits>
{
public:
    typedef BSTScatterTableBase<typename Traits::table_traits> table_type;

    // Adapts a key-only functor for ForEachImpl.
    template <class F>
    struct SetForEachConstShimFunctor
    {
        BSContainer::ForEachResult operator()(const typename Traits::key_type& arKey) const { return (*pFunctor)(arKey); }
        const F* pFunctor;
    };

    template <class F>
    __forceinline void ForEach(const F& arFunctor) const
    {
        SetForEachConstShimFunctor<F> kShim = {&arFunctor};
        this->ForEachImpl(kShim);
    }
};


template <class Key, template <class> class HashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<Key, HashPolicy, BSTScatterTableHeapAllocator> >
{
};

namespace BSScript
{
    class Object;
    class ErrorLogger;
}

namespace GameScript
{
    namespace Internal
    {
        class EventRegistrationObjectList : public BSIntrusiveRefCounted
        {
        public:
            // The DumpEventInformationToLog lambda's captures; its call operator is out of line (a lambda type cannot be named here).
            struct DumpObjectFunctor
            {
                BSContainer::ForEachResult lambda_f9f22f9d_operator_call(const BSTSmartPointer<BSScript::Object>& arspObject) const;
                BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::Object>& arspObject) const { return lambda_f9f22f9d_operator_call(arspObject); }
                const char* pLinePrefix;
                const char* pEventMessage;
                const char* pEventData;
                unsigned __int64 uiObject;
                const BSFixedString& rScriptName;
                BSScript::ErrorLogger& rLogger;
            };

            void DumpEventInformationToLog(const char* apLinePrefix, const char* apEventMessage, const char* apEventData, unsigned __int64 aObject,
                                           const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;

            BSTSet<BSTSmartPointer<BSScript::Object>, BSTScatterTableDefaultHashPolicy> RegistrationSet;
        };

        // src: PC_PDB_2019 0x141337ec0
        void EventRegistrationObjectList::DumpEventInformationToLog(const char* apLinePrefix, const char* apEventMessage, const char* apEventData,
                                                                    unsigned __int64 aObject, const BSFixedString& aScriptName,
                                                                    BSScript::ErrorLogger& arLogger) const
        {
            DumpObjectFunctor kFunctor = {apLinePrefix, apEventMessage, apEventData, aObject, aScriptName, arLogger};
            RegistrationSet.ForEach(kFunctor);
        }
    }
}
}   // namespace ns_GameScript_Internal_EventRegistrationObjectList_DumpEventInformationToLog

// @f4 0x1413380f0
namespace ns_lambda_3f5623e4_operator_call {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS_2;
void __fastcall BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(void* arr, uint32_t newSize);
void __fastcall BSScript_Variable_Cleanup(void* var);
void __fastcall BSScript_Variable_FromString(void* var, const void* s);
uint32_t __fastcall BSScript_TypeInfo_GetRawType(const void* var);
}

struct MemCtx {
    uint32_t saved;
    MemCtx(uint32_t ctx) : saved(etMemContextS_2) { etMemContextS_2 = ctx; }
    ~MemCtx() { etMemContextS_2 = saved; }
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
    const void* f00;
    uint64_t f08;
    const bool* f10;
};

// src: PC_PDB_2019 0x1413380f0
bool PackStruct(const Src& src, VarArray& outArr) {
    MemCtx ctx(0x12);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(&outArr, 2);
    {
        Variable tmp(TypeInfo(2));
        BSScript_Variable_FromString(&tmp, src.f00);
        tmp.Swap(outArr.data[0]);
    }
    {
        bool b1 = *src.f10;
        Variable tmp(TypeInfo(5));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 5) {
            tmp.value = b1 ? 1ull : 0ull;
        }
        tmp.Swap(outArr.data[1]);
    }
    return true;
}
}   // namespace ns_lambda_3f5623e4_operator_call

// @f4 0x141338390
namespace ns_lambda_756bd238_operator_call {
// src: PC_PDB_2019 0x141338390

extern "C" __declspec(thread) unsigned int etMemContextS_2;

namespace BSScript {
class TypeInfo {
public:
    union { unsigned __int64 raw; struct { unsigned int type; unsigned int reserved; }; };
    TypeInfo() {}
    TypeInfo(unsigned int t) { raw = 0; type = t; }
};
class Variable {
public:
    TypeInfo m_type;
    unsigned __int64 m_data;
    void FromString(BSFixedString const&);
private:
    void Cleanup();
    friend struct VarAccess;
};
struct VarAccess { static void cleanup(Variable& v) { v.Cleanup(); } };
}
class BSScrapArrayAllocator {};
template<class T, class A>
class BSTArray {
public:
    bool SetSize(unsigned int);
    char pad00[8];
    T* data;
};
extern "C" void BSScript_Internal_CreateVarFromValue_BGSMessage(BSScript::Variable&, void*, void*);
struct Captures { void* string; void* second; void* message; };
struct Saved { unsigned int v; };
struct ArgsRef { BSTArray<BSScript::Variable,BSScrapArrayAllocator>* p; };
struct U64W { unsigned __int64 v; };

static inline void swap64(unsigned __int64& a, unsigned __int64& b)
{
    unsigned __int64 tmp = a;
    a = b;
    b = tmp;
}

extern "C" bool lambda_756bd238_operator_call(Captures* self, BSTArray<BSScript::Variable, BSScrapArrayAllocator>* arArgs)
{
    ArgsRef ar = { arArgs };
    Saved sv = { etMemContextS_2 };
    etMemContextS_2 = 0x12;

    ar.p->SetSize(2);

    BSScript::Variable temp;
    temp.m_type = BSScript::TypeInfo(2);
    temp.m_data = 0;
    temp.FromString(*(BSFixedString*)self->string);

    BSScript::Variable* vars = ar.p->data;
    U64W keep = { temp.m_type.raw };
    temp.m_type.raw = vars[0].m_type.raw;
    vars[0].m_type.raw = keep.v;
    swap64(temp.m_data, vars[0].m_data);
    BSScript::VarAccess::cleanup(temp);

    BSScript_Internal_CreateVarFromValue_BGSMessage(temp, *(void**)self->message, self->second);
    BSScript::Variable* vars2 = ar.p->data;
    U64W keep2 = { temp.m_type.raw };
    temp.m_type.raw = vars2[1].m_type.raw;
    vars2[1].m_type.raw = keep2.v;
    swap64(temp.m_data, vars2[1].m_data);
    BSScript::VarAccess::cleanup(temp);

    etMemContextS_2 = sv.v;
    return true;
}
}   // namespace ns_lambda_756bd238_operator_call

// @f4 0x1413384d0
namespace ns_lambda_641fe83a_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0;
};

struct Object2
{
    Object4* m0;
    Object3* m8;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8(void*);
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual int vf5(int, void*);
    uint8_t pad8[0x8];
    Object5* m10;
    unsigned char m18;
};

struct Object5
{
    uint8_t pad0[0x10];
    Object6* m10;
};

struct Object6
{
    void* m0;
};

extern "C" int BSStorage_PrepareStreamBuffer(void*, unsigned __int64);

unsigned int lambda_641fe83a_operator_call(Object2* apArg1, Object* apArg2)
{
    void* tmp = apArg1->m8->vf8(apArg2->m0);
    Object4* storage = apArg1->m0;
    int result;
    if (storage->m18 != 0 && storage->m10 != 0)
    {
        result = BSStorage_PrepareStreamBuffer(storage, 8);
        if (result == 0)
        {
            Object5* buffer = storage->m10;
            Object6* ptr = buffer->m10;
            ptr->m0 = tmp;
            ++buffer->m10;
        }
    }
    else
    {
        result = storage->vf5(8, &tmp);
    }
    return result == 0;
}
}   // namespace ns_lambda_641fe83a_operator_call

// @f4 0x141338580
namespace ns_lambda_fe3797e5_operator_call {
struct Provider {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual int find(uint32_t kind, void** out);
};

struct Validator {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual bool check(void* captured, void* arg);
};

struct Context {
    Provider* provider;
    Validator* validator;
};

struct ErrorCapture {
    void* vtable;
    void** capturedPtr;
};

struct Message {
    void* m_captured;
    void* m_vtable;
    void* m_functor;
    void* m_msg;
};

struct ErrorString {
    void* data;
};

struct ErrorHandler {
    virtual void release(int flags);
    virtual void unk08() ;
    virtual void unk10() ;
    virtual void unk18() ;
    virtual void unk20() ;
    virtual void unk28() ;
    virtual void unk30() ;
    virtual void unk38() ;
    virtual void unk40() ;
    virtual void unk48() ;
    virtual void unk50() ;
    virtual void unk58() ;
    virtual void unk60() ;
    virtual void unk68() ;
    virtual void unk70() ;
    virtual void unk78() ;
    virtual void unk80() ;
    virtual void unk88() ;
    virtual void unk90() ;
    virtual void unk98() ;
    virtual void unka0() ;
    virtual void unka8() ;
    virtual void unkb0() ;
    virtual void unkb8() ;
    virtual void unkc0() ;
    virtual void unkc8() ;
    virtual void unkd0() ;
    virtual void unkd8() ;
    virtual void unke0() ;
    virtual void unke8() ;
    virtual void unkf0() ;
    virtual void unkf8() ;
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void report(ErrorCapture* capture, uint32_t flags);
    long refCount;
};

struct Global {
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98;
    uint64_t unka0; uint64_t unka8;
    ErrorHandler* handler;
};

extern Global* BSTSingletonSDMBase_pinstanceS_45;
extern "C" char BSScript_Internal_CachedErrorMessageImpl_lambda_4cddb4c3_vftable[];

void BSScript_ICachedErrorMessage_ctor(ErrorCapture* capture);
void BSFixedString_ctor_void(ErrorString* message);
void BSFixedString_dtor(ErrorString* message);
void BSScript_ICachedErrorMessage_dtor(ErrorCapture* capture);

bool lambda_fe3797e5_operator_call(Context* self, void* arg, bool* output)
{
    void* found;
    void* captured = 0;
    int rc = self->provider->find(8, &found);
    captured = (rc == 0) ? found : captured;
    bool failed = (rc == 0);

    if (failed && !self->validator->check(captured, arg))
    {
        *output = false;

        ErrorHandler* handler = 0;
        ErrorHandler* candidate = BSTSingletonSDMBase_pinstanceS_45->handler;
        if (candidate) {
            handler = candidate;
            _InterlockedIncrement(&candidate->refCount);
        }

        Message msg;
        msg.m_captured = &captured;
        BSScript_ICachedErrorMessage_ctor((ErrorCapture*)&msg.m_vtable);
        msg.m_vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_4cddb4c3_vftable;
        msg.m_functor = &msg.m_captured;
        BSFixedString_ctor_void((ErrorString*)&msg.m_msg);

        handler->report((ErrorCapture*)&msg.m_vtable, 2);

        BSFixedString_dtor((ErrorString*)&msg.m_msg);
        BSScript_ICachedErrorMessage_dtor((ErrorCapture*)&msg.m_vtable);

        if (_InterlockedDecrement(&handler->refCount) == 0)
            handler->release(1);
    }

    return failed;
}
}   // namespace ns_lambda_fe3797e5_operator_call

// @f4 0x1413386b0
namespace ns_lambda_4cddb4c3_operator_call {
extern "C" {
    extern const char string_1084[];
    extern const char string_2[];
    void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* buf, const char* fmt, void* arg);
    void BSFixedString_operator_shl(void* dst, const char* s);
}

struct _FmtBuf_1413386b0 {
    char buf[0x400];
    const char* ptr;
    uint32_t f408;
    _FmtBuf_1413386b0() : ptr(0), f408(0) {}
    const char* CStr() const { return ptr ? ptr : string_2; }
};

// Formats the object tag string into a stack buffer and assigns the destination string.
// src: reasoned name
void FormatLabel(void*** a, void* dst) {
    _FmtBuf_1413386b0 b;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&b, string_1084, **a);
    BSFixedString_operator_shl(dst, b.CStr());
}
}   // namespace ns_lambda_4cddb4c3_operator_call

// @f4 0x141338750
namespace ns_lambda_f9f22f9d_operator_call {
struct Object;
struct Object2;

struct Object
{
    void* m0;
};

struct Object2
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    int lambda_f9f22f9d_operator_call(Object* apArg2);
};

struct StackObj30
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_87334e7a_vftable[];
void BSFixedString_ctor_void(void*);
void BSFixedString_dtor(void*);
int BSFixedString_QLength(void*);
void* BSScript_Object_GetHandle(void*);
void BSScript_ICachedErrorMessage_ctor(void*);
void BSScript_ICachedErrorMessage_dtor(void*);
void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(void*, void*, unsigned int);
bool BSScript_IsTypeOrParentType(void*, void*);

int Object2::lambda_f9f22f9d_operator_call(Object* apArg2)
{
    StackObj20 tmp;
    StackObj30 tmp2;
    if (apArg2->m0 != 0 && BSScript_Object_GetHandle(apArg2->m0) == this->m18)
    {
        if (BSFixedString_QLength(this->m20) == 0 || BSScript_IsTypeOrParentType(this->m20, apArg2->m0) != 0)
        {
            (&tmp2.m20)[0] = apArg2;
            (&tmp2.m8)[0] = this->m0;
            (&tmp2.m10)[0] = this->m8;
            (&tmp2.m18)[0] = this->m10;
            void* value2 = this->m28;
            BSScript_ICachedErrorMessage_ctor(&tmp);
            tmp.m0 = BSScript_Internal_CachedErrorMessageImpl_lambda_87334e7a_vftable;
            tmp.m8 = &tmp2.m8;
            BSFixedString_ctor_void(&tmp2.m0);
            BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(value2, &tmp, 0);
            BSFixedString_dtor(&tmp2.m0);
            BSScript_ICachedErrorMessage_dtor(&tmp);
        }
    }
    return 1;
}
}   // namespace ns_lambda_f9f22f9d_operator_call

// @f4 0x141338850
namespace ns_lambda_87334e7a_operator_call {
class BSFixedString
{
public:
    BSFixedString &operator=(const char *text);
};

struct Source
{
    void *object;
};

struct Registration
{
    const char *prefix;
    const char *name;
    const char *event;
    Source *source;
};

struct TextBuffer
{
    char data[1024];
    const char *text;
    uint32_t length;
};

void BSScript_Object_CastToString(void *object, char *buffer, uint32_t size, int flags);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(TextBuffer *buffer, const char *format, ...);
extern char string_2;

void lambda_87334e7a_operator_call(Registration *registration, BSFixedString *result)
{
    char name[1024];
    BSScript_Object_CastToString(registration->source->object, name, 1024, 0);
    TextBuffer buffer;
    buffer.text = 0;
    buffer.length = 0;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, "%s%s is registered for %s \"%s\"", registration->prefix,
                  name, registration->name, registration->event);
    *result = buffer.text ? buffer.text : &string_2;
}
}   // namespace ns_lambda_87334e7a_operator_call

// @f4 0x141338900
namespace ns_lambda_8714908a_operator_call {
uint64_t BSFixedString_QString(uint64_t);

int64_t lambda_8714908a_operator_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult161 = BSFixedString_QString(arg3);
    const uint64_t callResult271 = BSFixedString_QString(arg2);
    const uint32_t callResult381 = static_cast<uint32_t>(_stricmp(reinterpret_cast<const char*>(callResult271), reinterpret_cast<const char*>(callResult161)));
    return static_cast<int64_t>(static_cast<int32_t>(callResult381));
}
}   // namespace ns_lambda_8714908a_operator_call

// @f4 0x141338940
namespace ns_lambda_8714908a_helper_func_cdecl {
extern "C" const char* BSFixedString_QString(void* object);

// src: reasoned name — compares two objects' names case-insensitively.
int64_t lambda_8714908a_helper_func_cdecl(void* self, void* other)
{
    const char* otherName = BSFixedString_QString(other);
    const char* ownName = BSFixedString_QString(self);
    return _stricmp(ownName, otherName);
}
}   // namespace ns_lambda_8714908a_helper_func_cdecl

// @f4 0x1413389a0
namespace ns_lambda_68cc1dcd_operator_call {
uint64_t BSFixedString_QString(uint64_t);
uint64_t BSStorage_WriteString(uint64_t, uint64_t, uint8_t);

bool lambda_68cc1dcd_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSFixedString_QString(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult2 = BSStorage_WriteString(value2, callResult1, 1);
    return static_cast<uint32_t>(callResult2) == 0;
}
}   // namespace ns_lambda_68cc1dcd_operator_call

// @f4 0x141338cb0
namespace ns_lambda_7acb2a14_operator_call {
uint64_t BSStorage_ReadString_BSFixedString_bool(uint64_t, uint64_t, uint8_t);

bool lambda_7acb2a14_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult1 = BSStorage_ReadString_BSFixedString_bool(value1, arg2, 1);
    return static_cast<uint32_t>(callResult1) == 0;
}
}   // namespace ns_lambda_7acb2a14_operator_call

// @f4 0x141338d10
namespace ns_lambda_d1eaaa89_operator_call {
struct ScatterTableEntry;

struct ScatterTable {
    uint8_t reserved[0x10];
    uint8_t buckets[0x20];
    ScatterTableEntry* entry;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& out, uint64_t data, uint32_t len);
}

bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler(ScatterTable* table,
                   ScatterTableEntry* entry,
                   uint32_t crc,
                   const uint64_t* key,
                   uint64_t* scratch);

struct Closure {
    const uint64_t* key;
};

struct Argument {
    ScatterTable* table;
};

bool lambda_d1eaaa89_operator_call(Closure* self, Argument* arg) {
    const uint64_t* key = self->key;
    ScatterTable* table = arg->table;
    uint32_t crc;
    uint8_t scratch;
    BSCRC32::GenerateCRC(crc, *key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler(
        reinterpret_cast<ScatterTable*>(table->buckets),
        table->entry, crc, key, reinterpret_cast<uint64_t*>(&scratch));
}
}   // namespace ns_lambda_d1eaaa89_operator_call

// @f4 0x141338f40
namespace ns_lambda_55872eda_operator_call {
namespace BSScript {

// src: PC_PDB_2019 (BSScript::TypeInfo, reduced)
class TypeInfo
{
public:
    enum RawType
    {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    TypeInfo() : uiRawType(0) {}
    explicit TypeInfo(RawType aeType) : uiRawType(0) { eRawType = aeType; }

    RawType GetRawType() const;

    union
    {
        RawType eRawType;
        unsigned __int64 uiRawType;
    };
};

// src: PC_PDB_2019 (BSScript::Variable, 16 bytes; its destructor releases the value)
class Variable
{
public:
    Variable() : uiValue(0) {}
    explicit Variable(const TypeInfo& arType) : VarType(arType), uiValue(0) {}
    ~Variable() { Cleanup(); }

    void SetUInt(unsigned int auiValue)
    {
        if (VarType.GetRawType() == TypeInfo::kInt)
            uiValue = auiValue;
    }

    Variable& operator=(Variable&& arRHS)
    {
        TypeInfo type = arRHS.VarType;
        arRHS.VarType = VarType;
        VarType = type;
        unsigned __int64 value = arRHS.uiValue;
        arRHS.uiValue = uiValue;
        uiValue = value;
        return *this;
    }

    TypeInfo VarType;           // 00
    unsigned __int64 uiValue;   // 08

private:
    void Cleanup();
};

}   // namespace BSScript

// src: PC_PDB_2019 (BSScrapArrayAllocator: scrap heap, block, capacity)
class BSScrapArrayAllocator
{
public:
    void* pScrapHeap;       // 00
    void* pData;            // 08
    uint32_t uiCapacity;    // 10
};

// src: PC_PDB_2019 (BSTArray<T, BSScrapArrayAllocator>, reduced)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->pData)[auiIndex]; }
};

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiSaved(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiSaved; }

    uint32_t uiSaved;
};

// The lambda from BGSGameScriptMenuEventHandler.cpp that packs the captured int as the event's only script argument.
struct PackMenuEventIntArgFunctor
{
    const unsigned int& ruiValue;

    bool operator()(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const throw();
};

// src: PC_PDB_2019 0x141338f40
bool PackMenuEventIntArgFunctor::operator()(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const throw()
{
    MemoryContextScope kScope(0x12);
    arArgs.SetSize(1);
    unsigned int uiValue = ruiValue;
    BSScript::TypeInfo kType(BSScript::TypeInfo::kInt);
    BSScript::Variable kArg(kType);
    kArg.SetUInt(uiValue);
    arArgs[0] = static_cast<BSScript::Variable&&>(kArg);
    return true;
}
}   // namespace ns_lambda_55872eda_operator_call

// @f4 0x1413390b0
namespace ns_lambda_12aeae8b_operator_call {
// The hash of a key.  src: reasoned name
struct Hash
{
    unsigned int value;    // 0x00
    unsigned int m_pad04;  // 0x04
};

// The iterator the removal fills in.  src: reasoned name
struct Iter
{
    unsigned int m_index;   // 0x00
};

// The key holder.  src: reasoned name
struct Obj
{
    void* m_p0;   // 0x00
};

// The map.  src: reasoned name
struct Map
{
    char pad000[0x10];
    char m_x10[0x20];
    void* m_p30;   // 0x30
};

// The owner.  src: reasoned name
struct Self
{
    Obj* m_p0;   // 0x00
};

// The argument.  src: reasoned name
struct Some
{
    Map* m_p0;   // 0x00
};

// Computes the hash of the key.  src: reasoned name
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(Hash* aOut, void* aKey, unsigned int aSeed);

// Removes the entry for the key.  src: reasoned name
extern "C" void BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler(void* aMap, void* aEntry, unsigned int aHash, void* aKey, Iter* aIter);

// Removes the entry for the key.
// src: reasoned name
void lambda_12aeae8b_operator_call(Self* self, Some* a2)
{
    Obj* p = self->m_p0;
    Map* m = a2->m_p0;

    Hash h;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&h, p->m_p0, 0);

    Iter it;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler((char*)m + 0x10, m->m_p30, h.value, p, &it);
}
}   // namespace ns_lambda_12aeae8b_operator_call

// @f4 0x141339110
namespace ns_lambda_cf9010ab_operator_call {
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
void lambda_cf9010ab_operator_call(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, "%sMenu Events:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace ns_lambda_cf9010ab_operator_call

// @f4 0x1413391a0
namespace ns_lambda_f544f7e4_operator_call {
const char* BSFixedString_QString(const void* name) throw();
void GameScript_Internal_EventRegistrationObjectList_DumpEventInformationToLog(void* target, const char* a, const char* b, const char* c, void* d, void* e, void* f);

struct Named
{
    char pad[0x40];
    const char* name;
};

struct Owner
{
    void* f0;
    void* f8;
    void* f10;
    Named* source;
};

int lambda_f544f7e4_operator_call(Owner* self, void* name, void** target)
{
    if (*target)
    {
        const char* c = BSFixedString_QString(name);
        const char* n = self->source->name;
        GameScript_Internal_EventRegistrationObjectList_DumpEventInformationToLog(*target, n ? n : "", "menu open/close events for", c, self->f0, self->f8, self->f10);
    }
    return 1;
}
}   // namespace ns_lambda_f544f7e4_operator_call

// @f4 0x141339250
namespace ns_lambda_ff8660c1_operator_call {
struct RefHolder
{
    void* handle;
    void* name;
    void* logger;
    void* source;
};

struct RefOwner
{
    void* object;
};

struct ErrorContext
{
    void* source;
    void* owner;
};

struct CachedError
{
    void* vt;
    void* context;
};

struct ErrorFrame
{
    ErrorContext context;
    CachedError error;
    BSFixedString text;
};

extern unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_911f8ecd_vftable[];

void* BSScript_Object_GetHandle(void*);
int BSFixedString_QLength(void*);
bool BSScript_IsTypeOrParentType(void*, void*);
void BSScript_ICachedErrorMessage_ctor(void*) throw();
void BSFixedString_ctor_void(void*);
void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(void*, void*, unsigned int);
void BSFixedString_dtor(void*);
void BSScript_ICachedErrorMessage_dtor(void*);

int lambda_ff8660c1_operator_call(RefHolder* apArg1, RefOwner* apArg2)
{
    if (apArg2->object != 0 && BSScript_Object_GetHandle(apArg2->object) == apArg1->handle)
    {
        if (BSFixedString_QLength(apArg1->name) == 0 || BSScript_IsTypeOrParentType(apArg1->name, apArg2->object))
        {
            ErrorFrame frame;
            frame.context.source = apArg1->source;
            void* logger = apArg1->logger;
            frame.context.owner = apArg2;
            BSScript_ICachedErrorMessage_ctor(&frame.error);
            frame.error.vt = BSScript_Internal_CachedErrorMessageImpl_lambda_911f8ecd_vftable;
            frame.error.context = &frame.context;
            BSFixedString_ctor_void(&frame.text);
            BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(logger, &frame.error, 0);
            BSFixedString_dtor(&frame.text);
            BSScript_ICachedErrorMessage_dtor(&frame.error);
        }
    }
    return 1;
}
}   // namespace ns_lambda_ff8660c1_operator_call

// @f4 0x141339340
namespace ns_lambda_3a36554d_operator_call {
char* BSFixedString_QString(char*);
void GameScript_Internal_EventRegistrationObjectList_DumpEventInformationToLog(char*, char*, const char*, char*, char*, char*, char*);
extern char string_2[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_3a36554d_operator_call(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg2);
    if (value1 != 0) {
        char* result2 = BSFixedString_QString(arg1);
        char* value3 = *reinterpret_cast<char**>((arg0 + 0x10));
        char* value4 = *reinterpret_cast<char**>((arg0 + 0x18));
        char* value5 = *reinterpret_cast<char**>((value4 + 0x40));
        char* value6 = *reinterpret_cast<char**>((arg0 + 0x8));
        char* value7 = *reinterpret_cast<char**>(arg0);
        char* value8 = *reinterpret_cast<char**>(arg2);
        char* value9 = value5 != 0 ? value5 : string_2;
        GameScript_Internal_EventRegistrationObjectList_DumpEventInformationToLog(value8, value9, "tutorial event", result2, value7, value6, value3);
    }
    return 1;
}
}   // namespace ns_lambda_3a36554d_operator_call

// @f4 0x1413393e0
namespace ns_lambda_911f8ecd_operator_call {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* value);
    const char* c_str() const { return data ? data : ""; }

    const char* data;
};

class FixedLengthMemoryManagementPol
{
};

template <class CharT, uint32_t Size, class Policy>
class BSStringT
{
public:
    int SPrintF(const char* format, ...);
    const char* Get() const { return pData ? pData : ""; }

    CharT staticBuffer[Size];
    CharT* pData;
    uint32_t lengthInfo;
};

namespace BSScript
{
    class Object
    {
    public:
        void CastToString(char* buffer, uint32_t length, bool flag) const;
    };
}

struct ScriptObjectRef
{
    BSScript::Object* object;
};

struct MenuEventHandler
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    BSFixedString prefix;
};

struct MenuEventLogFunctor
{
    MenuEventHandler* handler;
    ScriptObjectRef* objectRef;

    void lambda_911f8ecd_operator_call(BSFixedString& arMessage) const;
};

void MenuEventLogFunctor::lambda_911f8ecd_operator_call(BSFixedString& arMessage) const
{
    char objectName[1024];
    objectRef->object->CastToString(objectName, sizeof(objectName), false);

    BSStringT<char, 1024, FixedLengthMemoryManagementPol> buffer;
    buffer.pData = 0;
    buffer.lengthInfo = 0;
    buffer.SPrintF("%s%s is registered for looks menu events", handler->prefix.c_str(), objectName);

    arMessage = buffer.Get();
}
}   // namespace ns_lambda_911f8ecd_operator_call

// @f4 0x1413394a0
namespace ns_lambda_3a3c1c96_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3a3c1c96_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3a3c1c96_operator_call

// @f4 0x141339520
namespace ns_lambda_ea62e13a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_ea62e13a_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_ea62e13a_operator_call

// @f4 0x141339590
namespace ns_BSScript_Internal_CreateVarFromValue_BGSMessage {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor_BSScriptTypeInfo(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_BSScript_ObjectTypeInfo_bool(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject_BSScriptVariable(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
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
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject_BGSMessage(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x6c: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_BGSMessage(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0x6c, typeInfo))
                source = BSScript_TypeInfo_ctor_BSScriptTypeInfo(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x6c, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            BSScript_Internal_BindCObject_BGSMessage(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_BSScript_ObjectTypeInfo_bool(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject_BSScriptVariable(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_BGSMessage

// @f4 0x1413397e0
namespace ns_lambda_3b9bc070_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3b9bc070_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_3b9bc070_operator_call

// @f4 0x141339830
namespace ns_lambda_3b9bc070_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3b9bc070_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_3b9bc070_helper_func_cdecl

// @f4 0x1413398b0
namespace ns_lambda_98746db9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_98746db9_operator_call(void* context, void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_98746db9_operator_call

// @f4 0x1413398d0
namespace ns_lambda_98746db9_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_98746db9_helper_func_cdecl(void* item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_98746db9_helper_func_cdecl

// @f4 0x141339930
namespace ns_lambda_fb16b42b_operator_call {
namespace BSStorageDefs {
enum ErrorCode { E_NO_ERROR = 0 };
}

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class BSFixedString {
public:
    const char* QString() const;
};

class BSStorage {
public:
    BSStorageDefs::ErrorCode WriteString(const char* apString, bool abTerminate);
};

struct SaveStorageWrapper {
    BSStorage* mpStorage;
    BSStorageDefs::ErrorCode WriteString(const BSFixedString& aKey, bool abTerminate) const {
        return mpStorage->WriteString(aKey.QString(), abTerminate);
    }
};

namespace BSScript {
class IVMSaveLoadInterface;
struct IHandleReaderWriter;
}

namespace GameScript {
bool SaveEmptySet(BSStorage& arStorage);

namespace Internal {
class EventRegistrationObjectList {
public:
    bool Save(const BSScript::IVMSaveLoadInterface& arSaveLoadInterface,
              const BSScript::IHandleReaderWriter& arHandleReaderWriter,
              BSStorage& arStorage) const;
};
}
}

struct Lambda_fb16b42b9f66e88dc3caf2fc1338de59 {
    bool* pbSuccess;
    SaveStorageWrapper* pWrapper;
    const BSScript::IVMSaveLoadInterface* pSaveLoadInterface;
    const BSScript::IHandleReaderWriter* pHandleReaderWriter;
    BSStorage* pStorage;

    BSContainer::ForEachResult operator()(const BSFixedString& aKey, GameScript::Internal::EventRegistrationObjectList* const& apValue) const;
};

// src: PC_PDB_2019 0x141339930
BSContainer::ForEachResult Lambda_fb16b42b9f66e88dc3caf2fc1338de59::operator()(
    const BSFixedString& aKey,
    GameScript::Internal::EventRegistrationObjectList* const& apValue) const
{
    *pbSuccess = *pbSuccess && (pWrapper->WriteString(aKey, true) == BSStorageDefs::E_NO_ERROR);
    if (apValue) {
        *pbSuccess = *pbSuccess && apValue->Save(*pSaveLoadInterface, *pHandleReaderWriter, *pStorage);
    } else {
        *pbSuccess = *pbSuccess && GameScript::SaveEmptySet(*pStorage);
    }
    return *pbSuccess ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace ns_lambda_fb16b42b_operator_call

// @f4 0x141339a10
namespace ns_lambda_d8beac9d_operator_call {
// src: PC_PDB_2019 0x141339a10

struct ScatterTable {
    uint32_t pad00;
    uint32_t freeCount;
    uint32_t capacity;
    bool empty() const { return (freeCount - capacity) == 0; }
};

struct List {
    char pad_00[0x10];
    ScatterTable table;
    char pad_1C[0x14];
    void* entries;
};

struct MatchFunctor {};
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* crc, unsigned __int64 key, unsigned int seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler(void* table, void* entries, unsigned int crc, void* key, void* functor);

uint32_t lambda_d8beac9d_operator_call(void* a_this, void* a_formal, List*& apList, bool& arbRemove)
{
    arbRemove = true;
    List* list = apList;
    if (list)
    {
        uint32_t crc;
        void* key = *(void**)a_this;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&crc, *(unsigned __int64*)key, 0);

        MatchFunctor functor;
        BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler(&list->table, list->entries, crc, key, &functor);

        arbRemove = apList->table.empty();
    }
    return 1;
}
}   // namespace ns_lambda_d8beac9d_operator_call

// @f4 0x141339a90
namespace ns_BSScript_Internal_BindCObject_BGSMessage {
extern "C" void __fastcall BSScript_ObjectBindPolicy_BindObject(void* target, void* src, void* val);

struct _141339a90_Ref {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct _141339a90_Holder {
    void* f00;
    _141339a90_Ref* ref;
};

struct _141339a90_Ctx {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct _141339a90_Target {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(_141339a90_Target*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct _141339a90_Self {
    _141339a90_Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, _141339a90_Ctx* ctx, _141339a90_Target* tgt);
};

void __fastcall _141339a90_Self::ApplyValue(void* key, _141339a90_Ctx* ctx, _141339a90_Target* tgt) {
    _141339a90_Ref* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (tgt->Resolve(sp->data, &id)) {
        void* val = ctx->v7(0x6c, key);
        if (ctx->v1(id, val) || val == ctx->v6()) {
            BSScript_ObjectBindPolicy_BindObject(tgt->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_BGSMessage

// @f4 0x14133a1b0
namespace ns_BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_ctor_BGSGameScriptMenuEventHandler {
void BSScript_Object_IncRef(void* ptr);

struct RefPtr {
    void* pointee;
};

RefPtr* BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_ctor_BGSGameScriptMenuEventHandler(RefPtr* self, const RefPtr* rhs)
{
    self->pointee = rhs->pointee;
    if (rhs->pointee)
        BSScript_Object_IncRef(rhs->pointee);
    return self;
}
}   // namespace ns_BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_ctor_BGSGameScriptMenuEventHandler

// @f4 0x14133a600
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptMenuEventHandler {
// Pooled key handle: equality compares the pointers; destroyed out of line.  src: reasoned (layout from use)
struct ScatterTableKey {
    bool operator==(const ScatterTableKey& other) const { return data == other.data; }
    const void* data;
};
extern void BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptMenuEventHandler(ScatterTableKey* key);

struct ScatterTableEntry
{
    ScatterTableKey key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by a pooled handle: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const ScatterTableKey* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptMenuEventHandler(&entry->key);
                    } else {
                        entry->next = 0;
                        BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptMenuEventHandler(&entry->key);
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptMenuEventHandler

// @f4 0x14133aab0
namespace ns_BSTSetBase_ForEach_lambda_5fa9d02a {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int lambda_5fa9d02a_operator_call(void* context, Slot* slot);
int BSTSetBase_ForEach_lambda_5fa9d02a(Table* table, void* context) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = lambda_5fa9d02a_operator_call(context, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace ns_BSTSetBase_ForEach_lambda_5fa9d02a

// @f4 0x14133ab50
namespace ns_BSTSetBase_ForEach_lambda_641fe83a {
void BSTScatterTableBase_ForEachImpl_BGSGameScriptMenuEventHandler_2(void* self, void** value);

void BSTSetBase_ForEach_lambda_641fe83a(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_BGSGameScriptMenuEventHandler_2((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_641fe83a

// @f4 0x14133ab70
namespace ns_BSTSetBase_ForEach_lambda_74e9058b {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int lambda_74e9058b_operator_call(void* context, Slot* slot);
int BSTSetBase_ForEach_lambda_74e9058b(Table* table, void* context) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = lambda_74e9058b_operator_call(context, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace ns_BSTSetBase_ForEach_lambda_74e9058b

// @f4 0x14133ac10
namespace ns_BSTArray_ForEach_lambda_dab78333 {
struct Object;
void BSScript_Object_IncRef(Object* object);

struct ObjectPointer {
    __forceinline ObjectPointer(Object* object) : object(object) {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ObjectPointer(const ObjectPointer& other);
    Object* object;
};

struct Visitor;
uint32_t lambda_dab78333_operator_call(Visitor* visitor, ObjectPointer object);

template <class T>
struct Array {
    struct It {
        __forceinline It() : position(0) {}
        __forceinline bool operator!=(const It& other) const {
            return position != other.position;
        }
        __forceinline It& operator++() {
            ++position;
            return *this;
        }
        __forceinline T& operator*() const {
            return *position;
        }
        T* position;
    };
    __forceinline It begin() const {
        It it;
        if (size) {
            it.position = data;
        }
        return it;
    }
    __forceinline It end() const {
        It it;
        if (size) {
            it.position = data + size;
        }
        return it;
    }

    uint32_t BSTArray_ForEach_lambda_dab78333(Visitor* visitor) const;

    T* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

// Visits every object until the visitor stops.
template <>
uint32_t Array<Object*>::BSTArray_ForEach_lambda_dab78333(Visitor* visitor) const {
    uint32_t result = 1;
    for (It it = begin(), last = end(); it != last; ++it) {
        result = lambda_dab78333_operator_call(visitor, ObjectPointer(*it));
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_dab78333

// @f4 0x14133acb0
namespace ns_BSTSetBase_ForEach_lambda_f9f22f9d {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int lambda_f9f22f9d_operator_call(void* context, Slot* slot);
int BSTSetBase_ForEach_lambda_f9f22f9d(Table* table, void* context) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = lambda_f9f22f9d_operator_call(context, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace ns_BSTSetBase_ForEach_lambda_f9f22f9d

// @f4 0x14133ad50
namespace ns_BSTArray_ForEach_lambda_fa07bce2 {
struct ScriptObject;

// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct ObjectArray
{
    void* pBuffer;          // +0x00
    unsigned __int64 cap;   // +0x08
    unsigned int iSize;     // +0x10
};

extern "C" void BSScript_Object_IncRef(ScriptObject* object);
extern "C" int lambda_fa07bce2_operator_call(void* functor, ScriptObject** item);

extern "C" int BSTArray_ForEach_lambda_fa07bce2(ObjectArray* array, void* functor)
{
    ScriptObject** pBuffer;
    if (array->iSize == 0)
        pBuffer = nullptr;
    else
        pBuffer = (ScriptObject**)array->pBuffer;

    ScriptObject** end;
    if (array->iSize == 0)
        end = nullptr;
    else
        end = (ScriptObject**)array->pBuffer + array->iSize;

    if (pBuffer != end)
    {
        int result;
        do
        {
            ScriptObject* object = *pBuffer;
            ScriptObject** item = &object;
            if (object != nullptr)
                BSScript_Object_IncRef(object);
            result = lambda_fa07bce2_operator_call(functor, item);
            if (result != 1)
                break;
            ++pBuffer;
        } while (pBuffer != end);
        return result;
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_fa07bce2

// @f4 0x14133adf0
namespace ns_BSTArray_ForEach_lambda_ff8660c1 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_ff8660c1_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_ff8660c1(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_ff8660c1_operator_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_ff8660c1

// @f4 0x14133ae60
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_3a36554d {
// Source unit: Game/Script/EventHandlers/BGSGameScriptMenuEventHandler.cpp

extern const char string_1086[];   // "tutorial event"

namespace BSScript
{
	class Object;
	class ErrorLogger;
}

namespace GameScript
{
	namespace Internal
	{
		class EventRegistrationObjectList;
	}
}

// src: PDB 1.10.155 - the interned string handle held in every scatter-table slot.
class BSFixedString
{
public:
	const char* pString;   // 00
};

// src: PDB 1.10.155 - the handler the recorded events belong to.
class EventHandlerPrefixSource
{
public:
	unsigned char gap00[0x40];   // 00
	const char* pString;         // 40
};

// src: PDB 1.10.155 - the functor MenuEventHandler::DumpEventInformationToLog passes in.
class DumpEventFunctor
{
public:
	BSScript::Object* aObject;                       // 00
	BSFixedString aScriptName;                       // 08
	BSScript::ErrorLogger* arLogger;                 // 10
	const EventHandlerPrefixSource* indentedPrefix;  // 18
};

// src: PDB 1.10.155 - BSTSmartPointer<EventRegistrationObjectList, BSTSmartPointerIntrusiveRefCount>.
class EventRegistrationListPointer
{
public:
	GameScript::Internal::EventRegistrationObjectList* pPtr;   // 00
};

// src: PDB 1.10.155 - one scatter-table slot: the key, the value and the chain link.
class BSTScatterTableEntry
{
public:
	BSFixedString Key;                    // 00
	EventRegistrationListPointer Value;   // 08
	BSTScatterTableEntry* pNext;          // 10
};

class BSTScatterTable
{
public:
	unsigned char gap00[4];            // 00
	unsigned int uiSize;               // 04  // src: PDB 1.10.155
	unsigned char gap08[0x18];         // 08
	BSTScatterTableEntry* pTable;      // 20  // src: PDB 1.10.155

	void BSTScatterTableBase_ForEachImpl_lambda_3a36554d(const DumpEventFunctor& aFunctor) const;
};

struct ScatterIterator
{
	BSTScatterTableEntry* entry;   // 00
	BSTScatterTableEntry* stop;    // 08

	ScatterIterator() : entry(nullptr), stop(nullptr) {}

	void seek()
	{
		while (keepSeeking(entry, stop))
			++entry;
	}

private:
	static bool keepSeeking(BSTScatterTableEntry* current, BSTScatterTableEntry* stop)
	{
		return current < stop && current->pNext == nullptr;
	}
};

static ScatterIterator tableBegin(const BSTScatterTable* table)
{
	BSTScatterTableEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries;
		it.stop = entries + table->uiSize;
		it.seek();
	}
	return it;
}

static ScatterIterator tableEnd(const BSTScatterTable* table)
{
	BSTScatterTableEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries + table->uiSize;
		it.stop = it.entry;
	}
	return it;
}

extern "C" const char* BSFixedString_QString(const BSFixedString* aString);   // BSFixedString::QString

// src: PDB 1.10.155 - GameScript::Internal::EventRegistrationObjectList::DumpEventInformationToLog
extern "C" void GameScript_Internal_EventRegistrationObjectList_DumpEventInformationToLog(const GameScript::Internal::EventRegistrationObjectList* aList,
	const char* aPrefix,
	const char* aEventType,
	const char* aEventName,
	BSScript::Object* aObject,
	BSFixedString aScriptName,
	BSScript::ErrorLogger* aLogger);

// src: PC_PDB_2019 0x14133ae60 - BSTScatterTableBase::ForEachImpl<lambda_3a36554d>
void BSTScatterTable::BSTScatterTableBase_ForEachImpl_lambda_3a36554d(const DumpEventFunctor& aFunctor) const
{
	ScatterIterator current = tableBegin(this);
	ScatterIterator last = tableEnd(this);
	for (;;)
	{
		if (current.entry == last.entry)
			break;
		if (current.entry->Value.pPtr != nullptr)
		{
			const char* pEventName = BSFixedString_QString(&current.entry->Key);
			const char* pString = "";
			if (aFunctor.indentedPrefix->pString != nullptr)
				pString = aFunctor.indentedPrefix->pString;
			GameScript_Internal_EventRegistrationObjectList_DumpEventInformationToLog(current.entry->Value.pPtr, pString, string_1086, pEventName,
				aFunctor.aObject, aFunctor.aScriptName, aFunctor.arLogger);
		}
		do {
			++current.entry;
		} while (current.entry < current.stop && current.entry->pNext == nullptr);
	}
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_3a36554d

// @f4 0x14133af40
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_f544f7e4 {
// Source unit: Game/Script/EventHandlers/BGSGameScriptMenuEventHandler.cpp

extern const char string_1086[];   // "tutorial event"

namespace BSScript
{
	class Object;
	class ErrorLogger;
}

namespace GameScript
{
	namespace Internal
	{
		class EventRegistrationObjectList;
	}
}

// src: PDB 1.10.155 - the interned string handle held in every scatter-table slot.
class BSFixedString
{
public:
	const char* pString;   // 00
};

// src: PDB 1.10.155 - the handler the recorded events belong to.
class EventHandlerPrefixSource
{
public:
	uint64_t field00,field08,field10,field18,field20,field28,field30,field38;   // 00
	const char* pString;         // 40
};

// src: PDB 1.10.155 - the functor MenuEventHandler::DumpEventInformationToLog passes in.
class DumpEventFunctor
{
public:
	uint64_t aObject;                       // 00
	const BSFixedString* aScriptName;                       // 08
	BSScript::ErrorLogger* arLogger;                 // 10
	const EventHandlerPrefixSource* indentedPrefix;  // 18
};

// src: PDB 1.10.155 - BSTSmartPointer<EventRegistrationObjectList, BSTSmartPointerIntrusiveRefCount>.
class EventRegistrationListPointer
{
public:
	GameScript::Internal::EventRegistrationObjectList* pPtr;   // 00
};

// src: PDB 1.10.155 - one scatter-table slot: the key, the value and the chain link.
class BSTScatterTableEntry
{
public:
	BSFixedString Key;                    // 00
	EventRegistrationListPointer Value;   // 08
	BSTScatterTableEntry* pNext;          // 10
};

class BSTScatterTable
{
public:
	unsigned int field00;            // 00
	unsigned int uiSize;               // 04  // src: PDB 1.10.155
	uint64_t field08,field10,field18;         // 08
	BSTScatterTableEntry* pTable;      // 20  // src: PDB 1.10.155

	void BSTScatterTableBase_ForEachImpl_lambda_f544f7e4(const DumpEventFunctor& aFunctor) const;
};

struct ScatterIterator
{
	BSTScatterTableEntry* entry;   // 00
	BSTScatterTableEntry* stop;    // 08

	ScatterIterator() : entry(nullptr), stop(nullptr) {}

	void seek()
	{
		while (keepSeeking(entry, stop))
			++entry;
	}

private:
	static bool keepSeeking(BSTScatterTableEntry* current, BSTScatterTableEntry* stop)
	{
		return current < stop && current->pNext == nullptr;
	}
};

static ScatterIterator tableBegin(const BSTScatterTable* table)
{
	BSTScatterTableEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries;
		it.stop = entries + table->uiSize;
		it.seek();
	}
	return it;
}

static ScatterIterator tableEnd(const BSTScatterTable* table)
{
	BSTScatterTableEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries + table->uiSize;
		it.stop = it.entry;
	}
	return it;
}

extern "C" const char* BSFixedString_QString(const BSFixedString* aString);   // BSFixedString::QString

// src: PDB 1.10.155 - GameScript::Internal::EventRegistrationObjectList::DumpEventInformationToLog
extern "C" void GameScript_Internal_EventRegistrationObjectList_DumpEventInformationToLog(const GameScript::Internal::EventRegistrationObjectList* aList,
	const char* aPrefix,
	const char* aEventType,
	const char* aEventName,
	uint64_t aObject,
	const BSFixedString& aScriptName,
	BSScript::ErrorLogger* aLogger);

// src: PC_PDB_2019 0x14133af40 - BSTScatterTableBase::ForEachImpl<lambda_3a36554d>
void BSTScatterTable::BSTScatterTableBase_ForEachImpl_lambda_f544f7e4(const DumpEventFunctor& aFunctor) const
{
	ScatterIterator current = tableBegin(this);
	ScatterIterator last = tableEnd(this);
	for (;;)
	{
		if (current.entry == last.entry)
			break;
		if (current.entry->Value.pPtr != nullptr)
		{
			const char* pEventName = BSFixedString_QString(&current.entry->Key);
			const char* pString = "";
			if (aFunctor.indentedPrefix->pString != nullptr)
				pString = aFunctor.indentedPrefix->pString;
			GameScript_Internal_EventRegistrationObjectList_DumpEventInformationToLog(current.entry->Value.pPtr, pString, "menu open/close events for", pEventName,
				aFunctor.aObject, *aFunctor.aScriptName, aFunctor.arLogger);
		}
		do {
			++current.entry;
		} while (current.entry < current.stop && current.entry->pNext == nullptr);
	}
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_f544f7e4

// @f4 0x14133b020
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_fb16b42b {
int lambda_fb16b42b_operator_call(void* context, void* key, void* value);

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
void BSTScatterTableBase_ForEachImpl_lambda_fb16b42b(Table* table, void* context)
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
        result = lambda_fb16b42b_operator_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_fb16b42b

// @f4 0x14133b0c0
namespace ns_BSTScatterTableBase_ForEachImpl_BGSGameScriptMenuEventHandler {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int lambda_5fa9d02a_operator_call(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void BSTScatterTableBase_ForEachImpl_BGSGameScriptMenuEventHandler(SlotTable* table, void** context)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = lambda_5fa9d02a_operator_call(*context, iterator.current);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSGameScriptMenuEventHandler

// @f4 0x14133b160
namespace ns_BSTScatterTableBase_ForEachImpl_BGSGameScriptMenuEventHandler_2 {
namespace BSScript {
class Object;
class IVMSaveLoadInterface {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual uint64_t GetObjectID(const Object*);
};
}

namespace BSStorageDefs {
enum ErrorCode { Success, InsufficientSpace };
}

struct WriteBuffer {
    size_t capacity;
    unsigned char* start;
    unsigned char* cursor;

    size_t Used() const { return cursor - start; }
    size_t Available() const { return capacity - Used(); }
};

class BSStorage {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual BSStorageDefs::ErrorCode Write(size_t size, const unsigned char* data);
    uintptr_t unknown08;
    WriteBuffer* buffer;
    bool buffered;

    BSStorageDefs::ErrorCode Flush() {
        BSStorageDefs::ErrorCode error = BSStorageDefs::Success;
        if (buffer->Used()) {
            buffered = false;
            error = Write(buffer->Used(), buffer->start);
            buffered = true;
            buffer->cursor = buffer->start;
        }
        return error;
    }

    BSStorageDefs::ErrorCode Reserve(size_t size) {
        BSStorageDefs::ErrorCode error = BSStorageDefs::Success;
        if (buffer->Available() < size) {
            error = Flush();
            if (error == BSStorageDefs::Success && buffer->Available() < size)
                error = BSStorageDefs::InsufficientSpace;
        }
        return error;
    }

    BSStorageDefs::ErrorCode WriteID(const uint64_t& id) {
        BSStorageDefs::ErrorCode error;
        if (buffered && buffer) {
            error = Reserve(sizeof(id));
            if (error == BSStorageDefs::Success) {
                WriteBuffer& destination = *buffer;
                memcpy(destination.cursor, &id, sizeof(id));
                destination.cursor += sizeof(id);
            }
        } else {
            error = Write(sizeof(id), reinterpret_cast<const unsigned char*>(&id));
        }
        return error;
    }
};

struct lambda_641fe83ae00fadf93497ef97a39c3a2f {
    BSStorage& storage;
    BSScript::IVMSaveLoadInterface& ids;
};

template<class T> class BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class Policy> struct BSTSmartPointer { T* ptr; };
template<class T> class BSTScatterTableDefaultHashPolicy;
template<class T> class BSTScatterTableHeapAllocator;
template<class K, class V> class BSTSetKeyValuePolicy;
template<class K, class V, template<class,class> class Policy>
struct BSTScatterTableEntry {
    V value;
    BSTScatterTableEntry* next;
};
template<class K, class V, template<class,class> class Policy, class Hash, class Alloc, unsigned MinSize>
struct BSTScatterTableTraits { typedef BSTScatterTableEntry<K,V,Policy> Entry; };

template<class K, template<class> class Hash, template<class> class Alloc> class BSTSetTraits;
template<class Traits> struct BSTSetBase {
    template<class F> struct SetForEachConstShimFunctor { const F& callback; };
};

template<class Traits> class BSTScatterTableBase {
    typedef typename Traits::Entry Entry;
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    const Entry* sentinel;
    uintptr_t unknown18;
    Entry* pTable;
public:
    template<class F> void ForEachImpl(const F& aFunctor) const;
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;
typedef BSTScatterTableEntry<ObjectPtr, ObjectPtr, BSTSetKeyValuePolicy> ObjectEntry;
typedef BSTScatterTableTraits<ObjectPtr, ObjectPtr, BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<ObjectPtr>, BSTScatterTableHeapAllocator<ObjectEntry>, 8> TableTraits;
typedef BSTSetTraits<ObjectPtr, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> SetTraits;
typedef BSTSetBase<SetTraits>::SetForEachConstShimFunctor<lambda_641fe83ae00fadf93497ef97a39c3a2f> SaveFunctor;

// src: PC_PDB_2019 0x14133b160
template<> template<>
void BSTScatterTableBase<TableTraits>::ForEachImpl(const SaveFunctor& aFunctor) const
{
    Entry* current = 0;
    Entry* limit = 0;
    if (pTable) {
        current = pTable;
        limit = pTable + capacity;
        while (current < limit ? !current->next : false)
            ++current;
    }
    Entry* end = pTable ? pTable + capacity : 0;
    enum Visit { Stop, Continue };
    Visit visit = Continue;
    while (current != end && visit == Continue) {
        const lambda_641fe83ae00fadf93497ef97a39c3a2f& save = aFunctor.callback;
        BSStorageDefs::ErrorCode error = save.storage.WriteID(save.ids.GetObjectID(current->value.ptr));
        visit = error == BSStorageDefs::Success ? Continue : Stop;
        do {
            ++current;
        } while (current < limit && !current->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSGameScriptMenuEventHandler_2

// @f4 0x14133b2e0
namespace ns_BSTScatterTableBase_ForEachImpl_BGSGameScriptMenuEventHandler_3 {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int lambda_74e9058b_operator_call(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void BSTScatterTableBase_ForEachImpl_BGSGameScriptMenuEventHandler_3(SlotTable* table, void** context)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = lambda_74e9058b_operator_call(*context, iterator.current);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSGameScriptMenuEventHandler_3

// @f4 0x14133b380
namespace ns_BSTScatterTableBase_ForEachImpl_BGSGameScriptMenuEventHandler_4 {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int lambda_f9f22f9d_operator_call(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void BSTScatterTableBase_ForEachImpl_BGSGameScriptMenuEventHandler_4(SlotTable* table, void** context)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = lambda_f9f22f9d_operator_call(*context, iterator.current);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSGameScriptMenuEventHandler_4

// @f4 0x14133b420
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptMenuEventHandler {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void BSTSmartPointer_operator_assign_BGSGameScriptMenuEventHandler(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_BGSGameScriptMenuEventHandler(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSTSmartPointer_operator_assign_BGSGameScriptMenuEventHandler(context, &found->value);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptMenuEventHandler

// @f4 0x14133ba10
namespace ns_BSTScatterTableBase_KillTable_BGSGameScriptMenuEventHandler {
// Generic shapes for a table of named, reference-counted entries.
struct BSFixedString {
    uint64_t handle;
    ~BSFixedString();
};

struct RefTarget {
    uint32_t refCount;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
};

struct TableEntry {
    BSFixedString name;
    RefTarget* value;
    uint64_t flag;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    TableEntry* entries;
};

typedef void (*EntryCallback)(TableEntry* entry, RefTarget** value);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* guard);
extern void BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(void* object, void (*handler)(), bool flag);
extern void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler();

inline void ReleaseStorage(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}

void BSTScatterTableBase_KillTable_BGSGameScriptMenuEventHandler(EntryTable* table, EntryCallback callback, bool freeStorage)
{
    TableEntry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entries->flag != 0) {
                    callback(entries, &entries->value);
                    RefTarget* value = entries->value;
                    entries->flag = 0;
                    if (value) {
                        if (_InterlockedDecrement(reinterpret_cast<long*>(&value->refCount)) == 0) {
                            BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(&value->field_10, BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler, true);
                            ReleaseStorage(value);
                        }
                    }
                    entries->name.~BSFixedString();
                }
                ++entries;
            } while (remaining != 0);
        }
        if (freeStorage) {
            ReleaseStorage(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSGameScriptMenuEventHandler

// @f4 0x14133bea0
namespace ns_GameScript_LoadSet_BGSGameScriptMenuEventHandler {
namespace BSScript {
class Object {
public:
    void IncRef();
    unsigned int DecRef();
    ~Object();
};
}

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* buffer, unsigned int* initFence);

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed); // src: PC_PDB_2019 0x141b10830
}

// src: PC_PDB_2019, intrusive pointer type used for script objects
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : object(nullptr) {}

    void AcquireFrom(const BSTSmartPointer& other)
    {
        object = other.object;
        if (other.object)
            other.object->IncRef();
    }

    void Release()
    {
        T* released = object;
        if (released && released->DecRef() == 0) {
            released->~T();
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(released, false);
        }
    }

    T* get() const { return object; }

private:
    T* object;
};

// src: PC_PDB_2019, set key type
typedef BSTSmartPointer<BSScript::Object> ScriptObjectPtr;

// src: reasoned name, entry links implement coalesced hashing
struct ScriptObjectEntry {
    ScriptObjectPtr key;
    ScriptObjectEntry* next;

    void Construct(const ScriptObjectPtr& object, ScriptObjectEntry* successor)
    {
        key.AcquireFrom(object);
        next = successor;
    }
};

// src: reasoned layout, counts and entry links used by insertion
struct ScriptObjectTable {
    unsigned int sizeLimit;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    ScriptObjectEntry* chainEnd;
    void* allocator;
    ScriptObjectEntry* entries;

    void Insert(const ScriptObjectPtr& key);
};

void BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler(ScriptObjectTable* table);

// Q14: The table insertion is inlined at the load site.
__forceinline void ScriptObjectTable::Insert(const ScriptObjectPtr& key)
{
    unsigned int keyHash;
    BSCRC32::GenerateCRC(keyHash, reinterpret_cast<uint64_t>(key.get()), 0);
    const unsigned int hash = keyHash;
    for (;;) {
        ScriptObjectEntry* tableEntries = entries;
        if (tableEntries) {
            const unsigned int mask = capacity - 1;
            ScriptObjectEntry* bucket = tableEntries + (static_cast<uint64_t>(hash) & mask);
            if (!bucket->next) {
                bucket->Construct(key, chainEnd);
                --freeCount;
                return;
            }

            ScriptObjectEntry* current = bucket;
            do {
                if (current->key.get() == key.get())
                    return;
                current = current->next;
            } while (current != chainEnd);

            const unsigned int available = freeCount;
            ScriptObjectEntry* freeEntry = nullptr;
            if (available != 0) {
                do {
                    freeIndex = (freeIndex - 1) & mask;
                    ScriptObjectEntry* candidate = tableEntries + freeIndex;
                    if (!candidate->next)
                        freeEntry = candidate;
                } while (!freeEntry);
                freeCount = available - 1;

                unsigned int occupantHash;
                BSCRC32::GenerateCRC(occupantHash, reinterpret_cast<uint64_t>(bucket->key.get()), 0);
                ScriptObjectEntry* home = tableEntries + ((capacity - 1) & static_cast<uint64_t>(occupantHash));
                if (bucket == home) {
                    freeEntry->Construct(key, bucket->next);
                    bucket->next = freeEntry;
                } else {
                    while (home->next != bucket)
                        home = home->next;
                    memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                    home->next = freeEntry;
                    bucket->Construct(key, chainEnd);
                }
                return;
            }
        }
        BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler(this);
    }
}

// src: PC_PDB_2019, BSTSet layout with an embedded table
class ScriptObjectSet {
    virtual ~ScriptObjectSet();

public:
    ScriptObjectTable table;
};

// src: PC_PDB_2019, BSStorage
class BSStorage {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual unsigned int Seek(int64_t offset, unsigned int mode) const;
    virtual unsigned int Read(uint64_t size, unsigned char* buffer) const;

    template <class T>
    T ReadValue(unsigned int& status) const
    {
        T value;
        status = Read(sizeof(value), reinterpret_cast<unsigned char*>(&value));
        return status == 0 ? value : T();
    }
};

// src: reasoned name, captured function object for loading one object key
class ScriptObjectKeyLoader {
public:
    bool lambda_fe3797e5_operator_call(ScriptObjectPtr& key, bool& keyValid) const;

    bool ReadKey(ScriptObjectPtr& key, bool& loaded) const
    {
        bool keyValid = true;
        loaded = lambda_fe3797e5_operator_call(key, keyValid);
        return keyValid;
    }
};

// src: PC_PDB_2019 0x14133bea0, GameScript::LoadSet for script object keys
bool GameScript_LoadSet_BGSGameScriptMenuEventHandler(ScriptObjectSet& aSetToLoad, const ScriptObjectKeyLoader& aLoadKeyFunctor,
                   const BSStorage& aStorage, bool& arDataValid)
{
    unsigned int status;
    const unsigned int count = aStorage.ReadValue<unsigned int>(status);
    ScriptObjectPtr key;
    bool success = status == 0;
    unsigned long index = 0;
    while (success) {
        if (index >= count)
            break;
        const bool keyValid = aLoadKeyFunctor.ReadKey(key, success);
        if (success && keyValid)
            aSetToLoad.table.Insert(key);
        arDataValid = arDataValid && keyValid;
        index++;
    }
    key.Release();
    return success;
}
}   // namespace ns_GameScript_LoadSet_BGSGameScriptMenuEventHandler

// @f4 0x14133c170
namespace ns_BSScript_ErrorLogger_PostError_lambda_87334e7a {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_87334e7a_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_void(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_87334e7a(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_87334e7a_vftable;
    message.lambda = lambda;
    BSFixedString_ctor_void(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_87334e7a

// @f4 0x14133c1f0
namespace ns_BSScript_ErrorLogger_PostError_lambda_911f8ecd {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_911f8ecd_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_void(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_911f8ecd(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_911f8ecd_vftable;
    message.lambda = lambda;
    BSFixedString_ctor_void(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_911f8ecd

// @f4 0x14133c270
namespace ns_BSScript_ErrorLogger_PostError_lambda_cf9010ab {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_cf9010ab_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_void(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_cf9010ab(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_cf9010ab_vftable;
    message.lambda = lambda;
    BSFixedString_ctor_void(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_cf9010ab

// @f4 0x14133c2f0
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_4cddb4c3 {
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

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4cddb4c3_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor_void(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_lambda_4cddb4c3(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4cddb4c3_vftable;
    message.text = text;
    BSFixedString_ctor_void(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_4cddb4c3

// @f4 0x14133c370
namespace ns_GameScript_SaveMap_BGSGameScriptMenuEventHandler {
class BSFixedString
{
public:
    const char* QString() const throw();

    const void* pData;
};

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0
    };

    struct StreamBuffer
    {
        char* pBuffer;
        unsigned __int64 uiSize;
        char* pCurrent;
    };
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiBytes, const char* apData) throw();

    BSStorageDefs::ErrorCode BSStorage_PrepareStreamBuffer(unsigned __int64 auiBytes) throw();
    BSStorageDefs::ErrorCode WriteString(const char* apString, bool abWriteLength) throw();

    template <class T>
    __forceinline BSStorageDefs::ErrorCode WriteData(const T& aData) throw()
    {
        BSStorageDefs::ErrorCode eError;
        if (UseStreamBuffer && upStreamBuffer)
        {
            eError = BSStorage_PrepareStreamBuffer(sizeof(T));
            if (eError == BSStorageDefs::kSuccess)
            {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pCurrent) = aData;
                pBuffer->pCurrent += sizeof(T);
            }
        }
        else
        {
            eError = Write(sizeof(T), reinterpret_cast<const char*>(&aData));
        }
        return eError;
    }

    unsigned int uiRefCount;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

namespace BSScript
{
    class IVMSaveLoadInterface;
    class IHandleReaderWriter;
}

namespace GameScript
{
    namespace Internal
    {
        class EventRegistrationObjectList
        {
        public:
            bool Save(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
                               const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage) throw();
        };
    }

    bool SaveEmptySet(BSStorage& arStorage) throw();
}

struct RegistrationMapEntry
{
    BSFixedString kKey;
    GameScript::Internal::EventRegistrationObjectList* pValue;
    RegistrationMapEntry* pNext;
};

class RegistrationMap
{
public:
    typedef RegistrationMapEntry entry_type;

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEntry = apData;
                pEnd = apData + auiCapacity;
                while (!Done())
                    ++pEntry;
            }
        }
        const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }

        entry_type* pEntry;
        entry_type* pEnd;
    };

    unsigned int size() const { return uiCapacity - uiFree; }
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }

    template <class Functor>
    __forceinline void ForEach(Functor& arFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = arFunctor(it.pEntry->kKey, it.pEntry->pValue);
    }

    unsigned int uiPad00;
    unsigned int uiPad04;
    unsigned int uiPad08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

struct CompareFunctor
{
};

struct SaveKeyFunctor
{
    bool operator()(const BSFixedString& aKey) const throw()
    {
        return pStorage->WriteString(aKey.QString(), true) == BSStorageDefs::kSuccess;
    }

    BSStorage* pStorage;
};

bool GameScript_SaveMap_BGSGameScriptMenuEventHandler(const RegistrationMap& aMapToSave, const CompareFunctor& aCompareFunctor,
                   const SaveKeyFunctor& aSaveKeyFunctor, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
                   const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage) throw()
{
    unsigned int uiCount = aMapToSave.size();
    bool bSuccess = arStorage.WriteData(uiCount) == BSStorageDefs::kSuccess;
    if (bSuccess)
    {
        auto saveEntry = [&](const BSFixedString& aKey, GameScript::Internal::EventRegistrationObjectList* const& apValue)
            -> BSContainer::ForEachResult
        {
            bSuccess = bSuccess && aSaveKeyFunctor(aKey);
            if (apValue)
                bSuccess = bSuccess && apValue->Save(aSaveLoadInterface, aHandleReaderWriter, arStorage);
            else
                bSuccess = bSuccess && GameScript::SaveEmptySet(arStorage);
            return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
        };
        aMapToSave.ForEach(saveEntry);
    }
    return bSuccess;
}
}   // namespace ns_GameScript_SaveMap_BGSGameScriptMenuEventHandler

// @f4 0x14133c510
namespace ns_GameScript_SaveSet_BGSGameScriptMenuEventHandler {
// The buffer a save stream writes into directly; its cursor is at +0x10.
struct SaveBuffer
{
	void* unk00;
	void* unk08;
	char* cursor;
};

// A save stream: writes go straight into the buffer when it is open, through virtual slot 5 otherwise.
struct SaveStream
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual int WriteRaw(uint32_t a_size, const void* a_data);

	void* unk08;
	SaveBuffer* buffer;
	bool direct;

	template <class T>
	int Write(const T& a_value);
};

int BSStorage_PrepareStreamBuffer(SaveStream* a_stream, uint32_t a_size);

template <class T>
int SaveStream::Write(const T& a_value)
{
	int result;
	if (direct && buffer)
	{
		result = BSStorage_PrepareStreamBuffer(this, sizeof(T));
		if (result == 0)
		{
			SaveBuffer* out = buffer;
			*reinterpret_cast<T*>(out->cursor) = a_value;
			out->cursor += sizeof(T);
		}
	}
	else
	{
		result = WriteRaw(sizeof(T), &a_value);
	}
	return result;
}

// The pool at +8: how many entries it can hold and how many are in use.
struct EntryPool
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t used;

	uint32_t FreeCount() const
	{
		return capacity - used;
	}
};

struct PoolOwner
{
	void* unk00;
	EntryPool pool;

	bool GameScript_SaveSet_BGSGameScriptMenuEventHandler(void* a_unused, void* a_entry, SaveStream* a_stream);
};

struct Entry;

void BSTScatterTableBase_ForEachImpl_BGSGameScriptMenuEventHandler_2(EntryPool* a_pool, Entry* const& a_entry);

// Saves the number of free entries of the pool and, when that went through, hands the entry on to BSTScatterTableBase_ForEachImpl_BGSGameScriptMenuEventHandler_2.
bool PoolOwner::GameScript_SaveSet_BGSGameScriptMenuEventHandler(void* a_unused, void* a_entry, SaveStream* a_stream)
{
	bool ok = a_stream->Write(pool.FreeCount()) == 0;
	if (ok)
		BSTScatterTableBase_ForEachImpl_BGSGameScriptMenuEventHandler_2(&pool, static_cast<Entry*>(a_entry));
	return ok;
}
}   // namespace ns_GameScript_SaveSet_BGSGameScriptMenuEventHandler

// @f4 0x14133c5b0
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptMenuEventHandler {
struct FixedStr {
    void* pData;
};

struct RefObj {
    volatile long refCount;
};

struct SmartPtr {
    RefObj* ptr;
    __forceinline SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

extern "C" {
void BSFixedString_ctor_BSFixedString(FixedStr* dst, const FixedStr* src);
void BSTSmartPointer_operator_assign_BGSGameScriptMenuEventHandler(SmartPtr* dst, const SmartPtr* src);
}

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BGSGameScriptMenuEventHandler(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const SmartPtr* value);

struct ScatterEntry {
    FixedStr key;
    SmartPtr value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const SmartPtr& newValue)
        : value(newValue) {
        BSFixedString_ctor_BSFixedString(&key, &newKey);
        next = nextEntry;
    }
};

struct FixedStrWrap {
    void* pData;
    __forceinline FixedStrWrap(const FixedStrWrap& o) {
        BSFixedString_ctor_BSFixedString((FixedStr*)this, (const FixedStr*)&o);
    }
};

struct ScatterEntryB {
    FixedStrWrap key;
    SmartPtr value;
    ScatterEntryB* next;

    __forceinline ScatterEntryB(ScatterEntryB* nextEntry, const FixedStrWrap& newKey, const SmartPtr& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntryB* BSTScatterTableKernel_GetNewEntry_BGSGameScriptMenuEventHandler(ScatterTable* table, ScatterEntryB* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntryB* sentinel;
    bool SetAt(ScatterEntryB* entries, uint32_t hash, const FixedStrWrap* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x14133c5b0
bool ScatterTable::SetAt(ScatterEntryB* entries, uint32_t hash, const FixedStrWrap* key, const SmartPtr* value) {
    bool result = false;
    if (entries) {
        ScatterEntryB* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntryB(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntryB* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    BSTSmartPointer_operator_assign_BGSGameScriptMenuEventHandler(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntryB* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSGameScriptMenuEventHandler(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key.pData, 0);
                    ScatterEntryB* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BGSGameScriptMenuEventHandler((ScatterEntry*)freeEntry, (ScatterEntry*)entry->next, (const FixedStr*)key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntryB), entry, sizeof(ScatterEntryB));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BGSGameScriptMenuEventHandler((ScatterEntry*)entry, (ScatterEntry*)sentinel, (const FixedStr*)key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptMenuEventHandler

// @f4 0x14133c730
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptMenuEventHandler {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BGSGameScriptMenuEventHandler(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSGameScriptMenuEventHandler(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSGameScriptMenuEventHandler(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptMenuEventHandler(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BGSGameScriptMenuEventHandler(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptMenuEventHandler

// @f4 0x14133c960
namespace ns_std_Func_class_Do_alloc_lambda_3f5623e4_BSTThreadScrapSTLAllocator_void {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_90;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_3f5623e4 {
    explicit ScriptArrayCallbackImpl_3f5623e4(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_90), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_3f5623e42efbb25feab69a80646642a1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_3f5623e4_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_3f5623e4));
    function->impl = new (block) ScriptArrayCallbackImpl_3f5623e4(*lambda);
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_3f5623e4_BSTThreadScrapSTLAllocator_void

// @f4 0x14133caa0
namespace ns_std_Func_class_Do_alloc_lambda_756bd238_BSTThreadScrapSTLAllocator_void {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_91;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_756bd238 {
    explicit ScriptArrayCallbackImpl_756bd238(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_91), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_756bd23804314ebe6f44aa82db90dd5f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_756bd238_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_756bd238));
    function->impl = new (block) ScriptArrayCallbackImpl_756bd238(*lambda);
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_756bd238_BSTThreadScrapSTLAllocator_void

// @f4 0x14133cb40
namespace ns_std_Func_class_Reset_alloc_lambda_3f5623e4_BSTThreadScrapSTLAllocator_void {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_90;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_3f5623e4 {
    explicit ScriptArrayCallbackImpl_3f5623e4(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_90), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_3f5623e42efbb25feab69a80646642a1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_3f5623e4_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_3f5623e4));
    function->impl = new (block) ScriptArrayCallbackImpl_3f5623e4(*lambda);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_3f5623e4_BSTThreadScrapSTLAllocator_void

// @f4 0x14133cc80
namespace ns_std_Func_class_Reset_alloc_lambda_756bd238_BSTThreadScrapSTLAllocator_void {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_91;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_756bd238 {
    explicit ScriptArrayCallbackImpl_756bd238(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_91), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_756bd23804314ebe6f44aa82db90dd5f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_756bd238_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_756bd238));
    function->impl = new (block) ScriptArrayCallbackImpl_756bd238(*lambda);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_756bd238_BSTThreadScrapSTLAllocator_void

// @f4 0x14133cee0
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BGSGameScriptMenuEventHandler {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void BSFixedString_ctor_BSFixedString(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* BSTScatterTableDefaultKVStorage_ctor_BGSGameScriptMenuEventHandler(TargetObject* object, void* context, void** source)
{
    BSFixedString_ctor_BSFixedString(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BGSGameScriptMenuEventHandler

// @f4 0x14133cf20
namespace ns_BSTScatterTableEntry_ctor_BGSGameScriptMenuEventHandler {
void BSFixedString_ctor_BSFixedString(BSFixedString* string, const BSFixedString* source);

// An object whose reference count is its first field.
struct RefCounted {
    volatile long refCount;
};

// A counted reference to such an object.
struct RefCountedPointer {
    RefCounted* object;
};

struct NamedReference {
    NamedReference* BSTScatterTableEntry_ctor_BGSGameScriptMenuEventHandler(void* owner, const BSFixedString& name, const RefCountedPointer& reference);

    BSFixedString name;
    RefCountedPointer reference;
    void* owner;
};

// Sets the entry up with a copy of the name, a new reference to the object, and the owner; returns the entry.
NamedReference* NamedReference::BSTScatterTableEntry_ctor_BGSGameScriptMenuEventHandler(void* owner, const BSFixedString& name,
                                              const RefCountedPointer& reference)
{
    BSFixedString_ctor_BSFixedString(&this->name, &name);
    this->reference.object = reference.object;
    if (reference.object) {
        _InterlockedIncrement(&reference.object->refCount);
    }
    this->owner = owner;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BGSGameScriptMenuEventHandler

// @f4 0x14133d0b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4cddb4c3_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4cddb4c3_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_void(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_4cddb4c3_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4cddb4c3_vftable;
    BSFixedString_ctor_void(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4cddb4c3_ctor

// @f4 0x14133d0f0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_87334e7a_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_87334e7a_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_void(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_87334e7a_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_87334e7a_vftable;
    BSFixedString_ctor_void(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_87334e7a_ctor

// @f4 0x14133d130
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_911f8ecd_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_911f8ecd_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_void(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_911f8ecd_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_911f8ecd_vftable;
    BSFixedString_ctor_void(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_911f8ecd_ctor

// @f4 0x14133d170
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cf9010ab_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_cf9010ab_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_void(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_cf9010ab_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_cf9010ab_vftable;
    BSFixedString_ctor_void(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cf9010ab_ctor

// @f4 0x14133d3b0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptMenuEventHandler {
// Detached reference-counted payload released by its owning handle.
struct RefPayload
{
    volatile long refCount; // +0x00
    int unk04;
    int unk08;
    int unk0C;
    int unk10; // +0x10: argument passed to the destroy helper
};

struct OwnerHandle
{
    void* unk00;
    RefPayload* payload; // +0x08
};

extern "C"
{
    void BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(void* object, void (*destroy)(), bool flag);
    void MemoryManager_Deallocate(void* pool, void* object, bool flag);
    void MemoryManager_UpdateInitState(void* pool, void* target);
    void BSFixedString_dtor(void* owner);
    void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler();
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer;
}

// BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptMenuEventHandler: 110 bytes.
void BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptMenuEventHandler(OwnerHandle* owner)
{
    RefPayload* payload = owner->payload;
    if (payload)
    {
        if (_InterlockedDecrement(&payload->refCount) == 0)
        {
            BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(&payload->unk10, &BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler, true);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, payload, false);
        }
    }
    BSFixedString_dtor(owner);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptMenuEventHandler

// @f4 0x14133d480
namespace ns_BSTSmartPointer_dtor_BGSGameScriptMenuEventHandler {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler_address[];
extern MemoryManager MemoryManager_Instance_cbuffer;

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTSmartPointer_dtor_BGSGameScriptMenuEventHandler(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler_address, true);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
}
}   // namespace ns_BSTSmartPointer_dtor_BGSGameScriptMenuEventHandler

// @f4 0x14133d510
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4cddb4c3_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_4cddb4c3_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4cddb4c3_dtor

// @f4 0x14133d530
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_87334e7a_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_87334e7a_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_87334e7a_dtor

// @f4 0x14133d550
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_911f8ecd_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_911f8ecd_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_911f8ecd_dtor

// @f4 0x14133d570
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cf9010ab_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_cf9010ab_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cf9010ab_dtor

// @f4 0x14133d600
namespace ns_BSTScatterTableEntry_operator_assign_BGSGameScriptMenuEventHandler {
void BSTSmartPointer_operator_assign_BGSGameScriptMenuEventHandler(char*, char*);
void BSFixedString_operator_assign_BSFixedString(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSTScatterTableEntry_operator_assign_BGSGameScriptMenuEventHandler(char* p0, char* p1)
{
    BSFixedString_operator_assign_BSFixedString(p0);
    BSTSmartPointer_operator_assign_BGSGameScriptMenuEventHandler((p0 + 0x8), (p1 + 0x8));
    char* v3 = *reinterpret_cast<char**>((p1 + 0x10));
    *reinterpret_cast<char**>((p0 + 0x10)) = v3;
    return p0;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_BGSGameScriptMenuEventHandler

// @f4 0x14133d640
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptMenuEventHandler {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(void* payload, void* info, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** BSTSmartPointer_operator_assign_BGSGameScriptMenuEventHandler(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(previous->payload, &BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler, true);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, 0);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptMenuEventHandler

// @f4 0x14133d6c0
namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_EventRegistrationObjectList {
struct MemoryManager;
struct ScriptValue;
struct ScriptValueArray
{
    ScriptValue* values;
    uint32_t capacity;
    uint32_t size;
};

struct SharedScriptValues
{
    long references;
    uint32_t flags;
    void* owner;
    ScriptValueArray elements;
};

struct ScriptValueHandle
{
    SharedScriptValues* values;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler(ScriptValue*);
void BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(ScriptValueArray* array, void (*destroy)(ScriptValue*), bool releaseStorage);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

ScriptValueHandle& BSTSmartPointer_operator_assign_GameScript_Internal_EventRegistrationObjectList(ScriptValueHandle& handle, SharedScriptValues* replacement)
{
    SharedScriptValues* old = handle.values;
    if (replacement != old)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->references);

        handle.values = replacement;
        if (old && !_InterlockedDecrement(&old->references))
        {
            BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(&old->elements, BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler, true);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, old, false);
        }
    }
    return handle;
}
}   // namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_EventRegistrationObjectList

// @f4 0x14133d870
namespace ns_BSTEventSink_LooksMenuEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class LooksMenuEvent;

// src: RTTI (BSTEventSink<LooksMenuEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_LooksMenuEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<LooksMenuEvent>::BSTEventSink_LooksMenuEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_LooksMenuEvent_scalar_deleting_dtor

// @f4 0x14133d8c0
namespace ns_BSTEventSink_TutorialEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class TutorialEvent;

// src: RTTI (BSTEventSink<TutorialEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TutorialEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TutorialEvent>::BSTEventSink_TutorialEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TutorialEvent_scalar_deleting_dtor

// @f4 0x14133d910
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptMenuEventHandler {
struct ScriptRegistryEntry {
    void** dispatch;
    void* owner;
    void* registration;
    ScriptRegistryEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptMenuEventHandler(unsigned int deleteFlags);
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

extern void BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptMenuEventHandler(ScriptRegistryEntry* entry);
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

ScriptRegistryEntry* ScriptRegistryEntry::BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptMenuEventHandler(unsigned int deleteFlags)
{
    registration = nullptr;
    BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptMenuEventHandler(this);
    if (deleteFlags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptMenuEventHandler

// @f4 0x14133d970
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptMenuEventHandler {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_4cddb4c3 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_4cddb4c3* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_4cddb4c3* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_4cddb4c3* CachedErrorMessageImpl_4cddb4c3::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptMenuEventHandler

// @f4 0x14133d9e0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptMenuEventHandler_2 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_87334e7a {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_87334e7a* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_87334e7a* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_87334e7a* CachedErrorMessageImpl_87334e7a::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptMenuEventHandler_2

// @f4 0x14133da50
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptMenuEventHandler_3 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_911f8ecd {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_911f8ecd* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_911f8ecd* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_911f8ecd* CachedErrorMessageImpl_911f8ecd::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptMenuEventHandler_3

// @f4 0x14133dac0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptMenuEventHandler_4 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_cf9010ab {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_cf9010ab* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_cf9010ab* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_cf9010ab* CachedErrorMessageImpl_cf9010ab::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptMenuEventHandler_4

// @f4 0x14133db30
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptMenuEventHandler {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_9[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* std_Func_impl_scalar_deleting_dtor_BGSGameScriptMenuEventHandler(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_BGSGameScriptMenuEventHandler(uint32_t flags)
{
    vftable = std_Func_base_vftable_9;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptMenuEventHandler

// @f4 0x14133db80
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptMenuEventHandler_2 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_9[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* std_Func_impl_scalar_deleting_dtor_BGSGameScriptMenuEventHandler_2(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_BGSGameScriptMenuEventHandler_2(uint32_t flags)
{
    vftable = std_Func_base_vftable_9;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptMenuEventHandler_2

// @f4 0x14133dbd0
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptMenuEventHandler_3 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_9[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* std_Func_impl_scalar_deleting_dtor_BGSGameScriptMenuEventHandler_3(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_BGSGameScriptMenuEventHandler_3(uint32_t flags)
{
    vftable = std_Func_base_vftable_9;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptMenuEventHandler_3

// @f4 0x14133dc20
namespace ns_GameScript_Internal_EventRegistrationObjectList_scalar_deleting_dtor {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler(void* member);
void BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* GameScript_Internal_EventRegistrationObjectList_scalar_deleting_dtor(ManagedObject* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(object->members, BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler, true);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_GameScript_Internal_EventRegistrationObjectList_scalar_deleting_dtor

// @f4 0x14133dc90
namespace ns_GameScript_MenuEventHandler_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GameScript_MenuEventHandler_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_MenuEventHandler_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    GameScript_MenuEventHandler_dtor(apArg1, apArg2);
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
}   // namespace ns_GameScript_MenuEventHandler_scalar_deleting_dtor

// @f4 0x14133dd00
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSGameScriptMenuEventHandler {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSGameScriptMenuEventHandler(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSGameScriptMenuEventHandler

// @f4 0x14133de00
namespace ns_BSTScatterTableKernel_ConstructEntry_BGSGameScriptMenuEventHandler {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_BSFixedString(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry_BGSGameScriptMenuEventHandler(TargetObject* object, void* value, void* context, void** source)
{
    if (object == NULL)
        return;
    BSFixedString_ctor_BSFixedString(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    object->unknown010 = value;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BGSGameScriptMenuEventHandler

// @f4 0x14133de50
namespace ns_BSScript_TypeTraits_BGSMessage_CreateVarFromValue {
void BSScript_Internal_CreateVarFromValue_BGSMessage(void* apThis);

void* BSScript_TypeTraits_BGSMessage_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_BGSMessage(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_BGSMessage_CreateVarFromValue

// @f4 0x14133de70
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptMenuEventHandler {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptMenuEventHandler(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptMenuEventHandler

// @f4 0x14133df30
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptMenuEventHandler_2 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_BGSGameScriptMenuEventHandler_2(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptMenuEventHandler_2

// @f4 0x14133df90
namespace ns_BSTScatterTableBase_GetAtImpl_BGSGameScriptMenuEventHandler {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_operator_assign_BGSGameScriptMenuEventHandler(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_BGSGameScriptMenuEventHandler(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_operator_assign_BGSGameScriptMenuEventHandler(destination, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSGameScriptMenuEventHandler

// @f4 0x14133e030
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4cddb4c3_GetErrorMsg {
// Engine string handle, stored as one pointer-sized field.
struct BSFixedString {
    const char* handle;
};

struct CachedErrorMessageStandIn {
    void* field_00;
    void*** field_08;
    BSFixedString name;
};

struct FormattedMessageBuffer {
    char text[0x400];
    const char* formatted;
    int length;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern char string_2[];
extern char string_1084[];

void BSFixedString_ctor_char(BSFixedString* message, const char* text);
void BSFixedString_operator_shl(BSFixedString* message, const char* text);
void atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
void* BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormattedMessageBuffer* buffer, const char* format, void* argument);
void* BSFixedString_operator_assign_BSFixedString(void* name, BSFixedString* message);

// Virtual slot 1: formats the message once and binds it when the name is still the default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_4cddb4c3_GetErrorMsg(CachedErrorMessageStandIn* self, void* name) {
    const char* text = string_2;
    uint32_t guard = BSFixedString_QEmptyString_local_static_guard;
    if ((guard & 1) == 0) {
        guard |= 1;
        BSFixedString_QEmptyString_local_static_guard = guard;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, text);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (self->name.handle == BSFixedString_QEmptyString_empty.handle) {
        FormattedMessageBuffer buffer;
        buffer.formatted = 0;
        buffer.length = 0;
        BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, string_1084, **self->field_08);
        if (buffer.formatted != 0) {
            text = buffer.formatted;
        }
        BSFixedString_operator_shl(&self->name, text);
    }
    return BSFixedString_operator_assign_BSFixedString(name, &self->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4cddb4c3_GetErrorMsg

// @f4 0x14133e100
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_87334e7a_GetErrorMsg {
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
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_87334e7a_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_87334e7a_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_87334e7a_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_87334e7a_GetErrorMsg

// @f4 0x14133e180
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_911f8ecd_GetErrorMsg {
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
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_911f8ecd_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_911f8ecd_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_911f8ecd_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_911f8ecd_GetErrorMsg

// @f4 0x14133e200
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cf9010ab_GetErrorMsg {
extern "C" int atexit(void (*)());

class BSFixedString {
public:
    const char* pData;   // +0x00
    BSFixedString() throw();
    BSFixedString(char const* aText) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(BSFixedString const& arOther) throw();
    BSFixedString& operator=(char const* aText) throw();
};

class FixedLengthMemoryManagementPol {
public:
};

template <class T, int N, class Policy>
class BSStringT {
public:
    T m_buffer[N];
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT() {}
    int SPrintF(const char*, ...);
};

typedef BSStringT<char, 1024, FixedLengthMemoryManagementPol> Buffer;

extern "C" BSFixedString BSFixedString_QEmptyString_empty;
extern "C" unsigned int BSFixedString_QEmptyString_local_static_guard;
extern "C" char string_2[];
extern "C" char string_1085[];
extern "C" void atexit_BSFixedString_QEmptyString_empty_address();

inline void* operator new(size_t, void* apWhere) throw() { return apWhere; }

struct Self {
    void* vtable;                // +0x00
    void* pLambda;               // +0x08
    BSFixedString sMessage;      // +0x10
};

// src: PC_PDB_2019 0x14133e200
void BSScript_Internal_CachedErrorMessageImpl_lambda_cf9010ab_GetErrorMsg(Self* self, BSFixedString& arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(string_2);
        atexit(&atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (self->sMessage.pData == BSFixedString_QEmptyString_empty.pData)
    {
        const char* pName = *(const char**)self->pLambda;
        {
            Buffer buffer;
            buffer.SPrintF(string_1085, pName);
            self->sMessage = (buffer.pString ? buffer.pString : string_2);
        }
    }
    arMessage = self->sMessage;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cf9010ab_GetErrorMsg

// @f4 0x14133e2d0
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSGameScriptMenuEventHandler {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSGameScriptMenuEventHandler

// @f4 0x14133e3c0
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSGameScriptMenuEventHandler {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptMenuEventHandler()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSGameScriptMenuEventHandler

// @f4 0x14133e470
namespace ns_BSScript_TypeTraits_BGSMessage_QTypeInfo_BGSGameScriptMenuEventHandler {
class Counted
{
public:
    virtual ~Counted() {}
    volatile long refCount;     // 0x08
};

struct Result
{
    Result() {}
    Result(const Result& o) : raw(o.raw) {}

    union
    {
        struct
        {
            int code;
            int pad;
        };
        uint64_t raw;
    };
};

class Source
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool Fetch(int id, Counted** out);     // slot 9 (+0x48)
};

Result* BSScript_TypeInfo_ctor_BSScriptTypeInfo(Result* result, Counted** input, int flags);

Result* BSScript_TypeTraits_BGSMessage_QTypeInfo_BGSGameScriptMenuEventHandler(Result* out, Source* source)
{
    Counted* held = 0;
    Result failed;
    Result fetched;
    Result* result;
    if (source->Fetch(0x6c, &held))
        result = BSScript_TypeInfo_ctor_BSScriptTypeInfo(&fetched, &held, 0);
    else
    {
        failed.raw = 0;
        failed.code = 1;
        result = &failed;
    }
    *out = *result;
    Counted* p = held;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        delete p;
    return out;
}
}   // namespace ns_BSScript_TypeTraits_BGSMessage_QTypeInfo_BGSGameScriptMenuEventHandler

// @f4 0x14133e510
namespace ns_BSTEventSource_LooksMenuEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_LooksMenuEvent_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_LooksMenuEvent_RegisterSink

// @f4 0x14133e6c0
namespace ns_BSTEventSource_TutorialEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_TutorialEvent_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_TutorialEvent_RegisterSink

// @f4 0x14133e870
namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptMenuEventHandler {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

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
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BGSGameScriptMenuEventHandler_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BGSGameScriptMenuEventHandler(ScatterTable* table)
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
			BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BGSGameScriptMenuEventHandler_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptMenuEventHandler

// @f4 0x14133e980
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_GameScript_Internal_EventRegistrationObjectList {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler(void* item);

// A BSIntrusiveRefCounted container.
struct Shared {
    long refCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void BSTSmartPointerIntrusiveRefCount_Release_GameScript_Internal_EventRegistrationObjectList(Shared* shared)
{
    if (shared != NULL && _InterlockedDecrement(&shared->refCount) == 0)
    {
        BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(shared->contents, BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler, true);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, shared, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_GameScript_Internal_EventRegistrationObjectList

// @f4 0x14133e9e0
namespace ns_BSTArray_Remove_BGSGameScriptMenuEventHandler {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void BSTArray_DestructItems_BGSGameScriptBroadcastEventMgr();

class Shared_BSScript_Object_dtor
{
public:
    ~Shared_BSScript_Object_dtor() throw();
    int BSScript_Object_DecRef() throw();

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }
};

class SharedArray
{
public:
    Shared_BSScript_Object_dtor** data;    // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    BSTArrayBase base;              // 0x10

    void BSTArray_Remove_BGSGameScriptMenuEventHandler(uint32_t index, uint32_t count);
};

void SharedArray::BSTArray_Remove_BGSGameScriptMenuEventHandler(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        if (data)
        {
            Shared_BSScript_Object_dtor** it = data;
            if (base.size)
            {
                uint64_t i = base.size;
                do
                {
                    Shared_BSScript_Object_dtor* shared = *it;
                    if (shared && shared->BSScript_Object_DecRef() == 0)
                        delete shared;
                    ++it;
                    --i;
                } while (i != 0);
            }
            base.size = 0;
        }
        return;
    }
    BSTArray_DestructItems_BGSGameScriptBroadcastEventMgr();
    base.MoveItems(data, index, index + count, base.size - index - count, 8);
    base.size -= count;
}
}   // namespace ns_BSTArray_Remove_BGSGameScriptMenuEventHandler

// @f4 0x14133eac0
namespace ns_BSTHashMapBase_Remove_BGSGameScriptMenuEventHandler {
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

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptMenuEventHandler(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BGSGameScriptMenuEventHandler(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptMenuEventHandler(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSGameScriptMenuEventHandler

// @f4 0x14133eb10
namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptMenuEventHandler {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptMenuEventHandler(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool BSTScatterTableKernel_Remove_BGSGameScriptMenuEventHandler(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::BSTScatterTableKernel_Remove_BGSGameScriptMenuEventHandler(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptMenuEventHandler(table, hash, key, removed);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptMenuEventHandler

// @f4 0x14133eb30
namespace ns_GameScript_Internal_EventRegistrationObjectList_RemoveAllRegistrations {
struct TableEntry_141337ae0;
struct Table_141337ae0;

struct TableEntry_14133eb30;

// A hash table keyed by 64-bit values.
struct Table_14133eb30
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    uint64_t unk10;                  // 0x10
    uint64_t unk18;                  // 0x18
    TableEntry_14133eb30* entries;   // 0x20
};

// Owns the table at 0x10.
struct TableOwner
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    Table_14133eb30 table;           // 0x10
};

// Hashes a 64-bit key.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
// Removes the entry for key; removed receives a one-byte result.
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler(Table_141337ae0*,TableEntry_141337ae0*,uint32_t,const uint64_t*,uint8_t*);

// Removes key from the owner's table.
bool GameScript_Internal_EventRegistrationObjectList_RemoveAllRegistrations(TableOwner* owner, const uint64_t* key)
{
    Table_14133eb30* table = &owner->table;
    uint8_t removed;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler((Table_141337ae0*)table, (TableEntry_141337ae0*)table->entries, hash, key, &removed);
}
}   // namespace ns_GameScript_Internal_EventRegistrationObjectList_RemoveAllRegistrations

// @f4 0x14133eb80
namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSGameScriptMenuEventHandler {
// One 24-byte slot of the scatter table: key, value, chain link (null when the slot is free).
struct Entry {
    uint64_t key;
    uint64_t value;
    Entry* next;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSFixedString_operator_assign_BSFixedString(Entry* dest, Entry* src);
void BSTSmartPointer_operator_assign_BGSGameScriptMenuEventHandler(uint64_t* dest, uint64_t* src);
void BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptMenuEventHandler(Entry* entry);

struct Iterator {
    Entry* entry;
    Entry* end;
};

// A BSTScatterTable: hashed slots with chained collisions.
class ScatterTable {
public:
    Iterator BSTScatterTableBase_RemoveAtImpl_BGSGameScriptMenuEventHandler(Iterator where);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t unk0C;
    Entry* sentinel;
    uint64_t unk18;
    Entry* entries;
};

// Erases the entry the iterator points at and returns an iterator to the next used slot.
Iterator ScatterTable::BSTScatterTableBase_RemoveAtImpl_BGSGameScriptMenuEventHandler(Iterator where)
{
    Entry* entry = where.entry;
    if (entry) {
        Entry* removed = entry->next;
        if (removed) {
            if (removed == sentinel) {
                // Last link of its chain: unlink it from its predecessor and free the slot itself.
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
                Entry* prev = &entries[hash & (capacity - 1)];
                if (prev != entry) {
                    while (prev->next != entry)
                        prev = prev->next;
                    prev->next = sentinel;
                }
                removed = entry;
                ++entry;
            } else {
                // Pull the next link of the chain into this slot and free that one instead.
                BSFixedString_operator_assign_BSFixedString(entry, removed);
                BSTSmartPointer_operator_assign_BGSGameScriptMenuEventHandler(&entry->value, &removed->value);
                entry->next = removed->next;
                if (removed < entry)
                    ++entry;
            }
            removed->next = 0;
            BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptMenuEventHandler(removed);
            ++freeCount;
        }
        // Skip forward to the next used slot.
        bool found = false;
        while (!found && entry < where.end) {
            if (entry->next)
                found = true;
            else
                ++entry;
        }
    }
    Iterator result;
    result.entry = entry;
    result.end = where.end;
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSGameScriptMenuEventHandler

// @f4 0x14133ec80
namespace ns_BSTScatterTableBase_RemoveImpl_BGSGameScriptMenuEventHandler {
struct HashMap
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptMenuEventHandler(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BGSGameScriptMenuEventHandler(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptMenuEventHandler(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSGameScriptMenuEventHandler

// @f4 0x14133ece0
namespace ns_BSTScatterTableBase_ReserveImpl_BGSGameScriptMenuEventHandler {
struct ScatterEntry
{
    void* key;
    void* value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ScatterEntry* chainEnd;
    void* allocator;
    ScatterEntry* entries;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void BSTScatterTableBase_ReserveImpl_BGSGameScriptMenuEventHandler(ScatterTable* table, uint32_t requestedCapacity)
{
    if (!requestedCapacity)
        return;
    if (table->entries || table->capacity)
        return;

    uint32_t capacity = 1;
    uint32_t shiftsRemaining = 31;
    while (capacity < requestedCapacity && shiftsRemaining--)
        capacity *= 2;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScatterEntry* entry = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ScatterEntry) * static_cast<size_t>(capacity), 0, false));
    table->entries = entry;
    if (entry) {
        table->capacity = capacity;
        table->freeCount = capacity;
        table->freeHint = capacity;
        if (capacity) {
            do {
                entry->next = 0;
                ++entry;
            } while (--capacity);
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ReserveImpl_BGSGameScriptMenuEventHandler

// @f4 0x14133edd0
namespace ns_BSTScatterTableDefaultKVStorage_Set_BGSGameScriptMenuEventHandler {
void BSFixedString_operator_assign_BSFixedString(void* apThis, void* apOther);
void BSTSmartPointer_operator_assign_BGSGameScriptMenuEventHandler(void* apThis, void* apOther);

void BSTScatterTableDefaultKVStorage_Set_BGSGameScriptMenuEventHandler(char* apThis, char* apOther)
{
	BSFixedString_operator_assign_BSFixedString(apThis, apOther);
	BSTSmartPointer_operator_assign_BGSGameScriptMenuEventHandler(apThis + 8, apOther + 8);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_BGSGameScriptMenuEventHandler

// @f4 0x14133ee00
namespace ns_BSTScatterTableDefaultKVStorage_Set_BGSGameScriptMenuEventHandler_2 {
void BSFixedString_operator_assign_BSFixedString(void* apThis, void* apOther);
void BSTSmartPointer_operator_assign_BGSGameScriptMenuEventHandler(void* apThis, void* apOther);

void BSTScatterTableDefaultKVStorage_Set_BGSGameScriptMenuEventHandler_2(char* apThis, void* apA, void* apB)
{
	BSFixedString_operator_assign_BSFixedString(apThis, apA);
	BSTSmartPointer_operator_assign_BGSGameScriptMenuEventHandler(apThis + 8, apB);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_BGSGameScriptMenuEventHandler_2

// @f4 0x14133ee40
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptMenuEventHandler_2 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptMenuEventHandler(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BGSGameScriptMenuEventHandler_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSGameScriptMenuEventHandler(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptMenuEventHandler_2

// @f4 0x14133ef90
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptMenuEventHandler_2 {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSGameScriptMenuEventHandler(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSGameScriptMenuEventHandler(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSGameScriptMenuEventHandler_2(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptMenuEventHandler(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BGSGameScriptMenuEventHandler(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptMenuEventHandler_2

// @f4 0x14133f050
namespace ns_BSTEventSource_LooksMenuEvent_UnregisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_RemoveFast(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_LooksMenuEvent_UnregisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_RemoveFast(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_LooksMenuEvent_UnregisterSink

// @f4 0x14133f1f0
namespace ns_BSTEventSource_TutorialEvent_UnregisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_BSTEventSink_TutorialEvent_BSTArrayHeapAllocator_RemoveFast(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_TutorialEvent_UnregisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            BSTArray_BSTEventSink_TutorialEvent_BSTArrayHeapAllocator_RemoveFast(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_TutorialEvent_UnregisterSink

// @f4 0x14133f390
namespace ns_std_Func_impl_Copy_BGSGameScriptMenuEventHandler {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_90;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_3f5623e42efbb25feab69a80646642a1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_3f5623e4_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_90;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptMenuEventHandler

// @f4 0x14133f420
namespace ns_std_Func_impl_Copy_BGSGameScriptMenuEventHandler_2 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_92;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_55872eda7971030057a292dfb64e1621>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_55872eda_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_92;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptMenuEventHandler_2

// @f4 0x14133f4a0
namespace ns_std_Func_impl_Copy_BGSGameScriptMenuEventHandler_3 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_91;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_756bd23804314ebe6f44aa82db90dd5f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_756bd238_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_91;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptMenuEventHandler_3

// @f4 0x14133f530
namespace ns_std_Func_impl_Delete_this_BGSGameScriptMenuEventHandler {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_3f5623e4...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda3f5623e4FuncImpl
{
    virtual Lambda3f5623e4FuncImpl* _Copy(void* where) = 0;
    virtual Lambda3f5623e4FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda3f5623e4FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda3f5623e4FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptMenuEventHandler

// @f4 0x14133f590
namespace ns_std_Func_impl_Delete_this_BGSGameScriptMenuEventHandler_2 {
struct ManagedObject;
struct ObjectDispatch
{
    void* baseMethods[5];
    void (*destroy)(ManagedObject* object, uint32_t flags);
};
struct ManagedObject
{
    ObjectDispatch* dispatch;
};

struct MemoryManager;
struct ObjectHeap;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ObjectHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void ScrapHeap_Deallocate(ObjectHeap* heap, ManagedObject* object);

void std_Func_impl_Delete_this_BGSGameScriptMenuEventHandler(ManagedObject* object, bool releaseStorage)
{
    object->dispatch->destroy(object, 0);
    if (releaseStorage)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), object);
    }
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptMenuEventHandler_2

// @f4 0x14133f5f0
namespace ns_std_Func_impl_Delete_this_BGSGameScriptMenuEventHandler_3 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_756bd238...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda756bd238FuncImpl
{
    virtual Lambda756bd238FuncImpl* _Copy(void* where) = 0;
    virtual Lambda756bd238FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda756bd238FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda756bd238FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptMenuEventHandler_3

// @f4 0x14133f650
namespace ns_std_Func_impl_Do_call_BGSGameScriptMenuEventHandler {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_3f5623e4_operator_call(void*);

void std_Func_impl_Do_call_BGSGameScriptMenuEventHandler(Object* apArg1)
{
    lambda_3f5623e4_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptMenuEventHandler

// @f4 0x14133f660
namespace ns_std_Func_impl_Do_call_BGSGameScriptMenuEventHandler_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_55872eda_operator_call(void*);

void std_Func_impl_Do_call_BGSGameScriptMenuEventHandler_2(Object* apArg1)
{
    lambda_55872eda_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptMenuEventHandler_2

// @f4 0x14133f670
namespace ns_std_Func_impl_Do_call_BGSGameScriptMenuEventHandler_3 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_756bd238_operator_call(void*);

void std_Func_impl_Do_call_BGSGameScriptMenuEventHandler_3(Object* apArg1)
{
    lambda_756bd238_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptMenuEventHandler_3

// @f4 0x14133f680
namespace ns_std_Callable_base_lambda_3f5623e4_0_Get_BGSGameScriptMenuEventHandler {
void* std_Callable_base_lambda_3f5623e4_0_Get_BGSGameScriptMenuEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_3f5623e4_0_Get_BGSGameScriptMenuEventHandler

// @f4 0x14133f690
namespace ns_std_Callable_base_lambda_3f5623e4_0_Get_BGSGameScriptMenuEventHandler_2 {
void* std_Callable_base_lambda_3f5623e4_0_Get_BGSGameScriptMenuEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_3f5623e4_0_Get_BGSGameScriptMenuEventHandler_2

// @f4 0x14133f6a0
namespace ns_std_Callable_base_lambda_55872eda_0_Get_BGSGameScriptMenuEventHandler {
void* std_Callable_base_lambda_55872eda_0_Get_BGSGameScriptMenuEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_55872eda_0_Get_BGSGameScriptMenuEventHandler

// @f4 0x14133f6b0
namespace ns_std_Callable_base_lambda_55872eda_0_Get_BGSGameScriptMenuEventHandler_2 {
void* std_Callable_base_lambda_55872eda_0_Get_BGSGameScriptMenuEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_55872eda_0_Get_BGSGameScriptMenuEventHandler_2

// @f4 0x14133f6c0
namespace ns_std_Callable_base_lambda_756bd238_0_Get_BGSGameScriptMenuEventHandler {
void* std_Callable_base_lambda_756bd238_0_Get_BGSGameScriptMenuEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_756bd238_0_Get_BGSGameScriptMenuEventHandler

// @f4 0x14133f6d0
namespace ns_std_Callable_base_lambda_756bd238_0_Get_BGSGameScriptMenuEventHandler_2 {
void* std_Callable_base_lambda_756bd238_0_Get_BGSGameScriptMenuEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_756bd238_0_Get_BGSGameScriptMenuEventHandler_2

// @f4 0x14133f6e0
namespace ns_std_Func_impl_Get_BGSGameScriptMenuEventHandler {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptMenuEventHandler(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptMenuEventHandler

// @f4 0x14133f6f0
namespace ns_std_Func_impl_Get_BGSGameScriptMenuEventHandler_2 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptMenuEventHandler_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptMenuEventHandler_2

// @f4 0x14133f700
namespace ns_std_Func_impl_Get_BGSGameScriptMenuEventHandler_3 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptMenuEventHandler_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptMenuEventHandler_3

// @f4 0x14133f710
namespace ns_std_Func_impl_Move_BGSGameScriptMenuEventHandler {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_90;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_3f5623e42efbb25feab69a80646642a1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_3f5623e4_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_90;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptMenuEventHandler

// @f4 0x14133f7a0
namespace ns_std_Func_impl_Move_BGSGameScriptMenuEventHandler_2 {
// src: RTTI -- std::_Func_impl<lambda_55872eda7971030057a292dfb64e1621,
// BSTThreadScrapSTLAllocator, ...>::_Copy, virtual function slot 1.
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern char std_Func_impl_vftable_92[];
void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* allocator, uint32_t bytes, uint32_t alignment);
}

struct FuncImpl {
    void* vtable;
    uint64_t callable0;
    uint64_t callable1;
    uint64_t allocator;
};

typedef volatile uint32_t shared_word;

FuncImpl* FuncImpl_Copy(FuncImpl* self, FuncImpl* where)
{
    uint32_t scratch = 0;
    *(shared_word*)&scratch = 0;
    if (where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
        where = static_cast<FuncImpl*>(ScrapHeap_Allocate_u_int64_u_int64(heap, sizeof(FuncImpl), 8));
    }
    if (where) {
        where->vtable = std_Func_impl_vftable_92;
        where->callable0 = self->callable0;
        where->callable1 = self->callable1;
    }
    (void)scratch;
    return where;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptMenuEventHandler_2

// @f4 0x14133f820
namespace ns_std_Func_impl_Move_BGSGameScriptMenuEventHandler_3 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_91;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_756bd23804314ebe6f44aa82db90dd5f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_756bd238_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_91;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptMenuEventHandler_3

// @f4 0x14133f8b0
namespace ns_std_Func_impl_Target_type_BGSGameScriptMenuEventHandler {
// src: reasoned name

extern unsigned char lambda_3f5623e4_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptMenuEventHandler()
{
    return lambda_3f5623e4_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptMenuEventHandler

// @f4 0x14133f8c0
namespace ns_std_Func_impl_Target_type_BGSGameScriptMenuEventHandler_2 {
// src: reasoned name

extern unsigned char lambda_55872eda_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptMenuEventHandler_2()
{
    return lambda_55872eda_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptMenuEventHandler_2

// @f4 0x14133f8d0
namespace ns_std_Func_impl_Target_type_BGSGameScriptMenuEventHandler_3 {
// src: reasoned name

extern unsigned char lambda_756bd238_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptMenuEventHandler_3()
{
    return lambda_756bd238_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptMenuEventHandler_3

// @f4 0x14133f8e0
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptMenuEventHandler {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptMenuEventHandler(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptMenuEventHandler

// @f4 0x14133f930
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptMenuEventHandler_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptMenuEventHandler_2(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptMenuEventHandler_2

// @f4 0x14133f980
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptMenuEventHandler_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptMenuEventHandler_3(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptMenuEventHandler_3

// @f4 0x14133f9f0
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptMenuEventHandler {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptMenuEventHandler(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptMenuEventHandler

// @f4 0x14133fa40
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptMenuEventHandler_2 {
struct MemoryManager;
struct ThreadScratchHeap;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ThreadScratchHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void ScrapHeap_Deallocate(ThreadScratchHeap* heap, void* allocation);

struct ScratchAllocator
{
    void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptMenuEventHandler_2(void* allocation);
};

void ScratchAllocator::BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptMenuEventHandler_2(void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ThreadScratchHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Deallocate(heap, allocation);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptMenuEventHandler_2

// @f4 0x14133fa90
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptMenuEventHandler_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptMenuEventHandler_3(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptMenuEventHandler_3

// @f4 0x142ad3c70
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_BGSGameScriptMenuEventHandler {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_BGSGameScriptMenuEventHandler

// @f4 0x142ad3cc0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptMenuEventHandler {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptMenuEventHandler();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptMenuEventHandler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptMenuEventHandler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptMenuEventHandler

// @f4 0x142ad3cd0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptMenuEventHandler_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptMenuEventHandler_2();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptMenuEventHandler_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptMenuEventHandler_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptMenuEventHandler_2

// @f4 0x142ad3ce0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptMenuEventHandler_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptMenuEventHandler_3();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptMenuEventHandler_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptMenuEventHandler_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptMenuEventHandler_3

// @f4 0x142ad3cf0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptMenuEventHandler {
extern unsigned char EmptyIdentifierSC_BGSGameScriptMenuEventHandler[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptMenuEventHandler()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSGameScriptMenuEventHandler, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptMenuEventHandler

// @f4 0x142ad3d00
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptMenuEventHandler {
extern float fHk2BSScaleSC_BGSGameScriptMenuEventHandler;
extern float fBS2HkScaleSC_BGSGameScriptMenuEventHandler;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSGameScriptMenuEventHandler()
{
    fBS2HkScaleSC_BGSGameScriptMenuEventHandler = 1.0f / fHk2BSScaleSC_BGSGameScriptMenuEventHandler;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptMenuEventHandler

// @f4 0x142ad3d20
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptMenuEventHandler {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameScriptMenuEventHandler;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptMenuEventHandler();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptMenuEventHandler()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptMenuEventHandler, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptMenuEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptMenuEventHandler

// @f4 0x142ad3d50
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptMenuEventHandler {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_BGSGameScriptMenuEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptMenuEventHandler();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptMenuEventHandler()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptMenuEventHandler, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptMenuEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptMenuEventHandler

// @f4 0x142ad3d80
namespace ns_init_GameScript_sOnLooksMenuEventC {
class BSFixedString;
extern BSFixedString sOnLooksMenuEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnLooksMenuEventC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnLooksMenuEventC()
{
    BSFixedString_ctor_char(&sOnLooksMenuEventC, "OnLooksMenuEvent");
    atexit_atonexit(atexit_GameScript_sOnLooksMenuEventC);
}
}   // namespace ns_init_GameScript_sOnLooksMenuEventC

// @f4 0x142ad3db0
namespace ns_init_GameScript_sOnMenuOpenCloseEventC {
class BSFixedString;
extern BSFixedString sOnMenuOpenCloseEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnMenuOpenCloseEventC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnMenuOpenCloseEventC()
{
    BSFixedString_ctor_char(&sOnMenuOpenCloseEventC, "OnMenuOpenCloseEvent");
    atexit_atonexit(atexit_GameScript_sOnMenuOpenCloseEventC);
}
}   // namespace ns_init_GameScript_sOnMenuOpenCloseEventC

// @f4 0x142ad3de0
namespace ns_init_GameScript_sOnTutorialEventC {
class BSFixedString;
extern BSFixedString sOnTutorialEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnTutorialEventC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnTutorialEventC()
{
    BSFixedString_ctor_char(&sOnTutorialEventC, "OnTutorialEvent");
    atexit_atonexit(atexit_GameScript_sOnTutorialEventC);
}
}   // namespace ns_init_GameScript_sOnTutorialEventC

// @f4 0x142ad3e10
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptMenuEventHandler {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptMenuEventHandler;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptMenuEventHandler();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptMenuEventHandler()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptMenuEventHandler, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptMenuEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptMenuEventHandler

// @f4 0x142ad3e40
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptMenuEventHandler {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptMenuEventHandler;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptMenuEventHandler();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptMenuEventHandler()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptMenuEventHandler, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptMenuEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptMenuEventHandler

// @f4 0x142ad3e70
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptMenuEventHandler {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptMenuEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptMenuEventHandler();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptMenuEventHandler()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptMenuEventHandler, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptMenuEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptMenuEventHandler

// @f4 0x142ad3ea0
namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptMenuEventHandler {
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSGameScriptMenuEventHandler;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptMenuEventHandler();
int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSGameScriptMenuEventHandler()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSGameScriptMenuEventHandler, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSGameScriptMenuEventHandler);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptMenuEventHandler

// @f4 0x142ad3ed0
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptMenuEventHandler {
extern float fBS2HkScaleSC_BGSGameScriptMenuEventHandler;
extern float vBS2HkScaleSC_BGSGameScriptMenuEventHandler;
extern float vBS2HkScaleSC_m128_f32_1_BGSGameScriptMenuEventHandler;
extern float vBS2HkScaleSC_m128_f32_2_BGSGameScriptMenuEventHandler;

void init_bhkConvert_vBS2HkScaleSC_BGSGameScriptMenuEventHandler()
{
	vBS2HkScaleSC_BGSGameScriptMenuEventHandler = fBS2HkScaleSC_BGSGameScriptMenuEventHandler;
	vBS2HkScaleSC_m128_f32_1_BGSGameScriptMenuEventHandler = fBS2HkScaleSC_BGSGameScriptMenuEventHandler;
	vBS2HkScaleSC_m128_f32_2_BGSGameScriptMenuEventHandler = fBS2HkScaleSC_BGSGameScriptMenuEventHandler;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptMenuEventHandler

// @f4 0x142ad3f00
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptMenuEventHandler {
extern float fHk2BSScaleSC_BGSGameScriptMenuEventHandler;
extern float vHk2BSScaleSC_BGSGameScriptMenuEventHandler;
extern float vHk2BSScaleSC_m128_f32_1_BGSGameScriptMenuEventHandler;
extern float vHk2BSScaleSC_m128_f32_2_BGSGameScriptMenuEventHandler;

void init_bhkConvert_vHk2BSScaleSC_BGSGameScriptMenuEventHandler()
{
	vHk2BSScaleSC_BGSGameScriptMenuEventHandler = fHk2BSScaleSC_BGSGameScriptMenuEventHandler;
	vHk2BSScaleSC_m128_f32_1_BGSGameScriptMenuEventHandler = fHk2BSScaleSC_BGSGameScriptMenuEventHandler;
	vHk2BSScaleSC_m128_f32_2_BGSGameScriptMenuEventHandler = fHk2BSScaleSC_BGSGameScriptMenuEventHandler;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptMenuEventHandler

// @f4 0x142bf7770
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptMenuEventHandler {
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptMenuEventHandler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptMenuEventHandler

// @f4 0x142bf7780
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptMenuEventHandler_2 {
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptMenuEventHandler_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptMenuEventHandler_2

// @f4 0x142bf7790
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptMenuEventHandler_3 {
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptMenuEventHandler_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptMenuEventHandler_3

// @f4 0x142bf77a0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptMenuEventHandler {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameScriptMenuEventHandler;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "ScriptObject" is the initial value of the static released by atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptMenuEventHandler.
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptMenuEventHandler()
{
    BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptMenuEventHandler);
}
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptMenuEventHandler

// @f4 0x142bf77b0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptMenuEventHandler {
void BSFixedString_dtor(void* object);
extern char sEmptyStateNameC_BGSGameScriptMenuEventHandler;

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptMenuEventHandler()
{
    BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptMenuEventHandler);
}
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptMenuEventHandler

// @f4 0x142bf77c0
namespace ns_atexit_GameScript_sOnLooksMenuEventC {
class BSFixedString;
extern BSFixedString sOnLooksMenuEventC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_GameScript_sOnLooksMenuEventC destroys the static string. The paired initializer constructs the "OnLooksMenuEvent" fixed string.
void DestroyOnLooksMenuEventString()
{
    BSFixedString_dtor(&sOnLooksMenuEventC);
}
}   // namespace ns_atexit_GameScript_sOnLooksMenuEventC

// @f4 0x142bf77d0
namespace ns_atexit_GameScript_sOnMenuOpenCloseEventC {
class BSFixedString;
extern BSFixedString sOnMenuOpenCloseEventC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_GameScript_sOnMenuOpenCloseEventC destroys the static string. The paired initializer constructs the "OnMenuOpenCloseEvent" fixed string.
void DestroyOnMenuOpenCloseEventString()
{
    BSFixedString_dtor(&sOnMenuOpenCloseEventC);
}
}   // namespace ns_atexit_GameScript_sOnMenuOpenCloseEventC

// @f4 0x142bf77e0
namespace ns_atexit_GameScript_sOnTutorialEventC {
class BSFixedString;
extern BSFixedString sOnTutorialEventC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_GameScript_sOnTutorialEventC destroys the static string. The paired initializer constructs the "OnTutorialEvent" fixed string.
void DestroyOnTutorialEventString()
{
    BSFixedString_dtor(&sOnTutorialEventC);
}
}   // namespace ns_atexit_GameScript_sOnTutorialEventC

// @f4 0x142bf77f0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptMenuEventHandler {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptMenuEventHandler;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptMenuEventHandler.
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptMenuEventHandler()
{
    BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptMenuEventHandler);
}
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptMenuEventHandler

// @f4 0x142bf7800
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptMenuEventHandler {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptMenuEventHandler;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptMenuEventHandler.
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptMenuEventHandler()
{
    BSFixedString_dtor(&sStateVarNameC_BGSGameScriptMenuEventHandler);
}
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptMenuEventHandler

// @f4 0x142bf7810
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptMenuEventHandler {
void BSFixedString_dtor(void* object);
extern char sUngroupedPropertyGroupNameC_BGSGameScriptMenuEventHandler;

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptMenuEventHandler()
{
    BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptMenuEventHandler);
}
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptMenuEventHandler

// @f4 0x142bf7820
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptMenuEventHandler {
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSGameScriptMenuEventHandler;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "conditional" is the initial value of the static released by atexit_ScriptShared_sUserFlagConditional_BGSGameScriptMenuEventHandler.
void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptMenuEventHandler()
{
    BSFixedString_dtor(&sUserFlagConditional_BGSGameScriptMenuEventHandler);
}
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptMenuEventHandler
