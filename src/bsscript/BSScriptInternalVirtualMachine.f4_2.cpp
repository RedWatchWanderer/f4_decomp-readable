// Functions of bsscript/BSScriptInternalVirtualMachine in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <memory>
#include "Setting.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSScrapArray.h"

// @f4 0x142730b50
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_Internal_VirtualMachine_ctor {
#define BSTARRAY_SPECIAL_MEMBERS

// The game builds its lock members with BSSpinLock() : owningThread(0), lockCount(0) {}, a constructor the shared
// header does not declare yet; this member type does the same.
struct InitializedSpinLock : BSSpinLock
{
    InitializedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}

    explicit BSTArray(unsigned int auiCapacity)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        InitialReserve(kFunctor, auiCapacity, sizeof(T));
    }
};

class BSFixedString
{
public:
    const char* QString() const;

    const char* pString;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject);
    static void Release(T* apObject);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}

    T* pObject;
};

template <class T>
class BSTSmallSharedArray;

// The end marker every empty scatter table points at (the word 0xDEADBEEF); each instantiation has its own.
struct BSTScatterTableSentinel
{
};

template <class Key, class Value>
struct BSTScatterTableEndMarker
{
    static const BSTScatterTableSentinel* Get();
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
};

// An empty hash map (the scatter table's fields as the modding community names them).
template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    BSTHashMap() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(BSTScatterTableEndMarker<Key, Value>::Get()), pEntries(0) {}

    unsigned __int64 uiPad00;
    unsigned int uiPad08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    const BSTScatterTableSentinel* pSentinel;
    unsigned __int64 uiAllocatorPad;
    void* pEntries;
};

template <class Event>
class BSTEventSink;

// src: modding community (member names)
template <class Event>
class BSTEventSource
{
public:
    BSTEventSource() : lock(), notifying(false) {}

    InitializedSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    bool notifying;
};

template <class T>
struct BSTFreeListElem;

// src: modding community (member names)
template <class T>
class BSTFreeList
{
public:
    virtual ~BSTFreeList();

    unsigned int uiLock;
    BSTFreeListElem<T>* pFree;
};

// The pool behind a message queue: N free-list elements of 32 bytes each (out-of-line constructor).
template <class T, unsigned int N>
class BSTStaticFreeList : public BSTFreeList<T>
{
public:
    BSTStaticFreeList();

    char cElements[N * 0x20];
};

template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& arMessage) = 0;
    virtual bool TryPush(const T& arMessage) = 0;
    virtual bool Pop(T& arMessage) = 0;
    virtual bool TryPop(T& arMessage) = 0;
};

template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T>
{
public:
    BSTCommonMessageQueue() : uiLock(0) {}
    virtual ~BSTCommonMessageQueue();

    unsigned int uiLock;
};

// A message queue whose elements come from a free list (linked list with a tail pointer).
template <class T>
class BSTCommonLLMessageQueue : public BSTCommonMessageQueue<T>
{
public:
    explicit BSTCommonLLMessageQueue(BSTFreeList<T>* apFreeList) : pFreeList(apFreeList), pHead(0), ppTail(&pHead) {}
    virtual ~BSTCommonLLMessageQueue();
    virtual bool Push(const T& arMessage);
    virtual bool TryPush(const T& arMessage);
    virtual bool Pop(T& arMessage);
    virtual bool TryPop(T& arMessage);

    BSTFreeList<T>* pFreeList;
    BSTFreeListElem<T>* pHead;
    BSTFreeListElem<T>** ppTail;
};

namespace BSTLocklessQueue
{
template <class T, unsigned int SIZE, unsigned int FLAGS>
class PtrMultiProdCons;

template <class T, unsigned int SIZE, unsigned int FLAGS>
class ObjMultiProdCons;

template <class Q, class T, unsigned int SIZE, unsigned int FLAGS>
class ObjQueueBase
{
    friend class ObjMultiProdCons<T, SIZE, FLAGS>;

    ObjQueueBase();

    char cData[0x1c00];
};

// A multi-producer, multi-consumer queue of SIZE objects.
template <class T, unsigned int SIZE, unsigned int FLAGS>
class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, SIZE * 2, FLAGS>, T, SIZE, FLAGS>
{
public:
    ObjMultiProdCons() {}
};
}

// The cache-line aligned storage of a lockless queue.
template <class T>
struct __declspec(align(128)) BSTAlignedStorage
{
    char cData[sizeof(T)];
};

// A message queue over a lockless queue built in place inside the object.
template <class T, unsigned int N>
class BSTCommonStaticMessageQueue : public BSTMessageQueue<T>
{
public:
    typedef BSTLocklessQueue::ObjMultiProdCons<T, N, 0> QueueType;

    BSTCommonStaticMessageQueue() { pQueue = new (&kQueueStorage) QueueType(); }
    virtual ~BSTCommonStaticMessageQueue();
    virtual bool Push(const T& arMessage);
    virtual bool TryPush(const T& arMessage);
    virtual bool Pop(T& arMessage);
    virtual bool TryPop(T& arMessage);

    BSTAlignedStorage<QueueType> kQueueStorage;
    QueueType* pQueue;
};

