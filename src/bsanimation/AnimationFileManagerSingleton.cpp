// Functions of bsanimation/AnimationFileManagerSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include <cstdint>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x1416a65b0
namespace ns_AnimationFileManagerSingleton_ctor {
// src: RTTI / symbols in the executable
extern "C" bool BSTArrayBase_SetAllocSize(void* self, const void* functor, uint32_t a, uint32_t b, uint32_t c);
extern uint8_t IAnimationClipLoaderSingleton_vftable[];
extern uint8_t AnimationFileManagerSingleton_vftable[];
extern uint8_t BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern void*   BSTSingletonSDMBase_pinstanceS_89;
extern uint8_t WaitingForEventSendAS_iSize[];
extern uint8_t WaitingForEventSendAS[];
extern uint32_t uiMaxExpectedLoadedIdlesSC;
extern uint32_t WaitingForEventSendAS_iAllocSize;

struct Functor
{
    void* vptr;
    void* data;
};
struct Mgr
{
    void* vptr;
    char  pad[0x40];
};

Mgr* AnimationFileManagerSingleton_ctor(Mgr* self)
{
    self->vptr = (void*)IAnimationClipLoaderSingleton_vftable;
    char* p = (char*)self + 8;
    if (p)
        BSTSingletonSDMBase_pinstanceS_89 = p - 8;
    else
        BSTSingletonSDMBase_pinstanceS_89 = 0;
    self->vptr = (void*)AnimationFileManagerSingleton_vftable;
    Functor f;
    f.vptr = (void*)BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    f.data = (void*)WaitingForEventSendAS;
    BSTArrayBase_SetAllocSize((void*)WaitingForEventSendAS_iSize, &f, WaitingForEventSendAS_iAllocSize, uiMaxExpectedLoadedIdlesSC, 0x28);
    return self;
}
}   // namespace ns_AnimationFileManagerSingleton_ctor

// @f4 0x1416a6660
namespace ns_AnimationFileManagerSingleton_KillSDM {
// The global array block and its element count.  src: reasoned names
extern "C" uint8_t WaitingForEventSendAS[];
extern "C" uint32_t WaitingForEventSendAS_iSize;

// The other singletons cleared by the teardown.  src: reasoned names
extern "C" void* BSTSingletonSDMBase_pinstanceS_89;
extern "C" uint64_t IAnimationClipLoaderSingleton_pInstance;

// Destroys one array element.  src: traced callee
extern "C" void LoadingIdleAnimData_dtor(void* element);

// Tears down the second singleton.  src: traced callee
extern "C" void ClearIdleArrays_void();

// One array element.  src: reasoned name
struct Element {
    uint8_t data[0x28];
};

// Destroys the element array, frees its block and clears the global singletons.
// src: reasoned name
void AnimationFileManagerSingleton_KillSDM()
{
    void* data = *(void**)WaitingForEventSendAS;
    if (data != NULL) {
        uint32_t count = WaitingForEventSendAS_iSize;
        if (count != 0) {
            Element* element = (Element*)data;
            uint64_t remaining = count;
            do {
                LoadingIdleAnimData_dtor(element);
                element = (Element*)((char*)element + sizeof(Element));
            } while (--remaining != 0);
        }
        ((BSTArrayHeapAllocator*)WaitingForEventSendAS)->Deallocate();
        WaitingForEventSendAS_iSize = 0;
    }

    ClearIdleArrays_void();

    IAnimationClipLoaderSingleton_pInstance = 0;
    if (BSTSingletonSDMBase_pinstanceS_89 != NULL) {
        ((void (*)(void*, int32_t))(*(void***)BSTSingletonSDMBase_pinstanceS_89)[0])(
            BSTSingletonSDMBase_pinstanceS_89, 0);
        BSTSingletonSDMBase_pinstanceS_89 = NULL;
    }
}
}   // namespace ns_AnimationFileManagerSingleton_KillSDM

// @f4 0x1416a66f0
namespace ns_AnimationFileManagerSingleton_RequestIdles {
class BSFixedString {
public:
  const char *data;
  BSFixedString(const BSFixedString &aRhs) throw();
};
class BSReadWriteLock {
public:
  void LockForWrite() throw();
  void UnlockWrite() throw();
};
namespace BSResource {
struct EntryBase;
class EntryDBBaseUtil {
public:
  static bool ReleaseEntryAction(EntryBase *apEntry) throw();
};
}
struct IdleEntryQueue {
  char pad[0x18];
};
extern void BSResource_EntryQueue_Push_BGSAIWorldLocation_3(IdleEntryQueue *self, BSResource::EntryBase *apEntry) throw();
struct IdleEntryDB {
  char pad[0x22700];
  struct {
    IdleEntryQueue Buckets[32];
    volatile unsigned int uiStep;
    void Push(BSResource::EntryBase *apEntry, unsigned int auiStepDelay) throw() {
      auiStepDelay += uiStep;
      auiStepDelay &= 31;
      BSResource_EntryQueue_Push_BGSAIWorldLocation_3(&Buckets[auiStepDelay], apEntry);
    }
  } ReleaseQueueData;
};
extern IdleEntryDB *BSTSingletonSDMBase_pinstanceS;
struct IdleHandle {
  BSResource::EntryBase *pEntry;
  IdleHandle() throw() : pEntry(0) {}
  IdleHandle(IdleHandle &arRhs) throw() : pEntry(arRhs.Release()) {}
  BSResource::EntryBase *Release() throw() {
    BSResource::EntryBase *entry = pEntry;
    pEntry = 0;
    return entry;
  }
  ~IdleHandle() throw() {
    if (pEntry) {
      BSResource::EntryBase *entry = pEntry;
      IdleEntryDB *db = BSTSingletonSDMBase_pinstanceS;
      if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(entry))
        db->ReleaseQueueData.Push(entry, 31);
    }
  }
};
extern bool LoadIdle_AnimationFileManagerSingleton(const BSFixedString &arAnimationFilename,
                          IdleHandle &arHandle) throw();
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer(const BSTSmartPointer &o) throw() : ptr(o.ptr) {
    if (o.ptr)
      _InterlockedIncrement(&o.ptr->refCount);
  }
};
class BShkbAnimationGraph {
public:
  void *vtbl;
  volatile long refCount;
};
class BSAnimationGraphManager {
public:
  void *vtbl;
  volatile long refCount;
};
struct LoadingIdleAnimData {
  BSFixedString EventName;
  BSFixedString AnimationFilename;
  IdleHandle Handle;
  BSTSmartPointer<BShkbAnimationGraph> spAnimGraph;
  BSTSmartPointer<BSAnimationGraphManager> spManager;
  LoadingIdleAnimData(const BSFixedString &arEventName,
                      const BSFixedString &arAnimationFilename,
                      IdleHandle &arHandle,
                      const BSTSmartPointer<BShkbAnimationGraph> &aspGraph,
                      const BSTSmartPointer<BSAnimationGraphManager> &aspManager) throw()
      : EventName(arEventName), AnimationFilename(arAnimationFilename),
        Handle(arHandle), spAnimGraph(aspGraph), spManager(aspManager) {}
};
struct LoadingIdleArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase base;
};
struct IdleArrayFunctor {
  const void *const *vtable;
  BSTArrayHeapAllocator *allocator;
};
extern unsigned int BSTArrayBase_AddUninitialized(BSTArrayBase *self, IdleArrayFunctor *arFunctor,
                                  unsigned int auiAllocSize,
                                  unsigned int auiElemSize) throw();
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern __declspec(thread) unsigned etMemContextS_2;
extern BSReadWriteLock LoadedIdleLock_2;
extern LoadingIdleArray LoadingQueue;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned category) throw() : previous(etMemContextS_2) {
    etMemContextS_2 = category;
  }
  ~MemoryContext() throw() { etMemContextS_2 = previous; }
};
class AnimationFileManagerSingleton {
public:
  bool RequestIdles(const BSFixedString &arEventName,
                    const BSTSmartPointer<BShkbAnimationGraph> &aspAnimationGraph,
                    const BSFixedString &arAnimationFilename,
                    const BSTSmartPointer<BSAnimationGraphManager> &aspManager);
};
// src: PC_PDB_2019 0x1416a66f0
bool AnimationFileManagerSingleton::RequestIdles(
    const BSFixedString &arEventName,
    const BSTSmartPointer<BShkbAnimationGraph> &aspAnimationGraph,
    const BSFixedString &arAnimationFilename,
    const BSTSmartPointer<BSAnimationGraphManager> &aspManager) {
  bool result = false;
  IdleHandle tempHandle;
  if (LoadIdle_AnimationFileManagerSingleton(arAnimationFilename, tempHandle)) {
    {
    MemoryContext context(0x73);
    LoadedIdleLock_2.LockForWrite();
    IdleArrayFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &LoadingQueue.allocator;
    unsigned int index = BSTArrayBase_AddUninitialized(&LoadingQueue.base, &functor,
        LoadingQueue.allocator.capacity, sizeof(LoadingIdleAnimData));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff)
      new (static_cast<LoadingIdleAnimData *>(LoadingQueue.allocator.data) +
           index) LoadingIdleAnimData(arEventName, arAnimationFilename,
                                      tempHandle, aspAnimationGraph, aspManager);
    LoadedIdleLock_2.UnlockWrite();
    }
    result = true;
  }
  return result;
}
}   // namespace ns_AnimationFileManagerSingleton_RequestIdles

// @f4 0x1416a6890
namespace ns_AnimationFileManagerSingleton_CancelAllLoadingIdlesForGraphManager {
struct SmartPointer {
    void* p;
};

struct LoadingIdleAnimData {
    uint8_t pad0[0x20];
    void* pManager;
};

extern unsigned char LoadedIdleLock_2[];
extern unsigned char LoadingQueue[];
extern LoadingIdleAnimData* WaitingForEventSendAS;
extern uint32_t WaitingForEventSendAS_iSize;

void BSAnimationGraphManager_VisitActiveGraph_lambda_577a9ac9(void*, void**);
void LoadingHandleQueue_PopAllForManager(void*, const SmartPointer*);
void LoadingIdleAnimData_dtor(void*);
void BSReadWriteLock_LockForWrite(void*);
void BSTArrayBase_MoveItems(void*, void*, int, int, int, int);
void BSReadWriteLock_UnlockWrite(void*);

struct AnimationFileManagerSingleton {
    uint8_t pad0[0x10];
    void CancelAllLoadingIdlesForGraphManager(const SmartPointer& aspManagerC);
};

void AnimationFileManagerSingleton::CancelAllLoadingIdlesForGraphManager(const SmartPointer& aspManagerC)
{
    if (aspManagerC.p != 0)
    {
        void* pData;
        BSAnimationGraphManager_VisitActiveGraph_lambda_577a9ac9(aspManagerC.p, &pData);
    }

    BSReadWriteLock_LockForWrite(LoadedIdleLock_2);
    LoadingHandleQueue_PopAllForManager(LoadingQueue, &aspManagerC);

    uint32_t count = WaitingForEventSendAS_iSize;
    uint32_t found = 0xFFFFFFFF;
    uint32_t i = 0;
    if (count != 0)
    {
        void** field = (void**)((uint8_t*)WaitingForEventSendAS + 0x20);
        do
        {
            if (found != 0xFFFFFFFF)
                break;
            if (*field == aspManagerC.p)
                found = i;
            ++i;
            field = (void**)((uint8_t*)field + 0x28);
        } while (i < count);
    }

    if (found != 0xFFFFFFFF)
    {
        uint32_t remaining = count - found;
        uint32_t removeCount = 1;
        LoadingIdleAnimData* item = (LoadingIdleAnimData*)WaitingForEventSendAS + found;
        --remaining;
        if (remaining < removeCount)
            removeCount = remaining;
        else
            removeCount = removeCount;
        LoadingIdleAnimData_dtor(item);
        BSTArrayBase_MoveItems(&WaitingForEventSendAS_iSize, WaitingForEventSendAS, (int)found,
                      (int)(WaitingForEventSendAS_iSize - removeCount), (int)removeCount, 0x28);
        --WaitingForEventSendAS_iSize;
    }

    BSReadWriteLock_UnlockWrite(LoadedIdleLock_2);
}
}   // namespace ns_AnimationFileManagerSingleton_CancelAllLoadingIdlesForGraphManager

// @f4 0x1416a6980
namespace ns_AnimationFileManagerSingleton_ClearAllLoadedIdlesForGraphManager {
uint64_t BSAnimationGraphManager_ForEachAnimationGraph_lambda_1638893e(uint64_t, uint64_t);

uint32_t AnimationFileManagerSingleton_ClearAllLoadedIdlesForGraphManager(uint64_t arg1, uint64_t arg2)
{
    uint8_t outputValue1;
    uint64_t outputValue2;
    outputValue2 = reinterpret_cast<uintptr_t>(&outputValue1);
    outputValue1 = 0;
    BSAnimationGraphManager_ForEachAnimationGraph_lambda_1638893e(arg2, reinterpret_cast<uintptr_t>(&outputValue2));
    const uint8_t value4 = outputValue1;
    return static_cast<uint32_t>(value4);
}
}   // namespace ns_AnimationFileManagerSingleton_ClearAllLoadedIdlesForGraphManager

// @f4 0x1416a69c0
namespace ns_AnimationFileManagerSingleton_ClearAllUnclaimedLoadedIdlesForGraphManager {
extern __declspec(thread) uint32_t etMemContextS_2;

// The scoped memory context: allocations made in its scope are counted under this id.
struct AutoMemContext
{
    explicit AutoMemContext(uint32_t context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~AutoMemContext() { etMemContextS_2 = previous; }

    uint32_t previous;
};

template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer
{
public:
    T* pPtr;
};
class BSAnimationGraphManager;
typedef BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> BSAnimationGraphManagerPtr;

// An idle animation that was loaded for one graph.
struct LoadedIdleAnimData
{
    ~LoadedIdleAnimData();

