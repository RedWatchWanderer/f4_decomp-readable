// Functions of game/script/eventhandlers/BGSGameScriptLOSEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <functional>
#include <new>
#include "MemoryManager.h"

// @f4 0x14132fd00
namespace ns_lambda_3917b636_operator_call_BGSGameScriptLOSEventHandler {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_BGSGameScriptLOSEventHandler(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BGSGameScriptLOSEventHandler

// @f4 0x14132fd50
namespace ns_lambda_4b841932_operator_call_BGSGameScriptLOSEventHandler {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_BGSGameScriptLOSEventHandler(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_BGSGameScriptLOSEventHandler

// @f4 0x14132fda0
namespace ns_GameScript_LOSEventHandler_ctor {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator {
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase {
    BSTArrayBase_ctor_() throw();
};

// The handler's lock, created unlocked.
struct HandlerLock : BSSpinLock {
    HandlerLock() throw() { owningThread = 0; lockCount = 0; }
};

struct EventArray : BSTArrayHeapAllocator_ctor_, BSTArrayBase_ctor_ {};

class RefObject {
public:
    virtual ~RefObject() throw();
    long references;
};

struct EventSource {
    char prefix[0xb0];
    RefObject* object;
};
extern EventSource* BSTSingletonSDMBase_pinstanceS_45;

// Intrusive smart pointer to a RefObject.
struct RefObjectPtr {
    RefObjectPtr() throw() : object(0) {}

    RefObjectPtr& operator=(RefObject* other)
    {
        RefObject* previous = object;
        if (other != previous) {
            if (other)
                _InterlockedIncrement(&other->references);
            object = other;
            if (previous && _InterlockedDecrement(&previous->references) == 0)
                delete previous;
        }
        return *this;
    }

    RefObject* object;
};

namespace GameScript {

class LOSEventHandler; // src: RTTI

class __declspec(novtable) EventSink {
public:
    virtual ~EventSink() throw();
};

template<class T>
struct SingletonRegistration {
    SingletonRegistration(T*& target) throw() { target = static_cast<T*>(this); }
    char unused;
};

extern LOSEventHandler* BSTSingletonSDMBase_pinstanceS_87;

class LOSEventHandler : public EventSink, public SingletonRegistration<LOSEventHandler> {
public:
    LOSEventHandler() throw();
    virtual ~LOSEventHandler() throw();

private:
    RefObjectPtr source;
    HandlerLock lock;
    EventArray events;
};

LOSEventHandler::LOSEventHandler() throw()
    : SingletonRegistration<LOSEventHandler>(BSTSingletonSDMBase_pinstanceS_87)
{
    source = BSTSingletonSDMBase_pinstanceS_45->object;
}

}
}   // namespace ns_GameScript_LOSEventHandler_ctor

// @f4 0x14132fe50
namespace ns_GameScript_LOSEventHandler_dtor {
void BSTArray_dtor_BGSGameScriptLOSEventHandler(char*);
extern char GameScript_LOSEventHandler_vftable[];
extern char* BSTSingletonSDMBase_pinstanceS_87;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_LOSEventHandler_dtor(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0x20) - 0x20)) = GameScript_LOSEventHandler_vftable;
    BSTArray_dtor_BGSGameScriptLOSEventHandler((arg0 + 0x20));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x10));
    if (value2 != 0) {
        long value3 = _InterlockedDecrement(reinterpret_cast<long*>((value2 + 0x8)));
        if (value3 == 0) {
            char* value4 = *reinterpret_cast<char**>(value2);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value2))[0](value2, 1);
        }
    }
    BSTSingletonSDMBase_pinstanceS_87 = 0;
}
}   // namespace ns_GameScript_LOSEventHandler_dtor

// @f4 0x141330810
namespace ns_GameScript_LOSEventHandler_RegisterForDirectGainLOSEvent {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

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

struct Owner
{
    void GameScript_LOSEventHandler_RegisterForDirectGainLOSEvent(void* a, void* b, void* c, void* d, void* e);
    void GameScript_LOSEventHandler_RegisterForDirectLOSEventsImpl(void* a, void* b, void* c, void* d, void* e, bool flag) throw();

    char pad00[0x18];
    BSSpinLock lock;            // 0x18
};

void Owner::GameScript_LOSEventHandler_RegisterForDirectGainLOSEvent(void* a, void* b, void* c, void* d, void* e)
{
    ScopedMemoryContext memoryContext(0x12);
    BSAutoLock guard(&lock);
    GameScript_LOSEventHandler_RegisterForDirectLOSEventsImpl(a, b, c, d, e, false);
}
}   // namespace ns_GameScript_LOSEventHandler_RegisterForDirectGainLOSEvent

// @f4 0x1413309d0
namespace ns_GameScript_LOSEventHandler_UnregisterForLOSEvents {
extern __declspec(thread) uint32_t etMemContextS_2;
void BSSpinLock_Lock(BSSpinLock* lock, const char* owner);

struct Entry;

struct EntryVisitor
{
    Entry* const& entry;
    void*& first;
    void*& second;
};

struct EntryArray
{
    Entry** data;      // 00
    uint32_t capacity;  // 08
    uint32_t pad0C;     // 0C
    uint32_t size;      // 10

    void BSTArray_ConditionalRemove_lambda_b33633b4_bool(const EntryVisitor& visitor, bool arg2);
};

struct SavedContext
{
    uint32_t value;
};

struct SpinLockScope
{
    BSSpinLock* lock;
};

struct EntryOwner
{
    uint8_t unk00[0x18];
    BSSpinLock lock;     // 18
    EntryArray entries;  // 20

    void GameScript_LOSEventHandler_UnregisterForLOSEvents(Entry* const& entry, void* first, void* second);
};

// Visits the entry list under the owner's spin lock with the memory context set to 0x12.
void EntryOwner::GameScript_LOSEventHandler_UnregisterForLOSEvents(Entry* const& entry, void* first, void* second)
{
    SavedContext saved = { etMemContextS_2 };
    etMemContextS_2 = 0x12;
    SpinLockScope scope = { &lock };
    BSSpinLock_Lock(scope.lock, 0);
    EntryVisitor visitor = { entry, first, second };
    entries.BSTArray_ConditionalRemove_lambda_b33633b4_bool(visitor, true);
    if (scope.lock)
    {
        scope.lock->Unlock();
    }
    etMemContextS_2 = saved.value;
}
}   // namespace ns_GameScript_LOSEventHandler_UnregisterForLOSEvents

// @f4 0x1413311d0
namespace ns_GameScript_LOSEventHandler_RegisterForDirectLOSEventsImpl {
namespace BSScript {
struct Object;
}

namespace GameScript {

// BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>.  // src: PDB 1.10.155
struct ObjectSmartPointer {
    BSScript::Object* pPtr;
};

// GameScript::Internal::LOSEventData: the intrusive count follows the vftable.  // src: PDB 1.10.155
struct LOSEventData {
    void** __vftable;  // 0x00
    long uiRefCount;   // 0x08
};

// GameScript::Internal::LOSDirectEventData  // src: PDB 1.10.155
struct LOSDirectEventData : LOSEventData {
};

// BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>
// src: PDB 1.10.155
struct LOSEventArray {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// The match arguments of the conditional remove.  // src: PDB 1.10.155
struct LOSEventMatch {
    const ObjectSmartPointer* apObject;     // 0x00
    const unsigned __int64* aViewer;        // 0x08
    const unsigned __int64* aTarget;        // 0x10
    unsigned __int8* aeType;                // 0x18
    const BSFixedString* asSourceNode;      // 0x20
    const BSFixedString* asTargetNode;      // 0x28
    bool* bfound;                           // 0x30
};

// BSTArray<...>::ConditionalRemove<...>  // src: PDB 1.10.155
extern "C" void BSTArray_ConditionalRemove_lambda_2dc86873_bool(LOSEventArray* array, const LOSEventMatch* predicate, bool bRemoveAll);
// GameScript::Internal::LOSDirectEventData::LOSDirectEventData  // src: PDB 1.10.155
extern "C" LOSDirectEventData* GameScript_Internal_LOSDirectEventData_ctor_BGSGameScriptLOSEventHandler(void* memory, const ObjectSmartPointer* apObject,
                                              unsigned __int64 aViewer, unsigned __int64 aTarget, int eType,
                                              const BSFixedString* asSourceNode, const BSFixedString* asTargetNode);
// MemoryManager::Allocate  // src: PDB 1.10.155
extern "C" void* MemoryManager_Allocate(void* buffer, unsigned int size, unsigned int align, bool zeroed);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern "C" void MemoryManager_UpdateInitState(void* buffer, unsigned int* fence);
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155
extern "C" const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
// MemoryManager singleton buffer and init fence  // src: PDB 1.10.155
extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

// GameScript::LOSEventHandler  // src: PDB 1.10.155
struct LOSEventHandler {
    void** __vftable;         // 0x00
    char pad_08[0x08];        // 0x08 (singleton base)
    void* pVM;                // 0x10
    BSSpinLock LOSLock;       // 0x18
    LOSEventArray LOSEventA;  // 0x20

    void RegisterForDirectLOSEventsImpl(const ObjectSmartPointer* apObject, unsigned __int64 aViewer,
                                        const BSFixedString* asSourceNode, unsigned __int64 aTarget,
                                        const BSFixedString* asTargetNode, unsigned __int8 aeType);
};

void LOSEventHandler::RegisterForDirectLOSEventsImpl(const ObjectSmartPointer* apObject, unsigned __int64 aViewer,
                                                     const BSFixedString* asSourceNode, unsigned __int64 aTarget,
                                                     const BSFixedString* asTargetNode, unsigned __int8 aeType)
{
    if (aeType < 2u) {
        LOSEventArray* pArray = &LOSEventA;
        bool bfound = false;
        LOSEventMatch predicate;
        predicate.apObject = apObject;
        predicate.aViewer = &aViewer;
        predicate.aTarget = &aTarget;
        predicate.aeType = &aeType;
        predicate.asSourceNode = asSourceNode;
        predicate.asTargetNode = asTargetNode;
        predicate.bfound = &bfound;

        BSTArray_ConditionalRemove_lambda_2dc86873_bool(pArray, &predicate, true);
        if (!bfound) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

            LOSDirectEventData* pNew = (LOSDirectEventData*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x40, 0, false);
            LOSEventData* pEvent =
                pNew != nullptr
                    ? (LOSEventData*)GameScript_Internal_LOSDirectEventData_ctor_BGSGameScriptLOSEventHandler(pNew, apObject, aViewer, aTarget, aeType, asSourceNode, asTargetNode)
                    : nullptr;

            if (pEvent != nullptr)
                _InterlockedIncrement(&pEvent->uiRefCount);

            unsigned int capacity = pArray->allocator.capacity;
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&pArray->allocator);
            unsigned int index = pArray->base.AddUninitialized(functor, capacity, 8u);
            if (index != 0xFFFFFFFFu) {
                LOSEventData** buffer = (LOSEventData**)pArray->allocator.data;
                LOSEventData** slot = &buffer[index];
                if (slot != nullptr) {
                    *slot = pEvent;
                    if (pEvent == nullptr)
                        return;
                    _InterlockedIncrement(&pEvent->uiRefCount);
                }
            }

            if (pEvent != nullptr && _InterlockedDecrement(&pEvent->uiRefCount) == 0)
                ((void(__fastcall*)(LOSEventData*, int))pEvent->__vftable[0])(pEvent, 1);
        }
    }
}

}  // namespace GameScript
}   // namespace ns_GameScript_LOSEventHandler_RegisterForDirectLOSEventsImpl

// @f4 0x141331360
namespace ns_GameScript_Internal_LOSEventData_PreSave {
// Does nothing (an empty override or callback).
void GameScript_Internal_LOSEventData_PreSave()
{
}
}   // namespace ns_GameScript_Internal_LOSEventData_PreSave

// @f4 0x141331370
namespace ns_GameScript_Internal_LOSEventData_Save {
struct StorageBuf;
struct Storage;
struct SaveLoadIface;
struct HandleRW;
struct LOSEventData;

struct StorageBuf
{
    uint8_t pad0[0x10];
    unsigned char* m10;
};

struct Storage
{
    void** vtbl;
    uint8_t pad8[0x8];
    StorageBuf* m10;
    unsigned char m18;
};

struct SaveLoadIface
{
    void** vtbl;
};

struct HandleRW
{
    void** vtbl;
};

struct LOSEventData
{
    void** vtbl;
    uint8_t pad8[0x8];
    StorageBuf* pObject;
    unsigned __int64 ViewerHandle;
    unsigned __int64 TargetHandle;
    unsigned char eEventType;
};

extern "C" int BSStorage_PrepareStreamBuffer(void*, unsigned __int64);

bool GameScript_Internal_LOSEventData_Save(LOSEventData* apThis, Storage* arStorage, SaveLoadIface* aSaveLoadInterface, HandleRW* aHandleReaderWriter)
{
    union
    {
        unsigned char b;
        unsigned __int64 q;
    } tmp;
    bool ok;
    tmp.b = ((unsigned char(*)(LOSEventData*))apThis->vtbl[2])(apThis);
    if (arStorage->m18 != 0 && arStorage->m10 != 0)
    {
        if (BSStorage_PrepareStreamBuffer(arStorage, 1) != 0)
        {
            goto fail;
        }
        StorageBuf* buf = arStorage->m10;
        *buf->m10 = tmp.b;
        buf->m10 = buf->m10 + 1;
    }
    else
    {
        if (((int(*)(Storage*, unsigned __int64, unsigned char*))arStorage->vtbl[5])(arStorage, 1, &tmp.b) != 0)
        {
            goto fail;
        }
    }
    tmp.q = ((unsigned __int64(*)(SaveLoadIface*, StorageBuf*))aSaveLoadInterface->vtbl[8])(aSaveLoadInterface, apThis->pObject);
    if (arStorage->m18 != 0 && arStorage->m10 != 0)
    {
        if (BSStorage_PrepareStreamBuffer(arStorage, 8) != 0)
        {
            goto fail;
        }
        StorageBuf* buf = arStorage->m10;
        *(unsigned __int64*)buf->m10 = tmp.q;
        buf->m10 = buf->m10 + 8;
    }
    else
    {
        if (((int(*)(Storage*, unsigned __int64, unsigned __int64*))arStorage->vtbl[5])(arStorage, 8, &tmp.q) != 0)
        {
            goto fail;
        }
    }
    if (((bool(*)(HandleRW*, Storage*, void*))aHandleReaderWriter->vtbl[2])(aHandleReaderWriter, arStorage, (void*)apThis->ViewerHandle) == false)
    {
        goto fail;
    }
    if (((bool(*)(HandleRW*, Storage*, void*))aHandleReaderWriter->vtbl[2])(aHandleReaderWriter, arStorage, (void*)apThis->TargetHandle) == false)
    {
        goto fail;
    }
    tmp.b = apThis->eEventType;
    if (arStorage->m18 != 0 && arStorage->m10 != 0)
    {
        if (BSStorage_PrepareStreamBuffer(arStorage, 1) != 0)
        {
            goto fail;
        }
        StorageBuf* buf = arStorage->m10;
        *buf->m10 = tmp.b;
        buf->m10 = buf->m10 + 1;
        ok = true;
    }
    else
    {
        if (((int(*)(Storage*, unsigned __int64, unsigned char*))arStorage->vtbl[5])(arStorage, 1, &tmp.b) != 0)
        {
            goto fail;
        }
        ok = true;
    }
    return ok;
fail:
    return false;
}
}   // namespace ns_GameScript_Internal_LOSEventData_Save