namespace BSScript
{
class ErrorLogger;
class IMemoryPagePolicy;
class IClientVM;
class IStackCallbackSaveInterface;
class IProfilePolicy;
class ISavePatcherInterface;
class ObjectTypeInfo;
class StructTypeInfo;
class Stack;
class Object;
class Struct;
class Array;
struct StatsEvent;

class IVirtualMachine : public BSIntrusiveRefCounted
{
public:
    virtual ~IVirtualMachine();
    virtual bool RegisterObjectType(unsigned int auiTypeID, const char* apTypeName) = 0;
};

class IVMObjectBindInterface
{
public:
    virtual ~IVMObjectBindInterface();
};

class IVMSaveLoadInterface
{
public:
    virtual ~IVMSaveLoadInterface();
};

class IVMDebugInterface
{
public:
    virtual ~IVMDebugInterface();
};

// src: modding community (virtual function names and order)
class IObjectHandlePolicy
{
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const = 0;
    virtual bool GetHandleType(unsigned __int64 auiHandle, unsigned int& auiType) const = 0;
    virtual bool IsHandleLoaded(unsigned __int64 auiHandle) const = 0;
    virtual bool IsHandleObjectAvailable(unsigned __int64 auiHandle) const = 0;
    virtual bool ShouldAttemptToCleanHandle(unsigned __int64 auiHandle) const = 0;
    virtual unsigned __int64 EmptyHandle() const = 0;
};

class ObjectBindPolicy
{
public:
    virtual ~ObjectBindPolicy();

    IVirtualMachine* pVM;
    IVMObjectBindInterface* pBindInterface;
};

class ILoader
{
public:
    virtual ~ILoader();
};

class LinkerProcessor : public ILoader
{
public:
    LinkerProcessor(ErrorLogger& arkErrorLogger,
                    BSTHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo> >& arkObjectTypeMap,
                    BSTHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo> >& arkStructTypeMap);

    IVirtualMachine* pVM;
    char cUnk10[0x90];
};

namespace Internal
{
struct FunctionMessage;
struct SuspendedStack;
class CodeTasklet;
struct AttachedScript;
class EventRelay;

// Width of the string indices a save writes (16 or 32 bits).
enum StringIndexSize
{
    kStringIndex16,
    kStringIndex32
};

class WritableStringTable
{
public:
    WritableStringTable(StringIndexSize aeIndexSize);

    char cUnk00[0x18];
};

class ReadableStringTable
{
public:
    ReadableStringTable();

    char cUnk00[0x18];
};

class WritableTypeTable
{
public:
    WritableTypeTable();

    char cUnk00[0x10];
};

class ReadableTypeTable
{
public:
    ReadableTypeTable();

    char cUnk00[0x10];
};

class VirtualMachine : public IVirtualMachine,
                       public IVMObjectBindInterface,
                       public IVMSaveLoadInterface,
                       public IVMDebugInterface,
                       public BSTEventSource<StatsEvent>
{
public:
    enum FreezeState
    {
        kNotFrozen,
        kFreezing,
        kFrozen
    };

    struct PendingLatentReturn;
    struct LoadedArrayEntry;
    struct QueuedUnbindRefs;

    VirtualMachine(ErrorLogger& arkErrorLogger, IMemoryPagePolicy& arkMemoryPagePolicy, IObjectHandlePolicy& arkHandlePolicy,
                   ObjectBindPolicy& arkObjectBindPolicy, IClientVM& arkClientVM,
                   IStackCallbackSaveInterface& arkStackCallbackSaveInterface, IProfilePolicy* apProfilePolicy,
                   ISavePatcherInterface& arkSavePatcherInterface);
    virtual ~VirtualMachine();
    virtual bool RegisterObjectType(unsigned int auiTypeID, const char* apTypeName);

    ErrorLogger& rkErrorLogger;
    IMemoryPagePolicy& rkMemoryPagePolicy;
    IObjectHandlePolicy& rkHandlePolicy;
    ObjectBindPolicy& rkObjectBindPolicy;
    IClientVM& rkClientVM;
    IStackCallbackSaveInterface& rkStackCallbackSaveInterface;
    IProfilePolicy* pProfilePolicy;
    ISavePatcherInterface& rkSavePatcherInterface;
    InitializedSpinLock kTypeInfoLock;
    LinkerProcessor kLinker;
    BSTHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo> > kObjectTypeMap;
    BSTHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo> > kStructTypeMap;
    BSTHashMap<unsigned int, BSFixedString> kTypeIDToObjectType;
    BSTHashMap<BSFixedString, unsigned int> kObjectTypeToTypeID;
    BSTArray<BSTSmartPointer<ObjectTypeInfo> > kTypesToUnload;
    InitializedSpinLock kFuncQueueLock;
    BSTStaticFreeList<FunctionMessage, 1024> kFuncMsgPool;
    BSTCommonLLMessageQueue<FunctionMessage> kFuncMsgQueue;
    BSTArray<FunctionMessage> kOverflowFuncMsgArray;
    BSTArray<CodeTasklet*> VMTaskA;
    unsigned int uiWaitingFunctionMessages;
    bool bOverstressed;
    bool bInitialized;
    BSTCommonStaticMessageQueue<SuspendedStack, 128> kSuspendQueue1;
    BSTCommonStaticMessageQueue<SuspendedStack, 128> kSuspendQueue2;
    BSTArray<SuspendedStack> kOverflowSuspendArray1;
    BSTArray<SuspendedStack> kOverflowSuspendArray2;
    InitializedSpinLock kSuspendQueueLock;
    BSTCommonStaticMessageQueue<SuspendedStack, 128>* pStacksToResume;
    BSTArray<SuspendedStack>* pStacksToResumeOverflow;
    BSTCommonStaticMessageQueue<SuspendedStack, 128>* pStacksToSuspend;
    BSTArray<SuspendedStack>* pStacksToSuspendOverflow;
    InitializedSpinLock kRunningStacksLock;
    BSTHashMap<unsigned int, BSTSmartPointer<Stack> > kAllRunningStacks;
    BSTHashMap<unsigned int, BSTSmartPointer<Stack> > kWaitingLatentReturns;
    unsigned int uiNextStackID;
    InitializedSpinLock kFrozenStacksLock;
    BSTArray<std::unique_ptr<PendingLatentReturn> > PendingLatentReturns;
    BSTSmartPointer<Stack> kFrozenStacksListHead;
    unsigned int uiFrozenStackCount;
    FreezeState eFreezeState;
    InitializedSpinLock kAttachedScriptsLock;
    BSTHashMap<unsigned __int64, BSTSmallSharedArray<AttachedScript> > kAttachedScripts;
    unsigned int uiNextObjectToClean;
    unsigned __int64 NextAttachedObjToClean;
    BSTArray<BSTSmartPointer<Object> > kDetachedScripts;
    InitializedSpinLock StructsLock;
    unsigned int uiNextStructToClean;
    BSTArray<BSTSmartPointer<Struct> > AllStructs;
    InitializedSpinLock kArraysLock;
    unsigned int uiNextArrayToClean;
    BSTArray<BSTSmartPointer<Array> > kArrays;
    InitializedSpinLock kObjectResetLock;
    BSTArray<BSTSmartPointer<Object> > kObjectsAwaitingReset;
    InitializedSpinLock LoadTableLock;
    BSTHashMap<unsigned __int64, BSTSmartPointer<Object> > LoadTable;
    BSTHashMap<unsigned __int64, unsigned __int64> LoadHandlesTable;
    BSTHashMap<unsigned __int64, BSTSmartPointer<Struct> > StructLoadTable;
    BSTHashMap<unsigned __int64, LoadedArrayEntry> ArrayLoadTable;
    InitializedSpinLock kQueuedUnbindLock;
    BSTArray<QueuedUnbindRefs> kQueuedUnbinds;
    InitializedSpinLock kEventRelayLock;
    BSTHashMap<unsigned __int64, BSTSmartPointer<EventRelay> > kEventRelays;
    unsigned short usCurrentSaveGameVersion;
    unsigned int uiSaveObjectCount;
    unsigned int uiSaveStructCount;
    unsigned int uiSaveArrayCount;
    WritableStringTable kWritableStringTable;
    ReadableStringTable kReadableStringTable;
    WritableTypeTable kWritableTypeTable;
    ReadableTypeTable kReadableTypeTable;
};
}
}