    const char* name;
    void* animationEntry;
    void* animationBinding;
    uint64_t idleId;   // 0xffffffff: none
    const BSAnimationGraphManager* graph;
};

extern BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator> LoadedHandleAndBindingA_2;   // the loaded idles
extern BSReadWriteLock LoadedIdleLock_2;                                       // guards them

// Removes the loaded idles of the given graph that have no id.
struct lambda_577a9ac94a1d5a35b485a81cc94a044f
{
    void operator()(const BSAnimationGraphManagerPtr& graph) const
    {
        LoadedIdleLock_2.LockForWrite();
        uint32_t index = 0;
        while (index < LoadedHandleAndBindingA_2.size)
        {
            LoadedIdleAnimData* items = static_cast<LoadedIdleAnimData*>(LoadedHandleAndBindingA_2.data);
            if (items[index].graph == graph.pPtr && items[index].idleId == 0xffffffffu)
            {
                items[index].~LoadedIdleAnimData();
                LoadedHandleAndBindingA_2.MoveItems(items, index, index + 1, LoadedHandleAndBindingA_2.size - index - 1, sizeof(LoadedIdleAnimData));
                --LoadedHandleAndBindingA_2.size;
            }
            else
            {
                ++index;
            }
        }
        LoadedIdleLock_2.UnlockWrite();
    }
};

class BSAnimationGraphManager
{
public:
    const BSAnimationGraphManagerPtr* Graphs() const
    {
        return (graphCapacity & 0x80000000) ? reinterpret_cast<const BSAnimationGraphManagerPtr*>(&graphs) : graphs;
    }

    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    uint32_t graphCapacity;   // the top bit: the only graph is stored in place of the pointer
    uint32_t pad44;
    BSAnimationGraphManagerPtr* graphs;
    uint32_t graphCount;
    uint32_t pad54;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    BSSpinLock updateLock;
    void* unkD0;
    uint32_t activeGraph;
};

// BSAnimationGraphManager::VisitActiveGraph for the visitor above, a template instance the game keeps as its own function.
void BSAnimationGraphManager_VisitActiveGraph_lambda_577a9ac9(const BSAnimationGraphManager* manager, const lambda_577a9ac94a1d5a35b485a81cc94a044f& visitor)
{
    AutoMemContext context(0x73);
    BSAutoLock<BSSpinLock> lock(const_cast<BSSpinLock&>(manager->updateLock));
    if (manager->activeGraph < manager->graphCount)
        visitor(manager->Graphs()[manager->activeGraph]);
}

// src: reasoned name (it removes the loaded idles without an id from the active graph)
void RemoveLoadedIdlesWithoutId(void*, const BSAnimationGraphManager* manager)
{
    BSAnimationGraphManager_VisitActiveGraph_lambda_577a9ac9(manager, lambda_577a9ac94a1d5a35b485a81cc94a044f());
}
}   // namespace ns_AnimationFileManagerSingleton_ClearAllUnclaimedLoadedIdlesForGraphManager

// @f4 0x1416a69e0
namespace ns_AnimationFileManagerSingleton_CancelIdle {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct Entry {
    uint8_t unk00[8];
    uint64_t unk08;
    uint8_t unk10[0x10];
    uint64_t unk20;
};

extern "C" BSReadWriteLock LoadedIdleLock_2;
extern "C" Entry* LoadingQueue;
extern "C" uint32_t LoadingQueue_LoadingHandleAndBindingQueue_iSize;
extern "C" void BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_Remove(Entry** arr, uint32_t idx, uint32_t count);

struct Target {
    bool Fn(const uint64_t* a, const uint64_t* b);
};

bool Target::Fn(const uint64_t* a, const uint64_t* b) {
    BSReadWriteLock_LockForWrite(&LoadedIdleLock_2);
    bool found = false;
    uint32_t i = 0;
    do {
        if (i >= LoadingQueue_LoadingHandleAndBindingQueue_iSize) {
            break;
        }
        Entry* e = &LoadingQueue[i];
        if (e->unk20 == *b && e->unk08 == *a) {
            BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_Remove(&LoadingQueue, i, 1);
            found = true;
        }
        ++i;
    } while (!found);
    LoadedIdleLock_2.UnlockWrite();
    return found;
}
}   // namespace ns_AnimationFileManagerSingleton_CancelIdle

// @f4 0x1416a6f90
namespace ns_AnimationFileManagerSingleton_GetBindingForClipGeneratorImpl {
struct Arg1;
struct Arg2;
struct Type2_10;

struct Arg1
{
	char pad00[0x10];
	Type2_10* p10;
};

struct Arg2
{
	char pad00[0x90];
	unsigned __int64 u90;
};

struct Type2_10
{
	char pad00[0x30];
	unsigned __int64 u30;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_100;
unsigned __int64 BShkbAnimationGraphHelpers_GetGraphFromContext(Arg1*);
unsigned int BSBehaviorGraphSwapSingleton_GetClipGeneratorBinding(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int AnimationFileManagerSingleton_GetBindingForClipGeneratorImpl(void*, Arg1* apArg1, Arg2* apArg2)
{
	unsigned __int64 r0 = BShkbAnimationGraphHelpers_GetGraphFromContext(apArg1);
	unsigned __int64 v0 = r0;
	if (v0)
	{
	Type2_10* v1 = apArg1->p10;
	if (v1)
	{
	return BSBehaviorGraphSwapSingleton_GetClipGeneratorBinding(BSTSingletonSDMBase_pinstanceS_100, v0, apArg1->p10->u30, apArg2->u90 & 0xfffffffffffffffe);

	}
	}
	return 0;
}
}   // namespace ns_AnimationFileManagerSingleton_GetBindingForClipGeneratorImpl

// @f4 0x1416a8190
namespace ns_ClearIdleArrays {
struct RWLock_8190 { void LockForWrite(); void UnlockWrite(); uint8_t pad0[0x10]; };
struct LoadingIdleAnimData_8190 { uint8_t pad0[0x28]; };
struct LoadedIdleAnimData_8190 { uint8_t pad0[0x28]; };
struct RefCounted_8190 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    volatile long m_refs;
};
struct EntryQueue_8190 { uint8_t pad0[0x18]; };
struct EntryDB_8190 {
    uint8_t pad0[0x22700];
    EntryQueue_8190 m_queues[32];
    volatile uint32_t m_index;
};

extern "C" RWLock_8190 LoadedIdleLock_2;
extern "C" void* LoadingQueue;
extern "C" uint32_t LoadingQueue_LoadingHandleAndBindingQueue_iSize;
extern "C" void* LoadedHandleAndBindingA_2;
extern "C" uint32_t LoadedHandleAndBindingA_iSize;
extern "C" EntryDB_8190* BSTSingletonSDMBase_pinstanceS;

void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);
void BSTArrayBase_MoveItems(void*, void*, uint32_t, uint32_t, uint32_t, uint32_t);
void BSTArrayHeapAllocator_Deallocate(void*);
void LoadingIdleAnimData_dtor(void*);
void LoadedIdleAnimData_dtor(void*);
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void*);
void BSResource_EntryQueue_Push_BGSAIWorldLocation_3(void*, void*);

// src: PC_PDB_2019 0x1416a8190
void ClearIdleArrays()
{
    BSReadWriteLock_LockForWrite(&LoadedIdleLock_2);
    void* loading = LoadingQueue;
    uint32_t zero = 0;
    if (loading) {
        uint32_t count = LoadingQueue_LoadingHandleAndBindingQueue_iSize;
        if (count) {
            void* cur = loading;
            uint64_t n = count;
            do {
                LoadingIdleAnimData_dtor(cur);
                cur = (uint8_t*)cur + 0x28;
                --n;
            } while (n);
        }
        BSTArrayHeapAllocator_Deallocate(&LoadingQueue);
        LoadingQueue_LoadingHandleAndBindingQueue_iSize = zero;
    }
    while (LoadedHandleAndBindingA_iSize > zero) {
        void* arr = LoadedHandleAndBindingA_2;
        void* entry = *(void**)((uint8_t*)arr + 8);
        if (entry) {
            *(void**)((uint8_t*)arr + 8) = (void*)zero;
            EntryDB_8190* db = BSTSingletonSDMBase_pinstanceS;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
                uint32_t slot = db->m_index + 0x1f;
                slot &= 0x1f;
                BSResource_EntryQueue_Push_BGSAIWorldLocation_3(&db->m_queues[slot], entry);
            }
        }
        void* arr2 = LoadedHandleAndBindingA_2;
        RefCounted_8190* obj = *(RefCounted_8190**)((uint8_t*)arr2 + 0x10);
        if (obj && *(uint16_t*)((uint8_t*)obj + 0xa)) {
            long oldValue;
            long newValue;
            do {
                oldValue = obj->m_refs;
                newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&obj->m_refs, newValue, oldValue) != oldValue);
            if (!(newValue & 0xffff))
                obj->vf3();
        }
        *(void**)((uint8_t*)arr2 + 0x10) = (void*)zero;
        uint32_t count = LoadedHandleAndBindingA_iSize;
        uint32_t moveCount = count;
        --moveCount;
        uint32_t n = 1;
        if (moveCount < n)
            n = moveCount;
        LoadedIdleAnimData_dtor(LoadedHandleAndBindingA_2);
        BSTArrayBase_MoveItems(&LoadedHandleAndBindingA_iSize, LoadedHandleAndBindingA_2, zero, LoadedHandleAndBindingA_iSize - n, n, 0x28);
        --LoadedHandleAndBindingA_iSize;
    }
    BSReadWriteLock_UnlockWrite(&LoadedIdleLock_2);
}
}   // namespace ns_ClearIdleArrays

// @f4 0x1416a8310
namespace ns_LoadIdle {
// src: PC_PDB_2019 0x1416a8310
class FixedLengthMemoryManagementPol;


template <class T, int N, class Policy>
class BSStringT {
public:
    T fixedBuffer[N];   // 0x0
    T* pData;           // 0x108
    uint32_t uiSize;    // 0x110

    explicit BSStringT(const T* apString) : pData(0), uiSize(0) { Set(apString, 0); }
    bool Set(const T* apString, uint64_t aSize);

    uint32_t Length() const {
        uint16_t size = (uint16_t)uiSize;
        if (size == 0xFFFF) {
            return (uint32_t)strlen(pData);
        }
        return size;
    }
    const T* c_str() const { return pData ? pData : ""; }
    void SetAt(uint64_t index, T c) {
        if (pData && index < Length())
            pData[index] = c;
    }
    void SetLast(T c) { SetAt(Length() - 1ULL, c); }
};

namespace BSResource { struct RequestHandle; }

struct AnimationDBArgs {
    void* pLoadArgs;
    BSFixedString dataName;
};

const char* BSFixedString_QString(const BSFixedString* s);
unsigned int BSFixedString_QLength(const BSFixedString* s);
const BSFixedString& BShkbHkxDBUtils_QhkxDBDataName();
void BSFixedString_ctor_BSFixedString(BSFixedString* dst, const BSFixedString& src);
void BSFixedString_dtor(BSFixedString* s);
int BShkbHkxDB_Request(const char* path, BSResource::RequestHandle& handle, bool a, unsigned int b, const AnimationDBArgs& args);

bool LoadIdle_AnimationFileManagerSingleton(const BSFixedString& arAnimationFilename, BSResource::RequestHandle& arHandle)
{
    int result = 1;
    if (BSFixedString_QLength(&arAnimationFilename) != 0) {
        BSStringT<char, 260, FixedLengthMemoryManagementPol> animationFilename(BSFixedString_QString(&arAnimationFilename));
        animationFilename.SetLast('t');
        {
            AnimationDBArgs args;
            args.pLoadArgs = 0;
            BSFixedString_ctor_BSFixedString(&args.dataName, BShkbHkxDBUtils_QhkxDBDataName());
            result = BShkbHkxDB_Request(animationFilename.c_str(), arHandle, false, 1, args);
            BSFixedString_dtor(&args.dataName);
        }
        if (result == 1) {
            animationFilename.SetLast('x');
            AnimationDBArgs args;
            args.pLoadArgs = 0;
            BSFixedString_ctor_BSFixedString(&args.dataName, BShkbHkxDBUtils_QhkxDBDataName());
            result = BShkbHkxDB_Request(animationFilename.c_str(), arHandle, false, 1, args);
            BSFixedString_dtor(&args.dataName);
        }
    }
    return result != 1;
}
}   // namespace ns_LoadIdle

// @f4 0x1416a85b0
namespace ns_lambda_1638893e_operator_call {
extern "C" void BSReadWriteLock_LockForWrite(void* self);
extern "C" void BSReadWriteLock_UnlockWrite(void* self);
extern "C" void BSTArray_ConditionalRemove_lambda_2e4fee3c_bool(void* self, void* a, bool flag);
extern "C" char LoadedIdleLock_2;
extern "C" char LoadedHandleAndBindingA_2;

extern "C" uint32_t lambda_1638893e_operator_call(void* self, void* arg)
{
    BSReadWriteLock_LockForWrite(&LoadedIdleLock_2);
    void* v = *reinterpret_cast<void**>(self);
    struct {
        void* a;
        void* b;
    } pair;
    pair.a = arg;
    pair.b = v;
    BSTArray_ConditionalRemove_lambda_2e4fee3c_bool(&LoadedHandleAndBindingA_2, &pair, true);
    BSReadWriteLock_UnlockWrite(&LoadedIdleLock_2);
    return 1;
}
}   // namespace ns_lambda_1638893e_operator_call

// @f4 0x1416a8870
namespace ns_lambda_87262e31_operator_call {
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
bool lambda_87262e31_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2((char*)BSTSingletonSDMBase_pinstanceS + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_87262e31_operator_call

// @f4 0x1416a8900
namespace ns_lambda_b351af72_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b351af72_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_b351af72_operator_call

// @f4 0x1416a8950
namespace ns_lambda_b351af72_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b351af72_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_b351af72_helper_func_cdecl

// @f4 0x1416a89b0
namespace ns_BSTArray_Add_AnimationFileManagerSingleton {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct StackObj40
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
void* BSTArray_ConstructItems_AnimationFileManagerSingleton(void*, int, int, void*, void*, void*, void*, void*);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);

int BSTArray_Add_AnimationFileManagerSingleton(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6)
{
    StackObj40 tmp;
    int value = apArg1->m8;
    tmp.m8 = apArg1;
    tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    int result = BSTArrayBase_AddUninitialized(&apArg1->m10, &tmp, value, 0x28);
    if (result != -1)
    {
        BSTArray_ConstructItems_AnimationFileManagerSingleton(apArg1, result, 1, apArg2, apArg3, apArg4, apArg5, apArg6);
    }
    return result;
}
}   // namespace ns_BSTArray_Add_AnimationFileManagerSingleton

// @f4 0x1416a8ea0
namespace ns_BSTArray_ConditionalRemove_lambda_669773bc_bool {
// src: PC_PDB_2019 0x1416aa090
// Field names are inferred from the animation data and the invalid-handle test.
struct LoadedIdleAnimData
{
    const char* animationFilename;
    void* animationBinding;
    void* animationGraph;
    uint64_t idleHandle;
    void* animationTriggers;

    ~LoadedIdleAnimData();
};

// src: PC_PDB_2019 0x1416a8ea0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Remove(uint32_t index, uint32_t count);
};

// src: reasoned name for the array's element iterator
class IdleAnimIterator
{
public:
    IdleAnimIterator(LoadedIdleAnimData* item = nullptr) : item(item) {}
    ~IdleAnimIterator() {}

    IdleAnimIterator& SetEnd(const BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator>& array)
    {
        item = array.size == 0 ? nullptr : static_cast<LoadedIdleAnimData*>(array.data) + array.size;
        return *this;
    }

    LoadedIdleAnimData* item;
};

// src: PC_PDB_2019 0x1416a8ea0
void BSTArray_ConditionalRemove_lambda_669773bc_bool(BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator>* array,
                  const void* aFunctor, bool abRemoveFast)
{
    typedef LoadedIdleAnimData Item;
    IdleAnimIterator current(array->size == 0 ? nullptr : static_cast<Item*>(array->data));
    // Q14: Keep the end iterator temporary alive through the loop comparison.
    while (current.item != (array != nullptr ? IdleAnimIterator().SetEnd(*array).item : nullptr))
    {
        if (current.item->idleHandle == UINT32_MAX)
        {
            if (abRemoveFast)
            {
                uint32_t index = static_cast<uint32_t>(current.item - static_cast<Item*>(array->data));
                uint32_t remaining = array->size - index - 1;
                uint32_t count = remaining < 1 ? remaining : 1;
                static_cast<Item*>(array->data)[index].~Item();
                array->MoveItems(array->data, index, array->size - count, count, sizeof(Item));
                --array->size;
                current = IdleAnimIterator(array->size == 0 ? nullptr : static_cast<Item*>(array->data) + index);
            }
            else
            {
                uint32_t index = static_cast<uint32_t>(current.item - static_cast<Item*>(array->data));
                array->Remove(index, 1);
                current = IdleAnimIterator(array->size == 0 ? nullptr : static_cast<Item*>(array->data) + index);
            }
        }
        else
        {
            ++current.item;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_669773bc_bool

// @f4 0x1416aa020
namespace ns_hkRefPtr_hkbAnimationBindingWithTriggers_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkbAnimationBindingWithTriggers_dtor

// @f4 0x1416aa140
namespace ns_LoadingHandleQueue_dtor {
extern void LoadingIdleAnimData_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void LoadingHandleQueue_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                LoadingIdleAnimData_dtor(data);
                data += 0x28;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_LoadingHandleQueue_dtor

// @f4 0x1416aa1b0
namespace ns_LoadingIdleAnimData_dtor {
struct RefCounted
{
    virtual void Delete(uint32_t flags);
    long count;
};

struct FixedString
{
    const char* text;
};

struct Resource;

struct DeferredQueue
{
    uint32_t lock;
    Resource* head;
    Resource** tail;
};

struct DeferredRelease
{
    char state[0x22700];
    DeferredQueue queues[32];
    volatile uint32_t currentQueue;
};

extern DeferredRelease* BSTSingletonSDMBase_pinstanceS;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Resource* resource);
void BSResource_EntryQueue_Push_BGSAIWorldLocation_3(DeferredQueue* queue, Resource* resource);
void BSFixedString_dtor(FixedString* string);

struct ResourceBinding
{
    FixedString name;
    FixedString path;
    Resource* resource;
    RefCounted* source;
    RefCounted* target;

    void LoadingIdleAnimData_dtor();
};

inline void Release(RefCounted* object)
{
    if (object && !_InterlockedDecrement(&object->count))
        object->Delete(1);
}

void ResourceBinding::LoadingIdleAnimData_dtor()
{
    Release(target);
    Release(source);

    Resource* pending = resource;
    if (pending)
    {
        DeferredRelease* release = BSTSingletonSDMBase_pinstanceS;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pending))
        {
            uint32_t previous = release->currentQueue + 31;
            previous &= 31;
            BSResource_EntryQueue_Push_BGSAIWorldLocation_3(&release->queues[previous], pending);
        }
    }

    BSFixedString_dtor(&path);
    return BSFixedString_dtor(&name);
}
}   // namespace ns_LoadingIdleAnimData_dtor

// @f4 0x1416aa260
namespace ns_hkbAnimationBindingWithTriggers_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkbAnimationBindingWithTriggers_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkbAnimationBindingWithTriggers_operator_new

// @f4 0x1416aa2b0
namespace ns_BSResource_RHandleType_operator_assign_AnimationFileManagerSingleton {
class BSAnimationDBData;

namespace BShkbHkxDB
{
struct DBTraits;
}

namespace BSResource
{

struct EntryBase
{
};

struct EntryDBBaseUtil
{
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class TArgs>
class Entry : public EntryBase
{
};

template <class TTraits>
class EntryDB;

template <class TTraits, class TDB>
class EntryDBTraits
{
public:
    struct CArgs;
};

template <class TEntry>
struct EntryQueue
{
    uint64_t aPad00[3];
    void Push(TEntry* apEntry);
};

typedef Entry<BSAnimationDBData*, EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> >::CArgs> AnimEntry;

template <>
class EntryDB<BShkbHkxDB::DBTraits>
{
public:
    uint8_t aPad00[0x22700];
    EntryQueue<AnimEntry> aQueues[32];
    uint32_t uiCurQueue;
};

template <class TEntry, class TDB>
class RHandleType
{
public:
    mutable TEntry* pEntry;

    RHandleType& operator=(const RHandleType& arRhs);
};

}

extern BSResource::EntryDB<BShkbHkxDB::DBTraits>* BSTSingletonSDMBase_pinstanceS;

// src: PC_PDB_2019 0x1416aa2b0
template <>
BSResource::RHandleType<BSResource::AnimEntry, BSResource::EntryDB<BShkbHkxDB::DBTraits> >&
BSResource::RHandleType<BSResource::AnimEntry, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::operator=(
    const BSResource::RHandleType<BSResource::AnimEntry, BSResource::EntryDB<BShkbHkxDB::DBTraits> >& arRhs)
{
    AnimEntry* pNew = arRhs.pEntry;
    AnimEntry* pOld = pEntry;
    if (pNew != pOld)
    {
        arRhs.pEntry = nullptr;
        pEntry = pNew;
        if (pOld)
        {
            EntryDB<BShkbHkxDB::DBTraits>* pDB = BSTSingletonSDMBase_pinstanceS;
            if (EntryDBBaseUtil::ReleaseEntryAction(pOld))
            {
                uint32_t uiIdx = pDB->uiCurQueue + 31u;
                const uint32_t* pIdx = &uiIdx;
                pDB->aQueues[*pIdx & 31u].Push(pOld);
            }
        }
    }
    return *this;
}
}   // namespace ns_BSResource_RHandleType_operator_assign_AnimationFileManagerSingleton

// @f4 0x1416aa340
namespace ns_hkRefPtr_hkaAnimationBinding_operator_assign_AnimationFileManagerSingleton {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_hkaAnimationBinding_operator_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hkaAnimationBinding_operator_assign_AnimationFileManagerSingleton

// @f4 0x1416aa3d0
namespace ns_hkRefPtr_hkbAnimationBindingWithTriggers_operator_assign_hkRefPtr_hkbAnimationBindingWithTriggers {
struct RefCountedObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void DeleteThis();

    uint16_t refCount;
    uint16_t flags;
};

static inline void IncRef(RefCountedObject* obj)
{
    long* word = (long*)&obj->refCount;
    long oldValue;
    long newValue;
    do {
        oldValue = *word;
        newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
}

static inline uint16_t DecRef(RefCountedObject* obj)
{
    long* word = (long*)&obj->refCount;
    long oldValue;
    long newValue;
    do {
        oldValue = *word;
        newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
    return (uint16_t)newValue;
}

struct RefPtr {
    RefCountedObject* object;
};

void hkRefPtr_hkbAnimationBindingWithTriggers_operator_assign_hkRefPtr_hkbAnimationBindingWithTriggers(RefPtr* self, RefPtr* other)
{
    RefCountedObject* incoming = other->object;
    if (incoming && incoming->flags) {
        IncRef(incoming);
    }
    RefCountedObject* old = self->object;
    if (old && old->flags) {
        if (DecRef(old) == 0) {
            old->DeleteThis();
        }
    }
    self->object = other->object;
}
}   // namespace ns_hkRefPtr_hkbAnimationBindingWithTriggers_operator_assign_hkRefPtr_hkbAnimationBindingWithTriggers

// @f4 0x1416aa470
namespace ns_hkRefPtr_hkbAnimationBindingWithTriggers_operator_assign_hkbAnimationBindingWithTriggers {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_hkbAnimationBindingWithTriggers_operator_assign_hkbAnimationBindingWithTriggers(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hkbAnimationBindingWithTriggers_operator_assign_hkbAnimationBindingWithTriggers

// @f4 0x1416aa5e0
namespace ns_AnimationFileManagerSingleton_scalar_deleting_dtor {
class AnimationFileManagerSingleton;
extern AnimationFileManagerSingleton* BSTSingletonSDMBase_pinstanceS_89;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class IAnimationClipLoaderSingleton {
public:
    virtual ~IAnimationClipLoaderSingleton() throw() {}
};

class AnimationFileManagerSingleton : public IAnimationClipLoaderSingleton {
public:
    ~AnimationFileManagerSingleton() throw()
    {
        BSTSingletonSDMBase_pinstanceS_89 = 0;
    }

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    void* AnimationFileManagerSingleton_scalar_deleting_dtor(uint32_t flags);
};

void* AnimationFileManagerSingleton::AnimationFileManagerSingleton_scalar_deleting_dtor(uint32_t flags)
{
    this->AnimationFileManagerSingleton::~AnimationFileManagerSingleton();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
}   // namespace ns_AnimationFileManagerSingleton_scalar_deleting_dtor

// @f4 0x1416aa640
namespace ns_IAnimationClipLoaderSingleton_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IAnimationClipLoaderSingleton, vtable slot 0 is its scalar deleting destructor)
class IAnimationClipLoaderSingleton
{
public:
	virtual ~IAnimationClipLoaderSingleton() {}

	void* IAnimationClipLoaderSingleton_scalar_deleting_dtor(unsigned int flags);
};

void* IAnimationClipLoaderSingleton::IAnimationClipLoaderSingleton_scalar_deleting_dtor(unsigned int flags)
{
	this->IAnimationClipLoaderSingleton::~IAnimationClipLoaderSingleton();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IAnimationClipLoaderSingleton_scalar_deleting_dtor

// @f4 0x1416aa690
namespace ns_LoadedIdleAnimData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void LoadedIdleAnimData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* LoadedIdleAnimData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    LoadedIdleAnimData_dtor(apArg1, apArg2);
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
}   // namespace ns_LoadedIdleAnimData_scalar_deleting_dtor

// @f4 0x1416aa6f0
namespace ns_LoadingIdleAnimData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void LoadingIdleAnimData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* LoadingIdleAnimData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    LoadingIdleAnimData_dtor(apArg1, apArg2);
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
}   // namespace ns_LoadingIdleAnimData_scalar_deleting_dtor

// @f4 0x1416aa750
namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_Add {
extern void BSTArray_ConstructItems_u_int_u_int_LoadingIdleAnimData(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSize28(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0x28);
    if (index != UINT32_MAX) {
        BSTArray_ConstructItems_u_int_u_int_LoadingIdleAnimData(fields, index, 1, value);
    }
    return index;
}
}   // namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_Add

// @f4 0x1416aa910
namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_AddUninitialized {
struct LoadedIdleAnimData;  // LoadedIdleAnimData

// BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator>
struct LoadedIdleAnimDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t LoadedIdleAnimDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(LoadedIdleAnimData) */);
}
}   // namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1416aa950
namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_AddUninitialized {
struct LoadingIdleAnimData;  // LoadingIdleAnimData

// BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>
struct LoadingIdleAnimDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t LoadingIdleAnimDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(LoadingIdleAnimData) */);
}
}   // namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1416aa990
namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_Clear {
extern "C" void LoadedIdleAnimData_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_Clear(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                LoadedIdleAnimData_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_Clear

// @f4 0x1416aaa00
namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_Clear {
extern "C" void LoadingIdleAnimData_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_Clear(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                LoadingIdleAnimData_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_Clear

// @f4 0x1416aaa70
namespace ns_LoadingHandleQueue_Clear {
void LoadingIdleAnimData_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void LoadingHandleQueue_Clear(int64_t *argument1)

{

  int64_t value1;

  uint64_t value2;

  value1 = *argument1;

  if (value1 != 0) {

    if (*(uint32_t *)(argument1 + 2) != 0) {

      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);

      do {

        LoadingIdleAnimData_dtor((uint64_t)(value1));

        value1 = value1 + 0x28;

        value2 = value2 - 1;

      } while (value2 != 0);

    }

    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));

    *(uint32_t *)(argument1 + 2) = 0;

  }

  return;

}
}   // namespace ns_LoadingHandleQueue_Clear

// @f4 0x1416aaae0
namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_DestructItems {
struct LoadingIdleAnimData;
extern void LoadedIdleAnimData_dtor(LoadingIdleAnimData* item);

struct LoadingIdleAnimData {
    unsigned char animationData[40];
    ~LoadingIdleAnimData() { LoadedIdleAnimData_dtor(this); }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x1416aaae0
void BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    LoadingIdleAnimData* first = static_cast<LoadingIdleAnimData*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~LoadingIdleAnimData();
}
}   // namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_DestructItems

// @f4 0x1416aab20
namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_DestructItems {
struct LoadingIdleAnimData;
extern void LoadingIdleAnimData_dtor(LoadingIdleAnimData* item);

struct LoadingIdleAnimData {
    unsigned char animationData[40];
    ~LoadingIdleAnimData() { LoadingIdleAnimData_dtor(this); }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x1416aab20
void BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    LoadingIdleAnimData* first = static_cast<LoadingIdleAnimData*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~LoadingIdleAnimData();
}
}   // namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_DestructItems

// @f4 0x1416aabc0
namespace ns_LoadingHandleQueue_IsLoading {
// src: PC_PDB_2019 0x1416aabc0
// LoadingHandleQueue::IsLoading: reports whether a load for this animation file and graph manager is queued.

struct BSAnimationGraphManager;

struct BSTSmartPointerAnimationGraphManager {
    BSAnimationGraphManager* pObject;
};

struct LoadingHandle {
    uint64_t handle;
    BSFixedString animationFilename;
    uint64_t requestData;
    uint64_t reserved;
    BSTSmartPointerAnimationGraphManager spManager;
};

struct LoadingHandleQueue {
    LoadingHandle* pEntries;
    uint32_t capacity;
    uint32_t padding;
    uint32_t count;

    bool IsLoading(const BSFixedString& arAnimationFilename,
                       const BSTSmartPointerAnimationGraphManager& aspManager) const;
};

bool LoadingHandleQueue::IsLoading(const BSFixedString& arAnimationFilename,
                                       const BSTSmartPointerAnimationGraphManager& aspManager) const
{
    bool found = false;
    for (uint32_t index = 0; !found && index < count; ++index) {
        const LoadingHandle& entry = pEntries[index];
        found = entry.spManager.pObject == aspManager.pObject &&
                entry.animationFilename.pData == arAnimationFilename.pData;
    }
    return found;
}
}   // namespace ns_LoadingHandleQueue_IsLoading

// @f4 0x1416aac10
namespace ns_BSTSingletonSDM_KillSDM_AnimationFileManagerSingleton {
// AnimationFileManagerSingleton: the singleton object (destroyed through its virtual destructor).
class AnimationFileManagerSingleton {
public:
    virtual ~AnimationFileManagerSingleton();
};

extern AnimationFileManagerSingleton* BSTSingletonSDMBase_pinstanceS_89_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<AnimationFileManagerSingleton,BSTSingletonSDMOpStaticBuffer>
struct AnimationFileManagerSingletonSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void AnimationFileManagerSingletonSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_89_global) {
        BSTSingletonSDMBase_pinstanceS_89_global->~AnimationFileManagerSingleton();
        BSTSingletonSDMBase_pinstanceS_89_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_AnimationFileManagerSingleton

// @f4 0x1416aac40
namespace ns_BSTSingletonSDMBase_KillSDM_AnimationFileManagerSingleton {
// AnimationFileManagerSingleton: the singleton object (destroyed through its virtual destructor).
class AnimationFileManagerSingleton {
public:
    virtual ~AnimationFileManagerSingleton();
};

extern AnimationFileManagerSingleton* BSTSingletonSDMBase_pinstanceS_89_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<AnimationFileManagerSingleton,BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton>>>
struct AnimationFileManagerSingletonSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void AnimationFileManagerSingletonSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_89_global) {
        BSTSingletonSDMBase_pinstanceS_89_global->~AnimationFileManagerSingleton();
        BSTSingletonSDMBase_pinstanceS_89_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_AnimationFileManagerSingleton

// @f4 0x1416aac70
namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_MoveItems {
struct LoadedIdleAnimData;  // LoadedIdleAnimData

// BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator>
struct LoadedIdleAnimDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void LoadedIdleAnimDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 40  /* sizeof(LoadedIdleAnimData) */);
}
}   // namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_MoveItems

// @f4 0x1416aaca0
namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_MoveItems {
struct LoadingIdleAnimData;  // LoadingIdleAnimData

// BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>
struct LoadingIdleAnimDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void LoadingIdleAnimDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 40  /* sizeof(LoadingIdleAnimData) */);
}
}   // namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_MoveItems

// @f4 0x1416aacd0
namespace ns_LoadingHandleQueue_PopAllForManager {
struct Elem
{
    char pad00[0x20];
    uint64_t key;               // 0x20
};

void LoadingIdleAnimData_dtor(Elem* elem) throw();
struct Array
{
    Elem* data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    BSTArrayBase base;          // 0x10
};

void LoadingHandleQueue_PopAllForManager(Array* array, const uint64_t* key)
{
    uint32_t i = 0;
    while (i < array->base.size)
    {
        Elem* e = &array->data[i];
        if (e->key == *key)
        {
            if (array->base.size == 1)
            {
                if (array->data)
                {
                    Elem* p = array->data;
                    for (uint32_t n = array->base.size; n >= 1; --n)
                    {
                        LoadingIdleAnimData_dtor(p);
                        ++p;
                    }
                    array->base.size = 0;
                }
            }
            else
            {
                LoadingIdleAnimData_dtor(e);
                BSTArrayBase* b = &array->base;
                b->MoveItems(array->data, i, i + 1, b->size - i - 1, sizeof(Elem));
                --b->size;
            }
        }
        else
        {
            ++i;
        }
    }
}
}   // namespace ns_LoadingHandleQueue_PopAllForManager

// @f4 0x1416aadf0
namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_Remove {
class Element_LoadedIdleAnimData_dtor {
public:
    ~Element_LoadedIdleAnimData_dtor() throw();
    char data[0x28];
};

class ElementArray {
public:
    Element_LoadedIdleAnimData_dtor* data;    // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    BSTArrayBase base;              // 0x10

    void BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_Remove(uint32_t index, uint32_t count);
};

void ElementArray::BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_Remove(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        Element_LoadedIdleAnimData_dtor* it = data;
        if (it)
        {
            if (base.size)
            {
                uint64_t i = base.size;
                do
                {
                    it->~Element_LoadedIdleAnimData_dtor();
                    ++it;
                    --i;
                } while (i != 0);
            }
            base.size = 0;
        }
        return;
    }
    Element_LoadedIdleAnimData_dtor* e = &data[index];
    if (count)
    {
        uint64_t i = count;
        do
        {
            e->~Element_LoadedIdleAnimData_dtor();
            ++e;
            --i;
        } while (i != 0);
    }
    base.MoveItems(data, index, index + count, base.size - index - count, 0x28);
    base.size -= count;
}
}   // namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_Remove

// @f4 0x1416aaeb0
namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_Remove {
struct Elem {
    uint8_t unk00[0x28];
};

struct Arr {
    Elem* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

extern void LoadingIdleAnimData_dtor(Elem* elem);

void BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_Remove(Arr* arr, uint32_t index, uint32_t count) {
    uint32_t size = arr->base.size;
    if (count == size) {
        Elem* p = arr->data;
        if (p) {
            if (size) {
                size_t i = size;
                do {
                    LoadingIdleAnimData_dtor(p);
                    ++p;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
    } else {
        Elem* p = arr->data + index;
        if (count) {
            size_t i = count;
            do {
                LoadingIdleAnimData_dtor(p);
                ++p;
                --i;
            } while (i);
        }
        arr->base.MoveItems(arr->data, index, index + count, arr->base.size - index - count, sizeof(Elem));
        arr->base.size -= count;
    }
}
}   // namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_Remove

// @f4 0x1416aaf70
namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_RemoveAt {
extern void BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_Remove(void* self, uint32_t index, uint32_t count);

uint8_t** BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_RemoveAt(uint8_t** self, uint8_t** outIt, uint8_t* const* it)
{
    ptrdiff_t idx = (*it - *self) / 40;
    BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_Remove(self, static_cast<uint32_t>(idx), 1);
    if (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(self) + 0x10) == 0) {
        *outIt = nullptr;
    } else {
        *outIt = *self + static_cast<uint32_t>(idx) * 40ULL;
    }
    return outIt;
}
}   // namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1416ab000
namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_RemoveAt {
struct BindingEntry
{
    void* sourceOwner;
    const void* source;
    void* binding;
    void* targetOwner;
    const void* target;
};

struct BindingIterator
{
    BindingEntry* entry;

    BindingIterator(BindingEntry* position) : entry(position) {}
};

struct BindingArray
{
    BindingEntry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    BindingIterator BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_RemoveAt(const BindingIterator& position);
};

void BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_Remove(BindingArray* array, uint32_t index, uint32_t count);

BindingIterator BindingArray::BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_RemoveAt(const BindingIterator& position)
{
    const ptrdiff_t index = position.entry - entries;
    BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_Remove(this, static_cast<uint32_t>(index), 1);

    if (count == 0)
        return BindingIterator(0);

    return BindingIterator(entries + static_cast<uint32_t>(index));
}
}   // namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1416ab090
namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_LoadedIdleAnimData {
extern void BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_RemoveFast_u_int_u_int(void* self, uint32_t index, uint32_t count);

uint8_t** BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_LoadedIdleAnimData(uint8_t** self, uint8_t** outIt, uint8_t* const* it)
{
    ptrdiff_t idx = (*it - *self) / 40;
    BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_RemoveFast_u_int_u_int(self, static_cast<uint32_t>(idx), 1);
    if (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(self) + 0x10) == 0) {
        *outIt = nullptr;
    } else {
        *outIt = *self + static_cast<uint32_t>(idx) * 40ULL;
    }
    return outIt;
}
}   // namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_LoadedIdleAnimData

// @f4 0x1416ab120
namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_RemoveFast_u_int_u_int {
// The element destructor, called for each element that is removed.
void LoadedIdleAnimData_dtor(void* element);

// One 0x28-byte element of the array.
struct Element {
    uint8_t bytes[0x28];
};

// The array object: the heap allocator followed by the shared base that holds the element count.
struct ArrayObject {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

// Removes count elements starting at index, moving the last moveCount of them into the freed
// slots and shrinking the array.
void BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_RemoveFast_u_int_u_int(ArrayObject* self, uint32_t index, uint32_t count)
{
    uint32_t tail = self->base.size - index - count;
    uint32_t moveCount = tail < count ? tail : count;

    Element* item = static_cast<Element*>(self->alloc.data) + index;
    for (uint32_t i = 0; i < count; ++i) {
        LoadedIdleAnimData_dtor(item);
        ++item;
    }

    self->base.MoveItems(self->alloc.data, index, self->base.size - moveCount, moveCount, sizeof(Element));
    self->base.size -= count;
}
}   // namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_RemoveFast_u_int_u_int

// @f4 0x1416ab1d0
namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_LoadingIdleAnimData {
// An element of 40 bytes.
struct Entry28
{
	uint64_t m_value00;
	uint64_t m_value08;
	uint64_t m_value10;
	uint64_t m_value18;
	uint64_t m_value20;
};

// An iterator over the array: a pointer to the element.
struct EntryIterator
{
	EntryIterator(Entry28* a_entry) : m_entry(a_entry) {}

	Entry28* m_entry;
};

// A BSTArray of 40-byte elements.
struct EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase
{

	void BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_RemoveFast_u_int_u_int(uint32_t a_index, uint32_t a_count);
	EntryIterator BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_LoadingIdleAnimData(const EntryIterator& a_where);
};

// Removes the element the iterator points at and returns an iterator to the element that took its place.
EntryIterator EntryArray::BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_LoadingIdleAnimData(const EntryIterator& a_where)
{
	uint32_t index = (uint32_t)(a_where.m_entry - (Entry28*)data);
	BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_RemoveFast_u_int_u_int(index, 1);
	if (size == 0)
		return EntryIterator(0);
	return EntryIterator((Entry28*)data + index);
}
}   // namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_LoadingIdleAnimData

// @f4 0x1416ab260
namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_RemoveFast_u_int_u_int {
// The element destructor, called for each element that is removed.
void LoadingIdleAnimData_dtor(void* element);

// One 0x28-byte element of the array.
struct Element {
    uint8_t bytes[0x28];
};

// The array object: the heap allocator followed by the shared base that holds the element count.
struct ArrayObject {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

// Removes count elements starting at index, moving the last moveCount of them into the freed
// slots and shrinking the array.
void BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_RemoveFast_u_int_u_int(ArrayObject* self, uint32_t index, uint32_t count)
{
    uint32_t tail = self->base.size - index - count;
    uint32_t moveCount = tail < count ? tail : count;

    Element* item = static_cast<Element*>(self->alloc.data) + index;
    for (uint32_t i = 0; i < count; ++i) {
        LoadingIdleAnimData_dtor(item);
        ++item;
    }

    self->base.MoveItems(self->alloc.data, index, self->base.size - moveCount, moveCount, sizeof(Element));
    self->base.size -= count;
}
}   // namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_RemoveFast_u_int_u_int

// @f4 0x1416ab310
namespace ns_LoadingHandleQueue_RemoveLoadingIdle {
struct BindingEntry
{
    void* sourceOwner;
    const void* source;
    void* binding;
    void* targetOwner;
    const void* target;
};

struct BindingArray
{
    BindingEntry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    bool LoadingHandleQueue_RemoveLoadingIdle(const void* const& source, const void* const& target);
};

void BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_Remove(BindingArray* array, uint32_t index, uint32_t count);

bool BindingArray::LoadingHandleQueue_RemoveLoadingIdle(const void* const& source, const void* const& target)
{
    bool removed = false;
    for (uint32_t index = 0; !removed && index < count; ++index)
    {
        BindingEntry& entry = entries[index];
        if (entry.target == target && entry.source == source)
        {
            BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_Remove(this, index, 1);
            removed = true;
        }
    }
    return removed;
}
}   // namespace ns_LoadingHandleQueue_RemoveLoadingIdle

// @f4 0x1416ab390
namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 40);
}
}   // namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1416ab4c0
namespace ns_hkRefPtr_hkbAnimationBindingWithTriggers_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkbAnimationBindingWithTriggers_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hkbAnimationBindingWithTriggers_setAndDontIncrementRefCount