// @f4 0x141331950
namespace ns_GameScript_Internal_LOSDetectionEventData_Update {
class Actor;
class TESObjectREFR;

// Only the form type byte is needed here.
class TESForm {
public:
    uint8_t pad[0x1a];
    uint8_t formType;
};

namespace BSScript {
// src: RTTI (class); slot order from the modding community
class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t type, uint64_t handle) const = 0;
    virtual bool GetHandleType(uint64_t handle, uint32_t& type) const = 0;
    virtual bool IsHandleLoaded(uint64_t handle) const = 0;
    virtual bool IsHandleObjectAvailable(uint64_t handle) const = 0;
    virtual bool ShouldAttemptToCleanHandle(uint64_t handle) const = 0;
    virtual uint64_t EmptyHandle() const = 0;
    virtual uint64_t GetHandleForObject(uint32_t type, const void* object) const = 0;
    virtual bool HasParent(uint64_t childHandle) const = 0;
    virtual uint64_t GetParentHandle(uint64_t childHandle) const = 0;
    virtual uint64_t GetHandleScriptsMovedFrom(uint64_t newHandle) const = 0;
    virtual uint64_t GetSaveLoadHandle(uint64_t handle) const = 0;
    virtual TESForm* GetObjectForHandle(uint32_t type, uint64_t handle) const = 0;
};
}

bool GameScript_DetectionLOSToTarget(Actor* viewer, TESForm* target, void* context);

namespace GameScript {
namespace Internal {

struct LOSEventKey {
    uint64_t value;
};

// src: RTTI (class name); fields from this function
class LOSDetectionEventData {
public:
    typedef std::function<void(const LOSEventKey&, bool, Actor*, TESForm*)> Callback;

    virtual ~LOSDetectionEventData();
    virtual bool Process(void* context, BSScript::IObjectHandlePolicy* policy, const Callback& callback);

    uint64_t unk08;
    LOSEventKey key;
    uint64_t viewerHandle;
    uint64_t targetHandle;
    uint32_t losType;
};

// src: reasoned name (resolves the viewer actor and target, tests line of sight, fires the callback when the
// result is the one this registration waits for: 0 = gained, 1 = lost)
bool LOSDetectionEventData::Process(void* context, BSScript::IObjectHandlePolicy* policy, const Callback& callback)
{
    TESForm* viewerForm = policy->GetObjectForHandle(0x40, viewerHandle);
    TESForm* target = policy->GetObjectForHandle(0x40, targetHandle);
    Actor* viewer = 0;
    if (viewerForm && viewerForm->formType == 0x41)
        viewer = (Actor*)viewerForm;
    bool handled = false;
    if (viewer && target) {
        bool hasLOS = GameScript_DetectionLOSToTarget(viewer, target, context);
        if ((hasLOS && losType == 0) || (!hasLOS && losType == 1)) {
            callback(key, hasLOS, viewer, target);
            handled = true;
        }
    }
    return handled;
}

}
}
}   // namespace ns_GameScript_Internal_LOSDetectionEventData_Update

// @f4 0x141331bb0
namespace ns_GameScript_Internal_LOSDetectionEventData_DumpToLogIfMatches {
// src: PC_PDB_2019 0x141331bb0
// GameScript::Internal::LOSDetectionEventData::DumpToLogIfMatches (Game/Script/EventHandlers/BGSGameScriptLOSEventHandler.cpp):
// when the event's script object has the handle (and, if given, the script type) being dumped, posts a log line.

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    unsigned int QLength() const;

    const char* data;
};

extern const void* BSScript_Internal_CachedErrorMessageImpl_lambda_30da130d_vftable;   // vtable of CachedErrorMessageImpl<lambda> used below

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::Object, reduced)
    class Object
    {
    public:
        unsigned __int64 GetHandle() const;
    };

    struct IObjectHandlePolicy;

    class ICachedErrorMessage;
    void BSScript_ICachedErrorMessage_ctor(ICachedErrorMessage* apMessage) throw();   // ICachedErrorMessage::ICachedErrorMessage
    void BSScript_ICachedErrorMessage_dtor(ICachedErrorMessage* apMessage) throw();   // ICachedErrorMessage::~ICachedErrorMessage

    // src: PC_PDB_2019 (BSScript::ICachedErrorMessage; its constructor and destructor are out of line)
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage() { BSScript_ICachedErrorMessage_ctor(this); }
        ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }
    };

    namespace Internal
    {
        // src: PC_PDB_2019 (BSScript::Internal::CachedErrorMessageImpl<F> for the lambda below; its vtable is
        // BSScript_Internal_CachedErrorMessageImpl_lambda_30da130d_vftable, the lambda type cannot be named)
        template <class F>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(const F& aFunctor) : vftable(&BSScript_Internal_CachedErrorMessageImpl_lambda_30da130d_vftable), Functor(aFunctor) {}

            const void* vftable;        // 00
            const F& Functor;           // 08
            BSFixedString sMessage;     // 10
        };
    }

    // src: PC_PDB_2019 (BSScript::ErrorLogger, reduced)
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };

        template <class F>
        void PostError(Severity aeSeverity, const F& aFunctor)
        {
            PostCachedError(Internal::CachedErrorMessageImpl<F>(aFunctor), aeSeverity);
        }

    private:
        void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity);
    };
}

// BSScript::IsTypeOrParentType (src: PC_PDB_2019; the address is bound under another name)
bool BSScript_IsTypeOrParentType(const BSFixedString& aTypeName, BSScript::Object* apObject);

// src: PC_PDB_2019 (BSTSmartPointer<T>, reduced)
template <class T>
class BSTSmartPointer
{
public:
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 (GameScript::Internal::LOSEventData, reduced)
        class LOSEventData
        {
        public:
            virtual ~LOSEventData();
            virtual bool Unk01();
            virtual bool Unk02();
            virtual bool Unk03();
            virtual void ConvertToLogMessage(BSFixedString& arMessage, const BSScript::IObjectHandlePolicy& aHandlePolicy) const = 0;
            virtual bool Unk05();
            virtual void DumpToLogIfMatches(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName,
                const BSScript::IObjectHandlePolicy& aHandlePolicy, BSScript::ErrorLogger& arLogger) const = 0;

            unsigned int uiRefCount;                    // 08
            BSTSmartPointer<BSScript::Object> spObject; // 10
        };

        class LOSDetectionEventData : public LOSEventData
        {
        public:
            virtual void ConvertToLogMessage(BSFixedString& arMessage, const BSScript::IObjectHandlePolicy& aHandlePolicy) const;
            virtual void DumpToLogIfMatches(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName,
                const BSScript::IObjectHandlePolicy& aHandlePolicy, BSScript::ErrorLogger& arLogger) const;
        };
    }
}

void GameScript::Internal::LOSDetectionEventData::DumpToLogIfMatches(const char* apLinePrefix, unsigned __int64 aObject,
    const BSFixedString& aScriptName, const BSScript::IObjectHandlePolicy& aHandlePolicy, BSScript::ErrorLogger& arLogger) const throw()
{
    const BSTSmartPointer<BSScript::Object>& rspObject = spObject;
    if (rspObject && rspObject->GetHandle() == aObject && (!aScriptName.QLength() || BSScript_IsTypeOrParentType(aScriptName, rspObject))) {
        arLogger.PostError(BSScript::ErrorLogger::kInfo, [apLinePrefix, &rspObject, &aHandlePolicy, this](BSFixedString& arMessage) {
            ConvertToLogMessage(arMessage, aHandlePolicy);
        });
    }
}
}   // namespace ns_GameScript_Internal_LOSDetectionEventData_DumpToLogIfMatches

// @f4 0x141331ca0
namespace ns_GameScript_Internal_LOSDirectEventData_Update {
class TESObjectREFR;
template<class Signature>
class BSTThreadScrapFunction : public std::function<Signature> {};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefCount>
class BSTSmartPointer { T* ptr; };

namespace BSScript {
class Object;
struct IObjectHandlePolicy {
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int, uint64_t) const = 0;
    virtual bool GetHandleType(uint64_t, unsigned int&) const = 0;
    virtual bool IsHandleLoaded(uint64_t) const = 0;
    virtual bool IsHandleObjectAvailable(uint64_t) const = 0;
    virtual bool ShouldAttemptToCleanHandle(uint64_t) const = 0;
    virtual uint64_t EmptyHandle() const = 0;
    virtual uint64_t GetHandleForObject(unsigned int, const void*) const = 0;
    virtual bool HasParent(uint64_t) const = 0;
    virtual uint64_t GetParentHandle(uint64_t) const = 0;
    virtual uint64_t GetHandleScriptsMovedFrom(uint64_t) const = 0;
    virtual uint64_t GetSaveRemappedHandle(uint64_t) const = 0;
    virtual void* GetObjectForHandle(unsigned int, uint64_t) const = 0;
};
}

namespace GameScript {
bool DirectLOSToTarget(const TESObjectREFR*, const BSFixedString&, TESObjectREFR*, const BSFixedString&, bool&);

namespace Internal {
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ScriptObjectPtr;
typedef BSTThreadScrapFunction<void(const ScriptObjectPtr&, bool, TESObjectREFR*, TESObjectREFR*)> SendLOSEvent;

class LOSEventData {
public:
    virtual ~LOSEventData();
    virtual bool Update(bool&, const BSScript::IObjectHandlePolicy&, const SendLOSEvent&) = 0;
protected:
    enum EventType { kGainLOS, kLoseLOS };
    uint32_t refCount;
    ScriptObjectPtr receiver;
    uint64_t viewerHandle;
    uint64_t targetHandle;
    EventType eventType;
};

class LOSDirectEventData : public LOSEventData {
public:
    virtual bool Update(bool&, const BSScript::IObjectHandlePolicy&, const SendLOSEvent&);
    BSFixedString sViewerNode;
    BSFixedString sTargetNode;
};

// src: PC_PDB_2019 0x141331ca0
bool LOSDirectEventData::Update(bool& arPerformedLOSCheck, const BSScript::IObjectHandlePolicy& aHandlePolicy,
                                const SendLOSEvent& aSendEventFunctor)
{
    const unsigned int referenceType = 0x40;
    TESObjectREFR* viewer = static_cast<TESObjectREFR*>(aHandlePolicy.GetObjectForHandle(referenceType, viewerHandle));
    TESObjectREFR* target = static_cast<TESObjectREFR*>(aHandlePolicy.GetObjectForHandle(referenceType, targetHandle));
    bool sent = false;
    if (viewer && target) {
        bool hasLOS = DirectLOSToTarget(viewer, sViewerNode, target, sTargetNode, arPerformedLOSCheck);
        if ((hasLOS && eventType == kGainLOS) || (!hasLOS && eventType == kLoseLOS)) {
            aSendEventFunctor(receiver, hasLOS, viewer, target);
            sent = true;
        }
    }
    return sent;
}
}
}
}   // namespace ns_GameScript_Internal_LOSDirectEventData_Update

// @f4 0x141331d80
namespace ns_GameScript_Internal_LOSDirectEventData_PreSave {
// The save string table.  src: PC_PDB_2019
class WritableStringTable
{
public:
    void AddToStringTable(BSFixedString const& str);
};

// The save/load interface.  src: PC_PDB_2019
class IVMSaveLoadInterface
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual WritableStringTable* V20();
};

// The LOS event data base.  src: PC_PDB_2019
class LOSEventData
{
public:
    virtual void Unknown00();
    char pad008[0x28];   // 0x08..0x2f
};

// The direct LOS event data.  src: PC_PDB_2019
class LOSDirectEventData : public LOSEventData
{
public:
    BSFixedString sViewerNode;   // 0x30
    BSFixedString sTargetNode;   // 0x38

    virtual void PreSave(IVMSaveLoadInterface& arSaveLoadInterface) const;
};

// The save string table append.  src: PC_PDB_2019
extern "C" void BSScript_Internal_WritableStringTable_AddToStringTable(WritableStringTable* self, BSFixedString const& str);

// src: PC_PDB_2019 0x141331d80
void LOSDirectEventData::PreSave(IVMSaveLoadInterface& arSaveLoadInterface) const
{
    BSScript_Internal_WritableStringTable_AddToStringTable(arSaveLoadInterface.V20(), sViewerNode);
    BSScript_Internal_WritableStringTable_AddToStringTable(arSaveLoadInterface.V20(), sTargetNode);
}
}   // namespace ns_GameScript_Internal_LOSDirectEventData_PreSave

