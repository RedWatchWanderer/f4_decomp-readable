// Functions of game/script/eventhandlers/BGSGameScriptBroadcastEventMgr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x1412e8980
namespace ns_GameScript_Internal_BroadcastEventManager_DropAllRunningData {
class BSTArrayHeapAllocator;
namespace BSScript { class Object; }
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* ptr;
};

template <class T, class Allocator>
class BSTArray {
public:
    void Clear(bool a_freeMemory);

    void* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

namespace GameScript { namespace Internal {
class BroadcastEventManager {
public:
    void DropAllRunningData();

    BSSpinLock lock;
    BSTArray<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> objects;   // +0x08
};
} }

extern __declspec(thread) uint32_t etMemContextS_2;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t a_context) : saved(etMemContextS_2) { etMemContextS_2 = a_context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 0x1412e8980
// Clears the running-data list under its lock, with the thread's memory context set to 0x12 meanwhile.
void GameScript::Internal::BroadcastEventManager::DropAllRunningData()
{
    MemoryContextScope context(0x12);
    BSAutoLock<BSSpinLock> guard(lock);
    objects.Clear(true);
}
}   // namespace ns_GameScript_Internal_BroadcastEventManager_DropAllRunningData

// @f4 0x1412e8d80
namespace ns_GameScript_Internal_BroadcastEventManager_Register {
// src: PC_PDB_2019 0x1412e8d80
extern __declspec(thread) uint32_t etMemContextS_2; // the calling thread's current memory context

struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = previous; }
    uint32_t previous;
};

namespace BSScript { class Object; }
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    bool operator==(const BSTSmartPointer& rhs) const { return pPtr == rhs.pPtr; }
    T* pPtr;
};