extern const BSFixedString sBaseObjectNameC_BSScriptInternalVirtualMachine;   // sBaseObjectNameC: the type every script object type derives from

extern BSTScatterTableSentinel BSTScatterTableKernel_deadbeef_414;
extern BSTScatterTableSentinel BSTScatterTableKernel_deadbeef_415;
extern BSTScatterTableSentinel BSTScatterTableKernel_deadbeef_45;
extern BSTScatterTableSentinel BSTScatterTableKernel_deadbeef_360;
extern BSTScatterTableSentinel BSTScatterTableKernel_deadbeef_416;
extern BSTScatterTableSentinel BSTScatterTableKernel_deadbeef_417;
extern BSTScatterTableSentinel BSTScatterTableKernel_deadbeef_418;
extern BSTScatterTableSentinel BSTScatterTableKernel_deadbeef_419;
extern BSTScatterTableSentinel BSTScatterTableKernel_deadbeef_420;
extern BSTScatterTableSentinel BSTScatterTableKernel_deadbeef_421;
extern BSTScatterTableSentinel BSTScatterTableKernel_deadbeef_422;

template <> inline const BSTScatterTableSentinel* BSTScatterTableEndMarker<BSFixedString, BSTSmartPointer<BSScript::ObjectTypeInfo> >::Get() { return &BSTScatterTableKernel_deadbeef_414; }
template <> inline const BSTScatterTableSentinel* BSTScatterTableEndMarker<BSFixedString, BSTSmartPointer<BSScript::StructTypeInfo> >::Get() { return &BSTScatterTableKernel_deadbeef_415; }
template <> inline const BSTScatterTableSentinel* BSTScatterTableEndMarker<unsigned int, BSFixedString>::Get() { return &BSTScatterTableKernel_deadbeef_45; }
template <> inline const BSTScatterTableSentinel* BSTScatterTableEndMarker<BSFixedString, unsigned int>::Get() { return &BSTScatterTableKernel_deadbeef_360; }
template <> inline const BSTScatterTableSentinel* BSTScatterTableEndMarker<unsigned int, BSTSmartPointer<BSScript::Stack> >::Get() { return &BSTScatterTableKernel_deadbeef_416; }
template <> inline const BSTScatterTableSentinel* BSTScatterTableEndMarker<unsigned __int64, BSTSmallSharedArray<BSScript::Internal::AttachedScript> >::Get() { return &BSTScatterTableKernel_deadbeef_417; }
template <> inline const BSTScatterTableSentinel* BSTScatterTableEndMarker<unsigned __int64, BSTSmartPointer<BSScript::Object> >::Get() { return &BSTScatterTableKernel_deadbeef_418; }
template <> inline const BSTScatterTableSentinel* BSTScatterTableEndMarker<unsigned __int64, unsigned __int64>::Get() { return &BSTScatterTableKernel_deadbeef_419; }
template <> inline const BSTScatterTableSentinel* BSTScatterTableEndMarker<unsigned __int64, BSTSmartPointer<BSScript::Struct> >::Get() { return &BSTScatterTableKernel_deadbeef_420; }
template <> inline const BSTScatterTableSentinel* BSTScatterTableEndMarker<unsigned __int64, BSScript::Internal::VirtualMachine::LoadedArrayEntry>::Get() { return &BSTScatterTableKernel_deadbeef_421; }
template <> inline const BSTScatterTableSentinel* BSTScatterTableEndMarker<unsigned __int64, BSTSmartPointer<BSScript::Internal::EventRelay> >::Get() { return &BSTScatterTableKernel_deadbeef_422; }

// src: PC_PDB_2019 0x142730b50
BSScript::Internal::VirtualMachine::VirtualMachine(ErrorLogger& arkErrorLogger, IMemoryPagePolicy& arkMemoryPagePolicy,
                                                   IObjectHandlePolicy& arkHandlePolicy, ObjectBindPolicy& arkObjectBindPolicy,
                                                   IClientVM& arkClientVM,
                                                   IStackCallbackSaveInterface& arkStackCallbackSaveInterface,
                                                   IProfilePolicy* apProfilePolicy, ISavePatcherInterface& arkSavePatcherInterface)
    : rkErrorLogger(arkErrorLogger),
      rkMemoryPagePolicy(arkMemoryPagePolicy),
      rkHandlePolicy(arkHandlePolicy),
      rkObjectBindPolicy(arkObjectBindPolicy),
      rkClientVM(arkClientVM),
      rkStackCallbackSaveInterface(arkStackCallbackSaveInterface),
      pProfilePolicy(apProfilePolicy),
      rkSavePatcherInterface(arkSavePatcherInterface),
      kLinker(arkErrorLogger, kObjectTypeMap, kStructTypeMap),
      kFuncMsgQueue(&kFuncMsgPool),
      VMTaskA(128),
      uiWaitingFunctionMessages(0),
      bOverstressed(false),
      bInitialized(false),
      pStacksToResume(&kSuspendQueue1),
      pStacksToResumeOverflow(&kOverflowSuspendArray1),
      pStacksToSuspend(&kSuspendQueue2),
      pStacksToSuspendOverflow(&kOverflowSuspendArray2),
      uiNextStackID(0),
      uiFrozenStackCount(0),
      eFreezeState(kNotFrozen),
      uiNextObjectToClean(0),
      NextAttachedObjToClean(arkHandlePolicy.EmptyHandle()),
      uiNextStructToClean(0),
      uiNextArrayToClean(0),
      uiSaveObjectCount(0),
      uiSaveStructCount(0),
      uiSaveArrayCount(0),
      kWritableStringTable(kStringIndex32)
{
    rkObjectBindPolicy.pVM = this;
    rkObjectBindPolicy.pBindInterface = this;
    kLinker.pVM = this;
    RegisterObjectType(static_cast<unsigned int>(-1), sBaseObjectNameC_BSScriptInternalVirtualMachine.QString());
}
}   // namespace ns_BSScript_Internal_VirtualMachine_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142749820
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_Internal_VirtualMachine_LoadFuncMsgQueue {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142749820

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

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* pData;
};

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void V08();
    virtual void V10();
    virtual void V18();
    virtual int Read(uint64_t auiNumBytes, void* apBuffer) const;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    void Add(const T& arItem)
    {
        uint32_t uiIndex;
        {
            BSTArrayAllocatorFunctor<A> kFunctor(this);
            uiIndex = AddUninitialized(kFunctor, A::capacity, sizeof(T));
        }
        if (uiIndex != (uint32_t)-1)
            new (&((T*)A::data)[uiIndex]) T(arItem);
    }
};

namespace BSScript {
class Stack {
public:
    ~Stack();
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    uint32_t uiRefCount;
};

class IFunction {
public:
    virtual ~IFunction();
    uint32_t uiRefCount;   // 08
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
};

class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void V008();
    virtual void V010();
    virtual void V018();
    virtual void V020();
    virtual void V028();
    virtual void V030();
    virtual void V038();
    virtual void V040();
    virtual void V048();
    virtual void V050();
    virtual void V058();
    virtual void V060();
    virtual void V068();
    virtual void V070();
    virtual void V078();
    virtual void V080();
    virtual void V088();
    virtual void V090();
    virtual void V098();
    virtual void V0A0();
    virtual void V0A8();
    virtual void V0B0();
    virtual void V0B8();
    virtual void V0C0();
    virtual void V0C8();
    virtual void V0D0();
    virtual void V0D8();
    virtual void V0E0();
    virtual void V0E8();
    virtual void V0F0();
    virtual void V0F8();
    virtual void V100();
    virtual void V108();
    virtual void V110();
    virtual void V118();
    virtual void V120();
    virtual void V128();
    virtual void V130();
    virtual void V138();
    virtual void V140();
    virtual void V148();
    virtual void V150();
    virtual void V158();
    virtual void V160();
    virtual void V168();
    virtual void V170();
    virtual void V178();
    virtual void V180();
    virtual void V188();
    virtual void V190();
    virtual void V198();
    virtual void V1A0();
    virtual void V1A8();
    virtual void V1B0();
    virtual void V1B8();
    virtual void V1C0();
    virtual void V1C8();
    virtual void V1D0();
    virtual void V1D8();
    virtual void V1E0();
    virtual void TraceErrorSlot(const ICachedErrorMessage& akMsg, int aiSeverity);   // 1E8, name guessed  src: reasoned
    char pad08[0x10];
};

namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T aMessage) : kMessage(aMessage) {}
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

    T kMessage;
    BSFixedString kCached;
};

class FunctionMessage {
public:
    FunctionMessage() : eType(0), pStack(0), pFunction(0) {}
    FunctionMessage(const FunctionMessage& arOther) : eType(arOther.eType)
    {
        pStack = arOther.pStack;
        if (pStack)
            _InterlockedIncrement((long*)&pStack->uiRefCount);
        pFunction = arOther.pFunction;
        if (pFunction)
            _InterlockedIncrement((long*)&pFunction->uiRefCount);
    }
    ~FunctionMessage()
    {
        IFunction* pF = pFunction;
        if (pF && _InterlockedExchangeAdd((long*)&pF->uiRefCount, -1) - 1 == 0)
            delete pF;
        Stack* pS = pStack;
        if (pS && !_InterlockedDecrement((long*)&pS->uiRefCount))
            delete pS;
    }

    bool ReadMessage(const BSStorage& akStorage, const IVMSaveLoadInterface& akSaveLoad, IVirtualMachine& arVM,
                     bool& arbValid);

    uint32_t eType;
    Stack* pStack;
    IFunction* pFunction;
};

template <class T>
class BSTCommonLLMessageQueue {
public:
    virtual ~BSTCommonLLMessageQueue();
    virtual bool TryPush(const T& akMessage);   // slot name guessed  src: reasoned
};

class VirtualMachine : public IVirtualMachine, public IVMSaveLoadInterface {
public:
    bool LoadFuncMsgQueue(const BSStorage& akStorage, bool& arbDataValid);

    char pad020[0x8260 - 0x20];
    BSTCommonLLMessageQueue<FunctionMessage> kFuncMsgQueue;                                   // 8260
    char pad8268[0x8288 - 0x8268];
    BSTArray<FunctionMessage, BSTArrayHeapAllocator> kOverflowFuncMsgArray;  // 8288
    char pad82A0[0x82b8 - 0x82a0];
    uint32_t uiWaitingFunctionMessages;                                       // 82B8
};
}
}

extern const char string_3315[];

bool BSScript::Internal::VirtualMachine::LoadFuncMsgQueue(const BSStorage& akStorage, bool& arbDataValid)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(18), false, 0, 0);
    uint32_t uiNumMsgs = 0;
    __declspec(align(8)) uint32_t uiValue;
    int iError = akStorage.Read(sizeof(uiValue), &uiValue);
    if (iError == 0)
        uiNumMsgs = uiValue;
    bool bResult = iError == 0;
    FunctionMessage kcurMsg;
    for (uint32_t i = 0; i < uiNumMsgs && bResult; ++i) {
        bool bmsgValid = true;
        bResult = kcurMsg.ReadMessage(akStorage, *static_cast<IVMSaveLoadInterface*>(this), *this, bmsgValid);
        if (bResult && bmsgValid) {
            if (!kFuncMsgQueue.TryPush(kcurMsg))
                kOverflowFuncMsgArray.Add(kcurMsg);
            ++uiWaitingFunctionMessages;
        } else {
            TraceErrorSlot(CachedErrorMessageImpl<const char*>(string_3315), 2);
            arbDataValid = false;
        }
    }
    return bResult;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_LoadFuncMsgQueue
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14274a0c0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_Internal_VirtualMachine_LoadPendingLatentReturns {
#define BSTARRAY_SPECIAL_MEMBERS

extern "C" {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_86ddea8a_vftable;
void BSFixedString_ctor_void(BSFixedString* apThis);
void BSFixedString_dtor(BSFixedString* apThis);
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSScript_ICachedErrorMessage_dtor(void* apThis);
}

namespace BSStorageDefs {
enum ErrorCode {
    kNoError = 0
};
class StreamBuffer;
}

class BSIntrusiveRefCounted {
public:
    volatile long uiRefCount;
};

class BSStorage {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const = 0;
    virtual uint64_t GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(uint64_t aOffset, int aMode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(uint64_t auiSize, void* apData) const = 0;

    template <class T>
    bool Read(T& arValue) const {
        __declspec(align(8)) T kTemp;
        BSStorageDefs::ErrorCode eErr = Read(sizeof(T), &kTemp);
        if (eErr == BSStorageDefs::kNoError) {
            arValue = kTemp;
        }
        return eErr == BSStorageDefs::kNoError;
    }

    BSIntrusiveRefCounted kRefCount;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool bUseStreamBuffer;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray();

    uint32_t Add(const T& arItem) {
        uint32_t uiIndex;
        {
            BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
            uiIndex = this->AddUninitialized(kFunctor, this->capacity, sizeof(T));
        }
        if (uiIndex != 0xFFFFFFFF) {
            T* pSlot = reinterpret_cast<T*>(this->data) + uiIndex;
            if (pSlot) {
                *pSlot = arItem;
            }
        }
        return uiIndex;
    }
};

namespace BSScript {

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
};

class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& akMessage, ErrorLogger::Severity aeSeverity) const = 0;

    uint64_t uiRefCount;
};

class IVMObjectBindInterface {
public:
    virtual ~IVMObjectBindInterface();
};

class IVMDebugInterface {
public:
    virtual ~IVMDebugInterface();
};

class Variable {
public:
    struct TypeInfo {
        TypeInfo() : data(0) {
            rawType = 0;
        }
        union {
            uint64_t data;
            uint32_t rawType;
        };
    };

    Variable() : varType(), value(0) {}

    Variable(const Variable& arOther) : varType(), value(0) {
        Assign(arOther);
    }

    ~Variable() {
        Cleanup();
    }

    void Swap(Variable& arOther) {
        TypeInfo kType = varType;
        varType = arOther.varType;
        arOther.varType = kType;
        uint64_t uiVal = value;
        value = arOther.value;
        arOther.value = uiVal;
    }

    void SetNone() {
        Variable kTemp;
        kTemp.Swap(*this);
    }

    bool ReadVariable(const BSStorage& akStorage, const IVMSaveLoadInterface& akSaveLoad, IVirtualMachine& akVM, bool& arbValid);

private:
    void Cleanup();
    void Assign(const Variable& arOther);

public:
    TypeInfo varType;
    uint64_t value;
};

namespace Internal {

struct CachedErrorMessageRaw {
    void* vftable;
    const uint32_t* pCapture;
    BSFixedString kCachedMsg;
};

class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface, public IVMDebugInterface {
public:
    struct PendingLatentReturn {
        static void* operator new(size_t auiSize) {
            return MemoryManager::Instance().Allocate(auiSize, 0, false);
        }

        PendingLatentReturn(uint32_t auiStackID, const Variable& arReturnVal)
            : uiStackID(auiStackID), kReturnVal(arReturnVal) {}

        uint32_t uiStackID;
        Variable kReturnVal;
    };

    uint64_t kStatsEventSource[11];
    uint64_t kFieldsBeforeLatent[6058];
    BSTArray<PendingLatentReturn*> PendingLatentReturns;

private:
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& akMessage, ErrorLogger::Severity aeSeverity) const {}
    bool LoadPendingLatentReturns(BSStorage const& aStorage, bool& arDataValid);
};

} // namespace Internal
} // namespace BSScript

struct AutoMemoryContext {
    AutoMemoryContext(uint32_t auiContext) : uiPrevContext(etMemContextS_2) {
        etMemContextS_2 = auiContext;
    }
    ~AutoMemoryContext() {
        etMemContextS_2 = uiPrevContext;
    }
    uint32_t uiPrevContext;
};

// src: PC_PDB_2019 0x14274a0c0
bool BSScript::Internal::VirtualMachine::LoadPendingLatentReturns(BSStorage const& aStorage, bool& arDataValid) {
    uint32_t uiCount = 0;
    bool bSuccess = aStorage.Read(uiCount);
    AutoMemoryContext kMemContext(0x12);

    for (uint32_t i = 0; bSuccess && i < uiCount; ++i) {
        uint32_t uiStackID = 0;
        bool bReadID = aStorage.Read(uiStackID);
        Variable latentReturnVal;
        bool varValid = false;
        if (bReadID && latentReturnVal.ReadVariable(aStorage, *this, *this, varValid)) {
            bSuccess = true;
            if (!varValid) {
                const uint32_t uiFailedStackID = uiStackID;
                CachedErrorMessageRaw kErrorMsg;
                BSScript_ICachedErrorMessage_ctor(&kErrorMsg);
                kErrorMsg.vftable = &BSScript_Internal_CachedErrorMessageImpl_lambda_86ddea8a_vftable;
                kErrorMsg.pCapture = &uiFailedStackID;
                BSFixedString_ctor_void(&kErrorMsg.kCachedMsg);
                PostCachedErrorToLogger(*reinterpret_cast<const ICachedErrorMessage*>(&kErrorMsg), ErrorLogger::kError);
                BSFixedString_dtor(&kErrorMsg.kCachedMsg);
                BSScript_ICachedErrorMessage_dtor(&kErrorMsg);
                latentReturnVal.SetNone();
            }
            PendingLatentReturn* pReturn = new PendingLatentReturn(uiStackID, latentReturnVal);
            PendingLatentReturns.Add(pReturn);
        } else {
            bSuccess = false;
        }
        arDataValid = arDataValid && varValid;
    }

    return bSuccess;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_LoadPendingLatentReturns
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14274b7a0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_Internal_BuildChildReferenceFunctor_AddToParentNode {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& aString);
    ~BSFixedString();

    bool operator==(const BSFixedString& aString) const { return pData == aString.pData; }

    BSStringPool::Entry* pData;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, uint64_t auiData, unsigned int auiSeed);
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr) { _InterlockedIncrement(&apPtr->uiRefCount); }
    static __forceinline void Release(T* apPtr)
    {
        if (_InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager<T>::Release(pObject);
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (aRhs.pPtr != pPtr)
        {
            T* pOld = pPtr;
            T* pNew = aRhs.pPtr;
            if (pNew)
                RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(BSTSmartPointer&& aRhs)
    {
        if (pPtr != aRhs.pPtr)
        {
            T* pOld = pPtr;
            pPtr = aRhs.pPtr;
            aRhs.pPtr = pOld;
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray();

    unsigned int Add(const T& aItem);
};

// Scatter table (hash map) templates, as the game's symbol names spell them.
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
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <> struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<uint64_t>(akKey.pData), 0);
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
    struct NoOpPreviousValueFunctor {};

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& akKey,
               const typename Traits::value_type& akValue, F& afPrevious);

    const entry_type* GetAt(const entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& akKey) const
    {
        const entry_type* pFound = 0;
        if (apEntries)
        {
            const entry_type* pEntry = &apEntries[auiHash & (this->uiSize - 1)];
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

    template <class V>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& akKey, V& arValue) const
    {
        const entry_type* pEntry = GetAt(apEntries, auiHash, akKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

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

protected:
    bool GetAtImpl(const typename Traits::key_type& akKey, typename Traits::value_type& arValue) const
    {
        return BSTScatterTableKernel<Traits>::GetAt(pTable, this->hash_policy_type::operator()(akKey), akKey, arValue);
    }

    bool SetAtImpl(const typename Traits::key_type& akKey, const typename Traits::value_type& akValue)
    {
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kPrevious;
        return SetAtImpl(akKey, akValue, kPrevious);
    }

    template <class F>
    bool SetAtImpl(const typename Traits::key_type& akKey, const typename Traits::value_type& akValue, F& kPrevious)
    {
        const unsigned int uiHash = this->hash_policy_type::operator()(akKey);
        while (!BSTScatterTableKernel<Traits>::SetAt(pTable, uiHash, akKey, akValue, kPrevious))
            Rehash();
        return true;
    }

private:
    void Rehash();

public:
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
struct BSTHashMapTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef typename Table<K, V>::type table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    bool GetAt(const typename Traits::key_type& akKey, typename Traits::value_type& arValue) const
    {
        return this->GetAtImpl(akKey, arValue);
    }

    bool SetAt(const typename Traits::key_type& akKey, const typename Traits::value_type& akValue)
    {
        return this->SetAtImpl(akKey, akValue);
    }
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, Table> >
{
};

struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    long uiRefCount;
};

namespace BSScript
{
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();

        long uiRefCount;
        BSFixedString sName;                                // name guessed
        BSTSmartPointer<ObjectTypeInfo> spParentTypeInfo;   // name guessed
    };

    namespace Internal
    {
        namespace
        {
            class ScriptNode : public BSIntrusiveRefCounted
            {
            public:
                ScriptNode(const BSFixedString& asName) : sName(asName) {}
                ~ScriptNode();

                static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
                static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

                BSFixedString sName;                                                                // name guessed
                BSTArray<BSTSmartPointer<ScriptNode>, BSTArrayHeapAllocator> kChildren;           // name guessed
            };

            class BuildChildReferenceFunctor
            {
            private:
                void AddToParentNode(const BSTSmartPointer<ScriptNode>& apNode,
                                     const BSTSmartPointer<ObjectTypeInfo>& apObjType);

                BSTHashMap<BSFixedString, BSTSmartPointer<ScriptNode>, BSTDefaultScatterTable>& rkNodeMap;   // name guessed
            };

            // src: PC_PDB_2019 0x14274b7a0
            void BuildChildReferenceFunctor::AddToParentNode(const BSTSmartPointer<ScriptNode>& apNode,
                                                             const BSTSmartPointer<ObjectTypeInfo>& apObjType)
            {
                BSTSmartPointer<ObjectTypeInfo> pparentType;
                pparentType = apObjType->spParentTypeInfo;
                if (pparentType)
                {
                    BSTSmartPointer<ScriptNode> pparentNode;
                    if (!rkNodeMap.GetAt(pparentType->sName, pparentNode) || !pparentNode)
                    {
                        pparentNode = BSTSmartPointer<ScriptNode>(new ScriptNode(pparentType->sName));
                        rkNodeMap.SetAt(pparentType->sName, pparentNode);
                        AddToParentNode(pparentNode, pparentType);
                    }
                    pparentNode->kChildren.Add(apNode);
                }
            }
        }
    }
}
}   // namespace ns_BSScript_Internal_BuildChildReferenceFunctor_AddToParentNode
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14274ead0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_ConditionalRemove_BSScript_Internal_DeadlockedStacksCollectionFunctor_bool {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSScript
{
    // src: PC_PDB_2019 (layout)
    class Stack
    {
    public:
        ~Stack() throw();

        long uiRefCount;             // +0x00
        unsigned char pad04[0x64];
        unsigned int eState;         // +0x68
        unsigned char pad6C[0x14];
        unsigned int uiStackID;      // +0x80
    };

    namespace Internal
    {
        class IFuncCallQuery
        {
        public:
            virtual ~IFuncCallQuery() throw();

            long uiRefCount;         // +0x08
        };
    }
}

class StackPointer
{
public:
    StackPointer(const StackPointer& arOther) throw() : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            _InterlockedIncrement(&arOther.pPtr->uiRefCount);
    }

    ~StackPointer() throw()
    {
        BSScript::Stack* pOld = pPtr;
        if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
        {
            pOld->~Stack();
            MemoryManager::Instance().Deallocate(pOld, false);
        }
    }

    BSScript::Stack* pPtr;
};

class FuncCallQueryPointer
{
public:
    FuncCallQueryPointer(const FuncCallQueryPointer& arOther) throw() : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            _InterlockedIncrement(&arOther.pPtr->uiRefCount);
    }

    ~FuncCallQueryPointer() throw()
    {
        BSScript::Internal::IFuncCallQuery* pOld = pPtr;
        if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
            delete pOld;
    }

    BSScript::Internal::IFuncCallQuery* pPtr;
};

namespace BSScript
{
    namespace Internal
    {
        struct SuspendedStack
        {
            __forceinline ~SuspendedStack() throw() {}
            StackPointer spStack;                    // +0x00
            FuncCallQueryPointer spFuncCallQuery;    // +0x08
        };

        struct StackIDSetNode
        {
            unsigned int Entries[8];                 // +0x00
            StackIDSetNode* pNodes[9];               // +0x20
            unsigned int uiUsedEntries;              // +0x68
        };

        // BSTScrapSet<unsigned int>
        struct StackIDSet
        {
            __forceinline bool Find(unsigned int auiID) const throw()
            {
                const StackIDSetNode* pNode = pRoot;
                while (pNode)
                {
                    unsigned int uiLow = 0;
                    const unsigned int uiUsed = pNode->uiUsedEntries;
                    unsigned int uiHigh = uiUsed;
                    while (uiLow < uiHigh)
                    {
                        unsigned int uiMid = (uiLow + uiHigh) >> 1;
                        if (auiID <= pNode->Entries[uiMid])
                            uiHigh = uiMid;
                        else
                            uiLow = uiMid + 1;
                    }
                    if (uiHigh < uiUsed && pNode->Entries[uiHigh] == auiID)
                        return true;
                    pNode = pNode->pNodes[uiHigh];
                }
                return false;
            }

            void* pScrapHeap;                        // +0x00
            unsigned int uiActiveEntry;              // +0x08
            unsigned int uiAllocatedSize;            // +0x0C
            StackIDSetNode* pRoot;                   // +0x10
            StackIDSetNode* pAvailNodes;             // +0x18
        };
    }
}

namespace BSContainer { enum ForEachResult { Stop, Continue, SkipChildren }; }

template<class T> class BSTArrayConstIterator {
public:
    const T* pCurrent;
    ~BSTArrayConstIterator() {}
    explicit BSTArrayConstIterator(const T* p) : pCurrent(p) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& other) : pCurrent(other.pCurrent) {}
    bool operator!=(const BSTArrayConstIterator& other) const { return pCurrent != other.pCurrent; }
};

template<class T> class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    ~BSTArrayIterator() {}
    explicit BSTArrayIterator(T* p) : BSTArrayConstIterator<T>(p) {}
    BSTArrayIterator(const BSTArrayIterator& other) : BSTArrayConstIterator<T>(other) {}
    const BSTArrayIterator& operator=(const BSTArrayIterator& other) {
        this->pCurrent = other.pCurrent;
        return *this;
    }
    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++() { ++this->pCurrent; return *this; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* buffer() { return static_cast<T*>(this->data); }
    T* QData() throw() { return static_cast<T*>(this->data); }
    iterator at(unsigned index) {
        if (size == 0)
            return iterator(0);
        return iterator(buffer() + index);
    }
    iterator begin() { return iterator(size == 0 ? 0 : buffer()); }
    iterator end() { return iterator(size == 0 ? 0 : buffer() + size); }

    __forceinline unsigned int Add(const T& arItem) throw()
    {
        unsigned int uiIndex;
        {
            BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
            uiIndex = AddUninitialized(kFunctor, this->capacity, sizeof(T));
        }
        if (uiIndex != (unsigned int)-1)
            new (QData() + uiIndex) T(arItem);
        return uiIndex;
    }

    void Remove(unsigned index, unsigned count);
    __forceinline iterator RemoveAt(iterator pos) {
        unsigned index = static_cast<unsigned>(pos.pCurrent - buffer());
        Remove(index, 1);
        return at(index);
    }
    __forceinline iterator RemoveFast(iterator pos) {
        unsigned index = static_cast<unsigned>(pos.pCurrent - buffer());
        unsigned tail = size - index - 1;
        unsigned count = tail < 1 ? tail : 1;
        buffer()[index].~T();
        MoveItems(data, index, size - count, count, sizeof(T));
        --size;
        return at(index);
    }
    template<class Predicate> void ConditionalRemove(Predicate&, bool);
};

namespace BSScript
{
    namespace Internal
    {
        struct DeadlockedStacksCollectionFunctor
        {
            __forceinline BSContainer::ForEachResult operator()(SuspendedStack& arStack, bool& abRemove) throw()
            {
                Stack* pStack = arStack.spStack.pPtr;
                if (pStack && pPotentiallyDeadlockedStacks->Find(pStack->uiStackID) && pStack->eState != 0)
                {
                    kDeadlockedStacks.Add(arStack);
                    abRemove = true;
                }
                return BSContainer::Continue;
            }

            const StackIDSet* pPotentiallyDeadlockedStacks;                     // +0x00
            BSTArray<SuspendedStack, BSScrapArrayAllocator> kDeadlockedStacks;  // +0x08
        };
    }
}

typedef BSTArray<BSScript::Internal::SuspendedStack, BSTArrayHeapAllocator> SuspendedStackArray;

// src: PC_PDB_2019 0x14274ead0
template<> template<>
void SuspendedStackArray::ConditionalRemove(BSScript::Internal::DeadlockedStacksCollectionFunctor& aFunctor, bool abRemoveFast) {
    iterator curr = begin();
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (result == BSContainer::Continue && curr != end()) {
        bool remove = false;
        result = aFunctor(*curr, remove);
        if (remove) {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = RemoveAt(curr);
        } else {
            ++curr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_BSScript_Internal_DeadlockedStacksCollectionFunctor_bool
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14275cb80
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_Internal_ScriptNode_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

class BSFixedString {
public:
    const char* pData;
    ~BSFixedString();
};

extern void BSTSmartPointerIntrusiveRefCount_BSScript_Internal_ScriptNode_Release(void* apObject);

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apObject) {
        BSTSmartPointerIntrusiveRefCount_BSScript_Internal_ScriptNode_Release(apObject);
    }
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;

    ~BSTSmartPointer() {
        RefCount<T>::Release(pObject);
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        T* p = static_cast<T*>(this->data);
        if (p) {
            uint32_t count = this->size;
            if (count) {
                uint64_t remaining = count;
                do {
                    p->~T();
                    ++p;
                } while (--remaining);
            }
            this->Deallocate();
            this->size = 0;
        }
    }
};

namespace BSScript {
namespace Internal {
namespace {

struct ScriptNode {
    uint32_t uiRefCount;
    BSFixedString Name;
    BSTArray<BSTSmartPointer<ScriptNode> > Children;

    ~ScriptNode();
};

// src: PC_PDB_2019 0x14275cb80
ScriptNode::~ScriptNode() {}

}
}
}
}   // namespace ns_BSScript_Internal_ScriptNode_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