// @f4 0x141331de0
namespace ns_GameScript_Internal_LOSDirectEventData_Save {
struct Context
{
    uint64_t unk00;
};

struct Target
{
    uint64_t unk00;
};

struct Source
{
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
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual Target* unk98();
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t first;
    uint64_t second;
};

bool GameScript_Internal_LOSEventData_Save(Holder* holder, Context* context, Source* source);
bool BSScript_Internal_WritableStringTable_WriteString(Target* target, Context* context, void* out);

bool GameScript_Internal_LOSDirectEventData_Save(Holder* holder, Context* context, Source* source)
{
    if (GameScript_Internal_LOSEventData_Save(holder, context, source))
    {
        if (BSScript_Internal_WritableStringTable_WriteString(source->unk98(), context, &holder->first))
        {
            if (BSScript_Internal_WritableStringTable_WriteString(source->unk98(), context, &holder->second))
                return true;
        }
    }
    return false;
}
}   // namespace ns_GameScript_Internal_LOSDirectEventData_Save

// @f4 0x141332010
namespace ns_GameScript_Internal_LOSDirectEventData_DumpToLogIfMatches {
// src: PC_PDB_2019 0x141331bb0
// GameScript::Internal::LOSDirectEventData::DumpToLogIfMatches (Game/Script/EventHandlers/BGSGameScriptLOSEventHandler.cpp):
// when the event's script object has the handle (and, if given, the script type) being dumped, posts a log line.

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    unsigned int QLength() const;

    const char* data;
};

extern const void* BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_vftable;   // vtable of CachedErrorMessageImpl<lambda> used below

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::Object, reduced)
    class Object
    {
    public:
        unsigned __int64 GetHandle() const;
    };

    struct IObjectHandlePolicy;

    class ICachedErrorMessage;
    void BSScript_ICachedErrorMessage_ctor(ICachedErrorMessage* apMessage) throw();   // ICachedErrorMessage::ICachedErrorMessage
    void BSScript_ICachedErrorMessage_dtor(ICachedErrorMessage* apMessage) throw();   // ICachedErrorMessage::~ICachedErrorMessage

    // src: PC_PDB_2019 (BSScript::ICachedErrorMessage; its constructor and destructor are out of line)
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage() { BSScript_ICachedErrorMessage_ctor(this); }
        ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }
    };

    namespace Internal
    {
        // src: PC_PDB_2019 (BSScript::Internal::CachedErrorMessageImpl<F> for the lambda below; its vtable is
        // BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_vftable, the lambda type cannot be named)
        template <class F>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(const F& aFunctor) : vftable(&BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_vftable), Functor(aFunctor) {}

            const void* vftable;        // 00
            const F& Functor;           // 08
            BSFixedString sMessage;     // 10
        };
    }

    // src: PC_PDB_2019 (BSScript::ErrorLogger, reduced)
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };

        template <class F>
        void PostError(Severity aeSeverity, const F& aFunctor)
        {
            PostCachedError(Internal::CachedErrorMessageImpl<F>(aFunctor), aeSeverity);
        }

    private:
        void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity);
    };
}

// BSScript::IsTypeOrParentType (src: PC_PDB_2019; the address is bound under another name)
bool BSScript_IsTypeOrParentType(const BSFixedString& aTypeName, BSScript::Object* apObject);

// src: PC_PDB_2019 (BSTSmartPointer<T>, reduced)
template <class T>
class BSTSmartPointer
{
public:
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 (GameScript::Internal::LOSEventData, reduced)
        class LOSEventData
        {
        public:
            virtual ~LOSEventData();
            virtual bool Unk01();
            virtual bool Unk02();
            virtual bool Unk03();
            virtual void ConvertToLogMessage(BSFixedString& arMessage, const BSScript::IObjectHandlePolicy& aHandlePolicy) const = 0;
            virtual bool Unk05();
            virtual void DumpToLogIfMatches(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName,
                const BSScript::IObjectHandlePolicy& aHandlePolicy, BSScript::ErrorLogger& arLogger) const = 0;

            unsigned int uiRefCount;                    // 08
            BSTSmartPointer<BSScript::Object> spObject; // 10
        };

        class LOSDirectEventData : public LOSEventData
        {
        public:
            virtual void ConvertToLogMessage(BSFixedString& arMessage, const BSScript::IObjectHandlePolicy& aHandlePolicy) const;
            virtual void DumpToLogIfMatches(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName,
                const BSScript::IObjectHandlePolicy& aHandlePolicy, BSScript::ErrorLogger& arLogger) const;
        };
    }
}

void GameScript::Internal::LOSDirectEventData::DumpToLogIfMatches(const char* apLinePrefix, unsigned __int64 aObject,
    const BSFixedString& aScriptName, const BSScript::IObjectHandlePolicy& aHandlePolicy, BSScript::ErrorLogger& arLogger) const throw()
{
    const BSTSmartPointer<BSScript::Object>& rspObject = spObject;
    if (rspObject && rspObject->GetHandle() == aObject && (!aScriptName.QLength() || BSScript_IsTypeOrParentType(aScriptName, rspObject))) {
        arLogger.PostError(BSScript::ErrorLogger::kInfo, [apLinePrefix, &rspObject, &aHandlePolicy, this](BSFixedString& arMessage) {
            ConvertToLogMessage(arMessage, aHandlePolicy);
        });
    }
}
}   // namespace ns_GameScript_Internal_LOSDirectEventData_DumpToLogIfMatches

// @f4 0x141332100
namespace ns_GameScript_Internal_LOSDirectEventData_Load {
// Serialization context that hands out the underlying storage interface.  src: reasoned name
class StackFrameSaveContext {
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
    virtual void Slot20();
    virtual void* GetStorage();
};

// Object that saves two handles after its base class data.  src: reasoned name
struct TwoHandleSavedObject {
    char base[0x30];
    uint64_t first;
    uint64_t second;
};

bool GameScript_Internal_LOSEventData_Load(TwoHandleSavedObject* object, void* stream, StackFrameSaveContext* context, void* extra,
    uint16_t version, void* owner);
bool BSScript_Internal_ReadableStringTable_ReadString(void* storage, void* stream, uint64_t* value);

// Saves the base class data, then both handles; fails as soon as one write fails.  src: reasoned name
bool GameScript_Internal_LOSDirectEventData_Load(TwoHandleSavedObject* object, void* stream, StackFrameSaveContext* context, void* extra,
    uint16_t version, void* owner)
{
    return GameScript_Internal_LOSEventData_Load(object, stream, context, extra, version, owner)
        && BSScript_Internal_ReadableStringTable_ReadString(context->GetStorage(), stream, &object->first)
        && BSScript_Internal_ReadableStringTable_ReadString(context->GetStorage(), stream, &object->second);
}
}   // namespace ns_GameScript_Internal_LOSDirectEventData_Load

// @f4 0x1413321b0
namespace ns_lambda_4713f507_operator_call {
extern uint8_t string_1075[];
void BSsprintf_char_u_int64_char(uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_operator_shl(uint64_t, uint64_t);

void lambda_4713f507_operator_call(uint64_t *argument1,uint64_t argument2)

{
  uint8_t value1 [1024];

  BSsprintf_char_u_int64_char((uint64_t)(value1),(uint64_t)(0x400),(uint64_t)(string_1075),(uint64_t)(*(uint8_t *)*argument1));
  BSFixedString_operator_shl((uint64_t)(argument2),(uint64_t)(value1));
  return;
}
}   // namespace ns_lambda_4713f507_operator_call

// @f4 0x141332210
namespace ns_lambda_89635543_operator_call {
extern char string_1076[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(void*, const char*);

void lambda_89635543_operator_call(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), string_1076, v2);
    BSFixedString_operator_shl(apArg2, buffer);
}
}   // namespace ns_lambda_89635543_operator_call

// @f4 0x1413322d0
namespace ns_lambda_30da130d_operator_call {
// Formats a cached line-of-sight detection error message.  // src: PDB 1.10.155
// <lambda_30da130d6d128b27909b9e97e0c6bf55>::operator()

// Inline 1024-byte character buffer followed by its string header.  // src: PDB 1.10.155
struct BSStringBuffer
{
    char text[1024];
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// A script-side argument holder; the object at +0x18 supplies the string arguments.  // src: PDB 1.10.155
struct MessageEntry
{
    char reserved[0x18];
    void* viewerValue;
    void* targetValue;
    unsigned int detectionFlags;
};

// Script object whose virtual slot 15 takes a string argument.  // src: PDB 1.10.155
struct ScriptObject
{
    virtual void unused00() = 0;
    virtual void unused01() = 0;
    virtual void unused02() = 0;
    virtual void unused03() = 0;
    virtual void unused04() = 0;
    virtual void unused05() = 0;
    virtual void unused06() = 0;
    virtual void unused07() = 0;
    virtual void unused08() = 0;
    virtual void unused09() = 0;
    virtual void unused10() = 0;
    virtual void unused11() = 0;
    virtual void unused12() = 0;
    virtual void unused13() = 0;
    virtual void unused14() = 0;
    virtual void SetStringArgument(void* value, BSFixedString* text) = 0;
};

struct ObjectHolder
{
    void* object;
};

// Captured script arguments of the message handler.  // src: PDB 1.10.155
struct MessageArgs
{
    const char* firstName;
    ObjectHolder* castHolder;
    ScriptObject* scriptObject;
    MessageEntry* targetEntry;
};

extern const char string_2[];
extern const char string_1078[];  // "gained"
extern const char string_1079[];  // "lost"
extern const char string_1081[];  // format string

void BSScript_Object_CastToString(void* scriptObject, char* buffer, unsigned int size, bool flag);
void BSFixedString_ctor_void(BSFixedString* self);
void BSFixedString_dtor(BSFixedString* self);
const char* BSFixedString_QString(BSFixedString* self);
void BSFixedString_operator_shl(BSFixedString* self, const char* text);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(BSStringBuffer* buffer, const char* format, const char* arg1,
                   const char* arg2, const char* arg3, const char* arg4, const char* arg5);

// The lambda that builds a cached line-of-sight detection error message.  // src: PDB 1.10.155
void FormatLOSDetectionMessage(MessageArgs* args, BSFixedString* out)
{
    BSStringBuffer buffer;
    char objectName[1024];
    BSFixedString targetString;
    BSFixedString viewerString;

    BSScript_Object_CastToString(args->castHolder->object, objectName, 0x400, false);
    BSFixedString_ctor_void(&viewerString);
    BSFixedString_ctor_void(&targetString);

    args->scriptObject->SetStringArgument(args->targetEntry->viewerValue, &viewerString);
    args->scriptObject->SetStringArgument(args->targetEntry->targetValue, &targetString);

    buffer.pString = nullptr;
    buffer.sLen = 0;
    buffer.sMaxLen = 0;

    const char* targetText = BSFixedString_QString(&targetString);
    const char* viewerText = BSFixedString_QString(&viewerString);

    const char* detection = args->targetEntry->detectionFlags == 0 ? string_1078 : string_1079;

    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, string_1081, args->firstName, objectName, detection, viewerText, targetText);

    const char* text = string_2;
    if (buffer.pString != nullptr)
        text = buffer.pString;
    BSFixedString_operator_shl(out, text);

    buffer.pString = nullptr;
    BSFixedString_dtor(&targetString);
    BSFixedString_dtor(&viewerString);
}
}   // namespace ns_lambda_30da130d_operator_call

// @f4 0x141332450
namespace ns_lambda_148b56cf_operator_call {
class BSFixedString {
public:
    const char* data;
    __declspec(nothrow) BSFixedString();
    __declspec(nothrow) ~BSFixedString();
    __declspec(nothrow) BSFixedString& operator=(const char* str);
    __declspec(nothrow) const char* QString() const;
};

template <typename T, unsigned N, typename P>
struct BSStringT {
    char buffer[N];
    char* heapData;
    unsigned short length;
    unsigned short maxLength;
    BSStringT() : heapData(nullptr), length(0), maxLength(0) {}
    ~BSStringT() { heapData = nullptr; }
    __declspec(nothrow) int SPrintF(const char* fmt, ...);
};
class FixedLengthMemoryManagementPol {};

namespace BSScript {
struct Object {
    __declspec(nothrow) void CastToString(char* out, unsigned size, bool flag) const;
};
}

struct VMVirtual {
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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    __declspec(nothrow) virtual void GetName(void* handle, BSFixedString* out);
};

struct LOSHandle {
    char pad0[1];
};

struct LOSEvent {
    void* pad0;
    void* pad1;
    void* pad2;
    void* handleA;
    void* handleB;
    int lost;
    BSFixedString targetString;
    BSFixedString viewerString;
};

struct LOSMessageLambda {
    const char* formatArg;
    BSScript::Object** object;
    VMVirtual* vm;
    LOSEvent* event;
    void operator()(BSFixedString& arMessage) const throw();
};

extern const char string_1083[];
extern const char string_2[];
extern const char string_1079[];  // "lost"
extern const char string_1078[];  // "gained"

// src: PC_PDB_2019 0x141332450
void LOSMessageLambda::operator()(BSFixedString& arMessage) const throw()
{
    char objectName[0x400];
    (*object)->CastToString(objectName, 0x400, false);
    BSFixedString viewerString;
    BSFixedString targetString;
    vm->GetName(event->handleA, &viewerString);
    vm->GetName(event->handleB, &targetString);
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> buffer;
    buffer.SPrintF(string_1083, formatArg, objectName, event->lost == 0 ? string_1078 : string_1079,
                 viewerString.QString(), event->targetString.QString(), targetString.QString(),
                 event->viewerString.QString());
    const char* result = buffer.heapData;
    arMessage = result ? result : string_2;
}
}   // namespace ns_lambda_148b56cf_operator_call

// @f4 0x141332940
namespace ns_lambda_5ae089e4_operator_call {
class Result;

class ObjectA
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual Result* unknown198();
};

class ObjectB
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual Result* unknown028(void* source, Result* result);
};

struct SubA
{
    uint8_t unknown000[0x10];
    ObjectA* unknown010;
};

struct SubB
{
    ObjectB* unknown000;
};