template <class T> class ObjectArray
{
public:
    unsigned int Find(const T& arItem) const
    {
        unsigned int uiIndex = 0xFFFFFFFF;
        for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
        {
            if (pData[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }
    unsigned int BSTArray_Add_BGSGameScriptBroadcastEventMgr(const T& arItem); // Add, BSTArray<BSTSmartPointer<BSScript::Object>,BSTArrayHeapAllocator>::Add
    T* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
};

namespace GameScript { namespace Internal {

class BroadcastEventManager
{
public:
    void Register(const BSTSmartPointer<BSScript::Object>& apObject);
    BSSpinLock kLock;                                              // +0x00
    ObjectArray<BSTSmartPointer<BSScript::Object> > kObjects; // +0x08
};

void BroadcastEventManager::Register(const BSTSmartPointer<BSScript::Object>& apObject)
{
    MemoryContextScope kContext(0x12);
    BSAutoLock<BSSpinLock> kLocker(kLock);
    if (kObjects.Find(apObject) == 0xFFFFFFFF)
        kObjects.BSTArray_Add_BGSGameScriptBroadcastEventMgr(apObject);
}

} }
}   // namespace ns_GameScript_Internal_BroadcastEventManager_Register

// @f4 0x1412e8e60
namespace ns_GameScript_Internal_BroadcastEventManager_Unregister {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

// Saves the thread's memory context for the scope.
struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

namespace BSScript { class Object; }

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
};

void BSTArray_RemoveFast_BGSGameScriptBroadcastEventMgr(void* array, uint32_t index, uint32_t count);

namespace GameScript {
namespace Internal {

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

class BroadcastEventManager
{
public:
    void Unregister(const ObjectPtr& apObject);

    BSSpinLock EventLock;                                   // 0x00
    BSTArray<ObjectPtr, BSTArrayHeapAllocator> WantsEvents; // 0x08
};

// src: PC_PDB_2019 0x1412e8e60
void BroadcastEventManager::Unregister(const ObjectPtr& apObject)
{
    MemoryContextScope context(0x12);
    BSAutoLock<BSSpinLock> guard(EventLock);

    uint32_t i = 0;
    BSTArray<ObjectPtr, BSTArrayHeapAllocator>* pWantsEvents = &WantsEvents;
    uint32_t index = (uint32_t)-1;
    unsigned __int64 byteOffset;
    const uint32_t count = pWantsEvents->GetSize();
    if (count != 0)
    {
        byteOffset = 0;
        for (; i < count && index == (uint32_t)-1; ++i)
        {
            BSScript::Object* candidate = *(BSScript::Object**)((char*)pWantsEvents->data + byteOffset);
            if (candidate == apObject.pPtr)
                index = i;
            byteOffset += sizeof(ObjectPtr);
        }
        if (index != (uint32_t)-1)
            BSTArray_RemoveFast_BGSGameScriptBroadcastEventMgr(pWantsEvents, index, 1);
    }
    (void)guard;
}

} // namespace Internal
} // namespace GameScript
}   // namespace ns_GameScript_Internal_BroadcastEventManager_Unregister

// @f4 0x1412e8f40
namespace ns_GameScript_Internal_BroadcastEventManager_Broadcast {
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T** appPtr) { _InterlockedIncrement(&(*appPtr)->uiRefCount); }
    template <class T>
    static void Release(T** appPtr)
    {
        if (_InterlockedDecrement(&(*appPtr)->uiRefCount) == 0)
            delete *appPtr;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager::Acquire(&pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(&pPtr);
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

template <class T>
class BSScrapArray;

template <class F>
class BSTThreadScrapFunction;

namespace BSScript {
class Variable;
class IVirtualMachine;

class IStackCallbackFunctor {
public:
    virtual ~IStackCallbackFunctor();
    virtual void CallQueued();
    virtual void CallCanceled();
    virtual void StartMultiDispatch();  // +0x18
    virtual void EndMultiDispatch();    // +0x20

    volatile long uiRefCount;  // +0x08
};
}

namespace GameScript {
namespace Internal {
class BroadcastEventManager {
public:
    struct BroadcastFunctor {
        BSScript::IVirtualMachine* pVM;
        const BSFixedString* pEventName;
        const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>* pArgs;
        const BSTSmartPointer<BSScript::IStackCallbackFunctor>* pCallback;
    };

    void Broadcast(BSScript::IVirtualMachine& arVM, const BSFixedString& aEventName,
                   const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& aArguments,
                   const BSTSmartPointer<BSScript::IStackCallbackFunctor>& aspCallback) const;

    mutable BSSpinLock EventLock;  // +0x00
    uint64_t WantsEvents;
};
}
}

void BSTArray_ForEach_lambda_0f4e478a(const uint64_t* apMap, GameScript::Internal::BroadcastEventManager::BroadcastFunctor& arFunctor);

// src: PC_PDB_2019 0x1412e8f40
void GameScript::Internal::BroadcastEventManager::Broadcast(BSScript::IVirtualMachine& arVM, const BSFixedString& aEventName,
                                                            const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& aArguments,
                                                            const BSTSmartPointer<BSScript::IStackCallbackFunctor>& aspCallback) const
{
    BSTSmartPointer<BSScript::IStackCallbackFunctor> autoCallback(aspCallback);
    if (autoCallback)
        autoCallback->StartMultiDispatch();
    {
        BSAutoLock<BSSpinLock> kAutoLock(EventLock);
        BroadcastFunctor kFunctor = { &arVM, &aEventName, &aArguments, &aspCallback };
        BSTArray_ForEach_lambda_0f4e478a(&WantsEvents, kFunctor);
    }
    if (autoCallback)
        autoCallback->EndMultiDispatch();
}
}   // namespace ns_GameScript_Internal_BroadcastEventManager_Broadcast

// @f4 0x1412e9710
namespace ns_BSTArray_ForEach_lambda_0f4e478a {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

struct Element
{
    void* value;
};

class Handler
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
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
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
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
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Process(Element* element, void* a, void* b, void* c);   // 0x168
};

struct Context
{
    Handler* handler;     // 0x00
    void* a;                        // 0x08
    void* b;                        // 0x10
    void* c;                        // 0x18
};

struct List
{
    Element* data;        // 0x00
    char pad08[8];
    uint32_t size;                  // 0x10

    Element* begin() { return size == 0 ? 0 : data; }
    Element* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach_lambda_0f4e478a(Context* ctx);
};

int List::BSTArray_ForEach_lambda_0f4e478a(Context* ctx)
{
    for (Element* it = begin(), *last = end(); it != last; ++it)
    {
        ScopedMemoryContext scope(0x12);
        ctx->handler->Process(it, ctx->a, ctx->b, ctx->c);
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_0f4e478a
