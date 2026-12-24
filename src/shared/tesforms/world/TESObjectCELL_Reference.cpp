// Functions of shared/tesforms/world/TESObjectCELL_Reference in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <memory>
#include "BSSpinLock.h"
#include "Setting.h"
#include <type_traits>
#include "MemoryManager.h"
#include <atomic>
#include "BSSimpleList.h"

// @f4 0x1403e0000
namespace ns_TESObjectCELL_AddReference_TESObjectCELL_Reference {
// src: modding community (handle reference count: low 10 bits count references)
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCount; // 0x08
};

// src: reasoned
struct Reference
{
    uint8_t           unk000[0x20];
    BSHandleRefObject handleRef; // 0x20
    uint8_t           unk030[0xB0];
    void*             parentCell; // 0xE0
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t* handle, Reference** reference); // looks a handle up

// src: reasoned
struct Owner
{
    void TESObjectCELL_AddReference_TESObjectCELL_Reference(const uint32_t* handle, bool flag);
    void TESObjectCELL_AddReference_TESObjectREFR_bool(Reference* reference, bool flag);
};

// Processes the handle's reference when it is in a cell.
void Owner::TESObjectCELL_AddReference_TESObjectCELL_Reference(const uint32_t* handle, bool flag)
{
    Reference* found = NULL;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, &found);
    Reference* reference = found;
    if (reference)
    {
        if (reference->parentCell)
            TESObjectCELL_AddReference_TESObjectREFR_bool(reference, flag);
        BSHandleRefObject* counted = &reference->handleRef;
        if (((_InterlockedExchangeAdd(&counted->refCount, -1) - 1) & 0x3FF) == 0)
        {
            counted->DeleteThis();
        }
    }
}
}   // namespace ns_TESObjectCELL_AddReference_TESObjectCELL_Reference

// @f4 0x1403e1150
namespace ns_TESObjectCELL_PerformQueuedChildAttaches {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_69;
extern __declspec(thread) unsigned int etMemContextS_2;
extern char TESObjectCELL_PerformCellNodeAttachHelper[];
void QueuedCellAttachManager_PerformAttaches(unsigned __int64, void*);

void TESObjectCELL_PerformQueuedChildAttaches()
{
	unsigned __int64 v0 = BSTSingletonSDMBase_pinstanceS_69;
	unsigned int v1 = etMemContextS_2;
	etMemContextS_2 = 0x67;
	QueuedCellAttachManager_PerformAttaches(v0, TESObjectCELL_PerformCellNodeAttachHelper);
	etMemContextS_2 = v1;
}
}   // namespace ns_TESObjectCELL_PerformQueuedChildAttaches

// @f4 0x1403e11b0
namespace ns_TESObjectCELL_DispatchQueuedChildAttachesToJobs {
struct DispatchQueue;
struct DispatchRequest;
struct DispatchHandler;

extern __declspec(thread) int32_t etMemContextS_2;
extern DispatchQueue* BSTSingletonSDMBase_pinstanceS_69;
extern DispatchHandler TESObjectCELL_PerformCellNodeAttachHelper;

void QueuedCellAttachManager_DispatchToJobs(DispatchQueue* queue, const DispatchHandler* handler, const DispatchRequest* request);

void TESObjectCELL_DispatchQueuedChildAttachesToJobs(const DispatchRequest* request)
{
    int32_t* context = &etMemContextS_2;
    int32_t previous = etMemContextS_2;
    etMemContextS_2 = 0x67;
    QueuedCellAttachManager_DispatchToJobs(BSTSingletonSDMBase_pinstanceS_69, &TESObjectCELL_PerformCellNodeAttachHelper, request);
    *context = previous;
}
}   // namespace ns_TESObjectCELL_DispatchQueuedChildAttachesToJobs

// @f4 0x1403e1210
namespace ns_TESObjectCELL_QueueAnimatedRefOperation {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SpinWait {
  unsigned count;
  SpinWait() throw() : count(0) {}
  void wait() throw() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

struct BSNonReentrantSpinLock {
  volatile long value;
  void Lock() throw() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&value, 1, 0) != 0)
      spin.wait();
    _mm_mfence();
  }
  void Unlock() throw() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};

struct BSNonReentrantAutoLock {
  BSNonReentrantSpinLock *pLock;
  BSNonReentrantAutoLock(BSNonReentrantSpinLock &lock) throw() : pLock(&lock) { pLock->Lock(); }
  ~BSNonReentrantAutoLock() throw() { pLock->Unlock(); }
};

template <int A, int B> class BSUntypedPointerHandle {
public:
  unsigned handle;
};

template <class T, class Handle> class BSPointerHandle {
public:
  Handle handle;
  BSPointerHandle(const BSPointerHandle &r) throw() : handle(r.handle) {}
  bool operator==(const BSPointerHandle &r) const throw() { return handle.handle == r.handle.handle; }
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class TESObjectCELL {
public:
  char formData[0x14];
  unsigned formID;
  static void QueueAnimatedRefOperation(TESObjectREFR *apRef, bool abAdd);
};

class TESObjectREFR {
public:
  char refData[0xb8];
  TESObjectCELL *parentCell;
  RefHandle TESObjectREFR_GetHandle() throw();
};

template <class A, class B> struct BSTTuple {
  A first;
  B second;
  BSTTuple(const A &aFirst, B aSecond) throw() : first(aFirst), second(aSecond) {}
  bool operator==(const BSTTuple &r) const throw() { return first == r.first && second == r.second; }
};

struct BSTScatterTableDefaultKVStorage {};
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry *next;
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits {
  typedef K key_type;
  typedef V mapped_type;
  typedef BSTScatterTableEntry<K, V, S> entry_type;
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue) throw();
extern void *BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_3(void *self, void *apTable) throw();
extern void BSTScatterTableBase_Rehash_TESObjectCELL_Reference_3(void *self) throw();

template <class Traits> class BSTScatterTableKernel {
public:
  typedef typename Traits::key_type Key;
  typedef typename Traits::mapped_type Value;
  typedef typename Traits::entry_type Entry;
  struct NoOpPreviousValueFunctor {};

  static unsigned Hash(const Key &key) throw() {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, *reinterpret_cast<const unsigned __int64 *>(&key), 0);
    return hash;
  }
  template <class F> bool SetAt(Entry *apTable, unsigned auiHashValue, const Key &aKey, const Value &aValue, F &arPrev);

  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
};

template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry *apTable, unsigned auiHashValue, const Key &aKey, const Value &aValue, F &arPrev) {
  if (!apTable)
    return false;
  Entry *entry = &apTable[auiHashValue & (capacity - 1)];
  if (!entry->next) {
    entry->key = aKey;
    entry->value = aValue;
    entry->next = sentinel;
    --freeCount;
    return true;
  }
  Entry *probe = entry;
  do {
    if (probe->key == aKey) {
      probe->value = aValue;
      return true;
    }
    probe = probe->next;
  } while (probe != sentinel);
  Entry *freeEntry = static_cast<Entry *>(BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_3(this, apTable));
  if (!freeEntry)
    return false;
  Entry *home = &apTable[Hash(entry->key) & (capacity - 1)];
  if (home == entry) {
    freeEntry->key = aKey;
    freeEntry->value = aValue;
    freeEntry->next = entry->next;
    entry->next = freeEntry;
  } else {
    while (home->next != entry)
      home = home->next;
    memcpy(freeEntry, entry, sizeof(Entry));
    home->next = freeEntry;
    entry->key = aKey;
    entry->value = aValue;
    entry->next = sentinel;
  }
  return true;
}

template <class Traits> class BSTHashMap : public BSTScatterTableKernel<Traits> {
public:
  typedef BSTScatterTableKernel<Traits> Kernel;
  typedef typename Kernel::Key Key;
  typedef typename Kernel::Value Value;
  typedef typename Kernel::Entry Entry;

  __forceinline Entry *Find(const Key &key) const throw() {
    unsigned hash = Kernel::Hash(key);
    Entry *found = 0;
    if (this->entries) {
      Entry *entry = this->entries + (hash & (this->capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != this->sentinel);
      }
    }
    return found;
  }
  __forceinline bool GetAt(const Key &key, Value &value) const throw() {
    Entry *entry = Find(key);
    bool valid = entry != 0;
    if (valid)
      value = entry->value;
    return valid;
  }
  __forceinline void SetAt(const Key &key, Value value) throw() {
    typename Kernel::NoOpPreviousValueFunctor prev;
    unsigned hash = Kernel::Hash(key);
    while (!Kernel::SetAt(this->entries, hash, key, value, prev))
      BSTScatterTableBase_Rehash_TESObjectCELL_Reference_3(this);
  }
};

typedef BSTTuple<RefHandle, unsigned> MovingRefKey;
typedef BSTScatterTableTraits<MovingRefKey, unsigned, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<MovingRefKey>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<MovingRefKey, unsigned, BSTScatterTableDefaultKVStorage> >, 8>
    MovingRefTraits;

extern BSNonReentrantSpinLock LoadedRefArrayLock;
extern BSTHashMap<MovingRefTraits> LoadedRefArrayRefOpMap_at_8;

// src: PC_PDB_2019 0x1403e1210 (the animated-ref bits of the shared queue; sibling 0x1403e14d0 queues moving refs)
void TESObjectCELL::QueueAnimatedRefOperation(TESObjectREFR *apRef, bool abAdd) {
  if (!apRef || !apRef->parentCell)
    return;
  BSNonReentrantAutoLock lock(LoadedRefArrayLock);
  MovingRefKey op(apRef->TESObjectREFR_GetHandle(), apRef->parentCell->formID);
  unsigned refdata = 0;
  LoadedRefArrayRefOpMap_at_8.GetAt(op, refdata);
  if (abAdd)
    refdata = (refdata & ~2u) | 1;
  else
    refdata = (refdata & ~1u) | 2;
  LoadedRefArrayRefOpMap_at_8.SetAt(op, refdata);
}
}   // namespace ns_TESObjectCELL_QueueAnimatedRefOperation

// @f4 0x1403e1400
namespace ns_TESObjectCELL_PerformQueuedLoadedRefArrayOperations {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct AliasUpdateKey
{
    uint32_t referenceHandle;
    uint32_t questFormId;
};

struct Quest;

struct AliasUpdate
{
    AliasUpdateKey key;
    uint32_t flags;
    Quest* pendingQuest;
};

struct AliasManager {};

extern long LoadedRefArrayLock; // lock for the pending alias updates
extern AliasUpdate* LoadedRefArrayRefOpMap_pTable;
extern uint32_t LoadedRefArrayRefOpMap_uiSize; // pending update count
extern uint32_t LoadedRefArrayRefOpMap_uiFree;
extern uint32_t LoadedRefArrayRefOpMap_uiLastFree;

void lambda_929c5b2e_operator_call(AliasManager* manager, const AliasUpdateKey* key, uint32_t flags);

void TESObjectCELL_PerformQueuedLoadedRefArrayOperations()
{
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(&LoadedRefArrayLock, 1, 0) != 0)
    {
        if (spins < 10000)
        {
            ++spins;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();

    AliasUpdate* update = LoadedRefArrayRefOpMap_pTable;
    if (update)
    {
        uint32_t remaining = LoadedRefArrayRefOpMap_uiSize;
        while (remaining)
        {
            --remaining;
            if (update->pendingQuest)
            {
                AliasManager manager;
                AliasUpdateKey key = { update->key.referenceHandle, update->key.questFormId };
                lambda_929c5b2e_operator_call(&manager, &key, update->flags);
                update->pendingQuest = 0;
            }
            ++update;
        }
    }
    else
    {
        LoadedRefArrayRefOpMap_uiSize = 0;
    }
    LoadedRefArrayRefOpMap_uiFree = LoadedRefArrayRefOpMap_uiSize;
    LoadedRefArrayRefOpMap_uiLastFree = LoadedRefArrayRefOpMap_uiSize;

    _mm_mfence();
    _InterlockedExchange(&LoadedRefArrayLock, 0);
}
}   // namespace ns_TESObjectCELL_PerformQueuedLoadedRefArrayOperations

// @f4 0x1403e14d0
namespace ns_TESObjectCELL_QueueMovingRefOperation {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SpinWait {
  unsigned count;
  SpinWait() throw() : count(0) {}
  void wait() throw() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

struct BSNonReentrantSpinLock {
  volatile long value;
  void Lock() throw() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&value, 1, 0) != 0)
      spin.wait();
    _mm_mfence();
  }
  void Unlock() throw() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};

struct BSNonReentrantAutoLock {
  BSNonReentrantSpinLock *pLock;
  BSNonReentrantAutoLock(BSNonReentrantSpinLock &lock) throw() : pLock(&lock) { pLock->Lock(); }
  ~BSNonReentrantAutoLock() throw() { pLock->Unlock(); }
};

template <int A, int B> class BSUntypedPointerHandle {
public:
  unsigned handle;
};

template <class T, class Handle> class BSPointerHandle {
public:
  Handle handle;
  BSPointerHandle(const BSPointerHandle &r) throw() : handle(r.handle) {}
  bool operator==(const BSPointerHandle &r) const throw() { return handle.handle == r.handle.handle; }
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class TESObjectCELL {
public:
  char formData[0x14];
  unsigned formID;
  static void QueueMovingRefOperation(TESObjectREFR *apRef, bool abAdd);
};

class TESObjectREFR {
public:
  char refData[0xb8];
  TESObjectCELL *parentCell;
  RefHandle TESObjectREFR_GetHandle() throw();
};

template <class A, class B> struct BSTTuple {
  A first;
  B second;
  BSTTuple(const A &aFirst, B aSecond) throw() : first(aFirst), second(aSecond) {}
  bool operator==(const BSTTuple &r) const throw() { return first == r.first && second == r.second; }
};

struct BSTScatterTableDefaultKVStorage {};
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry *next;
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits {
  typedef K key_type;
  typedef V mapped_type;
  typedef BSTScatterTableEntry<K, V, S> entry_type;
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue) throw();
extern void *BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_3(void *self, void *apTable) throw();
extern void BSTScatterTableBase_Rehash_TESObjectCELL_Reference_3(void *self) throw();

template <class Traits> class BSTScatterTableKernel {
public:
  typedef typename Traits::key_type Key;
  typedef typename Traits::mapped_type Value;
  typedef typename Traits::entry_type Entry;
  struct NoOpPreviousValueFunctor {};

  static unsigned Hash(const Key &key) throw() {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, *reinterpret_cast<const unsigned __int64 *>(&key), 0);
    return hash;
  }
  template <class F> bool SetAt(Entry *apTable, unsigned auiHashValue, const Key &aKey, const Value &aValue, F &arPrev);

  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
};

template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry *apTable, unsigned auiHashValue, const Key &aKey, const Value &aValue, F &arPrev) {
  if (!apTable)
    return false;
  Entry *entry = &apTable[auiHashValue & (capacity - 1)];
  if (!entry->next) {
    entry->key = aKey;
    entry->value = aValue;
    entry->next = sentinel;
    --freeCount;
    return true;
  }
  Entry *probe = entry;
  do {
    if (probe->key == aKey) {
      probe->value = aValue;
      return true;
    }
    probe = probe->next;
  } while (probe != sentinel);
  Entry *freeEntry = static_cast<Entry *>(BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_3(this, apTable));
  if (!freeEntry)
    return false;
  Entry *home = &apTable[Hash(entry->key) & (capacity - 1)];
  if (home == entry) {
    freeEntry->key = aKey;
    freeEntry->value = aValue;
    freeEntry->next = entry->next;
    entry->next = freeEntry;
  } else {
    while (home->next != entry)
      home = home->next;
    memcpy(freeEntry, entry, sizeof(Entry));
    home->next = freeEntry;
    entry->key = aKey;
    entry->value = aValue;
    entry->next = sentinel;
  }
  return true;
}

template <class Traits> class BSTHashMap : public BSTScatterTableKernel<Traits> {
public:
  typedef BSTScatterTableKernel<Traits> Kernel;
  typedef typename Kernel::Key Key;
  typedef typename Kernel::Value Value;
  typedef typename Kernel::Entry Entry;

  __forceinline Entry *Find(const Key &key) const throw() {
    unsigned hash = Kernel::Hash(key);
    Entry *found = 0;
    if (this->entries) {
      Entry *entry = this->entries + (hash & (this->capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != this->sentinel);
      }
    }
    return found;
  }
  __forceinline bool GetAt(const Key &key, Value &value) const throw() {
    Entry *entry = Find(key);
    bool valid = entry != 0;
    if (valid)
      value = entry->value;
    return valid;
  }
  __forceinline void SetAt(const Key &key, Value value) throw() {
    typename Kernel::NoOpPreviousValueFunctor prev;
    unsigned hash = Kernel::Hash(key);
    while (!Kernel::SetAt(this->entries, hash, key, value, prev))
      BSTScatterTableBase_Rehash_TESObjectCELL_Reference_3(this);
  }
};

typedef BSTTuple<RefHandle, unsigned> MovingRefKey;
typedef BSTScatterTableTraits<MovingRefKey, unsigned, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<MovingRefKey>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<MovingRefKey, unsigned, BSTScatterTableDefaultKVStorage> >, 8>
    MovingRefTraits;

extern BSNonReentrantSpinLock LoadedRefArrayLock;
extern BSTHashMap<MovingRefTraits> LoadedRefArrayRefOpMap_at_8;

// src: PC_PDB_2019 0x1403e14d0
void TESObjectCELL::QueueMovingRefOperation(TESObjectREFR *apRef, bool abAdd) {
  if (!apRef || !apRef->parentCell)
    return;
  BSNonReentrantAutoLock lock(LoadedRefArrayLock);
  MovingRefKey op(apRef->TESObjectREFR_GetHandle(), apRef->parentCell->formID);
  unsigned refdata = 0;
  LoadedRefArrayRefOpMap_at_8.GetAt(op, refdata);
  if (abAdd)
    refdata = (refdata & ~8u) | 4;
  else
    refdata = (refdata & ~4u) | 8;
  LoadedRefArrayRefOpMap_at_8.SetAt(op, refdata);
}
}   // namespace ns_TESObjectCELL_QueueMovingRefOperation

// @f4 0x1403e16c0
namespace ns_TESObjectCELL_AddAnimatedRef {
extern __declspec(thread) uint32_t etMemContextS_2;

struct ContextSlot {
    uint32_t old;
    explicit ContextSlot(uint32_t context) : old(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = old; }
};

struct Ref {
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
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void* v140();
};

struct Inner {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* v4();
};

struct Target {
    uint64_t pad[0x1a];
    uint8_t* data;
};

struct Key {
    uint32_t value;
    uint32_t extra;
};

Key* TESObjectREFR_GetHandle(Ref* obj, void* out);
void AddUnique_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator(void* table, const Key* key);

void TESObjectCELL_AddAnimatedRef(Target* self, Ref* apRef)
{
    ContextSlot context(0x67);
    if (self->data && apRef) {
        Inner* first = (Inner*)apRef->v140();
        if (first) {
            Key key;
            uint32_t handle = TESObjectREFR_GetHandle(apRef, &key)->value;
            key.extra = 0;
            key.value = handle;
            Inner* other = (Inner*)apRef->v140();
            void* obj = other->v4();
            if (obj) {
                AddUnique_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator(self->data + 0xf0, &key);
            }
        }
    }
    context.Restore();
}
}   // namespace ns_TESObjectCELL_AddAnimatedRef

// @f4 0x1403e18e0
namespace ns_TESObjectCELL_KillRefVelocities {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void* vf140();
    uint8_t pad8[0xe8];
    void* mf0; // +0xf0
};

struct Object2
{
    uint8_t pad0[0x60];
    void* m60; // +0x60
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    int m8; // +0x8
};

extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;
Object2* TESObjectCELL_GetbhkWorld(void*);
void* BSVisit_TraverseScenegraphNPCollision_lambda_35d78784(void*, void*);
void* hknpBSWorld_markForWrite(void*);
void* hknpBSWorld_unmarkForWrite(void*);
void* hknpBSWorld_unmarkForRead(void*);

void TESObjectCELL_KillRefVelocities(void* apThis, Object* arRef)
{
    StackObj20 tmp;
    StackObj30 tmp2;
    void* value10;
    Object2* result;
    Object2* result2;
    void* result3;
    void* result4;
    void* result5;
    void* result6;
    void* result7;
    value10 = apThis;
    if (arRef->mf0 != 0)
    {
        result = (Object2*)TESObjectCELL_GetbhkWorld(apThis);
        void* value4;
        if (result != 0)
        {
            result2 = (Object2*)TESObjectCELL_GetbhkWorld(apThis);
            value4 = result2->m60;
        }
        else
        {
            value4 = 0;
        }
        tmp.m0 = value4;
        tmp.m8 = 1;
        if (bhkAutoWorldMark_UseEmptyMarks == 0)
        {
            if (value4 == 0)
            {
                goto L_83;
            }
            result3 = hknpBSWorld_markForWrite(value4);
        }
        else
        {
            tmp.m0 = 0;
            tmp.m8 = 2;
        }
        L_83: ;
        tmp2.m8 = value4;
        tmp2.m0 = &tmp;
        result4 = arRef->vf140();
        result5 = BSVisit_TraverseScenegraphNPCollision_lambda_35d78784(result4, &tmp2);
        if (tmp.m0 != 0)
        {
            if (tmp.m8 == 0)
            {
                result6 = hknpBSWorld_unmarkForRead(tmp.m0);
                return;
            }
            result7 = hknpBSWorld_unmarkForWrite(tmp.m0);
        }
        value10 = value4;
    }
}
}   // namespace ns_TESObjectCELL_KillRefVelocities

// @f4 0x1403e1e80
namespace ns_TESObjectCELL_AddSkyActorRef {
struct ObjectReference;

struct ObjectHandle
{
    uint32_t value;
};

struct HandleArray
{
    ObjectHandle* entries;
    uint32_t capacity;
    uint32_t reserved0c;
    uint32_t count;
};

struct ReferenceSet
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;
    uint64_t reserved20;
    uint64_t reserved28;
    uint64_t reserved30;
    uint64_t reserved38;
    uint64_t reserved40;
    uint64_t reserved48;
    uint64_t reserved50;
    uint64_t reserved58;
    uint64_t reserved60;
    uint64_t reserved68;
    uint64_t reserved70;
    uint64_t reserved78;
    uint64_t reserved80;
    uint64_t reserved88;
    uint64_t reserved90;
    uint64_t reserved98;
    uint64_t reserveda0;
    uint64_t reserveda8;
    uint64_t reservedb0;
    uint64_t reservedb8;
    uint64_t reservedc0;
    uint64_t reservedc8;
    uint64_t reservedd0;
    uint64_t reservedd8;
    uint64_t reservede0;
    uint64_t reservede8;
    uint64_t reservedf0;
    uint64_t reservedf8;
    uint64_t reserved100;
    uint64_t reserved108;
    uint64_t reserved110;
    uint64_t reserved118;
    uint64_t reserved120;
    uint64_t reserved128;
    uint64_t reserved130;
    uint64_t reserved138;
    uint64_t reserved140;
    uint64_t reserved148;
    HandleArray handles;
};

struct ReferenceTracker
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;
    uint64_t reserved20;
    uint64_t reserved28;
    uint64_t reserved30;
    uint64_t reserved38;
    uint64_t reserved40;
    uint64_t reserved48;
    uint64_t reserved50;
    uint64_t reserved58;
    uint64_t reserved60;
    uint64_t reserved68;
    uint64_t reserved70;
    uint64_t reserved78;
    uint64_t reserved80;
    uint64_t reserved88;
    uint64_t reserved90;
    uint64_t reserved98;
    uint64_t reserveda0;
    uint64_t reserveda8;
    uint64_t reservedb0;
    uint64_t reservedb8;
    uint32_t lockOwner;
    uint32_t lockDepth;
    uint64_t reservedc8;
    ReferenceSet* set;
};

extern __declspec(thread) int32_t etMemContextS_2;

void TESObjectCELL_CellRefLockEnter(ReferenceTracker* tracker);
void TESObjectCELL_CellRefLockLeave(ReferenceTracker* tracker);
ObjectHandle* TESObjectREFR_GetHandle(ObjectReference* reference, ObjectHandle* handle);

uint32_t AddUnique_Workshop_2(HandleArray* handles, const ObjectHandle* handle);

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }

    void Leave() { etMemContextS_2 = previous; }
};

void TESObjectCELL_AddSkyActorRef(ReferenceTracker* tracker, ObjectReference* reference)
{
    AllocationContext scope;
    scope.Enter(0x67);
    if (tracker->set && reference)
    {
        TESObjectCELL_CellRefLockEnter(tracker);
        ObjectHandle handle;
        ObjectHandle* newHandle = TESObjectREFR_GetHandle(reference, &handle);
        AddUnique_Workshop_2(&tracker->set->handles, newHandle);
        TESObjectCELL_CellRefLockLeave(tracker);
    }
    scope.Leave();
}
}   // namespace ns_TESObjectCELL_AddSkyActorRef

// @f4 0x1403e1f20
namespace ns_TESObjectCELL_RemoveSkyActorRef {
struct ObjectReference;
struct ReferenceSet;

extern __declspec(thread) int32_t etMemContextS_2; // current allocation context of this thread

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }
    void Leave() { etMemContextS_2 = previous; }
};

struct ProcessData
{
    uint8_t reserved000[0x150];
    ReferenceSet* trackedReferences;
};

const uint32_t* TESObjectREFR_GetHandle(ObjectReference* reference, uint32_t* handle);
void RemoveFirstEqual_TESObjectCELL_Reference_3(ReferenceSet** set, const uint32_t* handle);

struct ReferenceOwner
{
    uint8_t reserved000[0xd0];
    ProcessData* process;

    void TESObjectCELL_CellRefLockEnter();
    void TESObjectCELL_CellRefLockLeave();
    void TESObjectCELL_RemoveSkyActorRef(ObjectReference* reference);
};

// Adds the reference's handle to the tracked set of the process data, under the owner's lock.
void ReferenceOwner::TESObjectCELL_RemoveSkyActorRef(ObjectReference* reference)
{
    AllocationContextScope scope;
    scope.Enter(0x67);
    if (process && reference)
    {
        TESObjectCELL_CellRefLockEnter();
        uint32_t handle;
        RemoveFirstEqual_TESObjectCELL_Reference_3(&process->trackedReferences, TESObjectREFR_GetHandle(reference, &handle));
        TESObjectCELL_CellRefLockLeave();
    }
    scope.Leave();
}
}   // namespace ns_TESObjectCELL_RemoveSkyActorRef

// @f4 0x1403e2220
namespace ns_TESObjectCELL_RemoveFlightAvoidArea {
extern "C" {
    extern void RemoveFirstEqual_TESObjectCELL_Reference_3(void* rcx);
}

extern "C" void TESObjectCELL_RemoveFlightAvoidArea(void* rcx)
{
    void* unk_d0 = *(void**)((uint8_t*)rcx + 0xD0);

    if (unk_d0 != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)unk_d0 + 0x168;
        RemoveFirstEqual_TESObjectCELL_Reference_3(adjusted_ptr);
    }
}
}   // namespace ns_TESObjectCELL_RemoveFlightAvoidArea

// @f4 0x1403e2400
namespace ns_TESObjectCELL_AddDecalRef {
// src: PC_PDB_2019 0x1403e2400

extern "C" __declspec(thread) unsigned int etMemContextS_2;

struct NiRefObject {
    volatile long m_refCount;
    virtual void ReleaseRef();
    virtual void DecRef();
};

class TESObjectREFR {
public:
    void** m_vtable;
};
struct PrefHolder {
    TESObjectREFR* p;
    operator TESObjectREFR*() const { return p; }
    TESObjectREFR* operator->() const { return p; }
};
class HandleManager;

template <unsigned int IndexBits, unsigned int GenerationBits>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(BSPointerHandle const&);
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    operator T*() const { return m_pObject; }
    ~NiPointer() throw() {}
};

static inline void releaseRefr(TESObjectREFR* p) throw() {
    NiRefObject* rc = (NiRefObject*)((char*)p + 0x20);
    long old = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((old - 1) & 0x3ff) == 0)
        rc->DecRef();
}

template <class T, class M = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
        NiPointer<T>& aOut) throw();
};

class TESObjectCELL {
public:
    char pad0[0xd0];
    struct LoadedCellData* m_pLoadedData;
    bool AddDecalRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) throw();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

struct LoadedCellData {
    char pad0[0x138];
    BSTArray<uint32_t, BSTArrayHeapAllocator> ReferencesA;
};

struct AutoAllocContext {
    unsigned int prev;
    explicit AutoAllocContext(unsigned int value) : prev(etMemContextS_2) {
        etMemContextS_2 = value;
    }
    ~AutoAllocContext() { etMemContextS_2 = prev; }
};

bool TESObjectCELL::AddDecalRef(
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef)
{
    AutoAllocContext context(0x67);
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    PrefHolder pref = { spref.m_pObject };

    bool result;
    if (m_pLoadedData && pref.p &&
        ((void* (__thiscall *)(TESObjectREFR*))pref.p->m_vtable[140])(pref.p)) {
        result = true;
        BSTArray<uint32_t, BSTArrayHeapAllocator>* refs = &m_pLoadedData->ReferencesA;
        BSTArrayBase* pbase = (BSTArrayBase*)((char*)refs + 0x10);
        uint32_t cap = refs->capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)refs);
        uint32_t index = pbase->AddUninitialized(functor, cap, 4);
        if (index != (uint32_t)-1) {
            uint32_t* p = (uint32_t*)refs->data + index;
            if (p) *p = ahRef.m_handle;
        }
    } else result = false;
    if (pref.p) releaseRefr(pref.p);
    return result;
}
}   // namespace ns_TESObjectCELL_AddDecalRef

// @f4 0x1403e2520
namespace ns_TESObjectCELL_RemoveDecalRef {
extern __declspec(thread) int32_t etMemContextS_2;

struct MemoryContextScope
{
    int32_t previousContext;

    void Enter(int32_t aiContext)
    {
        previousContext = etMemContextS_2;
        etMemContextS_2 = aiContext;
    }

    void Leave()
    {
        etMemContextS_2 = previousContext;
    }
};

template <int Bits, int Gen>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

class TESObjectREFR;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther)
    {
        this->m_handle = arOther.m_handle;
    }

    bool operator==(const BSPointerHandle& arOther) const
    {
        return this->m_handle == arOther.m_handle;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* QData() { return static_cast<T*>(this->data); }
    const T* QData() const { return static_cast<const T*>(this->data); }

    uint32_t Find(const T& arItem) const
    {
        uint32_t uiCount = this->size;
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < uiCount && uiFound == 0xFFFFFFFF; ++i)
        {
            if (QData()[i] == arItem)
            {
                uiFound = i;
            }
        }
        return uiFound;
    }

    void RemoveFast(uint32_t auiIndex)
    {
        uint32_t uiTrailing = this->size - auiIndex - 1;
        uint32_t uiMoveCount = uiTrailing < 1 ? uiTrailing : 1;
        this->MoveItems(QData(), auiIndex, this->size - uiMoveCount, uiMoveCount, sizeof(T));
        --this->size;
    }
};

struct LOADED_CELL_DATA
{
    uint64_t cellDataHeader[0x138 / 8];
    BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator> DecalRefsA;
};

class TESObjectCELL
{
public:
    uint64_t cellHeader[0xd0 / 8];
    LOADED_CELL_DATA* pLoadedData;

    void RemoveDecalRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
};

// src: PC_PDB_2019 0x1403e2520
void TESObjectCELL::RemoveDecalRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef)
{
    MemoryContextScope contextScope;
    contextScope.Enter(0x67);
    if (pLoadedData)
    {
        uint32_t uiIndex = pLoadedData->DecalRefsA.Find(ahRef);
        if (uiIndex != 0xFFFFFFFF)
        {
            pLoadedData->DecalRefsA.RemoveFast(uiIndex);
        }
    }
    contextScope.Leave();
}
}   // namespace ns_TESObjectCELL_RemoveDecalRef

// @f4 0x1403e2600
namespace ns_TESObjectCELL_UpdateAllDecals {
uint64_t TESObjectCELL_ForEachDecalRef(uint64_t, uint64_t);
uint64_t TESObjectCELL_IDecalRefFunctor_dtor(uint64_t);

extern unsigned char UpdateAllDecalsRefFunctor_vftable[];

uint64_t TESObjectCELL_UpdateAllDecals(uint64_t arg1)
{
    uint64_t outputValue1;
    outputValue1 = reinterpret_cast<uintptr_t>(UpdateAllDecalsRefFunctor_vftable);
    TESObjectCELL_ForEachDecalRef(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t callResult2 = TESObjectCELL_IDecalRefFunctor_dtor(reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace ns_TESObjectCELL_UpdateAllDecals

// @f4 0x1403e2630
namespace ns_TESObjectCELL_ApplyAllDecals {
struct TESObjectCELL;

struct DecalReferenceFunctor
{
    const void** vtable;
};

extern const void* ApplyAllDecalsRefFunctor_vftable[];
extern bool bhkWorld_bPickCountOverride;

void bhkWorld_SetPickCountOverride(bool enabled);
void TESObjectCELL_ForEachDecalRef(TESObjectCELL* cell, DecalReferenceFunctor* visitor);
void TESObjectCELL_IDecalRefFunctor_dtor(DecalReferenceFunctor* visitor);

void TESObjectCELL_ApplyAllDecals(TESObjectCELL* cell)
{
    const bool previous = bhkWorld_bPickCountOverride;
    bhkWorld_SetPickCountOverride(true);

    DecalReferenceFunctor applyAllDecals = { ApplyAllDecalsRefFunctor_vftable };
    TESObjectCELL_ForEachDecalRef(cell, &applyAllDecals);

    bhkWorld_SetPickCountOverride(previous);
    TESObjectCELL_IDecalRefFunctor_dtor(&applyAllDecals);
}
}   // namespace ns_TESObjectCELL_ApplyAllDecals

// @f4 0x1403e2690
namespace ns_TESObjectCELL_GetWaterRefList {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x1a8.  src: reasoned name
struct Part {
    char unknown000[0x1a8];
    Member member;
};

// An object with an optional part at +0xd0.  src: reasoned name
struct Owner {
    char unknown000[0xd0];
    Part* part;

    Member* TESObjectCELL_GetWaterRefList() const;
};

// The part's member, or the default when there is no part.
Member* Owner::TESObjectCELL_GetWaterRefList() const
{
    return part ? &part->member : 0;
}
}   // namespace ns_TESObjectCELL_GetWaterRefList

// @f4 0x1403e5020
namespace ns_lambda_21f68619_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(DispatchSink* sink, Record* record);

bool lambda_21f68619_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_21f68619_operator_call

// @f4 0x1403e5070
namespace ns_lambda_21f68619_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_21f68619_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_21f68619_helper_func_cdecl

// @f4 0x1403e5110
namespace ns_lambda_8b1690be_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_8b1690be_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_8b1690be_operator_call

// @f4 0x1403e5130
namespace ns_lambda_8b1690be_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_8b1690be_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_8b1690be_helper_func_cdecl

// @f4 0x1403e51c0
namespace ns_lambda_ba57f66f_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_28;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_2(DispatchSink* sink, Record* record);

bool lambda_ba57f66f_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_28;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_ba57f66f_operator_call

// @f4 0x1403e5210
namespace ns_lambda_ba57f66f_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_28;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ba57f66f_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_28);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_ba57f66f_helper_func_cdecl

// @f4 0x1403e5360
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Add_TESObjectREFR {
// A reference-counted object the array keeps pointers to.
struct ReferencedObject {
    void* dispatch;
    uint64_t unk08[4];
    long referenceCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct ObjectPointer_1403e5360 {
    ReferencedObject* object;

    explicit ObjectPointer_1403e5360(ReferencedObject* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

// A BSTArray of ObjectPointer on the heap allocator.
struct ObjectPointerArray : BSTArrayHeapAllocator {
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Add_TESObjectREFR(ObjectPointerArray* array, ReferencedObject* object)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    uint32_t index = array->base.AddUninitialized(allocator, array->capacity, sizeof(ObjectPointer_1403e5360));
    if (index != uint32_t(-1))
        new (static_cast<ObjectPointer_1403e5360*>(array->data) + index) ObjectPointer_1403e5360(object);
    return index;
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Add_TESObjectREFR

// @f4 0x1403e53d0
namespace ns_AddUnique_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator {
// One entry: a key and its value.
struct KeyedEntry
{
    uint32_t key;
    uint32_t value;
};

// BSTArray<KeyedEntry> laid out as allocator then count.
struct KeyedEntryArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10

    // Index of the entry with the same key, or -1.
    uint32_t Find(const KeyedEntry& entry) const
    {
        uint32_t index = (uint32_t)-1;
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<KeyedEntry*>(allocator.data)[i].key == entry.key)
                index = i;
        }
        return index;
    }

    // Appends a copy of the entry; returns its index, or -1 when the array cannot grow.
    uint32_t Append(const KeyedEntry& entry)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(KeyedEntry));
        if (index != (uint32_t)-1)
        {
            KeyedEntry* slot = static_cast<KeyedEntry*>(allocator.data) + index;
            if (slot)
            {
                slot->key = entry.key;
                slot->value = entry.value;
            }
        }
        return index;
    }

    uint32_t AddUnique_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator(const KeyedEntry& entry);
};

// Returns the index of the entry with the same key, appending a copy when there is none (-1 on failure).
uint32_t KeyedEntryArray::AddUnique_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator(const KeyedEntry& entry)
{
    uint32_t index = Find(entry);
    if (index == (uint32_t)-1)
    {
        index = Append(entry);
    }
    return index;
}
}   // namespace ns_AddUnique_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator

// @f4 0x1403e5470
namespace ns_BSCRC32_CRC_BSMultiBoundNode_BSMultiBoundNode_u_int {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BSMultiBoundNode_BSMultiBoundNode_u_int: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BSMultiBoundNode_BSMultiBoundNode_u_int(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_BSMultiBoundNode_BSMultiBoundNode_u_int

// @f4 0x1403e5490
namespace ns_BSCRC32_CRC_BSMultiBoundNode_BSMultiBoundNode_u_int_BSIntToType_8 {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_BSMultiBoundNode_BSMultiBoundNode_u_int_BSIntToType_8(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&value, *source, scale);
    return value;
}
}   // namespace ns_BSCRC32_CRC_BSMultiBoundNode_BSMultiBoundNode_u_int_BSIntToType_8

// @f4 0x1403e54b0
namespace ns_BSCRC32_CRC_TESObjectCELL_Reference {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_TESObjectCELL_Reference: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_TESObjectCELL_Reference(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_TESObjectCELL_Reference

// @f4 0x1403e54d0
namespace ns_BSCRC32_CRC_TESObjectCELL_Reference_2 {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_TESObjectCELL_Reference_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&value, *source, scale);
    return value;
}
}   // namespace ns_BSCRC32_CRC_TESObjectCELL_Reference_2

// @f4 0x1403e5510
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESObjectCELL_Reference {
struct ScatterTableEntry
{
    uint32_t key;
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

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint32_t* key)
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
                    } else {
                        entry->next = 0;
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESObjectCELL_Reference

// @f4 0x1403e55e0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESObjectCELL_Reference_2 {
struct ScatterTableEntry
{
    uint32_t key;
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

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint32_t* key)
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
                    } else {
                        entry->next = 0;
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESObjectCELL_Reference_2

// @f4 0x1403e5710
namespace ns_Find_TESObjectCELL_Reference {
struct Entry
{
    uint32_t id;                // 0x00
    uint32_t value;             // 0x04
};

struct EntryArray
{
    Entry* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10
};

// Returns the index (from start on) of the entry with the given id, or -1.
int Find_TESObjectCELL_Reference(EntryArray* array, const uint32_t* id, uint32_t start)
{
    int index = -1;
    uint32_t count = array->size;
    for (uint32_t i = start; i < count; ++i)
    {
        if (index != -1)
            break;
        if (array->data[i].id == *id)
            index = i;
    }
    return index;
}
}   // namespace ns_Find_TESObjectCELL_Reference

// @f4 0x1403e5760
namespace ns_Find_TESObjectCELL_Reference_2 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride8(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 2 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_TESObjectCELL_Reference_2

// @f4 0x1403e57b0
namespace ns_Find_TESObjectCELL_Reference_3 {
namespace {
class QueuedNodeAttaches;
}

class NiNode;
template <class T>
class NiPointer {
    T* ptr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class T, class Predicate, class Allocator, class Value>
unsigned Find(const BSTArray<T, Allocator>&, const Value&, unsigned, Predicate&);

typedef std::unique_ptr<QueuedNodeAttaches> Attachment;
typedef NiPointer<NiNode> NodePointer;
typedef bool AttachmentPredicate(const Attachment&, const NodePointer&);

// src: PC_PDB_2019 0x1403e57b0
template <>
unsigned Find<Attachment, AttachmentPredicate, BSTArrayHeapAllocator, NodePointer>(
    const BSTArray<Attachment, BSTArrayHeapAllocator>& arArray, const NodePointer& arValue,
    unsigned aiStartIndex, AttachmentPredicate& arFunctor)
{
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(static_cast<const Attachment*>(arArray.data)[i], arValue))
            found = i;
    }
    return found;
}
}   // namespace ns_Find_TESObjectCELL_Reference_3

// @f4 0x1403e5820
namespace ns_Find_TESObjectCELL_Reference_4 {
struct QueueRecord
{
    void* payload;
};

struct QueuePage
{
    QueueRecord records[128];
    QueuePage* next;
};

struct QueueIterator
{
    QueueRecord* record;
    QueuePage* page;

    QueueIterator(QueueRecord* position, QueuePage* owner)
        : record(owner ? position : 0), page(owner) {}

    explicit QueueIterator(QueueRecord* finish) : record(finish), page(0) {}

    void Advance()
    {
        ++record;
        if (record >= page->records + 128)
        {
            page = page->next;
            if (page)
            {
                record = page->records;
            }
        }
    }

    bool operator!=(const QueueIterator& other) const
    {
        return record != other.record;
    }
};

struct PagedQueue
{
    QueuePage* firstPage;
    QueuePage** appendLink;
    QueuePage* lastPage;
    QueuePage* freePages;
    QueueRecord* writeCursor;
    QueueRecord* readCursor;

    QueueIterator End() const
    {
        QueueRecord* finish = writeCursor;
        if (lastPage && finish >= lastPage->records + 128 && lastPage->next)
        {
            finish = lastPage->next->records;
        }
        return QueueIterator(finish);
    }

    QueueIterator Begin() const
    {
        return readCursor == writeCursor
            ? End()
            : QueueIterator(readCursor, firstPage);
    }
};

typedef bool (*QueuePredicate)(const QueueRecord* record, void* context);

int32_t Find_TESObjectCELL_Reference_2(const PagedQueue* queue, void* context, QueuePredicate predicate)
{
    int32_t index = 0;
    QueueIterator current = queue->Begin();
    const QueueIterator end = queue->End();
    for (; current != end; ++index, current.Advance())
    {
        if (predicate(current.record, context))
        {
            return index;
        }
    }
    return -1;
}
}   // namespace ns_Find_TESObjectCELL_Reference_4

// @f4 0x1403e5920
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_TESObjectCELL_Reference {
// src: reasoned partial layouts for the graph state accessed by the visitor
struct AnimationGraphRuntimeState {
    std::aligned_storage<0x190, 8>::type graphData;
    bool hasUserControlledClip;
};

class BShkbAnimationGraph {
public:
    std::aligned_storage<0x370, 8>::type graphData;
    AnimationGraphRuntimeState* runtimeState;
};

extern const char* const* BShkbAnimationGraph_GetGraphTypeImpl(BShkbAnimationGraph* graph) throw(); // Q14: The graph getter performs no throwing work.
extern const char* BShkbAnimationGraph_GraphTypeName;

// src: PC_PDB_2019 (manager layout and graph functor)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class T, unsigned int InlineCount>
class BSTSmallArray;

template <>
class BSTSmallArray<BShkbAnimationGraph*, 1> {
public:
    uint32_t capacityAndFlags;
    union {
        BShkbAnimationGraph* inlineGraph;
        BShkbAnimationGraph** heapGraphs;
    };
    uint32_t size;

    BShkbAnimationGraph*& operator[](uint32_t index)
    {
        const uint32_t inlineStorageFlag = 0x80000000;
        return (capacityAndFlags & inlineStorageFlag ? &inlineGraph : heapGraphs)[index];
    }
};

class BSAnimationGraphChannel;
struct BSAnimationGraphEvent;

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class BSIntrusiveRefCounted {
    uint32_t refCount;
};

struct BSAnimationGraphVariableCache {
    std::aligned_storage<0x40, 8>::type variables;
};

struct BSAnimationGraphEventQueueEntry {
    const char* eventName;
    const char* eventPayload;
};

namespace BSContainer {
    // src: reasoned iteration results
    enum ForEachResult {
        kStop,
        kContinue
    };
}

namespace {
    // src: PC_PDB_2019 (functor name)
    struct FindUserControlledClipGenerator {
        bool found;

        BSContainer::ForEachResult operator()(BShkbAnimationGraph& graph)
        {
            BSContainer::ForEachResult result = BSContainer::kContinue;
            AnimationGraphRuntimeState* state = graph.runtimeState;
            const bool hasUserControlledClip = state && state->hasUserControlledClip;
            if (hasUserControlledClip) {
                found = hasUserControlledClip;
                result = BSContainer::kStop;
            }
            return result;
        }
    };
}

namespace AnimationSystemUtils {
    template <class Functor>
    struct VisithkbGraphFunctor {
        Functor& rFunctor;

        BSContainer::ForEachResult operator()(BShkbAnimationGraph* const& graph) const
        {
            BSContainer::ForEachResult result = BSContainer::kContinue;
            if (graph && *BShkbAnimationGraph_GetGraphTypeImpl(graph) == BShkbAnimationGraph_GraphTypeName) {
                result = rFunctor(*graph);
            }
            return result;
        }
    };
}

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    template <class Functor>
    void ForEachAnimationGraph(Functor& arFunctor);

private:
    BSTArray<BSAnimationGraphChannel*> spBoundChannelA;
    BSTArray<BSAnimationGraphChannel*> spBumpedChannelA;
    BSTSmallArray<BShkbAnimationGraph*, 1> spGraphA;
    BSTArray<BSAnimationGraphManager*> spSubManagersA;
    BSTArray<BSAnimationGraphEventQueueEntry> EventQueueA;
    BSAnimationGraphVariableCache VariableCache;
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
    uint32_t uiActiveGraph;
    uint32_t uiGenerateDepth;
};

// src: PC_PDB_2019 (scope for the thread's allocation context)
class AutoMemContext {
    uint32_t previousContext;

public:
    explicit AutoMemContext(uint32_t context) : previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    void Restore() const
    {
        etMemContextS_2 = previousContext;
    }
};

// src: PC_PDB_2019 0x1403e5920
template <>
void BSAnimationGraphManager::ForEachAnimationGraph(
    AnimationSystemUtils::VisithkbGraphFunctor<FindUserControlledClipGenerator>& arFunctor)
{
    // src: reasoned allocation context for animation graph traversal
    const uint32_t animationGraphContext = 0x73;
    // Q14: Save the context in the constructor and restore it after the lock scope.
    const AutoMemContext context(animationGraphContext);
    {
        BSAutoLock<BSSpinLock> lock(slUpdateLock);

        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (uint32_t index = 0; index < spGraphA.size; ++index) {
            if (result != BSContainer::kContinue) {
                break;
            }

            result = arFunctor(spGraphA[index]);
        }
    }
    context.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_TESObjectCELL_Reference

// @f4 0x1403e5a50
namespace ns_BSTScatterTableKernel_GetAt_TESObjectCELL_Reference {
// One bucket-chain entry: key (handle bits + tag), value, and the next entry.
// src: PDB 1.10.155
struct ScatterEntry
{
    unsigned int handleBits; // Key.First.iBits
    unsigned int keyTag;     // Key.Second
    unsigned int value;      // Value
    unsigned int reserved;   // aligns next to its natural boundary
    ScatterEntry* next;      // pNext
};

// Per-table kernel state. src: PDB 1.10.155
struct ScatterKernel
{
    unsigned int reserved0;
    unsigned int uiSize; // number of buckets, a power of two
    unsigned int reserved1;
    unsigned int reserved2;
    ScatterEntry* terminator; // pTerminator
};

// Finds a key in a scatter-table bucket chain and returns its value.
bool BSTScatterTableKernel_GetAt_TESObjectCELL_Reference(ScatterKernel* table, const ScatterEntry* buckets,
                   unsigned int hashValue, const ScatterEntry* key,
                   unsigned int* outValue)
{
    const ScatterEntry* found = nullptr;
    if (buckets != nullptr)
    {
        const ScatterEntry* entry =
            &buckets[hashValue & (table->uiSize - 1)];
        if (entry != nullptr && entry->next != nullptr)
        {
            while (entry->handleBits != key->handleBits ||
                   entry->keyTag != key->keyTag)
            {
                entry = entry->next;
                if (entry == nullptr || entry == table->terminator)
                    goto finish;
            }
            found = entry;
        }
    }
finish:
    bool result = found != nullptr;
    if (result)
        *outValue = found->value;
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESObjectCELL_Reference

// @f4 0x1403e5b50
namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_0655501c {
struct SubMap {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(SubMap* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate_lambda_0655501c(SubMap* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t etMemContextS_2;

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct AutoWriteLock {
    void* lock;
    AutoWriteLock(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) { prev = etMemContextS_2; etMemContextS_2 = v; }
    ~AutoTag() { etMemContextS_2 = prev; }
};

struct Handler {
    uint64_t unk00[4];
    SubMap* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: reasoned name
void Handler::Dispatch(void* a2, void* a3) {
    AutoTag tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr(), sizeof(SubMap), 0, false);
        SubMap* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&subMap, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock guard(&created->lock);
            }
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(created);
            MemoryManager_Deallocate(GetMemMgr(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate_lambda_0655501c(subMap, a2, a3);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_0655501c

// @f4 0x1403e5ca0
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_TESObjectCELL_Reference {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_TESObjectCELL_Reference(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESObjectCELL_Reference
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403e5d60
namespace ns_BSTScatterTableBase_KillTable_lambda_929c5b2e_bool {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct MapKey {
    __forceinline MapKey(const MapKey& other) : first(other.first), second(other.second) {}

    uint32_t first;
    uint32_t second;
};

struct MapEntry {
    MapKey key;
    uint32_t value;
    uint32_t unk0c;
    MapEntry* next;
};

struct MapVisitor;
void lambda_929c5b2e_operator_call(MapVisitor* visitor, MapKey* key, uint32_t value);

struct KeyMap {
    void BSTScatterTableBase_KillTable_lambda_929c5b2e_bool(MapVisitor* visitor, bool release);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t freeIndex;
    uint8_t unk10[0x10];
    MapEntry* entries;
};

// Reports and clears every used entry, optionally freeing the table.
void KeyMap::BSTScatterTableBase_KillTable_lambda_929c5b2e_bool(MapVisitor* visitor, bool release) {
    MapEntry* entry = entries;
    if (entry) {
        uint32_t remaining = capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                MapKey key = entry->key;
                lambda_929c5b2e_operator_call(visitor, &key, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (release) {
            MapEntry* block = entries;
            GetMemoryManager()->Deallocate(block, false);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    freeIndex = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_929c5b2e_bool

// @f4 0x1403e5e30
namespace ns_RemoveFirstEqual_TESObjectCELL_Reference {
// An animated reference stored in a loaded cell; its handle bits identify the object.  // src: PDB 1.10.155
struct AnimatedRefObject
{
    uint32_t handleBits;
    uint32_t reserved;
};

// Array of animated references held by a loaded cell.  // src: PDB 1.10.155
struct AnimatedRefArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// RemoveFirstEqual<LOADED_CELL_DATA::AnimatedRefObject, ArrayEqualFunctor<...>, BSTArrayHeapAllocator, ...>  // src: PDB 1.10.155
bool RemoveFirstEqual(AnimatedRefArray* arArray, const AnimatedRefObject* arValue, const void* arFunctor)
{
    uint32_t iSize = arArray->size;
    uint32_t iFound = 0xFFFFFFFFu;
    uint32_t i = 0;
    if (iSize != 0) {
        do {
            if (iFound != 0xFFFFFFFFu)
                break;
            if (((const AnimatedRefObject*)arArray->data)[i].handleBits == arValue->handleBits)
                iFound = i;
            ++i;
        } while (i < iSize);
        if (iFound != 0xFFFFFFFFu) {
            if (iSize == 1) {
                if (arArray->data != nullptr)
                    arArray->size = 0;
            } else {
                arArray->MoveItems(arArray->data, iFound, iFound + 1, iSize - iFound - 1, 8);
                --arArray->size;
            }
        }
    }
    return iFound != 0xFFFFFFFFu;
}
}   // namespace ns_RemoveFirstEqual_TESObjectCELL_Reference

// @f4 0x1403e5ed0
namespace ns_RemoveFirstEqual_TESObjectCELL_Reference_2 {
struct KeyEntry {
    uint32_t unk00;
    uint32_t unk04;
};

struct KeyList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool RemoveFirstEqual_TESObjectCELL_Reference(KeyList* list, uint32_t* value)
{
    uint32_t count = list->base.size;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i) {
        if (static_cast<KeyEntry*>(list->allocator.data)[i].unk00 == *value)
            index = i;
    }

    if (index != ~0u) {
        if (list->base.size == 1) {
            if (list->allocator.data != 0)
                list->base.size = 0;
        } else {
            list->base.MoveItems(list->allocator.data, index, index + 1,
                                 list->base.size - index - 1, sizeof(KeyEntry));
            --list->base.size;
        }
    }

    return index != ~0u;
}
}   // namespace ns_RemoveFirstEqual_TESObjectCELL_Reference_2

// @f4 0x1403e5f70
namespace ns_RemoveFirstEqual_TESObjectCELL_Reference_3 {
// RemoveFirstEqual_TESObjectCELL_Reference_2: removes the given value from an array of 32-bit values and says whether it was there: the first
// equal element is found, and the elements after it move down one place (an array of one element is just emptied).
// The array uses include/ BSTArray.h; the owning struct is a private stand-in in own words.

struct ValueArray
{
    bool RemoveFirstEqual_TESObjectCELL_Reference_2(const uint32_t& value);

    uint32_t Find(const uint32_t& value) const
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<uint32_t*>(allocator.data)[i] == value)
                index = i;
        }
        return index;
    }

    void Clear()
    {
        if (allocator.data)
            base.size = 0;
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1)
            Clear();
        else
        {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(uint32_t));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool ValueArray::RemoveFirstEqual_TESObjectCELL_Reference_2(const uint32_t& value)
{
    uint32_t index = Find(value);
    if (index != 0xFFFFFFFF)
        RemoveAt(index);
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_TESObjectCELL_Reference_3

// @f4 0x1403e6010
namespace ns_RemoveFirstEqual_TESObjectCELL_Reference_4 {
// RemoveFirstEqual_TESObjectCELL_Reference_3: removes the given value from an array of 32-bit values and says whether it was there: the first
// equal element is found, and the elements after it move down one place (an array of one element is just emptied).
// The array uses include/ BSTArray.h; the owning struct is a private stand-in in own words.

struct ValueArray
{
    bool RemoveFirstEqual_TESObjectCELL_Reference_3(const uint32_t& value);

    uint32_t Find(const uint32_t& value) const
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<uint32_t*>(allocator.data)[i] == value)
                index = i;
        }
        return index;
    }

    void Clear()
    {
        if (allocator.data)
            base.size = 0;
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1)
            Clear();
        else
        {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(uint32_t));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool ValueArray::RemoveFirstEqual_TESObjectCELL_Reference_3(const uint32_t& value)
{
    uint32_t index = Find(value);
    if (index != 0xFFFFFFFF)
        RemoveAt(index);
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_TESObjectCELL_Reference_4

// @f4 0x1403e60b0
namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

struct BSMultiBoundNode;

struct PtrHandle { unsigned int uiBits; PtrHandle& operator=(const PtrHandle& arOther) { uiBits = arOther.uiBits; return *this; } };
struct HandleEntry {
    BSMultiBoundNode* key;
    PtrHandle value;
    HandleEntry* next;
};

struct NoOpFunctor {};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference(HandleEntry* apEntries);
    bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference(HandleEntry* apTable, unsigned int auiHashValue, BSMultiBoundNode* const& aKey, const PtrHandle& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x1403e60b0
bool HandleKernel::BSTScatterTableKernel_SetAt_TESObjectCELL_Reference(HandleEntry* apTable, unsigned int auiHashValue, BSMultiBoundNode* const& aKey, const PtrHandle& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            pEntry->key = aKey;
            pEntry->value = aValue;
            pEntry->next = pSent;
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->key == aKey) {
                    pIter->value = aValue;
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(pEntry->key), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        HandleEntry* pNext = pEntry->next;
                        pFree->key = aKey;
                        pFree->value = aValue;
                        pFree->next = pNext;
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        HandleEntry* pSent = pSentinel;
                        pEntry->key = aKey;
                        pEntry->value = aValue;
                        pEntry->next = pSent;
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference

// @f4 0x1403e6220
namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_2 {
struct ScatterEntry {
    uint64_t key;
    ScatterEntry* next;

    ScatterEntry(const uint64_t& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const uint64_t* unusedVal);
};

// src: PC_PDB_2019 0x1403e6220
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const uint64_t* unusedVal) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_2

// @f4 0x1403e6350
namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_3 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

struct HandleKey {
    unsigned int uiHandle;
    unsigned int uiIndex;
    bool operator==(const HandleKey& arOther) const { return uiHandle == arOther.uiHandle && uiIndex == arOther.uiIndex; }
    HandleKey& operator=(const HandleKey& arOther) { uiHandle = arOther.uiHandle; uiIndex = arOther.uiIndex; return *this; }
};
struct HandleEntry {
    HandleKey key;
    unsigned int value;
    HandleEntry* next;
};
struct NoOpFunctor {};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_3(HandleEntry* apEntries);
    bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_3(HandleEntry* apTable, unsigned int auiHashValue, const HandleKey& aKey, const unsigned int& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x1403e6350
bool HandleKernel::BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_3(HandleEntry* apTable, unsigned int auiHashValue, const HandleKey& aKey, const unsigned int& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            pEntry->key = aKey;
            pEntry->value = aValue;
            pEntry->next = pSent;
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->key == aKey) {
                    pIter->value = aValue;
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_3(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&pEntry->key), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        HandleEntry* pNext = pEntry->next;
                        pFree->key = aKey;
                        pFree->value = aValue;
                        pFree->next = pNext;
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        HandleEntry* pSent = pSentinel;
                        pEntry->key = aKey;
                        pEntry->value = aValue;
                        pEntry->next = pSent;
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_3

// @f4 0x1403e64e0
namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_4 {
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_4(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_4(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_4

// @f4 0x1403e6650
namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_5 {
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_5(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_5(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable::BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_5(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_5(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_5

// @f4 0x1403e67c0
namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_6 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr {
    NiRefObj* ptr;

    __forceinline NiPtr& operator=(const NiPtr& other) {
        NiRefObj* old = ptr;
        NiRefObj* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr(const NiPtr& other) : ptr(other.ptr) {
        NiRefObj* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry {
    uint32_t key;
    NiPtr value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const NiPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_6(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const NiPtr* value);
};

// src: PC_PDB_2019 0x1403e67c0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const NiPtr* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_6(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_6

// @f4 0x1403e6990
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_TESObjectCELL_Reference(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESObjectCELL_Reference(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_TESObjectCELL_Reference(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference

// @f4 0x1403e6a20
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_2 {
struct Entry
{
    const void* key;
    Entry* next;
};

struct PointerTable
{
    uint32_t state;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

struct KeyPolicy;
struct InsertPolicy;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, const void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_2(PointerTable* table, Entry* entries, uint32_t hash,
                   const void* const* key, const KeyPolicy* keyPolicy,
                   const InsertPolicy* insertPolicy);
void BSTScatterTableBase_Rehash_TESObjectCELL_Reference_2(PointerTable* table);

void BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_2(PointerTable* table, const void* const* key,
                   const KeyPolicy* keyPolicy, const InsertPolicy* insertPolicy)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&computedHash, *key, 0);
    const uint32_t hash = computedHash;
    while (!BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_2(table, table->entries, hash, key, keyPolicy, insertPolicy))
        BSTScatterTableBase_Rehash_TESObjectCELL_Reference_2(table);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_2

// @f4 0x1403e6ab0
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_3 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_TESObjectCELL_Reference_3(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_TESObjectCELL_Reference_3(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_3

// @f4 0x1403e6b40
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_4 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_4(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_TESObjectCELL_Reference_4(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_4(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_4(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_TESObjectCELL_Reference_4(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_4

// @f4 0x1403e6bd0
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_5 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_5(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_TESObjectCELL_Reference_5(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_5(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_5(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_TESObjectCELL_Reference_5(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_5

// @f4 0x1403e6c60
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_6 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_6(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_TESObjectCELL_Reference_6(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_6(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_6(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_TESObjectCELL_Reference_6(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_6

// @f4 0x1403e6cf0
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_35d78784 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_35d78784_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_35d78784(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_35d78784_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_35d78784(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_35d78784

// @f4 0x1403e6e50
namespace ns_BSTArray_ctor_TESObjectCELL_Reference {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectCELL_Reference(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectCELL_Reference

// @f4 0x1403e71d0
namespace ns_BSChildLockExtra_AutoLock_ctor {
// The type info for the lookup.  src: data in the executable
extern "C" char NodeChildLockTag[];

// The typed-object lookup.  src: traced callee
extern "C" void* NiObjectNET_GetExtraData(void* a2, void* p);

// The reference lock init.  src: traced callee
extern "C" void BSSpinLock_Lock(void* p, uint32_t v);

// The owner.  src: reasoned name
struct Obj {
    uint8_t m_pad000[0x108];
    uint64_t m_uField108;   // +0x108
};

// Looks the object up when the high flag is set.  src: reasoned name
void** BSChildLockExtra_AutoLock_ctor(void** out, Obj* a2)
{
    *out = 0;

    uint8_t bit = (uint8_t)(a2->m_uField108 >> 47) & 1;
    if (bit)
    {
        void* r = NiObjectNET_GetExtraData(a2, NodeChildLockTag);
        *out = r;

        if (r)
            BSSpinLock_Lock((char*)r + 0x18, 0);
    }

    return out;
}
}   // namespace ns_BSChildLockExtra_AutoLock_ctor

// @f4 0x1403e7220
namespace ns_BSChildLockExtra_ctor {
extern uint8_t BSChildLockExtra_vftable[];
extern uint8_t NodeChildLockTag[];
extern void NiExtraData_ctor_void(void* self);
extern void NiExtraData_SetName(void* self, void* name);

struct ChildLockExtra {
    void* vtbl;
    uint64_t pad[2];
    BSSpinLock lock;
};

ChildLockExtra* BSChildLockExtra_ctor(ChildLockExtra* p)
{
    NiExtraData_ctor_void(p);
    p->vtbl = BSChildLockExtra_vftable;
    p->lock.owningThread = 0;
    p->lock.lockCount = 0;
    p->lock;
    NiExtraData_SetName(p, NodeChildLockTag);
    return p;
}
}   // namespace ns_BSChildLockExtra_ctor

// @f4 0x1403e72d0
namespace ns_QueuedAttachData_ctor {
extern "C" void TESObjectREFR_GetHandle(void* self, void* other);
extern "C" void LockChildAccess_NiNode(void* self);

struct Cls {
    uint32_t unk00;
    uint8_t b04;
};

extern "C" Cls* QueuedAttachData_ctor(Cls* self, void* obj, uint8_t flag)
{
    TESObjectREFR_GetHandle(obj, self);
    self->b04 = flag;
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void* (*Fn)(void*);
    void* result = reinterpret_cast<Fn>(vtable[0x8C])(obj);
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 0x28);
    if (p != nullptr) {
        LockChildAccess_NiNode(p);
    }
    return self;
}
}   // namespace ns_QueuedAttachData_ctor

// @f4 0x1403e7390
namespace ns_BSTArray_dtor_TESObjectCELL_Reference {
void BSTArray_Clear_TESObjectCELL_Reference(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_TESObjectCELL_Reference(void* apArg1)
{
    BSTArray_Clear_TESObjectCELL_Reference(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_dtor_TESObjectCELL_Reference

// @f4 0x1403e7410
namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor {
struct Slot {
    uint64_t f0;
};

struct Block {
    Slot slots[128];
    Block* next;
};

struct BlockQueue_1403e7410 {
    Block* head;
    Block** tailPtr;
    Block* tail;
    Block* freeList;
    Slot* writeCur;
    Slot* readCur;
    uint32_t count;

    void BSTObjectArenaHeapAlloc_Deallocate(Block* blk);
    void BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_1403e7410::BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor() {
    while (count != 0) {
        ++readCur;
        Slot* end = reinterpret_cast<Slot*>(&head->next);
        if (readCur >= end) {
            Block* next = *reinterpret_cast<Block**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            BSTObjectArenaHeapAlloc_Deallocate(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        BSTObjectArenaHeapAlloc_Deallocate(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block* next = freeList->next;
        BSTObjectArenaHeapAlloc_Deallocate(freeList);
        freeList = next;
    }
}
}   // namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor

// @f4 0x1403e7520
namespace ns_BSTScatterTableBase_dtor_TESObjectCELL_Reference {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TESObjectCELL_Reference(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TESObjectCELL_Reference(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_TESObjectCELL_Reference(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TESObjectCELL_Reference

// @f4 0x1403e7650
namespace ns_std_unique_ptr_dtor_TESObjectCELL_Reference {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned) throw();

class Counted
{
public:
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;     // 0x08
};

struct Member;
void BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(Member* member) throw();

struct Node
{
    Counted* owner;   // 0x00
    char pad08[8];
    char member[1];             // 0x10
};

void std_unique_ptr_dtor_TESObjectCELL_Reference(Node** holder)
{
    Node* node = *holder;
    if (node)
    {
        BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor((Member*)node->member);
        Counted* o = node->owner;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            o->Destroy();
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
    }
}
}   // namespace ns_std_unique_ptr_dtor_TESObjectCELL_Reference

// @f4 0x1403e7750
namespace ns_QueuedNodeAttaches_dtor {
uint64_t BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(uint64_t);
class DispatchInterface_28 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t QueuedNodeAttaches_dtor(uint64_t arg1)
{
    const uint64_t callResult1 = BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor((arg1 + 16));
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value2 == 0) {
        return callResult1;
    }
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        return callResult1;
    }
    return reinterpret_cast<DispatchInterface_28*>(value2)->Invoke();
}
}   // namespace ns_QueuedNodeAttaches_dtor

// @f4 0x1403e77a0
namespace ns_NiPointer_BSMultiBound_operator_assign_NiPointer_BSMultiBound {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BSMultiBound_operator_assign_NiPointer_BSMultiBound(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace ns_NiPointer_BSMultiBound_operator_assign_NiPointer_BSMultiBound

// @f4 0x1403e77e0
namespace ns_NiPointer_BSMultiBoundNode_operator_assign_BSMultiBoundNode {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSMultiBoundNode_operator_assign_BSMultiBoundNode(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSMultiBoundNode_operator_assign_BSMultiBoundNode

// @f4 0x1403e79f0
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_TESObjectCELL_Reference {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object4* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    Object6* volatile m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x370];
    Object5* m370; // +0x370
};

struct Object5
{
    uint8_t pad0[0x190];
    unsigned char m190; // +0x190
};

struct Object6
{
    unsigned char m0; // +0x0
};

extern void* BShkbAnimationGraph_GraphTypeName;
Object2* BShkbAnimationGraph_GetGraphTypeImpl(void*, Object*);

int AnimationSystemUtils_VisithkbGraphFunctor_operator_call_TESObjectCELL_Reference(Object3* apArg1, Object* apArg2)
{
    int value7 = 1;
    if (apArg2->m0 != 0)
    {
        int value6 = 1;
        if ((BShkbAnimationGraph_GetGraphTypeImpl(apArg2->m0, apArg2))->m0 == BShkbAnimationGraph_GraphTypeName)
        {
            int value5 = 1;
            Object4* graph = (&apArg2->m0)[0];
            Object6* out = apArg1->m0;
            if (graph->m370 != 0)
            {
                int value4 = 1;
                if (graph->m370->m190 != 0)
                {
                    out->m0 = 1;
                    value4 = 0;
                }
                value5 = value4;
            }
            value6 = value5;
        }
        value7 = value6;
    }
    return value7;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_TESObjectCELL_Reference

// @f4 0x1403e7a60
namespace ns_std_default_delete_QueuedNodeAttaches_operator_call {
struct Arg1;
class Type1_0;

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	Type1_0* p0;
	char pad08[0x8];
	Member10_Arg1 k10;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	volatile long u8;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);

void std_default_delete_QueuedNodeAttaches_operator_call(void*, Arg1* apArg1)
{
	if (apArg1)
	{
	BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(&apArg1->k10);
	Type1_0* v0 = apArg1->p0;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V1();
	}
	}
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(apArg1, false);
	}
}
}   // namespace ns_std_default_delete_QueuedNodeAttaches_operator_call

// @f4 0x1403e7ae0
namespace ns_ApplyAllDecalsRefFunctor_operator_call {
void TESObjectREFR_ApplyDecal(void*, void*);

int ApplyAllDecalsRefFunctor_operator_call(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        TESObjectREFR_ApplyDecal(apArg2, apArg2);
    }
    return 1;
}
}   // namespace ns_ApplyAllDecalsRefFunctor_operator_call

// @f4 0x1403e7b30
namespace ns_UpdateAllDecalsRefFunctor_operator_call {
void TESObjectREFR_UpdateDecal(void*, void*);

int UpdateAllDecalsRefFunctor_operator_call(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        TESObjectREFR_UpdateDecal(apArg2, apArg2);
    }
    return 1;
}
}   // namespace ns_UpdateAllDecalsRefFunctor_operator_call

// @f4 0x1403e7b50
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESObjectCELL_Reference {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_TESObjectCELL_Reference(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESObjectCELL_Reference

// @f4 0x1403e7ba0
namespace ns_std_unique_ptr_scalar_deleting_dtor_TESObjectCELL_Reference {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

Object* std_unique_ptr_scalar_deleting_dtor_TESObjectCELL_Reference(Object* apArg1, int apArg2)
{
    void* value7 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value = apArg1->m0;
        BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(&apArg1->m0->m10, apArg2);
        if (value->m0 != 0)
        {
            Object3* value3 = value->m0;
            long count0 = _InterlockedDecrement((long*)&value->m0->m8);
            if (count0 == 0)
            {
                value3->vf1();
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        value7 = value;
    }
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
}   // namespace ns_std_unique_ptr_scalar_deleting_dtor_TESObjectCELL_Reference

// @f4 0x1403e7c50
namespace ns_ApplyAllDecalsRefFunctor_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESObjectCELL_IDecalRefFunctor_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* ApplyAllDecalsRefFunctor_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESObjectCELL_IDecalRefFunctor_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_ApplyAllDecalsRefFunctor_scalar_deleting_dtor

// @f4 0x1403e7cb0
namespace ns_BSChildLockExtra_scalar_deleting_dtor {
struct ChildLockExtraVTable;
struct MemoryManager;

struct BSChildLockExtra
{
    const ChildLockExtraVTable* vtable;
};

extern const ChildLockExtraVTable BSChildLockExtra_vftable;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void NiExtraData_dtor(BSChildLockExtra* extra);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

BSChildLockExtra* BSChildLockExtra_scalar_deleting_dtor(BSChildLockExtra* extra, uint32_t flags)
{
    extra->vtable = &BSChildLockExtra_vftable;
    NiExtraData_dtor(extra);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, extra, false);
    }
    return extra;
}
}   // namespace ns_BSChildLockExtra_scalar_deleting_dtor

// @f4 0x1403e7d10
namespace ns_QueuedCellAttachManager_scalar_deleting_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    unsigned char m28; // +0x28
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_69;
void* BSTScatterTableBase_dtor_BGSLocation_4(void*, int);
void* BSTArray_Clear_TESObjectCELL_Reference(void*, unsigned char);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void* QueuedCellAttachManager_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_BGSLocation_4(&apArg1->m28, apArg2);
    BSTArray_Clear_TESObjectCELL_Reference(&apArg1->m8, 1);
    BSTArrayBase_dtor(&apArg1->m18);
    BSTArrayHeapAllocator_dtor(&apArg1->m8);
    BSTSingletonSDMBase_pinstanceS_69 = 0;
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
}   // namespace ns_QueuedCellAttachManager_scalar_deleting_dtor

// @f4 0x1403e7da0
namespace ns_QueuedNodeAttaches_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct SharedObject;
struct SharedObjectMethods
{
    void (*Destroy)(SharedObject*);
    void (*DeleteThis)(SharedObject*);
};

struct SharedObject
{
    SharedObjectMethods* methods;
    long references;
};

struct EntryList
{
    void* entries;
};

void BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(EntryList* list);

struct EntryOwner
{
    SharedObject* shared;
    void* owner;
    EntryList list;
    EntryOwner* QueuedNodeAttaches_scalar_deleting_dtor(uint32_t flags);
};

EntryOwner* EntryOwner::QueuedNodeAttaches_scalar_deleting_dtor(uint32_t flags)
{
    BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(&list);
    SharedObject* object = shared;
    if (object && !_InterlockedDecrement(&object->references))
        object->methods->DeleteThis(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }

    return this;
}
}   // namespace ns_QueuedNodeAttaches_scalar_deleting_dtor

// @f4 0x1403e7e10
namespace ns_UpdateAllDecalsRefFunctor_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESObjectCELL_IDecalRefFunctor_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* UpdateAllDecalsRefFunctor_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESObjectCELL_IDecalRefFunctor_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_UpdateAllDecalsRefFunctor_scalar_deleting_dtor

// @f4 0x1403e7e70
namespace ns_BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_Add {
// LOADED_CELL_DATA::AnimatedRefObject
struct LOADED_CELL_DATA_AnimatedRefObject {
    LOADED_CELL_DATA_AnimatedRefObject(const LOADED_CELL_DATA_AnimatedRefObject& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};

// BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>
struct LOADED_CELL_DATA_AnimatedRefObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const LOADED_CELL_DATA_AnimatedRefObject& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t LOADED_CELL_DATA_AnimatedRefObjectArray::Add(const LOADED_CELL_DATA_AnimatedRefObject& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(LOADED_CELL_DATA_AnimatedRefObject));
    if (index != (uint32_t)-1) {
        new (&static_cast<LOADED_CELL_DATA_AnimatedRefObject*>(data)[index]) LOADED_CELL_DATA_AnimatedRefObject(item);
    }
    return index;
}
}   // namespace ns_BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_Add

// @f4 0x1403e7ee0
namespace ns_BSTArray_Add_TESObjectCELL_Reference {
struct Object;
struct Arg1;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Elem2_0
{
	unsigned __int64 u0;
};

unsigned int BSTArray_Add_TESObjectCELL_Reference(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 8);
	Elem2_0* v1 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	unsigned __int64 v2 = apArg1->u0;
	apArg1->u0 = 0;
	v1->u0 = (unsigned __int64)v2;
	}
	return r0;
}
}   // namespace ns_BSTArray_Add_TESObjectCELL_Reference

// @f4 0x1403e7f40
namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Add {
extern "C" void* BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Reserve(void* self);

struct Data {
    uint32_t value;
    uint8_t flag;
};

struct Obj {
    uint64_t unk00[6];
    uint32_t count;
};

extern "C" uint32_t BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Add(Obj* self, Data* src)
{
    void* result = BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Reserve(self);
    if (result != nullptr) {
        *reinterpret_cast<uint32_t*>(result) = src->value;
        *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(result) + 4) = src->flag;
    }
    return self->count - 1;
}
}   // namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Add

// @f4 0x1403e7f90
namespace ns_BSMultiBoundRoom_AddJoinedMultiBound {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

// Reference-counted object: refcount at +0x8, virtual slot 1 deletes it.
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

// Smart pointer that holds a reference to its object.
struct Pointer
{
    Pointer(RefObject* p) throw() : object(p) { if (object) _InterlockedIncrement(&object->refCount); }
    ~Pointer() throw()
    {
        if (object && AtomicDecrement(&object->refCount) == 0)
            object->DeleteThis();
    }
    Pointer& operator=(const Pointer& other) throw()
    {
        RefObject* old = object;
        if (old != other.object)
        {
            if (other.object)
                _InterlockedIncrement(&other.object->refCount);
            object = other.object;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }

    RefObject* object;
};

struct ListItem
{
    ListItem* next;
    ListItem* prev;
    Pointer element;
};

struct Allocator
{
    ListItem* BSPointerAllocator_Allocate() throw();

    uint32_t count;
};

// Doubly linked pointer list (head, tail, allocator with the count).
struct PointerList
{
    void AddTail(const Pointer& element) throw()
    {
        ListItem* item = allocator.BSPointerAllocator_Allocate();
        item->element = element;
        item->next = 0;
        item->prev = tail;
        if (tail)
            tail->next = item;
        else
            head = item;
        ++allocator.count;
        tail = item;
    }

    ListItem* head;       // 0x180
    ListItem* tail;       // 0x188
    Allocator allocator;  // 0x190
};

struct Owner
{
    void BSMultiBoundRoom_AddJoinedMultiBound(RefObject* object);

    char pad00[0x180];
    PointerList list;     // 0x180
};

// Appends the object to the list, holding a reference to it.
void Owner::BSMultiBoundRoom_AddJoinedMultiBound(RefObject* object)
{
    Pointer pointer(object);
    list.AddTail(pointer);
}
}   // namespace ns_BSMultiBoundRoom_AddJoinedMultiBound

// @f4 0x1403e80b0
namespace ns_BSSimpleList_AddTail {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void* cbuffer, unsigned* fence);
extern "C" void* MemoryManager_Allocate(void* cbuffer, size_t size, unsigned alignment, bool aligned);

struct TESObjectREFR;

template <unsigned N, unsigned M>
struct BSUntypedPointerHandle
{
    unsigned value;
};

template <class T, class H>
struct BSPointerHandle
{
    H handle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
typedef BSSimpleList<RefHandle> RefList;
typedef RefList* (*RefAllocFn)(const RefHandle*, void*);

static inline RefList* InitRefListNode(RefList* node, const RefHandle& item)
{
    RefList** nodeNext = &node->m_pkNext;
    node->m_item = item;
    *nodeNext = nullptr;
    return node;
}

// src: PC_PDB_2019 0x1403e80b0
void BSSimpleList_AddTail(RefList* self, const RefHandle& item, RefAllocFn apAllocateFn, void* apArg)
{
    if (item.handle.value != 0)
    {
        RefList* last = self;
        RefList** next = &self->m_pkNext;
        if (*next)
        {
            do
            {
                last = *next;
                next = &last->m_pkNext;
            } while (*next);
        }

        if (last->m_item.handle.value != 0)
        {
            if (apAllocateFn)
            {
                RefHandle copy = item;
                last->m_pkNext = apAllocateFn(&copy, apArg);
            }
            else
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                RefList* node = (RefList*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x10, 0, false);
                last->m_pkNext = node ? InitRefListNode(node, item) : node;
            }
        }
        else
            last->m_item = item;
    }
}
}   // namespace ns_BSSimpleList_AddTail

// @f4 0x1403e8190
namespace ns_NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSPortal_AddTail {
// One link of the intrusive list: the chain pointers and the stored value.
// src: reasoned name
struct ListNode {
    ListNode* next;  // +0x00
    ListNode* prev;  // +0x08
    void* value;     // +0x10
};

// The list head, tail and length.  src: reasoned name
struct ValueList {
    ListNode* head;   // +0x00
    ListNode* tail;   // +0x08
    uint32_t count;   // +0x10
};

// Takes a fresh node from the pool.  src: reasoned name
extern "C" ListNode* BSPointerAllocator_Allocate(void* pool);

// Appends the value to the list.  src: reasoned name
void NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSPortal_AddTail(ValueList* self, void** value)
{
    ListNode* node = BSPointerAllocator_Allocate(&self->count);

    node->value = *value;
    node->next = NULL;
    node->prev = self->tail;

    if (self->tail != NULL)
        self->tail->next = node;
    else
        self->head = node;

    ++self->count;
    self->tail = node;
}
}   // namespace ns_NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSPortal_AddTail

// @f4 0x1403e81f0
namespace ns_NiTPointerListBase_AddTail_NiPointer_BSMultiBound {
struct RefObject {
    virtual void slot0();
    virtual void DeleteThis();
    long refCount;
};

struct ListNode {
    ListNode* next;
    ListNode* previous;
    RefObject* item;
};

struct List {
    ListNode* head;
    ListNode* tail;
    unsigned int count;
};

extern ListNode* BSPointerAllocator_Allocate(unsigned int* pool);

// Appends a node holding a counted reference to the list.
void NiTPointerListBase_AddTail_NiPointer_BSMultiBound(List* list, RefObject** value)
{
    ListNode* node = BSPointerAllocator_Allocate(&list->count);
    RefObject* old = node->item;
    RefObject* item = *value;
    if (old != item) {
        if (item) {
            _InterlockedIncrement(&item->refCount);
        }
        node->item = item;
        if (old) {
            unsigned int newRefCount = _InterlockedDecrement(&old->refCount);
            if (newRefCount == 0) {
                old->DeleteThis();
            }
        }
    }
    node->next = 0;
    node->previous = list->tail;
    if (list->tail) {
        list->tail->next = node;
    } else {
        list->head = node;
    }
    ++list->count;
    list->tail = node;
}
}   // namespace ns_NiTPointerListBase_AddTail_NiPointer_BSMultiBound

// @f4 0x1403e8280
namespace ns_BSTArray_AddUninitialized_TESObjectCELL_Reference {
struct LOADED_CELL_DATA_AnimatedRefObject;  // LOADED_CELL_DATA::AnimatedRefObject

// BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>
struct LOADED_CELL_DATA_AnimatedRefObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t LOADED_CELL_DATA_AnimatedRefObjectArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(LOADED_CELL_DATA::AnimatedRefObject) */);
}
}   // namespace ns_BSTArray_AddUninitialized_TESObjectCELL_Reference

// @f4 0x1403e82c0
namespace ns_BSTArray_AddUninitialized_TESObjectCELL_Reference_2 {
struct Std_unique_ptrAnonymous_namespace_QueuedNodeAttaches;  // std::unique_ptr<`anonymous_namespace'::QueuedNodeAttaches>

// BSTArray<std::unique_ptr<`anonymous_namespace'::QueuedNodeAttaches>, BSTArrayHeapAllocator>
struct Std_unique_ptrAnonymous_namespace_QueuedNodeAttachesArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Std_unique_ptrAnonymous_namespace_QueuedNodeAttachesArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(std::unique_ptr<`anonymous_namespace'::QueuedNodeAttaches>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_TESObjectCELL_Reference_2

// @f4 0x1403e8300
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESObjectCELL_Reference {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSMultiBoundNode*, BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>: one slot of the hash table.
struct BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry {
    void* key;
    uint32_t value;
    BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSMultiBoundNode*, BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>>
struct BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215EntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_TESObjectCELL_Reference(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215EntryAllocator::BSTScatterTableHeapAllocator_Allocate_TESObjectCELL_Reference(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESObjectCELL_Reference

// @f4 0x1403e8350
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESObjectCELL_Reference_2 {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESObjectCELL_Reference_2(void*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESObjectCELL_Reference_2

// @f4 0x1403e83a0
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESObjectCELL_Reference_3 {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool alignmentRequired);

// src: memory manager allocation with a 24-byte element stride.
void* Allocate24ByteEntries(void*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, static_cast<size_t>(count) * 24, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESObjectCELL_Reference_3

// @f4 0x1403e83f0
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESObjectCELL_Reference_4 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiNode*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiNode*>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_TESObjectCELL_Reference_3(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntryAllocator::BSTScatterTableHeapAllocator_Allocate_TESObjectCELL_Reference_3(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESObjectCELL_Reference_4

// @f4 0x1403e8440
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESObjectCELL_Reference_5 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, TESForm*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, TESForm*>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_TESObjectCELL_Reference_4(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntryAllocator::BSTScatterTableHeapAllocator_Allocate_TESObjectCELL_Reference_4(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESObjectCELL_Reference_5

// @f4 0x1403e8490
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESObjectCELL_Reference_6 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiPointer<BSMultiBoundNode>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiPointer<BSMultiBoundNode>>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_TESObjectCELL_Reference_5(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntryAllocator::BSTScatterTableHeapAllocator_Allocate_TESObjectCELL_Reference_5(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESObjectCELL_Reference_6

// @f4 0x1403e84e0
namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Begin_void {
struct Page
{
    unsigned char data[0x400];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x400 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Begin_void() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Begin_void() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Begin_void

// @f4 0x1403e8550
namespace ns_BSTArray_Clear_TESObjectCELL_Reference {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayHeapAllocator_Deallocate(Object*);

void BSTArray_Clear_TESObjectCELL_Reference(Object* apArg1, unsigned char apArg2)
{
    Object2* value14 = (Object2*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value12 = (Object2*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m0;
            int value2 = apArg1->m10;
            Object2* cur = (Object2*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            void* value11;
            do
            {
                value11 = cur->m0;
                if (cur->m0 != 0)
                {
                    Object3* value5 = cur->m0;
                    BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(&cur->m0->m10);
                    if (value5->m0 != 0)
                    {
                        Object4* value7 = value5->m0;
                        long count0 = _InterlockedDecrement((long*)&value5->m0->m8);
                        if (count0 == 0)
                        {
                            value7->vf1();
                        }
                    }
                    if (MemoryManager_Instance_uiinitFence != 2)
                    {
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value5, 0);
                    value11 = value5;
                }
                cur = (Object2*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value12 = cur;
        }
        if (apArg2 != 0)
        {
            BSTArrayHeapAllocator_Deallocate(apArg1);
        }
        apArg1->m10 = 0;
        value14 = value12;
    }
}
}   // namespace ns_BSTArray_Clear_TESObjectCELL_Reference

// @f4 0x1403e8630
namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Clear {
struct QueuePage {
    uint64_t items[128];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    uint64_t* writePtr;
    uint64_t* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear POD paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool freeAll) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 128) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Clear

// @f4 0x1403e8770
namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_ClearFront {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* page);

struct Page {
    uint64_t items[128];
    Page* next;
};

struct ChunkQueue {
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage(ChunkQueue* q, bool freePages)
{
    unsigned char take = freePages;
    q->curItem += 1;
    Page* cur = q->head;
    uint64_t* pageEnd = cur->items + 128;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        BSTObjectArenaHeapAlloc_Deallocate(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_ClearFront

// @f4 0x1403e88e0
namespace ns_BSTSingletonSDMOpStaticBuffer_QueuedCellAttachManager_Create {
extern int cBuffer_52;
extern int cBuffer_80;
extern unsigned char BSTScatterTableKernel_deadbeef_86[];
extern unsigned char BSTSingletonSDMOpStaticBuffer_QueuedCellAttachManager_QBuffer_cBuffer[];
extern unsigned char cBuffer_8_TESObjectCELL_Reference[];
extern unsigned char cBuffer_24_TESObjectCELL_Reference[];
extern void* BSTSingletonSDMBase_pinstanceS_69;
extern void* cBuffer_44_TESObjectCELL_Reference;
extern void* cBuffer_56_TESObjectCELL_Reference;
extern void* cBuffer_72_TESObjectCELL_Reference;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTSingletonSDMOpStaticBuffer_QueuedCellAttachManager_Create()
{
    BSTSingletonSDMBase_pinstanceS_69 = BSTSingletonSDMOpStaticBuffer_QueuedCellAttachManager_QBuffer_cBuffer;
    BSTArrayHeapAllocator_ctor(cBuffer_8_TESObjectCELL_Reference);
    BSTArrayBase_ctor(cBuffer_24_TESObjectCELL_Reference);
    cBuffer_44_TESObjectCELL_Reference = 0;
    cBuffer_52 = 0;
    cBuffer_72_TESObjectCELL_Reference = 0;
    cBuffer_56_TESObjectCELL_Reference = BSTScatterTableKernel_deadbeef_86;
    cBuffer_80 = 0;
    return BSTSingletonSDMOpStaticBuffer_QueuedCellAttachManager_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_QueuedCellAttachManager_Create

// @f4 0x1403e8940
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESObjectCELL_Reference {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESObjectCELL_Reference(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESObjectCELL_Reference

// @f4 0x1403e89d0
namespace ns_BSTArray_DestructItems_TESObjectCELL_Reference {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool);
extern void BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(void*);

class NiNode {
public:
    virtual ~NiNode();
    virtual void DeleteThis();
    long refCount;
    void DecRefCount()
    {
        unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }
};

namespace {
class QueuedNodeAttaches {
    NiNode* node;
    void* context;
    struct AttachQueue {
        void* data;
    } attaches;
public:
    ~QueuedNodeAttaches() throw()
    {
        BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(&attaches);
        if (node)
            node->DecRefCount();
    }
    void operator delete(void* storage)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
    }
};
}

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned, unsigned);
};
typedef std::unique_ptr<QueuedNodeAttaches> Attachment;
template<>
// src: PC_PDB_2019 0x1403e89d0
void BSTArray<Attachment, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    Attachment* next = static_cast<Attachment*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~Attachment();
}
}   // namespace ns_BSTArray_DestructItems_TESObjectCELL_Reference

// @f4 0x1403e8ae0
namespace ns_BSTScatterTableKernel_GetAt_TESObjectCELL_Reference_2 {
// One bucket-chain entry: key (handle bits + tag), value, and the next entry.
// src: PDB 1.10.155
struct ScatterEntry
{
    unsigned int first;      // key first (handle bits)
    unsigned int second;     // key second (tag)
    unsigned int value;      // stored value
    unsigned int reserved;   // aligns next to its natural boundary
    ScatterEntry* next;      // +0x10
};

struct ScatterKey
{
    unsigned int first;
    unsigned int second;
};

// Per-table kernel state: bucket count at +4, chain terminator at +0x10.
// src: PDB 1.10.155
struct ScatterTable
{
    unsigned char reserved0[4];
    unsigned int uiSize;      // +4
    unsigned int uiFree;      // +8
    unsigned int uiLastFree;  // +0xc
    ScatterEntry* terminator; // +0x10

    // Returns the entry matching aKey in the bucket chain, or null.
    const ScatterEntry* GetAt(const ScatterEntry* apTable, unsigned int hash, const ScatterKey* key) const
    {
        const ScatterEntry* found = nullptr;
        if (apTable)
        {
            const ScatterEntry* entry = &apTable[hash & (uiSize - 1)];
            if (entry && entry->next)
            {
                while (entry->first != key->first || entry->second != key->second)
                {
                    entry = entry->next;
                    if (!entry)
                        return found;
                    if (entry == terminator)
                        return nullptr;
                }
                found = entry;
            }
        }
        return found;
    }
};

// BSTScatterTableKernel<BSTTuple<BSPointerHandle<TESObjectREFR>,unsigned int>,...>::GetAt
// src: PC_PDB_2019 0x1403e8ae0
const ScatterEntry* BSTScatterTableKernel_GetAt_TESObjectCELL_Reference_2(ScatterTable* table, const ScatterEntry* apTable, unsigned int hash, const ScatterKey* key)
{
    return table->GetAt(apTable, hash, key);
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESObjectCELL_Reference_2

// @f4 0x1403e8b50
namespace ns_BSTScatterTableBase_GetAtImpl_TESObjectCELL_Reference {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t *hash, uint64_t key, uint32_t unk);

struct HashEntry {
    uint32_t keyLow;
    uint32_t keyHigh;
    uint32_t value;
    uint32_t unk0c;
    HashEntry *next;
};

struct HashTable {
    uint32_t unk000;
    uint32_t mask;
    uint32_t unk008;
    uint32_t unk00c;
    HashEntry *end;
    uint64_t unk018;
    HashEntry *buckets;
};

struct HashKey {
    uint32_t low;
    uint32_t high;
};

bool BSTScatterTableBase_GetAtImpl_TESObjectCELL_Reference(HashTable *table, const HashKey *key, uint32_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *(const uint64_t *)key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->keyLow == key->low && entry->keyHigh == key->high) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESObjectCELL_Reference

// @f4 0x1403e8c40
namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference {
// BSTScatterTableEntry<BSMultiBoundNode*, BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>: one slot of the hash table.
struct BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry {
    void* key;
    uint32_t value;
    BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* next;
};

// BSTScatterTableKernel for keys BSMultiBoundNode* and values BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>: the counts of a hash table.
struct BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215EntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference(BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215EntryKernel::BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference(BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* entries)
{
    BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference

// @f4 0x1403e8ca0
namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_2 {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_2(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_2

// @f4 0x1403e8cf0
namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_3 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_3(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_3(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_3

// @f4 0x1403e8d50
namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_4 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiNode*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values NiNode*: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_4(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntryKernel::BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_4(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiNodeEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_4

// @f4 0x1403e8db0
namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_5 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, TESForm*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values TESForm*: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_5(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntryKernel::BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_5(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215TESFormEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_5

// @f4 0x1403e8e10
namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_6 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiPointer<BSMultiBoundNode>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values NiPointer<BSMultiBoundNode>: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry* BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_6(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntryKernel::BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_6(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerBSMultiBoundNodeEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_6

// @f4 0x1403e8e70
namespace ns_TESObjectLIGH_GetNoFlicker {
struct Object;

struct Object
{
	char pad00[0x154];
	unsigned int u154;
};

unsigned char TESObjectLIGH_GetNoFlicker(Object* apThis)
{
	unsigned int v0 = apThis->u154;
	if (!((unsigned char)(v0 >> 3) & 1))
	{
	if (!((unsigned char)(v0 >> 6) & 1))
	{
	if (!((unsigned char)(v0 >> 7) & 1))
	{
	if (!((unsigned char)(v0 >> 8) & 1))
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace ns_TESObjectLIGH_GetNoFlicker

// @f4 0x1403e8ea0
namespace ns_TESForm_GetReflectedByAutoWater {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char TESForm_GetReflectedByAutoWater(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 28);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESForm_GetReflectedByAutoWater

// @f4 0x1403e8eb0
namespace ns_Sky_GetSkyStaticColor {
struct Obj { char m_pad[1]; };
Obj* Sky_GetSkyStaticColor(Obj* self) { return (Obj*)((char*)self + 0x144); }
}   // namespace ns_Sky_GetSkyStaticColor

// @f4 0x1403e8ec0
namespace ns_BSTScatterTableDefaultHashPolicy_BSMultiBoundNode_Hash {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_BSMultiBoundNode_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BSMultiBoundNode_Hash

// @f4 0x1403e8ee0
namespace ns_BSTScatterTableDefaultHashPolicy_Hash_TESObjectCELL_Reference {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash_TESObjectCELL_Reference(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_Hash_TESObjectCELL_Reference

// @f4 0x1403e9030
namespace ns_BSTSingletonSDM_InitSDM_TESObjectCELL_Reference {
extern void* BSTSingletonSDMBase_pinstanceS_69;
void* BSTSingletonSDMOpStaticBuffer_QueuedCellAttachManager_Create();

void BSTSingletonSDM_InitSDM_TESObjectCELL_Reference()
{
    if (BSTSingletonSDMBase_pinstanceS_69 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_69 = BSTSingletonSDMOpStaticBuffer_QueuedCellAttachManager_Create();
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_TESObjectCELL_Reference

// @f4 0x1403e9050
namespace ns_BSTSingletonSDMBase_InitSDM_TESObjectCELL_Reference {
extern void* BSTSingletonSDMBase_pinstanceS_69;
void* BSTSingletonSDMOpStaticBuffer_QueuedCellAttachManager_Create();

void BSTSingletonSDMBase_InitSDM_TESObjectCELL_Reference()
{
    if (BSTSingletonSDMBase_pinstanceS_69 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_69 = BSTSingletonSDMOpStaticBuffer_QueuedCellAttachManager_Create();
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_TESObjectCELL_Reference

// @f4 0x1403e91f0
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESObjectCELL_Reference {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESObjectCELL_Reference()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESObjectCELL_Reference

// @f4 0x1403e9200
namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_PageEnd {
void* BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_PageEnd

// @f4 0x1403e9210
namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_PageEndT {
void* BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_PageEndT

// @f4 0x1403e9220
namespace ns_QueuedAttachData_PerformAttach {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiNode;

class TESObjectREFR
{
public:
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
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual NiNode* GetNiNode();     // 0x460

    char pad08[0x18];
    class Handle {
    public:
        virtual void Slot0();
        virtual void DeleteThis() throw();
        volatile long count;
        void DecRefHandle() throw()
        {
            if ((AtomicDecrement(&count) & 0x3ff) == 0)
                DeleteThis();
        }
    } handle;           // 0x20
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t* handle, TESObjectREFR** out) throw();

class QueuedAttachData
{
public:
    // src: PC_PDB_2019 0x1403e9220
    void QueuedAttachData_PerformAttach(const NiPointer<NiNode>& aspParent, void (*apPerformAttachFunc)(TESObjectREFR&, NiNode*, bool)) const;

    uint32_t handle;    // 0x00
    bool flag;          // 0x04
};

void QueuedAttachData::QueuedAttachData_PerformAttach(const NiPointer<NiNode>& aspParent, void (*apPerformAttachFunc)(TESObjectREFR&, NiNode*, bool)) const
{
    TESObjectREFR* spchildRef = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&handle, &spchildRef);
    TESObjectREFR* childRef = spchildRef;
    if (childRef)
    {
        if (childRef->GetNiNode())
            apPerformAttachFunc(*childRef, aspParent.m_pObject, flag);
        childRef->handle.DecRefHandle();
    }
}
}   // namespace ns_QueuedAttachData_PerformAttach

// @f4 0x1403e9620
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_TESObjectCELL_Reference {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_7(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_TESObjectCELL_Reference(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_7(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESObjectCELL_Reference
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403e9730
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_TESObjectCELL_Reference_2 {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_8(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_TESObjectCELL_Reference_2(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 8> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_8(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESObjectCELL_Reference_2
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403e9840
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_TESObjectCELL_Reference_3 {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_9(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_TESObjectCELL_Reference_3(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_9(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESObjectCELL_Reference_3
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403e9950
namespace ns_BSTScatterTableBase_Rehash_TESObjectCELL_Reference_4 {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void* Allocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

inline void Free(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);

struct TableEntry
{
    uint32_t key;
    void* value;
    TableEntry* next;
};

struct IdScatterTable
{
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    TableEntry* sentinel;
    void* allocator;
    TableEntry* entries;

    bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_10(TableEntry* table, uint32_t hash, const TableEntry* source);
    void BSTScatterTableBase_Rehash_TESObjectCELL_Reference_4();
};

// Doubles the table (eight entries at first) and reinserts every used entry from the old storage.
void IdScatterTable::BSTScatterTableBase_Rehash_TESObjectCELL_Reference_4()
{
    uint32_t oldCapacity = capacity;
    TableEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
    TableEntry* newEntries = static_cast<TableEntry*>(Allocate(newCapacity * sizeof(TableEntry)));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeOffset = newCapacity;
    if (newEntries)
    {
        TableEntry* entry = newEntries;
        for (uint32_t remaining = newCapacity; remaining; --remaining)
        {
            entry->next = 0;
            ++entry;
        }
    }

    if (oldEntries)
    {
        TableEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_10(entries, hash, entry);
            }
            ++entry;
        }
        Free(oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESObjectCELL_Reference_4

// @f4 0x1403e9a60
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_TESObjectCELL_Reference_5 {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_11(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_TESObjectCELL_Reference_5(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_11(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESObjectCELL_Reference_5
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403e9b70
namespace ns_BSTScatterTableBase_Rehash_TESObjectCELL_Reference_6 {
struct MemoryManager;
extern "C" void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" uint32_t      MemoryManager_Instance_uiinitFence;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// BSTScatterTable<uint32_t, 8-byte value> (24-byte entry)  // src: modding community
struct ScatterTableEntry {
    uint32_t           key;
    uint64_t           value;
    ScatterTableEntry* next;
};

struct BSTScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_12(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_TESObjectCELL_Reference_6();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_TESObjectCELL_Reference_6() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(MemoryManager_Allocate(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_12(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESObjectCELL_Reference_6

// @f4 0x1403e9c80
namespace ns_BSTHashMapBase_Remove_TESObjectCELL_Reference {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESObjectCELL_Reference(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_TESObjectCELL_Reference(UnkOwner* a_this, const uint32_t* a_key)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_TESObjectCELL_Reference(map, map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TESObjectCELL_Reference

// @f4 0x1403e9cd0
namespace ns_BSTHashMapBase_Remove_TESObjectCELL_Reference_2 {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESObjectCELL_Reference_2(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_TESObjectCELL_Reference_2(UnkOwner* a_this, const uint32_t* a_key)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_TESObjectCELL_Reference_2(map, map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TESObjectCELL_Reference_2

// @f4 0x1403e9d20
namespace ns_BSTScatterTableKernel_Remove_TESObjectCELL_Reference {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_TESObjectCELL_Reference(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_TESObjectCELL_Reference(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_TESObjectCELL_Reference(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESObjectCELL_Reference

// @f4 0x1403e9d40
namespace ns_BSTScatterTableKernel_Remove_TESObjectCELL_Reference_2 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_TESObjectCELL_Reference_2(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_TESObjectCELL_Reference_2(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_TESObjectCELL_Reference_2(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESObjectCELL_Reference_2

// @f4 0x1403e9d60
namespace ns_BSTObjectArena_RemoveHeadPage_TESObjectCELL_Reference {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct Block {
    char data[0x400];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void BSTObjectArena_RemoveHeadPage_TESObjectCELL_Reference(Queue* q, bool freeBlk) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (freeBlk) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_TESObjectCELL_Reference

// @f4 0x1403e9de0
namespace ns_BSTScatterTableBase_RemoveImpl_TESObjectCELL_Reference {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_TESObjectCELL_Reference(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_TESObjectCELL_Reference(UnkMap* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_TESObjectCELL_Reference(map, map->entries, hash, key, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESObjectCELL_Reference

// @f4 0x1403e9e30
namespace ns_BSTScatterTableBase_RemoveImpl_TESObjectCELL_Reference_2 {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_TESObjectCELL_Reference_2(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_TESObjectCELL_Reference_2(UnkMap* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_TESObjectCELL_Reference_2(map, map->entries, hash, key, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESObjectCELL_Reference_2

// @f4 0x1403e9e80
namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Reserve {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x400];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Reserve(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x400) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x408);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Reserve

// @f4 0x1403e9f70
namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_7 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_7(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_7

// @f4 0x1403ea0c0
namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_8 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_8(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_8

// @f4 0x1403ea260
namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_9 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_3(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_9(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_3(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_9

// @f4 0x1403ea3b0
namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_10 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_4(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_10(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_4(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_10

// @f4 0x1403ea500
namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_11 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_5(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_11(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_5(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_11

// @f4 0x1403ea650
namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_12 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_6(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_12(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESObjectCELL_Reference_6(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_12

// @f4 0x1403ea7a0
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_7 {
struct TableKey;

struct TableEntry
{
    TableKey* key;
    uint32_t value;
    TableEntry* next;
};

struct PointerTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFreeIndex;
    TableEntry* sentinel;
    void* allocator;
    TableEntry* entries;

    void BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_7(TableKey* const& key, const uint32_t& value);
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, const void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference(PointerTable* table, TableEntry* entries, uint32_t hash,
    TableKey* const& key, const uint32_t& value, bool* inserted);
void BSTScatterTableBase_Rehash_TESObjectCELL_Reference(PointerTable* table);

void PointerTable::BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_7(TableKey* const& key, const uint32_t& value)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&computedHash, key, 0);
    const uint32_t hash = computedHash;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_TESObjectCELL_Reference(this, entries, hash, key, value, &inserted))
        BSTScatterTableBase_Rehash_TESObjectCELL_Reference(this);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_7

// @f4 0x1403ea830
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectREFR_TESObjectREFR {
// Scatter hash table mapping a reference pointer to a reference pointer, as used by
// the cell's reference table.  // src: PDB 1.10.155

struct ScatterTableEntry;

bool BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* crc, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_2(void* table, ScatterTableEntry* entries, uint32_t hash,
                   void* const* key, void* const* value, bool* previousValue);
void BSTScatterTableBase_Rehash_TESObjectCELL_Reference_2(void* table);

struct ScatterTable
{
    uint8_t capacity[0x20];     // table bookkeeping; only the entry array is touched here
    ScatterTableEntry* entries; // 0x20  // src: PDB 1.10.155 (pTable)
};

// Inserts the key/value pair, growing the table until an entry could be taken.
bool BSTScatterTableBase_SetAtImpl_TESObjectREFR_TESObjectREFR(ScatterTable* table, void* const* aKey, void* const* aValue)
{
    uint32_t crc;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&crc, (uint64_t)*aKey, 0);
    uint32_t hash = crc;

    bool previousValue;
    bool taken = BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_2(table, table->entries, hash, aKey, aValue, &previousValue);
    while (!taken)
    {
        BSTScatterTableBase_Rehash_TESObjectCELL_Reference_2(table);
        taken = BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_2(table, table->entries, hash, aKey, aValue, &previousValue);
    }
    return taken;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectREFR_TESObjectREFR

// @f4 0x1403ea8c0
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_8 {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_3(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESObjectCELL_Reference_3(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_8(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_TESObjectCELL_Reference_3(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_8

// @f4 0x1403ea950
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_9 {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_4(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_TESObjectCELL_Reference_4(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_9(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_4(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_TESObjectCELL_Reference_4(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_9

// @f4 0x1403ea9e0
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_10 {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_5(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_TESObjectCELL_Reference_5(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_10(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_5(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_TESObjectCELL_Reference_5(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_10

// @f4 0x1403eaa70
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_11 {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_6(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_TESObjectCELL_Reference_6(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_11(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_TESObjectCELL_Reference_6(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_TESObjectCELL_Reference_6(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_Reference_11

// @f4 0x1403eabe0
namespace ns_BSOcclusionShape_SetRotation {
struct Row
{
    float v[4];

    Row& operator=(const Row& o) throw()
    {
        Set(o.v[0], o.v[1], o.v[2], o.v[3]);
        return *this;
    }

    void Set(float a, float b, float c, float d) throw()
    {
        v[0] = a;
        v[1] = b;
        v[2] = c;
        v[3] = d;
    }
};

struct Transform34
{
    Row rows[3];
};

struct Holder
{
    char pad00[0x20];
    Transform34 transform;    // 0x20
    char pad50[4];
    bool dirty;                         // 0x54

    void BSOcclusionShape_SetRotation(const Transform34& value);
};

void Holder::BSOcclusionShape_SetRotation(const Transform34& value)
{
    for (int i = 0; i < 3; ++i)
        transform.rows[i] = value.rows[i];
    dirty = true;
}
}   // namespace ns_BSOcclusionShape_SetRotation

// @f4 0x1403eac50
namespace ns_BSPortal_SetSharedGeometryNode {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x140.  src: reasoned name
struct Holder {
    char unknown000[0x140];
    RefObject* object;

    void BSPortal_SetSharedGeometryNode(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::BSPortal_SetSharedGeometryNode(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_BSPortal_SetSharedGeometryNode

// @f4 0x1403eac90
namespace ns_BSTScatterTableKernel_SetTableCounters_TESObjectCELL_Reference {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters_TESObjectCELL_Reference(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace ns_BSTScatterTableKernel_SetTableCounters_TESObjectCELL_Reference

// @f4 0x1403eaca0
namespace ns_BSTScatterTableKernel_SetTableCounters_TESObjectCELL_Reference_2 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters_TESObjectCELL_Reference_2(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace ns_BSTScatterTableKernel_SetTableCounters_TESObjectCELL_Reference_2

// @f4 0x1403eacb0
namespace ns_BSTScatterTableKernel_SetTableCounters_TESObjectCELL_Reference_3 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters_TESObjectCELL_Reference_3(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace ns_BSTScatterTableKernel_SetTableCounters_TESObjectCELL_Reference_3

// @f4 0x1403eacc0
namespace ns_BSTScatterTableKernel_SetTableCounters_TESObjectCELL_Reference_4 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters_TESObjectCELL_Reference_4(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace ns_BSTScatterTableKernel_SetTableCounters_TESObjectCELL_Reference_4

// @f4 0x1403eacd0
namespace ns_BSTScatterTableKernel_SetTableCounters_TESObjectCELL_Reference_5 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters_TESObjectCELL_Reference_5(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace ns_BSTScatterTableKernel_SetTableCounters_TESObjectCELL_Reference_5

// @f4 0x1403eace0
namespace ns_BSTScatterTableKernel_SetTableCounters_TESObjectCELL_Reference_6 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters_TESObjectCELL_Reference_6(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace ns_BSTScatterTableKernel_SetTableCounters_TESObjectCELL_Reference_6

// @f4 0x1403eacf0
namespace ns_HandleDetail_AsKeyStorage_SetValue_NiNode {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void HandleDetail_AsKeyStorage_SetValue_NiNode(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace ns_HandleDetail_AsKeyStorage_SetValue_NiNode

// @f4 0x1403ead00
namespace ns_HandleDetail_AsKeyStorage_SetValue_TESForm {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void HandleDetail_AsKeyStorage_SetValue_TESForm(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace ns_HandleDetail_AsKeyStorage_SetValue_TESForm

// @f4 0x1403ead10
namespace ns_HandleDetail_AsKeyStorage_SetValue_NiPointer_BSMultiBoundNode {
class RefObject
{
public:
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

struct RefHolder
{
    void* unk00;
    RefObject* ptr;   // 0x08
};

void HandleDetail_AsKeyStorage_SetValue_NiPointer_BSMultiBoundNode(RefHolder* self, RefObject** other)
{
    RefObject* newObj = *other;
    RefObject* oldObj = self->ptr;
    if (oldObj != newObj)
    {
        if (newObj)
            _InterlockedIncrement(&newObj->refCount);
        self->ptr = newObj;
        if (oldObj && _InterlockedDecrement(&oldObj->refCount) == 0)
            oldObj->DeleteThis();
    }
}
}   // namespace ns_HandleDetail_AsKeyStorage_SetValue_NiPointer_BSMultiBoundNode

// @f4 0x1403ead40
namespace ns_BSTScatterTableDefaultKVStorage_SetValue_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5 {
// Stores *apValue into the 32-bit field at offset 8. Name unknown.
struct BSTScatterTableDefaultKVStorage_SetValue_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_Object
{
    void* pField00;          // 00
    unsigned int uiField08;  // 08
};

void BSTScatterTableDefaultKVStorage_SetValue_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(BSTScatterTableDefaultKVStorage_SetValue_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_Object* apObject, const unsigned int* apValue)
{
    apObject->uiField08 = *apValue;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_SetValue_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5

// @f4 0x1403ead50
namespace ns_BSTScatterTableDefaultKVStorage_SetValue_u_int {
struct Self {
    void* f000;
    int value;
};

// src: reasoned - field accessor at offset 0x8
void BSTScatterTableDefaultKVStorage_SetValue_u_int(Self* self, const int* src)
{
    self->value = *src;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_SetValue_u_int

// @f4 0x1403ead60
namespace ns_BSTScatterTableEntry_SetValue_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5 {
struct Self {
    void* f000;
    int value;
};

// src: reasoned - field accessor at offset 0x8
void BSTScatterTableEntry_SetValue_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(Self* self, const int* src)
{
    self->value = *src;
}
}   // namespace ns_BSTScatterTableEntry_SetValue_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5

// @f4 0x1403ead70
namespace ns_BSTScatterTableEntry_SetValue_TESObjectREFR {
// Does nothing (an empty override or callback).
void BSTScatterTableEntry_SetValue_TESObjectREFR()
{
}
}   // namespace ns_BSTScatterTableEntry_SetValue_TESObjectREFR

// @f4 0x1403ead80
namespace ns_BSTScatterTableEntry_SetValue_u_int {
// Object whose second field receives a 32-bit value from an external source.
class Unk1403EAD80 {
public:
    void BSTScatterTableEntry_SetValue_u_int(const int* value);

    void* unk00;
    int unk08;
};

// Copies the pointed-to value into the object's second field.
void Unk1403EAD80::BSTScatterTableEntry_SetValue_u_int(const int* value)
{
    unk08 = *value;
}
}   // namespace ns_BSTScatterTableEntry_SetValue_u_int

// @f4 0x1403ead90
namespace ns_BSTScatterTableEntry_SetValue_NiNode {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void BSTScatterTableEntry_SetValue_NiNode(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace ns_BSTScatterTableEntry_SetValue_NiNode

// @f4 0x1403eada0
namespace ns_BSTScatterTableEntry_SetValue_TESForm {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void BSTScatterTableEntry_SetValue_TESForm(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace ns_BSTScatterTableEntry_SetValue_TESForm

// @f4 0x1403eadb0
namespace ns_BSTScatterTableEntry_SetValue_NiPointer_BSMultiBoundNode {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiRefObject
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;         // 0x08
};

struct Holder
{
    void* pad00;
    NiRefObject* ptr;     // 0x08

    void BSTScatterTableEntry_SetValue_NiPointer_BSMultiBoundNode(NiRefObject* const* other);
};

void Holder::BSTScatterTableEntry_SetValue_NiPointer_BSMultiBoundNode(NiRefObject* const* other)
{
    NiRefObject* object = *other;
    NiRefObject* old = ptr;
    if (old != object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
        ptr = object;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_BSTScatterTableEntry_SetValue_NiPointer_BSMultiBoundNode

// @f4 0x1403eade0
namespace ns_BSTSetKeyValuePolicy_TESObjectREFR_TESObjectREFR_SetValue {
// Empty function: no observable work. Name unknown.
void BSTSetKeyValuePolicy_TESObjectREFR_TESObjectREFR_SetValue()
{
}
}   // namespace ns_BSTSetKeyValuePolicy_TESObjectREFR_TESObjectREFR_SetValue

// @f4 0x1403eadf0
namespace ns_BSTArray_Swap_TESObjectCELL_Reference {
struct Swap18 { void* p; uint32_t a; uint32_t pad; uint32_t b; };
template <class T> inline void SwapValues(T& x, T& y) { T t = x; x = y; y = t; }
void SwapEntryFields(Swap18* x, Swap18* y) { SwapValues(y->b, x->b); SwapValues(y->a, x->a); SwapValues(y->p, x->p); }
}   // namespace ns_BSTArray_Swap_TESObjectCELL_Reference

// @f4 0x1403eae20
namespace ns_BSNonReentrantSpinLock_TryLock {
// Reasoned: a spin lock word; tries to take it (with a fence on success).
struct BSNonReentrantSpinLock_TryLock_Lock
{
    bool BSNonReentrantSpinLock_TryLock();
    volatile long state;
};

bool BSNonReentrantSpinLock_TryLock_Lock::BSNonReentrantSpinLock_TryLock()
{
    bool taken = _InterlockedCompareExchange(&state, 1, 0) == 0;
    if (taken)
        _mm_mfence();
    return taken;
}
}   // namespace ns_BSNonReentrantSpinLock_TryLock

// @f4 0x1403eaed0
namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_begin_TESObjectCELL_Reference {
struct Page
{
    unsigned char data[0x400];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x400 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_begin_TESObjectCELL_Reference() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_begin_TESObjectCELL_Reference() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_begin_TESObjectCELL_Reference

// @f4 0x1429ccb70
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectCELL_Reference {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectCELL_Reference();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectCELL_Reference() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectCELL_Reference);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectCELL_Reference

// @f4 0x1429ccba0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObjectCELL_Reference {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObjectCELL_Reference()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObjectCELL_Reference

// @f4 0x1429ccbb0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference

// @f4 0x1429ccbc0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_2

// @f4 0x1429ccbd0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_3

// @f4 0x1429ccbe0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_4();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_4

// @f4 0x1429ccbf0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_5 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_5();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_5

// @f4 0x1429ccc00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_6 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_6();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_6()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_6

// @f4 0x1429ccc10
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_7 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_7();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_7()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_7);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_7

// @f4 0x1429ccc20
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_8 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_8();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_8()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_8);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_8

// @f4 0x1429ccc30
namespace ns_init_AddRefLock {
extern int AddRefLock_uiLockCount;

void init_AddRefLock()
{
    AddRefLock_uiLockCount = 0;
}
}   // namespace ns_init_AddRefLock

// @f4 0x1429ccc40
namespace ns_init_ChildLockLock {
extern int ChildLockLock_uiLockCount;

void init_ChildLockLock()
{
    ChildLockLock_uiLockCount = 0;
}
}   // namespace ns_init_ChildLockLock

// @f4 0x1429ccc50
namespace ns_init_DEG_15_TESObjectCELL_Reference {
extern float DEG_1_TESObjectCELL_Reference;
extern float real_41700000;
extern float DEG_15_TESObjectCELL_Reference;

void init_DEG_15_TESObjectCELL_Reference()
{
	DEG_15_TESObjectCELL_Reference = real_41700000 * DEG_1_TESObjectCELL_Reference;
}
}   // namespace ns_init_DEG_15_TESObjectCELL_Reference

// @f4 0x1429ccc70
namespace ns_init_DEG_1_TESObjectCELL_Reference {
extern float DEG_TO_RAD_TESObjectCELL_Reference;
extern float DEG_1_TESObjectCELL_Reference;

void init_DEG_1_TESObjectCELL_Reference()
{
    DEG_1_TESObjectCELL_Reference = DEG_TO_RAD_TESObjectCELL_Reference;
}
}   // namespace ns_init_DEG_1_TESObjectCELL_Reference

// @f4 0x1429ccc90
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectCELL_Reference {
extern unsigned char EmptyIdentifierSC_TESObjectCELL_Reference[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectCELL_Reference()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_TESObjectCELL_Reference, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectCELL_Reference

// @f4 0x1429ccca0
namespace ns_init_LoadedRefArrayLock {
void atexit_LoadedRefArrayLock();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_LoadedRefArrayLock()
{
    atexit_atonexit(atexit_LoadedRefArrayLock);
}
}   // namespace ns_init_LoadedRefArrayLock

// @f4 0x1429cccb0
namespace ns_init_LoadedRefArrayRefOpMap {
void atexit_LoadedRefArrayRefOpMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_LoadedRefArrayRefOpMap()
{
    atexit_atonexit(atexit_LoadedRefArrayRefOpMap);
}
}   // namespace ns_init_LoadedRefArrayRefOpMap

// @f4 0x1429cccc0
namespace ns_init_NodeChildLockTag {
extern unsigned char NodeChildLockTag[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_NodeChildLockTag();

void init_NodeChildLockTag()
{
    BSFixedString_ctor_char(NodeChildLockTag, "NCL");
    atexit_atonexit(atexit_NodeChildLockTag);
}
}   // namespace ns_init_NodeChildLockTag

// @f4 0x1429cccf0
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectCELL_Reference {
extern float fHk2BSScaleSC_TESObjectCELL_Reference;
extern float fBS2HkScaleSC_TESObjectCELL_Reference;

float init_bhkConvert_fBS2HkScaleSC_TESObjectCELL_Reference()
{
    fBS2HkScaleSC_TESObjectCELL_Reference = 1.0f / fHk2BSScaleSC_TESObjectCELL_Reference;
    return 1.0f / fHk2BSScaleSC_TESObjectCELL_Reference;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectCELL_Reference

// @f4 0x1429ccd10
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectCELL_Reference {
extern float DEG_15_TESObjectCELL_Reference;
extern float fMaxAngleToConsiderForwardC_TESObjectCELL_Reference;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectCELL_Reference()
{
    fMaxAngleToConsiderForwardC_TESObjectCELL_Reference = DEG_15_TESObjectCELL_Reference;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectCELL_Reference

// @f4 0x1429ccd30
namespace ns_init_Movement_Constants_fSmallAngleS_TESObjectCELL_Reference {
extern float DEG_1_TESObjectCELL_Reference;
extern float fSmallAngleS_TESObjectCELL_Reference;

void init_Movement_Constants_fSmallAngleS_TESObjectCELL_Reference()
{
    fSmallAngleS_TESObjectCELL_Reference = DEG_1_TESObjectCELL_Reference;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESObjectCELL_Reference

// @f4 0x1429ccd50
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESObjectCELL_Reference {
extern float DEG_1_TESObjectCELL_Reference;
extern float fSmallAngleSpeedS_TESObjectCELL_Reference;

void init_Movement_Constants_fSmallAngleSpeedS_TESObjectCELL_Reference()
{
    fSmallAngleSpeedS_TESObjectCELL_Reference = DEG_1_TESObjectCELL_Reference;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESObjectCELL_Reference

// @f4 0x1429ccd70
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESObjectCELL_Reference {
extern "C" float fBS2HkScaleSC_TESObjectCELL_Reference;
extern "C" float vBS2HkScaleSC_TESObjectCELL_Reference;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESObjectCELL_Reference;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESObjectCELL_Reference;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESObjectCELL_Reference()
{
    float v = fBS2HkScaleSC_TESObjectCELL_Reference;
    vBS2HkScaleSC_TESObjectCELL_Reference = v;
    vBS2HkScaleSC_m128_f32_1_TESObjectCELL_Reference = v;
    vBS2HkScaleSC_m128_f32_2_TESObjectCELL_Reference = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESObjectCELL_Reference

// @f4 0x1429ccda0
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObjectCELL_Reference {
extern "C" float fHk2BSScaleSC_TESObjectCELL_Reference;
extern "C" float vHk2BSScaleSC_TESObjectCELL_Reference;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESObjectCELL_Reference;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESObjectCELL_Reference;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESObjectCELL_Reference()
{
    float v = fHk2BSScaleSC_TESObjectCELL_Reference;
    vHk2BSScaleSC_TESObjectCELL_Reference = v;
    vHk2BSScaleSC_m128_f32_1_TESObjectCELL_Reference = v;
    vHk2BSScaleSC_m128_f32_2_TESObjectCELL_Reference = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObjectCELL_Reference

// @f4 0x142b697c0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectCELL_Reference {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectCELL_Reference

// @f4 0x142b69820
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference

// @f4 0x142b69830
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_2

// @f4 0x142b69840
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_3

// @f4 0x142b69850
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_4

// @f4 0x142b69860
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_5

// @f4 0x142b69870
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_6

// @f4 0x142b69880
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_7 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_7()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_7

// @f4 0x142b69890
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_8 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_8()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectCELL_Reference_8

// @f4 0x142b698a0
namespace ns_atexit_LoadedRefArrayLock {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_LoadedRefArrayLock()
{
}
}   // namespace ns_atexit_LoadedRefArrayLock

// @f4 0x142b698b0
namespace ns_atexit_LoadedRefArrayRefOpMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LoadedRefArrayRefOpMap_at_8;
void BSTScatterTableBase_dtor_TESObjectCELL_Reference(void *object);

void atexit_LoadedRefArrayRefOpMap() { BSTScatterTableBase_dtor_TESObjectCELL_Reference(&LoadedRefArrayRefOpMap_at_8); }
}   // namespace ns_atexit_LoadedRefArrayRefOpMap

// @f4 0x142b698c0
namespace ns_atexit_NodeChildLockTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NodeChildLockTag;
void BSFixedString_dtor(void *object);

void atexit_NodeChildLockTag() { BSFixedString_dtor(&NodeChildLockTag); }
}   // namespace ns_atexit_NodeChildLockTag