struct Wrapper
{
    SubB* unknown000;
    SubA* unknown008;
};

Result* lambda_5ae089e4_operator_call(Wrapper* object, void* source)
{
    ObjectA* objectA = object->unknown008->unknown010;
    ObjectB* objectB = object->unknown000->unknown000;
    return objectB->unknown028(source, objectA->unknown198());
}
}   // namespace ns_lambda_5ae089e4_operator_call

// @f4 0x1413329b0
namespace ns_lambda_072ca50f_operator_call {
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
void lambda_072ca50f_operator_call(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, "%sLOS Events:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace ns_lambda_072ca50f_operator_call

// @f4 0x141332a40
namespace ns_lambda_c89ef14c_operator_call {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_c89ef14c_operator_call(char* arg0, char* arg1, char* arg2)
{
    *reinterpret_cast<uint8_t*>(arg2) = 0;
    char* value1 = *reinterpret_cast<char**>(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    char* value3 = *reinterpret_cast<char**>(value2);
    char* value4 = *reinterpret_cast<char**>((value1 + 0x10));
    if (value4 == value3) {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        char* value6 = *reinterpret_cast<char**>(value5);
        char* value7 = *reinterpret_cast<char**>((value1 + 0x18));
        if (value7 == value6) {
            char* value8 = *reinterpret_cast<char**>((arg0 + 0x10));
            char* value9 = *reinterpret_cast<char**>(value8);
            char* value10 = *reinterpret_cast<char**>((value1 + 0x20));
            if (value10 == value9) {
                char* value11 = *reinterpret_cast<char**>(value1);
                uint32_t result12 = (*reinterpret_cast<uint32_t (***)(char*, char*, char*, char*)>(value1))[2](value1, value9, arg2, value6);
                if (result12 == 0) {
                    char* value13 = *reinterpret_cast<char**>((arg0 + 0x18));
                    uint8_t value14 = *reinterpret_cast<uint8_t*>(value13);
                    char* value15 = *reinterpret_cast<char**>(arg1);
                    *reinterpret_cast<uint32_t*>((value15 + 0x28)) = value14;
                    char* value16 = *reinterpret_cast<char**>((arg0 + 0x20));
                    *reinterpret_cast<uint8_t*>(value16) = 1;
                    return 0;
                }
                *reinterpret_cast<uint8_t*>(arg2) = 1;
                return 0;
            }
            return 1;
        }
    }
    return 1;
}
}   // namespace ns_lambda_c89ef14c_operator_call

// @f4 0x141332b30
namespace ns_lambda_2dc86873_operator_call {
class DispatchInterface_48 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t) = 0;
};
uint64_t BSFixedString_operator_assign_BSFixedString(uint64_t, uint64_t);

uint32_t lambda_2dc86873_operator_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1 + 0x10);
    if (!(value4 != value3)) {
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
        if (!(value7 != value6)) {
            const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
            const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value8);
            const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value1 + 0x20);
            if (!(value10 != value9)) {
                const uint64_t value11 = *reinterpret_cast<const uint64_t*>(value1);
                const uint64_t callResult1 = reinterpret_cast<DispatchInterface_48*>(value1)->Invoke(value9, arg3, value6);
                if (!(static_cast<uint32_t>(callResult1) != 1)) {
                    const uint64_t value13 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
                    const uint8_t value14 = *reinterpret_cast<const uint8_t*>(value13);
                    const uint64_t value15 = *reinterpret_cast<const uint64_t*>(arg2);
                    *reinterpret_cast<uint32_t*>(value15 + 0x28) = static_cast<uint32_t>(value14);
                    const uint64_t value17 = *reinterpret_cast<const uint64_t*>(arg2);
                    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
                    const uint64_t value19 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
                    BSFixedString_operator_assign_BSFixedString(value17 + 0x30, value18);
                    BSFixedString_operator_assign_BSFixedString(value17 + 0x38, value19);
                    const uint64_t value22 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
                    *reinterpret_cast<uint8_t*>(value22) = 1;
                    return 0;
                }
                *reinterpret_cast<uint8_t*>(arg3) = 1;
                return 0;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace ns_lambda_2dc86873_operator_call

// @f4 0x141332c10
namespace ns_lambda_5d1cd3e5_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_5d1cd3e5_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2((char*)BSTSingletonSDMBase_pinstanceS + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_5d1cd3e5_operator_call

// @f4 0x141332c90
namespace ns_lambda_8a37982f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_8a37982f_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_8a37982f_operator_call

// @f4 0x141332f50
namespace ns_lambda_00a70da8_operator_call {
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
bool lambda_00a70da8_operator_call(void* context, Entry** item)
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
}   // namespace ns_lambda_00a70da8_operator_call

// @f4 0x141332fa0
namespace ns_lambda_00a70da8_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_00a70da8_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_00a70da8_helper_func_cdecl

// @f4 0x141333020
namespace ns_lambda_eabdc631_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_eabdc631_operator_call(void* context, void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_eabdc631_operator_call

// @f4 0x141333040
namespace ns_lambda_eabdc631_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_eabdc631_helper_func_cdecl(void* item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_eabdc631_helper_func_cdecl

// @f4 0x141333070
namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptLOSEventHandler {
struct Shared
{
    virtual void* destroy(uint32_t flags);
    uint32_t refCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Node
{
    void* field_00;
    Shared* shared;
};

struct Wrapper
{
    Node* node;
};

struct Allocator
{
    virtual void slot_00();
    virtual bool slot_08(uint32_t value, void* item);
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void* slot_30();
    virtual void* slot_38(uint32_t size, void* owner);
};

struct Registry;
extern void BSScript_ObjectBindPolicy_BindObject(Registry* registry, void* owner, void* item);

struct Query
{
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool slot_60(void* key, uint32_t* result);
    virtual void slot_68();
    virtual void slot_70();
    virtual void slot_78();
    virtual void slot_80();
    virtual void slot_88();
    virtual void slot_90();
    virtual void slot_98();
    virtual void slot_a0();
    virtual void slot_a8();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void slot_c0();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void slot_d8();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void slot_f0();
    virtual void slot_f8();
    virtual void slot_100();
    virtual void slot_108();
    virtual void slot_110();
    virtual void slot_118();
    virtual void slot_120();
    virtual void slot_128();
    virtual void slot_130();
    virtual void slot_138();
    virtual void slot_140();
    virtual void slot_148();
    virtual void slot_150();
    virtual void slot_158();
    virtual void slot_160();
    virtual void slot_168();
    virtual void slot_170();
    virtual void slot_178();
    virtual void slot_180();
    virtual void slot_188();
    virtual void slot_190();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptLOSEventHandler(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
{
    Shared* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->shared) {
        shared = wrapper->node->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->refCount));
    }
    if (query->slot_60(&shared->field_10, &value)) {
        void* item = allocator->slot_38(0x40, owner);
        if (allocator->slot_08(value, item) || item == allocator->slot_30()) {
            BSScript_ObjectBindPolicy_BindObject(query->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->refCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptLOSEventHandler

// @f4 0x141333660
namespace ns_BSTArray_ConditionalRemove_lambda_2dc86873_bool {
struct EventString {
  const char *value;
  void BSFixedString_operator_assign_BSFixedString(const EventString &other);
};

struct LOSEventData {
  virtual ~LOSEventData();
  virtual void Reserved();
  virtual unsigned kind() const;
  long references;
  unsigned __int64 receiver, observer, target;
  unsigned state;
  EventString firstName, secondName;
  void setNames(const EventString &first, const EventString &second) {
    firstName.BSFixedString_operator_assign_BSFixedString(first);
    secondName.BSFixedString_operator_assign_BSFixedString(second);
  }
  void release() {
    if (!_InterlockedDecrement(&references))
      delete this;
  }
};

struct EventList;
struct EventIterator {
  LOSEventData **entry;
  EventIterator(EventList &list, unsigned index);
  EventIterator(const EventIterator &other) : entry(other.entry) {}
  ~EventIterator() {}
  EventIterator &operator=(const EventIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const EventIterator &other) const {
    return entry != other.entry;
  }
};
struct EventList {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  LOSEventData **data() { return static_cast<LOSEventData **>(allocator.data); }
  void BSTArray_Remove_BGSGameScriptLOSEventHandler(unsigned index, unsigned number);
};
inline EventIterator::EventIterator(EventList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.data() + index;
}

enum VisitAction { Stop, Continue };
struct LOSVisitor {
  const unsigned __int64 &receiver, &observer, &target;
  const bool &visible;
  const EventString &firstName, &secondName;
  bool &updated;
  VisitAction operator()(LOSEventData *const &entry, bool &remove) const {
    VisitAction result = Continue;
    remove = false;
    if (entry->receiver == receiver && entry->observer == observer &&
        entry->target == target) {
      if (entry->kind() == 1) {
        entry->state = visible;
        entry->setNames(firstName, secondName);
        updated = true;
        result = Stop;
      } else {
        remove = true;
        result = Stop;
      }
    }
    return result;
  }
};

void BSTArray_ConditionalRemove_lambda_2dc86873_bool(EventList &list, const LOSVisitor &visit, bool unordered) {
  EventIterator it(list, 0u);
  VisitAction action = Continue;
  while (it != EventIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = 1u;
        if (remaining < moved)
          moved = remaining;
        LOSEventData *event = list.data()[index];
        if (event)
          event->release();
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.data(), index, source, moved, sizeof(event));
        --list.count.size;
        it = EventIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        list.BSTArray_Remove_BGSGameScriptLOSEventHandler(index, 1);
        it = EventIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_2dc86873_bool

// @f4 0x141333a70
namespace ns_BSTArray_ConditionalRemove_lambda_c89ef14c_bool {
struct LOSEventData {
  virtual ~LOSEventData();
  virtual void Reserved();
  virtual unsigned kind() const;
  long references;
  unsigned __int64 receiver, observer, target;
  unsigned state;
  void release() {
    if (!_InterlockedDecrement(&references))
      delete this;
  }
};

struct EventList;
struct EventIterator {
  LOSEventData **entry;
  EventIterator(EventList &list, unsigned index);
  EventIterator(const EventIterator &other) : entry(other.entry) {}
  ~EventIterator() {}
  EventIterator &operator=(const EventIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const EventIterator &other) const {
    return entry != other.entry;
  }
};
struct EventList {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  LOSEventData **data() { return static_cast<LOSEventData **>(allocator.data); }
  void BSTArray_Remove_BGSGameScriptLOSEventHandler(unsigned index, unsigned number);
};
inline EventIterator::EventIterator(EventList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.data() + index;
}

enum VisitAction { Stop, Continue };
struct LOSVisitor {
  const unsigned __int64 &receiver, &observer, &target;
  const bool &visible;
  bool &updated;
  VisitAction operator()(LOSEventData *const &entry, bool &remove) const {
    VisitAction result = Continue;
    remove = false;
    if (entry->receiver == receiver && entry->observer == observer &&
        entry->target == target) {
      if (entry->kind() == 0) {
        entry->state = visible;
        updated = true;
        result = Stop;
      } else {
        remove = true;
        result = Stop;
      }
    }
    return result;
  }
};

void BSTArray_ConditionalRemove_lambda_c89ef14c_bool(EventList &list, const LOSVisitor &visit, bool unordered) {
  EventIterator it(list, 0u);
  VisitAction action = Continue;
  while (it != EventIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        LOSEventData *event = list.data()[index];
        if (event)
          event->release();
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.data(), index, source, moved, sizeof(event));
        --list.count.size;
        it = EventIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        list.BSTArray_Remove_BGSGameScriptLOSEventHandler(index, 1);
        it = EventIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_c89ef14c_bool

// @f4 0x141333f10
namespace ns_BSScript_ErrorLogger_PostError_lambda_072ca50f {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_072ca50f_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_072ca50f(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_072ca50f_vftable;
    message.lambda = lambda;
    BSFixedString_ctor_void(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_072ca50f

// @f4 0x141333f90
namespace ns_BSScript_ErrorLogger_PostError_lambda_148b56cf {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_148b56cf(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_vftable;
    message.lambda = lambda;
    BSFixedString_ctor_void(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_148b56cf

// @f4 0x141334010
namespace ns_BSScript_ErrorLogger_PostError_lambda_30da130d {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_30da130d_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_30da130d(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_30da130d_vftable;
    message.lambda = lambda;
    BSFixedString_ctor_void(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_30da130d

// @f4 0x141334090
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_19 {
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

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor_void(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_char_19(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.text = text;
    BSFixedString_ctor_void(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_19

// @f4 0x141334110
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_4713f507 {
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

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4713f507_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor_void(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_lambda_4713f507(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4713f507_vftable;
    message.text = text;
    BSFixedString_ctor_void(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_4713f507

// @f4 0x141334190
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_5ae089e4 {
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

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_5ae089e4_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor_void(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_lambda_5ae089e4(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_5ae089e4_vftable;
    message.text = text;
    BSFixedString_ctor_void(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_5ae089e4

// @f4 0x141334210
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_89635543 {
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

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_89635543_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor_void(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_lambda_89635543(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_89635543_vftable;
    message.text = text;
    BSFixedString_ctor_void(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_89635543

// @f4 0x1413342c0
namespace ns_std_Func_class_Do_alloc_lambda_5016f41b_BSTThreadScrapSTLAllocator_void {
// A stored callback target keeps its callable and allocator in a heap block taken
// from the engine's per-thread scrap memory.  src: RTTI (the block's vtable is
// std::_Func_impl with BSTThreadScrapSTLAllocator and a BSScrapArray argument).

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern char std_Func_impl_vftable_89[];

extern "C" void MemoryManager_UpdateInitState(void* memory, uint32_t* state);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* memory);
extern "C" void* ScrapHeap_Allocate_u_int64_u_int64(void* memory, uint64_t size, uint64_t align);

// Returns this thread's scrap memory, creating the shared one on first use.
inline void* GetScrapHeap()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
}

// Allocator for the stored callback target: the block comes from the scrap heap.
template <class T>
class ScrapFunctionAllocator {
public:
    ScrapFunctionAllocator() {}
    ~ScrapFunctionAllocator() {}
    template <class U>
    ScrapFunctionAllocator(const ScrapFunctionAllocator<U>&)
    {
    }
    T* allocate(uint64_t count)
    {
        return static_cast<T*>(ScrapHeap_Allocate_u_int64_u_int64(GetScrapHeap(), count * sizeof(T), 8));
    }
    void deallocate(T*, uint64_t) {}
};

// The three words a callback captures.
struct ScrapFunctionTarget {
    void* first;
    void* second;
    void* third;
};

// One allocated callback target: its vtable, the captured words and its allocator.
struct ScrapFunctionImpl {
    ScrapFunctionImpl(const ScrapFunctionTarget& value, const ScrapFunctionAllocator<ScrapFunctionImpl>& alloc)
        : vtable(&std_Func_impl_vftable_89), target(value), allocator(alloc)
    {
    }
    void* vtable;
    ScrapFunctionTarget target;
    ScrapFunctionAllocator<ScrapFunctionImpl> allocator;
};

// The function object: inline storage first, the allocated target at 0x18.
struct ScrapFunctionHolder {
    void* inlineStorage[3];
    ScrapFunctionImpl* impl;
};

void std_Func_class_Do_alloc_lambda_5016f41b_BSTThreadScrapSTLAllocator_void(ScrapFunctionHolder* holder, const ScrapFunctionTarget* target, ScrapFunctionAllocator<void> given)
{
    void* memory = 0;
    ScrapFunctionImpl* impl = 0;
    if (sizeof(ScrapFunctionImpl) <= sizeof(holder->inlineStorage)) {
        memory = holder->inlineStorage;
        impl = ::new (memory) ScrapFunctionImpl(*target, given);
    } else {
        ScrapFunctionAllocator<ScrapFunctionImpl> allocator = given;
        memory = allocator.allocate(1);
        impl = ::new (memory) ScrapFunctionImpl(*target, allocator);
    }
    holder->impl = impl;
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_5016f41b_BSTThreadScrapSTLAllocator_void

// @f4 0x141334390
namespace ns_std_Func_class_Reset_alloc_lambda_5016f41b_BSTThreadScrapSTLAllocator_void {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_89;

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
struct ScriptArrayCallbackImpl_5016f41b {
    explicit ScriptArrayCallbackImpl_5016f41b(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_89), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_5016f41b4f1d50c8770fe9bb9903028b>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_5016f41b_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_5016f41b));
    function->impl = new (block) ScriptArrayCallbackImpl_5016f41b(*lambda);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_5016f41b_BSTThreadScrapSTLAllocator_void

// @f4 0x141334500
namespace ns_BSTArray_ctor_BGSGameScriptLOSEventHandler {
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
RecordArray* BSTArray_ctor_BGSGameScriptLOSEventHandler(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSGameScriptLOSEventHandler

// @f4 0x141334640
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_072ca50f_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_072ca50f_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_void(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_072ca50f_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_072ca50f_vftable;
    BSFixedString_ctor_void(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_072ca50f_ctor

// @f4 0x141334680
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_void(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_vftable;
    BSFixedString_ctor_void(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_ctor

// @f4 0x1413346c0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_30da130d_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_30da130d_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_void(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_30da130d_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_30da130d_vftable;
    BSFixedString_ctor_void(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_30da130d_ctor

// @f4 0x141334700
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4713f507_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4713f507_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_void(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_4713f507_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4713f507_vftable;
    BSFixedString_ctor_void(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4713f507_ctor

// @f4 0x141334740
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5ae089e4_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_5ae089e4_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_void(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_5ae089e4_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_5ae089e4_vftable;
    BSFixedString_ctor_void(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5ae089e4_ctor

// @f4 0x141334780
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_89635543_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_89635543_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_void(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_89635543_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_89635543_vftable;
    BSFixedString_ctor_void(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_89635543_ctor

// @f4 0x141334830
namespace ns_GameScript_Internal_LOSDetectionEventData_ctor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    int m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char GameScript_Internal_LOSEventData_vftable[];
extern unsigned char GameScript_Internal_LOSDetectionEventData_vftable[];
void BSScript_Object_IncRef(void*, Object2*, void*, void*);

Object* GameScript_Internal_LOSDetectionEventData_ctor(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4, int apArg5)
{
    apArg1->m8 = 0;
    (&apArg1->m0)[0] = GameScript_Internal_LOSEventData_vftable;
    apArg1->m10 = apArg2->m0;
    if (apArg2->m0 != 0)
    {
        BSScript_Object_IncRef(apArg2->m0, apArg2, apArg3, apArg4);
    }
    apArg1->m18 = apArg3;
    apArg1->m28 = apArg5;
    apArg1->m20 = apArg4;
    apArg1->m0 = GameScript_Internal_LOSDetectionEventData_vftable;
    return apArg1;
}
}   // namespace ns_GameScript_Internal_LOSDetectionEventData_ctor

// @f4 0x1413348d0
namespace ns_GameScript_Internal_LOSDirectEventData_ctor_BGSGameScriptLOSEventHandler {
// src: RTTI / vtable symbols in the executable
extern void* GameScript_Internal_LOSEventData_vftable;
extern void* GameScript_Internal_LOSDirectEventData_vftable;

struct BSFixedString { void* unk00; };
extern "C" void BSFixedString_ctor_BSFixedString(BSFixedString* self, const BSFixedString* src);
extern "C" void BSScript_Object_IncRef(void* object);

struct EventData {
    void*    vtable;
    uint32_t unk08;
    uint8_t  unk0c[4];
    void*    source;
    void*    target;
    void*    unk20;
    uint32_t unk28;
    uint8_t  unk2c[4];
    BSFixedString name;
    BSFixedString value;
};

EventData* GameScript_Internal_LOSDirectEventData_ctor_BGSGameScriptLOSEventHandler(EventData* self, void** arg2, void* arg3, void* arg4,
                         uint32_t arg5, const BSFixedString* arg6, const BSFixedString* arg7)
{
    uint32_t* p = (uint32_t*)self + 2;
    *p = 0;
    self->vtable = &GameScript_Internal_LOSEventData_vftable;
    self->source = *arg2;
    if (*arg2)
        BSScript_Object_IncRef(*arg2);
    self->unk28 = arg5;
    self->target = arg3;
    self->vtable = &GameScript_Internal_LOSDirectEventData_vftable;
    self->unk20 = arg4;
    BSFixedString_ctor_BSFixedString(&self->name, arg6);
    BSFixedString_ctor_BSFixedString(&self->value, arg7);
    return self;
}
}   // namespace ns_GameScript_Internal_LOSDirectEventData_ctor_BGSGameScriptLOSEventHandler

// @f4 0x141334960
namespace ns_GameScript_Internal_LOSDirectEventData_ctor_void {
void BSFixedString_ctor_void(char*);
extern char GameScript_Internal_LOSDirectEventData_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* GameScript_Internal_LOSDirectEventData_ctor_void(char* p0)
{
    *reinterpret_cast<uint32_t*>(((p0 + 0x30) - 0x28)) = 0;
    *reinterpret_cast<char**>(((p0 + 0x30) - 0x20)) = 0;
    *reinterpret_cast<char**>(((p0 + 0x30) - 0x18)) = 0;
    *reinterpret_cast<char**>(((p0 + 0x30) - 0x10)) = 0;
    *reinterpret_cast<uint32_t*>(((p0 + 0x30) - 0x8)) = 0;
    *reinterpret_cast<char**>(((p0 + 0x30) - 0x30)) = GameScript_Internal_LOSDirectEventData_vftable;
    BSFixedString_ctor_void((p0 + 0x30));
    BSFixedString_ctor_void((p0 + 0x38));
    return p0;
}
}   // namespace ns_GameScript_Internal_LOSDirectEventData_ctor_void

// @f4 0x1413349e0
namespace ns_GameScript_Internal_LOSEventData_ctor {
// The event-data vtable.  src: RTTI (??_7LOSEventData@Internal@GameScript@@6B@)
extern "C" uint8_t GameScript_Internal_LOSEventData_vftable[];

// Locks the referenced object while the event is built.  src: traced callee
extern "C" void BSScript_Object_IncRef(void* object);

// The reference holder passed by the caller.  src: reasoned name
struct ObjectRef {
    void* m_pObject00;  // +0x00
};

// The line-of-sight event data.  src: RTTI (LOSEventData)
struct LOSEventData {
    void* m_pVtable;      // 0x00
    uint32_t m_field08;   // 0x08
    uint32_t m_pad0c;     // 0x0c
    void* m_pField10;     // 0x10
    void* m_pField18;     // 0x18
    void* m_pField20;     // 0x20
    uint32_t m_field28;   // 0x28
};

// src: reasoned name — initialises a line-of-sight event from its arguments.
LOSEventData* GameScript_Internal_LOSEventData_ctor(LOSEventData* self, ObjectRef* ref, void* arg3, void* arg4,
                            uint32_t arg5)
{
    uint32_t& field08 = self->m_field08;
    field08 = 0;

    self->m_pVtable = GameScript_Internal_LOSEventData_vftable;

    self->m_pField10 = ref->m_pObject00;
    if (ref->m_pObject00 != NULL)
        BSScript_Object_IncRef(ref->m_pObject00);

    self->m_pField18 = arg3;
    self->m_pField20 = arg4;
    self->m_field28 = arg5;
    return self;
}
}   // namespace ns_GameScript_Internal_LOSEventData_ctor

// @f4 0x141334a40
namespace ns_BSTArray_dtor_BGSGameScriptLOSEventHandler {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// An object kept alive by an intrusive reference count.
struct RefCountedItem {
    virtual ~RefCountedItem();

    long refCount;  // 08
};

// A BSTArray of reference-counted pointers.
struct RefCountedItemArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArray_dtor_BGSGameScriptLOSEventHandler(RefCountedItemArray* array)
{
    RefCountedItem** items = static_cast<RefCountedItem**>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                RefCountedItem* item = *items;
                if (item && _InterlockedDecrement(&item->refCount) == 0) {
                    delete item;
                }
                ++items;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace ns_BSTArray_dtor_BGSGameScriptLOSEventHandler

// @f4 0x141334b30
namespace ns_BSTThreadScrapFunction_dtor_BGSGameScriptLOSEventHandler {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void BSTThreadScrapFunction_dtor_BGSGameScriptLOSEventHandler();
};

void ObjectStub::BSTThreadScrapFunction_dtor_BGSGameScriptLOSEventHandler()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_BSTThreadScrapFunction_dtor_BGSGameScriptLOSEventHandler

// @f4 0x141334ba0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_072ca50f_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_072ca50f_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_072ca50f_dtor

// @f4 0x141334bc0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_dtor

// @f4 0x141334be0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_30da130d_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_30da130d_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_30da130d_dtor

// @f4 0x141334c00
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4713f507_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_4713f507_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4713f507_dtor

// @f4 0x141334c20
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5ae089e4_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_5ae089e4_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5ae089e4_dtor

// @f4 0x141334c40
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_89635543_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_89635543_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_89635543_dtor

// @f4 0x141334c70
namespace ns_std_Func_class_dtor_BGSGameScriptLOSEventHandler {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BGSGameScriptLOSEventHandler(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BGSGameScriptLOSEventHandler

// @f4 0x141334cc0
namespace ns_std_function_dtor_BGSGameScriptLOSEventHandler {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_BGSGameScriptLOSEventHandler();
};

void ObjectStub::std_function_dtor_BGSGameScriptLOSEventHandler()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_dtor_BGSGameScriptLOSEventHandler

// @f4 0x141334d20
namespace ns_GameScript_Internal_LOSDirectEventData_dtor {
uint64_t BSFixedString_dtor(uint64_t);
uint64_t GameScript_Internal_LOSEventData_dtor(uint64_t);

uint64_t GameScript_Internal_LOSDirectEventData_dtor(uint64_t arg1)
{
    BSFixedString_dtor((arg1 + 0x38));
    BSFixedString_dtor(arg1 + 0x30);
    return GameScript_Internal_LOSEventData_dtor(arg1);
}
}   // namespace ns_GameScript_Internal_LOSDirectEventData_dtor

// @f4 0x141334d50
namespace ns_GameScript_Internal_LOSEventData_dtor {
extern uint8_t GameScript_Internal_LOSEventData_vftable[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);
extern void BSScript_Object_dtor(uint64_t);
extern uint32_t BSScript_Object_DecRef(uint64_t);

void GameScript_Internal_LOSEventData_dtor(uint64_t *argument1)
{
  int64_t value1;
  int value2;

  value1 = argument1[2];
  *argument1 = reinterpret_cast<uint64_t>(GameScript_Internal_LOSEventData_vftable);
  if (value1 != 0) {
    value2 = BSScript_Object_DecRef((uint64_t)(value1));
    if (value2 == 0) {
      BSScript_Object_dtor((uint64_t)(value1));
      if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
      }
      MemoryManager_Deallocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(value1), (uint64_t)(0));
      return;
    }
  }
  return;
}
}   // namespace ns_GameScript_Internal_LOSEventData_dtor

// @f4 0x141334dd0
namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_LOSEventData {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_operator_assign_GameScript_Internal_LOSEventData(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (apObject != pOld)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_LOSEventData

// @f4 0x141334e10
namespace ns_BSTSmartPointer_operator_assign_BSScript_Object {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSScript_Object_IncRef(char*);
uint32_t BSScript_Object_DecRef(char*);
void BSScript_Object_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTSmartPointer_operator_assign_BSScript_Object(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (arg1 != value1) {
        if (arg1 != 0) {
            BSScript_Object_IncRef(arg1);
        }
        *reinterpret_cast<char**>(arg0) = arg1;
        if (value1 != 0) {
            uint32_t result3 = BSScript_Object_DecRef(value1);
            if (result3 == 0) {
                BSScript_Object_dtor(value1);
                int value5 = MemoryManager_Instance_uiinitFence;
                if (value5 != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(value1, false);
            }
        }
    }
    return arg0;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSScript_Object

// @f4 0x141334f30
namespace ns_std_Func_class_operator_call_BGSGameScriptLOSEventHandler {
namespace std
{
    // The standard bad-function-call handler.  src: CRT
    __declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}

// The stored callback object.  src: reasoned name
struct Callback
{
    virtual void Slot00();  // 0x00
    virtual void Slot08();  // 0x08
    virtual void Invoke(int a2, unsigned char& a3, void*& a4, void*& a5);  // 0x10
};

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x18];
    Callback* m_p18;  // 0x18
};

// Invokes the stored callback with the forwarded arguments.
// src: reasoned name
void std_Func_class_operator_call_BGSGameScriptLOSEventHandler(Self* self, int a2, unsigned char a3, void* a4, void* a5)
{
    if (self->m_p18 == NULL)
        std::_Xbad_function_call();

    self->m_p18->Invoke(a2, a3, a4, a5);
}
}   // namespace ns_std_Func_class_operator_call_BGSGameScriptLOSEventHandler

// @f4 0x141334f70
namespace ns_BSTSmartPointer_scalar_deleting_dtor_BGSGameScriptLOSEventHandler {
struct ObjectPool;

struct RefCounted
{
    void** vtable;
    long count;
};

struct Holder
{
    uint64_t value;
};
extern int32_t MemoryManager_Instance_uiinitFence;
extern ObjectPool MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(ObjectPool*,int32_t*);
void MemoryManager_Deallocate(ObjectPool*,void*,uint32_t);

Holder* BSTSmartPointer_scalar_deleting_dtor_BGSGameScriptLOSEventHandler(Holder* holder, int flags)
{
    RefCounted* object = (RefCounted*)holder->value;
    if (object != nullptr)
    {
        if (_InterlockedDecrement(&object->count) == 0)
            ((void (*)(RefCounted*, int))object->vtable[0])(object, 1);
    }

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState((ObjectPool*)&MemoryManager_Instance_cbuffer, (int32_t*)&MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate((ObjectPool*)&MemoryManager_Instance_cbuffer, holder, false);
    }

    return holder;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_BGSGameScriptLOSEventHandler

// @f4 0x141334fe0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptLOSEventHandler {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141334fe0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141334fe0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl141334fe0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141334fe0* CachedErrorMessageImpl141334fe0::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptLOSEventHandler

// @f4 0x141335050
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptLOSEventHandler_2 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141335050 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141335050* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl141335050* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141335050* CachedErrorMessageImpl141335050::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptLOSEventHandler_2

// @f4 0x1413350c0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptLOSEventHandler_3 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1413350c0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1413350c0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl1413350c0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1413350c0* CachedErrorMessageImpl1413350c0::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptLOSEventHandler_3

// @f4 0x141335130
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptLOSEventHandler_4 {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct FixedString { const char* text; };
struct NamedValue
{
    const void* operations;
    void* value;
    FixedString name;
};

void BSFixedString_dtor(FixedString* name);
void BSScript_ICachedErrorMessage_dtor(NamedValue* object);

NamedValue* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptLOSEventHandler(NamedValue* object, uint32_t deleteFlags)
{
    BSFixedString_dtor(&object->name);
    BSScript_ICachedErrorMessage_dtor(object);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptLOSEventHandler_4

// @f4 0x1413351a0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptLOSEventHandler_5 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1413351a0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1413351a0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl1413351a0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1413351a0* CachedErrorMessageImpl1413351a0::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptLOSEventHandler_5

// @f4 0x141335210
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptLOSEventHandler_6 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141335210 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141335210* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl141335210* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141335210* CachedErrorMessageImpl141335210::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptLOSEventHandler_6

// @f4 0x141335280
namespace ns_std_Func_base_scalar_deleting_dtor_BGSGameScriptLOSEventHandler {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_29[];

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

    EventSink* std_Func_base_scalar_deleting_dtor_BGSGameScriptLOSEventHandler(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_base_scalar_deleting_dtor_BGSGameScriptLOSEventHandler(uint32_t flags)
{
    vftable = std_Func_base_vftable_29;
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
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BGSGameScriptLOSEventHandler

// @f4 0x1413352d0
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptLOSEventHandler {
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

    EventSink* std_Func_impl_scalar_deleting_dtor_BGSGameScriptLOSEventHandler(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_BGSGameScriptLOSEventHandler(uint32_t flags)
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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptLOSEventHandler

// @f4 0x141335320
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptLOSEventHandler_2 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_29[];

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

    EventSink* std_Func_impl_scalar_deleting_dtor_BGSGameScriptLOSEventHandler_2(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_BGSGameScriptLOSEventHandler_2(uint32_t flags)
{
    vftable = std_Func_base_vftable_29;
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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptLOSEventHandler_2

// @f4 0x141335370
namespace ns_GameScript_Internal_LOSDetectionEventData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;      // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void GameScript_Internal_LOSEventData_dtor(void* object);
void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

// Scalar deleting destructor: destroys the object and frees it through the game heap when asked.
void* GameScript_Internal_LOSDetectionEventData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    GameScript_Internal_LOSEventData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_GameScript_Internal_LOSDetectionEventData_scalar_deleting_dtor

// @f4 0x1413353d0
namespace ns_GameScript_Internal_LOSDirectEventData_scalar_deleting_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    uint8_t pad31[0x7];
    unsigned char m38; // +0x38
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* GameScript_Internal_LOSEventData_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* GameScript_Internal_LOSDirectEventData_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    BSFixedString_dtor(&apArg1->m38);
    BSFixedString_dtor(&apArg1->m30);
    GameScript_Internal_LOSEventData_dtor(apArg1);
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
}   // namespace ns_GameScript_Internal_LOSDirectEventData_scalar_deleting_dtor

// @f4 0x141335440
namespace ns_GameScript_Internal_LOSEventData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GameScript_Internal_LOSEventData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_Internal_LOSEventData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    GameScript_Internal_LOSEventData_dtor(apArg1, apArg2);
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
}   // namespace ns_GameScript_Internal_LOSEventData_scalar_deleting_dtor

// @f4 0x1413354a0
namespace ns_GameScript_LOSEventHandler_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char GameScript_LOSEventHandler_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_87;
void* BSTArray_dtor_BGSGameScriptLOSEventHandler(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* GameScript_LOSEventHandler_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = GameScript_LOSEventHandler_vftable;
    BSTArray_dtor_BGSGameScriptLOSEventHandler(&apArg1->m20, apArg2);
    if (apArg1->m10 != 0)
    {
        Object2* value2 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value2->vf0(1);
        }
    }
    BSTSingletonSDMBase_pinstanceS_87 = 0;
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
}   // namespace ns_GameScript_LOSEventHandler_scalar_deleting_dtor

// @f4 0x141335560
namespace ns_BSTArray_Add_BGSGameScriptLOSEventHandler {
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_BGSGameScriptLOSEventHandler(CountedArray* array, Counted** value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Counted** slot = &static_cast<Counted**>(array->allocator.data)[index];
        if (slot) {
            *slot = *value;
            if (*value) {
                _InterlockedIncrement(reinterpret_cast<long*>(&(*value)->refCount));
            }
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BGSGameScriptLOSEventHandler

// @f4 0x1413355d0
namespace ns_BSTArray_AddUninitialized_BGSGameScriptLOSEventHandler {
struct BSTSmartPointerGameScript_Internal_LOSEventDataBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerGameScript_Internal_LOSEventDataBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerGameScript_Internal_LOSEventDataBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSGameScriptLOSEventHandler

// @f4 0x141335620
namespace ns_GameScript_Internal_LOSDirectEventData_ChangeNodes {
// Assigns one fixed string to another.  src: traced callee
extern "C" void BSFixedString_operator_assign_BSFixedString(void* pDestination, void* pSource);

// The object holding the two fixed strings.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x30];
    uint8_t m_kField30[8];   // +0x30
    uint8_t m_kField38[8];   // +0x38
};

// Copies the two fixed strings into the object.  src: reasoned name
//
// The second source is saved in rdi across the first assignment, and the
// second assignment becomes the tail `lea rcx,[rbx+0x38]; mov rdx,rdi; jmp`.
void GameScript_Internal_LOSDirectEventData_ChangeNodes(Self* self, void* pFirst, void* pSecond)
{
    BSFixedString_operator_assign_BSFixedString(&self->m_kField30, pFirst);
    BSFixedString_operator_assign_BSFixedString(&self->m_kField38, pSecond);
}
}   // namespace ns_GameScript_Internal_LOSDirectEventData_ChangeNodes

// @f4 0x141335650
namespace ns_BSTArray_Clear_BGSGameScriptLOSEventHandler {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_Clear_BGSGameScriptLOSEventHandler(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSGameScriptLOSEventHandler

// @f4 0x1413356d0
namespace ns_BSScript_TypeTraits_TESObjectREFR_CreateVarFromValue_BGSGameScriptLOSEventHandler {
void BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptLOSEventHandler(void* apThis);

void* BSScript_TypeTraits_TESObjectREFR_CreateVarFromValue_BGSGameScriptLOSEventHandler(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptLOSEventHandler(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_TESObjectREFR_CreateVarFromValue_BGSGameScriptLOSEventHandler

// @f4 0x1413356f0
namespace ns_BSTArray_DestructItems_BGSGameScriptLOSEventHandler {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray
{
    NiRefObject** data;  // 00
};

void BSTArray_DestructItems_BGSGameScriptLOSEventHandler(RefObjectPtrArray* a_array, uint32_t a_start, uint32_t a_count)
{
    NiRefObject** iter = a_array->data + a_start;
    for (uint32_t i = 0; i < a_count; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace ns_BSTArray_DestructItems_BGSGameScriptLOSEventHandler

// @f4 0x141335740
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_072ca50f_GetErrorMsg {
// src: PC_PDB_2019 0x141335740
// BSScript::Internal::CachedErrorMessageImpl<lambda>::GetErrorMsg, for the line-of-sight events message

void BSFixedString_dtor(void* apString) throw();  // BSFixedString destructor

class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() { BSFixedString_dtor(this); }

    BSFixedString& operator=(const char* apString);
    BSFixedString& operator=(const BSFixedString& arString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    const char* pData;
};

class FixedLengthMemoryManagementPol
{
};

template <class T, unsigned int SIZE, class POLICY>
class BSStringT
{
public:
    BSStringT() : pString(0), uiLength(0) {}
    int SPrintF(const char* apFormat, ...);
    const char* c_str() const { return pString ? pString : ""; }

    char cBuffer[SIZE];        // 000
    char* pString;             // 400
    unsigned int uiLength;     // 408
};

typedef BSStringT<char, 1024, FixedLengthMemoryManagementPol> ErrorText;

struct LineOfSightEventsMessageFunctor
{
    static void Print(BSFixedString& arMessage, const char* apPrefix)
    {
        ErrorText message;
        message.SPrintF("%sLOS Events:", apPrefix);
        arMessage = message.c_str();
    }

    void operator()(BSFixedString& arMessage) const { Print(arMessage, *ppPrefix); }

    const char* const* ppPrefix;    // reference capture
};

class __declspec(novtable) ICachedErrorMessage
{
public:
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const;
};

class CachedLineOfSightEventsMessage : public ICachedErrorMessage
{
public:
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

    LineOfSightEventsMessageFunctor functor;     // 08 lambda
    mutable BSFixedString sCachedMessage;   // 10
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;          // guard of the shared empty string
extern BSFixedString BSFixedString_QEmptyString_empty;     // empty BSFixedString
void atexit_BSFixedString_QEmptyString_empty();                   // atexit destructor of the empty string
extern "C" int atexit(void (*apFunc)());

void CachedLineOfSightEventsMessage::GetErrorMsg(BSFixedString& arMessage) const
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString("");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (sCachedMessage == BSFixedString_QEmptyString_empty) {
        functor(sCachedMessage);
    }
    arMessage = sCachedMessage;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_072ca50f_GetErrorMsg

// @f4 0x141335810
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_GetErrorMsg {
// BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_GetErrorMsg: CachedErrorMessageImpl<lambda>, virtual function slot 1. Builds the cached
// message on first use (while it still equals the shared empty string, which is created once)
// and copies it to a_out.

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;

BSFixedString* BSFixedString_ctor_char(BSFixedString* a_string, const char* a_text);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*a_function)());
void lambda_148b56cf_operator_call(void* a_capture, BSFixedString* a_message);
void BSFixedString_operator_assign_BSFixedString(BSFixedString* a_dst, const BSFixedString& a_src);

class CachedLambdaErrorMessage
{
public:
    virtual void Unk_00();

    void BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_GetErrorMsg(BSFixedString* a_out);

    void* capture;
    BSFixedString message;
};

void CachedLambdaErrorMessage::BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_GetErrorMsg(BSFixedString* a_out)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message.pData == BSFixedString_QEmptyString_empty.pData) {
        lambda_148b56cf_operator_call(capture, &message);
    }
    BSFixedString_operator_assign_BSFixedString(a_out, message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_GetErrorMsg

// @f4 0x141335890
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_30da130d_GetErrorMsg {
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
void lambda_30da130d_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_30da130d_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_30da130d_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_30da130d_GetErrorMsg

// @f4 0x141335910
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4713f507_GetErrorMsg {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    unsigned char m0; // +0x0
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char string_2[];
extern void* BSFixedString_QEmptyString_empty;
void* BSsprintf_char_u_int64_char(void*, int, const char*, int);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_operator_shl(void*, void*);
void BSFixedString_operator_assign_BSFixedString(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void BSScript_Internal_CachedErrorMessageImpl_lambda_4713f507_GetErrorMsg(Object* apArg1, void* apArg2)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    {
        unsigned char tmp[1024];
        if ((void*)apArg1->m10 == (void*)BSFixedString_QEmptyString_empty)
        {
            BSsprintf_char_u_int64_char(tmp, 0x400, "Unknown LOS event type %u", apArg1->m8->m0->m0);
            BSFixedString_operator_shl(&apArg1->m10, tmp);
        }
    }
    BSFixedString_operator_assign_BSFixedString(apArg2, &apArg1->m10);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4713f507_GetErrorMsg

// @f4 0x1413359c0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5ae089e4_GetErrorMsg {
// src: PC_PDB_2019 0x1413359c0

extern "C" int atexit(void (*)());
extern "C" char string_2[];
extern "C" void atexit_BSFixedString_QEmptyString_empty_address();
extern "C" unsigned int BSFixedString_QEmptyString_local_static_guard;

class BSFixedString {
public:
    void* m_data;
    BSFixedString();
    BSFixedString(char const*);
    BSFixedString& operator=(BSFixedString const&);
};
extern "C" BSFixedString BSFixedString_QEmptyString_empty;

inline void* operator new(size_t, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

struct ObjB { void** vtable; };
struct ObjD { void** vtable; };
struct A { char pad[0x10]; ObjB* p10; };
struct C { ObjD* p0; };
struct LambdaCtx { C* p0; A* p8; };
struct Result { void* value; };

struct Impl {
    void** vtable;
    LambdaCtx* m_functor;
    BSFixedString m_msg;
};

void BSScript_Internal_CachedErrorMessageImpl_lambda_5ae089e4_GetErrorMsg(Impl* self, BSFixedString& arMessage) throw()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(string_2);
        atexit(&atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (self->m_msg.m_data == BSFixedString_QEmptyString_empty.m_data)
    {
        LambdaCtx* ctx = self->m_functor;
        ObjB* b = ctx->p8->p10;
        ObjD* d = ctx->p0->p0;
        void** vD = *(void***)d;
        void** vB = *(void***)b;
        Result r = ((Result (*)(ObjB*))vB[0x198 / 8])(b);
        ((void (*)(ObjD*, BSFixedString&, Result))vD[0x28 / 8])(d, self->m_msg, r);
    }
    arMessage = self->m_msg;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5ae089e4_GetErrorMsg

// @f4 0x141335a70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_89635543_GetErrorMsg {
// Stand-in for the engine's interned string.  The members below are the ctor, the
// C-string assignment and the copy assignment (src: symbol map / RTTI).
struct BSFixedString {
    void BSFixedString_ctor_char(const char* text);
    void BSFixedString_operator_shl(const char* text);
    BSFixedString& BSFixedString_operator_assign_BSFixedString(const BSFixedString& other);
    const char* data;
};

extern "C" {
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char string_2[];
extern char atexit_BSFixedString_QEmptyString_empty_address;
extern const char string_1076[];
bool atexit_atonexit(const void* callback);
}

int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

struct CachedErrorMessageImpl {
    void* vtable;
    uint64_t** saveIdPtr;
    BSFixedString message;
};

// Builds the cached "missing object" message on first use and copies it to the caller.
BSFixedString& BSScript_Internal_CachedErrorMessageImpl_lambda_89635543_GetErrorMsg(CachedErrorMessageImpl* self, BSFixedString& out)
{
    uint32_t flags = BSFixedString_QEmptyString_local_static_guard;
    if (!(flags & 1)) {
        BSFixedString_QEmptyString_local_static_guard = flags | 1;
        BSFixedString_QEmptyString_empty.BSFixedString_ctor_char(string_2);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty_address);
    }

    if (self->message.data == BSFixedString_QEmptyString_empty.data) {
        char text[0x400];
        uint64_t saveId = **self->saveIdPtr;
        FormatTextBuffer(text, sizeof(text), string_1076, saveId);
        self->message.BSFixedString_operator_shl(text);
    }
    return out.BSFixedString_operator_assign_BSFixedString(self->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_89635543_GetErrorMsg

// @f4 0x141335b80
namespace ns_GameScript_Internal_LOSDetectionEventData_LOSType {
// src: RTTI (GameScript::Internal::LOSDetectionEventData)
namespace GameScript {
namespace Internal {

class LOSDetectionEventData {
public:
    virtual int LOSType();
};

}
}

// Virtual slot 2 of the event data vtable; always reports zero.
int GameScript::Internal::LOSDetectionEventData::LOSType()
{
    return 0;
}
}   // namespace ns_GameScript_Internal_LOSDetectionEventData_LOSType

// @f4 0x141335b90
namespace ns_GameScript_Internal_LOSDirectEventData_LOSType {
// src: reasoned - constant getter
int GameScript_Internal_LOSDirectEventData_LOSType()
{
    return 1;
}
}   // namespace ns_GameScript_Internal_LOSDirectEventData_LOSType

// @f4 0x141335ba0
namespace ns_GameScript_Internal_LOSEventData_Matches_BGSGameScriptLOSEventHandler {
// A value holder: the pointer at 0x10.  src: reasoned name
struct Holder {
    uint8_t pad000[0x10];
    void* value;  // 0x10
};

// The compared value record: its pointer first.  src: reasoned name
struct ValueRecord {
    void* value;  // 0x00
};

// Tells whether the holder holds the same pointer as the record.  src: reasoned name
bool GameScript_Internal_LOSEventData_Matches_BGSGameScriptLOSEventHandler(Holder* self, ValueRecord* other)
{
    return self->value == other->value;
}
}   // namespace ns_GameScript_Internal_LOSEventData_Matches_BGSGameScriptLOSEventHandler

// @f4 0x141335bb0
namespace ns_GameScript_Internal_LOSEventData_Matches_BGSGameScriptLOSEventHandler_2 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
};

unsigned char GameScript_Internal_LOSEventData_Matches_BGSGameScriptLOSEventHandler_2(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	unsigned __int64 v0 = apArg1->u0;
	if (apThis->u10 == v0)
	{
	if (apThis->u18 == auiArg2)
	{
	if (apThis->u20 == auiArg3)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_GameScript_Internal_LOSEventData_Matches_BGSGameScriptLOSEventHandler_2

// @f4 0x141335bd0
namespace ns_BSTArray_MoveItems_BGSGameScriptLOSEventHandler {
struct BSTSmartPointerGameScript_Internal_LOSEventDataBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerGameScript_Internal_LOSEventDataBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerGameScript_Internal_LOSEventDataBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_MoveItems_BGSGameScriptLOSEventHandler

// @f4 0x141335c80
namespace ns_BSTArray_Remove_BGSGameScriptLOSEventHandler {
struct RefCounted {
    virtual void* Destroy(uint32_t flags) = 0;
    uint32_t refCount;
};

struct RefArray {
    RefCounted** data;
    uint32_t capacity;
    uint32_t pad_0c;
    BSTArrayBase base;
};

static inline void Release(RefCounted* object)
{
    if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
        object->Destroy(1);
}

// Removes a run of reference-counted elements from an array, releasing them.
void BSTArray_Remove_BGSGameScriptLOSEventHandler(RefArray* array, uint32_t index, uint32_t count)
{
    if (count == array->base.size) {
        RefCounted** item = array->data;
        if (item) {
            if (array->base.size != 0) {
                for (uint64_t remaining = array->base.size; remaining != 0; ++item, --remaining)
                    Release(*item);
            }
            array->base.size = 0;
        }
    } else {
        RefCounted** item = array->data + index;
        if (count != 0) {
            for (uint64_t remaining = count; remaining != 0; ++item, --remaining)
                Release(*item);
        }
        array->base.MoveItems(array->data, index, index + count, array->base.size - index - count, 8);
        array->base.size -= count;
    }
}
}   // namespace ns_BSTArray_Remove_BGSGameScriptLOSEventHandler

// @f4 0x141335d70
namespace ns_BSTArray_RemoveAt_BGSGameScriptLOSEventHandler {
namespace GameScript {
namespace Internal {
class LOSEventData;
}
}

struct BSTSmartPointerIntrusiveRefCount;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x141335d70
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, BSTSmartPointerIntrusiveRefCount> > BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, BSTSmartPointerIntrusiveRefCount> >);
}   // namespace ns_BSTArray_RemoveAt_BGSGameScriptLOSEventHandler

// @f4 0x141335de0
namespace ns_BSTArray_RemoveFast_BGSGameScriptLOSEventHandler {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item
{
    uint64_t ptr;
};

class Iterator
{
public:
    Iterator() : pItem(0) {}
    Iterator(Item* apItem) : pItem(apItem) {}
    Iterator(const Iterator& arOther) : pItem(arOther.pItem) {}

    Item* pItem;
};

class Array
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator();
        return Iterator(pData + auiIndex);
    }

    void BSTArray_RemoveFast_u_int_u_int_BGSGameScriptLOSEventHandler(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator BSTArray_RemoveFast_BGSGameScriptLOSEventHandler(Iterator aWhere);

    Item* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator Array::BSTArray_RemoveFast_BGSGameScriptLOSEventHandler(Iterator aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_RemoveFast_u_int_u_int_BGSGameScriptLOSEventHandler(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace ns_BSTArray_RemoveFast_BGSGameScriptLOSEventHandler

// @f4 0x141335e50
namespace ns_BSTArray_RemoveFast_u_int_u_int_BGSGameScriptLOSEventHandler {
struct _141335e50_Ref {
    void* vtbl;
    volatile long refCount;
    void Delete(int d) {
        typedef void (__fastcall *Fn)(void*, int);
        (*(Fn**)this)[0](this, d);
    }
};

struct _141335e50_Ptr {
    _141335e50_Ref* p;
    ~_141335e50_Ptr() {
        _141335e50_Ref* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Delete(1);
        }
    }
};

struct _141335e50_Arr {
    _141335e50_Ptr* data;
    uint32_t pad08;
    uint32_t cap;
    uint32_t size;

    // src: reasoned name
    void __fastcall RemoveRange(uint32_t idx, uint32_t count);
};

void __fastcall _141335e50_Arr::RemoveRange(uint32_t idx, uint32_t count) {
    uint32_t tail = size - idx - count;
    uint32_t moveCnt = count;
    if (tail < count) {
        moveCnt = tail;
    }
    _141335e50_Ptr* p = &data[idx];
    if (count) {
        uint64_t i = count;
        do {
            p->~_141335e50_Ptr();
            ++p;
            --i;
        } while (i);
    }
    ((BSTArrayBase*)&size)->MoveItems(data, idx, size - moveCnt, moveCnt, 8);
    size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_u_int_u_int_BGSGameScriptLOSEventHandler

// @f4 0x141335f30
namespace ns_std_Func_impl_Copy_BGSGameScriptLOSEventHandler {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_89;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_5016f41b4f1d50c8770fe9bb9903028b>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_5016f41b_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_89;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptLOSEventHandler

// @f4 0x141335fc0
namespace ns_std_Func_impl_Copy_BGSGameScriptLOSEventHandler_2 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_88;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ec6ecb629c93fc27821aca8c19ff1dfa>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_ec6ecb62_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_88;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptLOSEventHandler_2

// @f4 0x141336040
namespace ns_std_Func_impl_Delete_this_BGSGameScriptLOSEventHandler {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_5016f41b...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda5016f41bFuncImpl
{
    virtual Lambda5016f41bFuncImpl* _Copy(void* where) = 0;
    virtual Lambda5016f41bFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda5016f41bFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda5016f41bFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptLOSEventHandler

// @f4 0x1413360a0
namespace ns_std_Func_impl_Delete_this_BGSGameScriptLOSEventHandler_2 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ec6ecb62...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdaec6ecb62FuncImpl
{
    virtual Lambdaec6ecb62FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaec6ecb62FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaec6ecb62FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaec6ecb62FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptLOSEventHandler_2

// @f4 0x141336100
namespace ns_std_Func_impl_Do_call_BSScrapArray_BSScript_Variable_BGSGameScriptLOSEventHandler {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_5016f41b_operator_call(void*);

void std_Func_impl_Do_call_BSScrapArray_BSScript_Variable_BGSGameScriptLOSEventHandler(Object* apArg1)
{
    lambda_5016f41b_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BSScrapArray_BSScript_Variable_BGSGameScriptLOSEventHandler

// @f4 0x141336110
namespace ns_std_Func_impl_Do_call_BGSGameScriptLOSEventHandler {
void lambda_ec6ecb62_operator_call(void*, void*, uint8_t, void*, void*);

void std_Func_impl_Do_call_BGSGameScriptLOSEventHandler(void* apObj, void* apArg2, uint8_t* apFlag, void** apValue, void** apOut)
{
    lambda_ec6ecb62_operator_call((uint8_t*)apObj + 8, apArg2, *apFlag, *apValue, *apOut);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptLOSEventHandler

// @f4 0x141336130
namespace ns_std_Callable_base_lambda_5016f41b_0_Get_BGSGameScriptLOSEventHandler {
void* std_Callable_base_lambda_5016f41b_0_Get_BGSGameScriptLOSEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_5016f41b_0_Get_BGSGameScriptLOSEventHandler

// @f4 0x141336140
namespace ns_std_Callable_base_lambda_5016f41b_0_Get_BGSGameScriptLOSEventHandler_2 {
void* std_Callable_base_lambda_5016f41b_0_Get_BGSGameScriptLOSEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_5016f41b_0_Get_BGSGameScriptLOSEventHandler_2

// @f4 0x141336150
namespace ns_std_Callable_base_lambda_ec6ecb62_0_Get_BGSGameScriptLOSEventHandler {
void* std_Callable_base_lambda_ec6ecb62_0_Get_BGSGameScriptLOSEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_ec6ecb62_0_Get_BGSGameScriptLOSEventHandler

// @f4 0x141336160
namespace ns_std_Callable_base_lambda_ec6ecb62_0_Get_BGSGameScriptLOSEventHandler_2 {
void* std_Callable_base_lambda_ec6ecb62_0_Get_BGSGameScriptLOSEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_ec6ecb62_0_Get_BGSGameScriptLOSEventHandler_2

// @f4 0x141336170
namespace ns_std_Func_impl_Get_BGSGameScriptLOSEventHandler {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptLOSEventHandler(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptLOSEventHandler

// @f4 0x141336180
namespace ns_std_Func_impl_Get_BGSGameScriptLOSEventHandler_2 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptLOSEventHandler_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptLOSEventHandler_2

// @f4 0x141336190
namespace ns_std_Func_class_Local_BGSGameScriptLOSEventHandler {
class NiPointer {
public:
    bool std_Func_class_Local_BGSGameScriptLOSEventHandler();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_BGSGameScriptLOSEventHandler()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_BGSGameScriptLOSEventHandler

// @f4 0x1413361a0
namespace ns_std_Func_impl_Move_BGSGameScriptLOSEventHandler {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_89;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_5016f41b4f1d50c8770fe9bb9903028b>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_5016f41b_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_89;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptLOSEventHandler

// @f4 0x141336230
namespace ns_std_Func_impl_Move_BGSGameScriptLOSEventHandler_2 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_88;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ec6ecb629c93fc27821aca8c19ff1dfa>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_ec6ecb62_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_88;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptLOSEventHandler_2

// @f4 0x1413362c0
namespace ns_std_Func_impl_Target_type_BGSGameScriptLOSEventHandler {
// src: reasoned name

extern unsigned char lambda_5016f41b_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptLOSEventHandler()
{
    return lambda_5016f41b_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptLOSEventHandler

// @f4 0x1413362d0
namespace ns_std_Func_impl_Target_type_BGSGameScriptLOSEventHandler_2 {
// src: reasoned name

extern unsigned char lambda_ec6ecb62_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptLOSEventHandler_2()
{
    return lambda_ec6ecb62_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptLOSEventHandler_2

// @f4 0x1413362e0
namespace ns_std_Func_class_Tidy_BGSGameScriptLOSEventHandler {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BGSGameScriptLOSEventHandler(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BGSGameScriptLOSEventHandler

// @f4 0x141336310
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptLOSEventHandler {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptLOSEventHandler(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptLOSEventHandler

// @f4 0x141336360
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptLOSEventHandler_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptLOSEventHandler_2(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptLOSEventHandler_2

// @f4 0x1413363f0
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptLOSEventHandler {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptLOSEventHandler(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptLOSEventHandler

// @f4 0x141336440
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptLOSEventHandler_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptLOSEventHandler_2(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptLOSEventHandler_2

// @f4 0x142ad3950
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptLOSEventHandler {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptLOSEventHandler();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptLOSEventHandler() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptLOSEventHandler);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptLOSEventHandler

// @f4 0x142ad3980
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSGameScriptLOSEventHandler {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSGameScriptLOSEventHandler()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSGameScriptLOSEventHandler

// @f4 0x142ad3990
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptLOSEventHandler {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptLOSEventHandler();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptLOSEventHandler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptLOSEventHandler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptLOSEventHandler

// @f4 0x142ad39a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptLOSEventHandler_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptLOSEventHandler_2();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptLOSEventHandler_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptLOSEventHandler_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptLOSEventHandler_2

// @f4 0x142ad39b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptLOSEventHandler_3 {
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptLOSEventHandler_3;
void atexit_atonexit(void *object);

void init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptLOSEventHandler_3() { atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptLOSEventHandler_3); }
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptLOSEventHandler_3

// @f4 0x142ad39c0
namespace ns_init_DEG_15_BGSGameScriptLOSEventHandler {
extern float DEG_1_BGSGameScriptLOSEventHandler;
extern float DEG_15_BGSGameScriptLOSEventHandler;

// Derives one global setting from another at startup.
void init_DEG_15_BGSGameScriptLOSEventHandler()
{
    DEG_15_BGSGameScriptLOSEventHandler = DEG_1_BGSGameScriptLOSEventHandler * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSGameScriptLOSEventHandler

// @f4 0x142ad39e0
namespace ns_init_DEG_1_BGSGameScriptLOSEventHandler {
extern float DEG_TO_RAD_BGSGameScriptLOSEventHandler;
extern float DEG_1_BGSGameScriptLOSEventHandler;

void init_DEG_1_BGSGameScriptLOSEventHandler()
{
    DEG_1_BGSGameScriptLOSEventHandler = DEG_TO_RAD_BGSGameScriptLOSEventHandler;
}
}   // namespace ns_init_DEG_1_BGSGameScriptLOSEventHandler

// @f4 0x142ad3a00
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptLOSEventHandler {
extern unsigned char EmptyIdentifierSC_BGSGameScriptLOSEventHandler[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptLOSEventHandler()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSGameScriptLOSEventHandler, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptLOSEventHandler

// @f4 0x142ad3a10
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptLOSEventHandler {
extern float fHk2BSScaleSC_BGSGameScriptLOSEventHandler;
extern float fBS2HkScaleSC_BGSGameScriptLOSEventHandler;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSGameScriptLOSEventHandler()
{
    fBS2HkScaleSC_BGSGameScriptLOSEventHandler = 1.0f / fHk2BSScaleSC_BGSGameScriptLOSEventHandler;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptLOSEventHandler

// @f4 0x142ad3a30
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameScriptLOSEventHandler {
extern float DEG_15_BGSGameScriptLOSEventHandler;
extern float fMaxAngleToConsiderForwardC_BGSGameScriptLOSEventHandler;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameScriptLOSEventHandler()
{
    fMaxAngleToConsiderForwardC_BGSGameScriptLOSEventHandler = DEG_15_BGSGameScriptLOSEventHandler;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameScriptLOSEventHandler

// @f4 0x142ad3a50
namespace ns_init_Movement_Constants_fSmallAngleS_BGSGameScriptLOSEventHandler {
extern float DEG_1_BGSGameScriptLOSEventHandler;
extern float fSmallAngleS_BGSGameScriptLOSEventHandler;

void init_Movement_Constants_fSmallAngleS_BGSGameScriptLOSEventHandler()
{
    fSmallAngleS_BGSGameScriptLOSEventHandler = DEG_1_BGSGameScriptLOSEventHandler;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSGameScriptLOSEventHandler

// @f4 0x142ad3a70
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptLOSEventHandler {
extern float DEG_1_BGSGameScriptLOSEventHandler;
extern float fSmallAngleSpeedS_BGSGameScriptLOSEventHandler;

void init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptLOSEventHandler()
{
    fSmallAngleSpeedS_BGSGameScriptLOSEventHandler = DEG_1_BGSGameScriptLOSEventHandler;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptLOSEventHandler

// @f4 0x142ad3a90
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptLOSEventHandler {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSGameScriptLOSEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptLOSEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptLOSEventHandler()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptLOSEventHandler, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptLOSEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptLOSEventHandler

// @f4 0x142ad3ac0
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptLOSEventHandler {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_BGSGameScriptLOSEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptLOSEventHandler();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptLOSEventHandler()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptLOSEventHandler, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptLOSEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptLOSEventHandler

// @f4 0x142ad3af0
namespace ns_init_sOnGainLOSEvent {
class BSFixedString;
extern BSFixedString sOnGainLOSEvent_BGSGameScriptLOSEventHandler;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnGainLOSEvent();
int atexit_atonexit(void (*cleanup)());

void init_sOnGainLOSEvent()
{
    BSFixedString_ctor_char(&sOnGainLOSEvent_BGSGameScriptLOSEventHandler, "OnGainLOS");
    atexit_atonexit(atexit_sOnGainLOSEvent);
}
}   // namespace ns_init_sOnGainLOSEvent

// @f4 0x142ad3b20
namespace ns_init_sOnLostLOSEvent {
class BSFixedString;
extern BSFixedString sOnLostLOSEvent_BGSGameScriptLOSEventHandler;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnLostLOSEvent();
int atexit_atonexit(void (*cleanup)());

void init_sOnLostLOSEvent()
{
    BSFixedString_ctor_char(&sOnLostLOSEvent_BGSGameScriptLOSEventHandler, "OnLostLOS");
    atexit_atonexit(atexit_sOnLostLOSEvent);
}
}   // namespace ns_init_sOnLostLOSEvent

// @f4 0x142ad3b50
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptLOSEventHandler {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptLOSEventHandler;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptLOSEventHandler();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptLOSEventHandler()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptLOSEventHandler, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptLOSEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptLOSEventHandler

// @f4 0x142ad3b80
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptLOSEventHandler {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptLOSEventHandler;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptLOSEventHandler();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptLOSEventHandler()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptLOSEventHandler, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptLOSEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptLOSEventHandler

// @f4 0x142ad3bb0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptLOSEventHandler {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptLOSEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptLOSEventHandler();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptLOSEventHandler()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptLOSEventHandler, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptLOSEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptLOSEventHandler

// @f4 0x142ad3be0
namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptLOSEventHandler {
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSGameScriptLOSEventHandler;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptLOSEventHandler();
int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSGameScriptLOSEventHandler()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSGameScriptLOSEventHandler, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSGameScriptLOSEventHandler);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptLOSEventHandler

// @f4 0x142ad3c10
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptLOSEventHandler {
extern float fBS2HkScaleSC_BGSGameScriptLOSEventHandler;
extern float vBS2HkScaleSC_BGSGameScriptLOSEventHandler;
extern float vBS2HkScaleSC_m128_f32_1_BGSGameScriptLOSEventHandler;
extern float vBS2HkScaleSC_m128_f32_2_BGSGameScriptLOSEventHandler;

void init_bhkConvert_vBS2HkScaleSC_BGSGameScriptLOSEventHandler()
{
	vBS2HkScaleSC_BGSGameScriptLOSEventHandler = fBS2HkScaleSC_BGSGameScriptLOSEventHandler;
	vBS2HkScaleSC_m128_f32_1_BGSGameScriptLOSEventHandler = fBS2HkScaleSC_BGSGameScriptLOSEventHandler;
	vBS2HkScaleSC_m128_f32_2_BGSGameScriptLOSEventHandler = fBS2HkScaleSC_BGSGameScriptLOSEventHandler;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptLOSEventHandler

// @f4 0x142ad3c40
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptLOSEventHandler {
extern float fHk2BSScaleSC_BGSGameScriptLOSEventHandler;
extern float vHk2BSScaleSC_BGSGameScriptLOSEventHandler;
extern float vHk2BSScaleSC_m128_f32_1_BGSGameScriptLOSEventHandler;
extern float vHk2BSScaleSC_m128_f32_2_BGSGameScriptLOSEventHandler;

void init_bhkConvert_vHk2BSScaleSC_BGSGameScriptLOSEventHandler()
{
	vHk2BSScaleSC_BGSGameScriptLOSEventHandler = fHk2BSScaleSC_BGSGameScriptLOSEventHandler;
	vHk2BSScaleSC_m128_f32_1_BGSGameScriptLOSEventHandler = fHk2BSScaleSC_BGSGameScriptLOSEventHandler;
	vHk2BSScaleSC_m128_f32_2_BGSGameScriptLOSEventHandler = fHk2BSScaleSC_BGSGameScriptLOSEventHandler;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptLOSEventHandler

// @f4 0x142bf7660
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptLOSEventHandler {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptLOSEventHandler()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptLOSEventHandler

// @f4 0x142bf76c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptLOSEventHandler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptLOSEventHandler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptLOSEventHandler

// @f4 0x142bf76d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptLOSEventHandler_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptLOSEventHandler_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptLOSEventHandler_2

// @f4 0x142bf76e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptLOSEventHandler_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptLOSEventHandler_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptLOSEventHandler_3

// @f4 0x142bf76f0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptLOSEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSGameScriptLOSEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptLOSEventHandler() { BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptLOSEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptLOSEventHandler

// @f4 0x142bf7700
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptLOSEventHandler {
void BSFixedString_dtor(void* object);
extern char sEmptyStateNameC_BGSGameScriptLOSEventHandler;

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptLOSEventHandler()
{
    BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptLOSEventHandler);
}
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptLOSEventHandler

// @f4 0x142bf7710
namespace ns_atexit_sOnGainLOSEvent {
class BSFixedString;
extern BSFixedString sOnGainLOSEvent_BGSGameScriptLOSEventHandler;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_sOnGainLOSEvent destroys the static string. The paired initializer constructs the "OnGainLOS" fixed string.
void DestroyOnGainLOSString()
{
    BSFixedString_dtor(&sOnGainLOSEvent_BGSGameScriptLOSEventHandler);
}
}   // namespace ns_atexit_sOnGainLOSEvent

// @f4 0x142bf7720
namespace ns_atexit_sOnLostLOSEvent {
class BSFixedString;
extern BSFixedString sOnLostLOSEvent_BGSGameScriptLOSEventHandler;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_sOnLostLOSEvent destroys the static string. The paired initializer constructs the "OnLostLOS" fixed string.
void DestroyOnLostLOSString()
{
    BSFixedString_dtor(&sOnLostLOSEvent_BGSGameScriptLOSEventHandler);
}
}   // namespace ns_atexit_sOnLostLOSEvent

// @f4 0x142bf7730
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptLOSEventHandler {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptLOSEventHandler;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptLOSEventHandler.
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptLOSEventHandler()
{
    BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptLOSEventHandler);
}
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptLOSEventHandler

// @f4 0x142bf7740
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptLOSEventHandler {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptLOSEventHandler;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptLOSEventHandler.
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptLOSEventHandler()
{
    BSFixedString_dtor(&sStateVarNameC_BGSGameScriptLOSEventHandler);
}
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptLOSEventHandler

// @f4 0x142bf7750
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptLOSEventHandler {
void BSFixedString_dtor(void* object);
extern char sUngroupedPropertyGroupNameC_BGSGameScriptLOSEventHandler;

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptLOSEventHandler()
{
    BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptLOSEventHandler);
}
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptLOSEventHandler

// @f4 0x142bf7760
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptLOSEventHandler {
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSGameScriptLOSEventHandler;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "conditional" is the initial value of the static released by atexit_ScriptShared_sUserFlagConditional_BGSGameScriptLOSEventHandler.
void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptLOSEventHandler()
{
    BSFixedString_dtor(&sUserFlagConditional_BGSGameScriptLOSEventHandler);
}
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptLOSEventHandler
