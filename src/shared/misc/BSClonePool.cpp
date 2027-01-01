// Functions of shared/misc/BSClonePool in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSNonReentrantSpinLock.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include <algorithm>
#include <windows.h>
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include <cstring>
#include "BSFixedString.h"
#include "shared/DispatchView.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/PointerEntry.h"
#include "shared/RefCounted.h"
#include "shared/RefObj.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "shared/TableEntry.h"
#include "MemoryManager.h"
#include "NiAVObject.h"
#include "shared/AlwaysMatchFunctor.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"

template <class L, class R> struct ArrayEqualFunctor;

// @f4 0x1401c9f70  shared/misc/BSClonePool.cpp:42
namespace ns_BSClonePools_ctor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char BSTScatterTableKernel_deadbeef_BSClonePools;
void MemoryManager_UpdateInitState(void *manager, int *state) throw();


struct BSTScatterTableEntry {
  char data[0x10];
  BSTScatterTableEntry *pNext;
};

struct BSClonePools {
  char pad[0x14];
  uint32_t Pools_uiSize;
  uint32_t Pools_uiFree;
  uint32_t Pools_uiLastFree;
  void *Pools_pTerminator;
  char pad2[0x8];
  BSTScatterTableEntry *Pools_pTable;
  uint32_t Lock;
  BSClonePools();
};

extern BSClonePools *BSTSingletonSDMBase_pinstanceS_BSClonePools;

// src: PC_PDB_2019 0x1401c9f70
BSClonePools::BSClonePools() {
  BSTSingletonSDMBase_pinstanceS_BSClonePools = this;
  uint32_t n = 1;
  uint32_t c = 31;
  do {
    if (c-- == 0)
      break;
    n += n;
  } while (n < 32);
  Pools_uiSize = n;
  Pools_uiFree = n;
  Pools_pTerminator = &BSTScatterTableKernel_deadbeef_BSClonePools;
  Pools_uiLastFree = n;
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  Pools_pTable = (BSTScatterTableEntry *)((MemoryManager *)&MemoryManager_Instance_cbuffer)->Allocate((size_t)n * 24, 0, false);
  if (Pools_pTable && Pools_uiSize) {
    BSTScatterTableEntry *e = Pools_pTable;
    uint32_t c = Pools_uiSize;
    do {
      e->pNext = 0;
      --c;
      ++e;
    } while (c);
  }
  Lock = 0;
}
}   // namespace ns_BSClonePools_ctor

// @f4 0x1401ca040  shared/misc/BSClonePool.cpp:47
namespace ns_BSClonePools_dtor {
extern uint8_t BSTScatterTableKernel_NoOpFunctor_BSClonePools;
extern void* BSTSingletonSDMBase_pinstanceS_BSClonePools;

void BSTScatterTableBase_KillTable_BSClonePools(void* arg0, void* arg1, bool arg2);

void BSClonePools_dtor(uint8_t* object)
{
    BSTScatterTableBase_KillTable_BSClonePools(object + 0x10, &BSTScatterTableKernel_NoOpFunctor_BSClonePools, true);
    BSTSingletonSDMBase_pinstanceS_BSClonePools = 0;
}
}   // namespace ns_BSClonePools_dtor

// @f4 0x1401ca410  shared/misc/BSClonePool.cpp:98
#pragma push_macro("NOMINMAX")
namespace ns_BSClonePools_KillClones {
#define NOMINMAX


namespace BSCRC32 { // src: PC_PDB_2019 0x141b10830
void GenerateCRC(unsigned int& crc, unsigned __int64 key, unsigned int seed) throw(); // Q14: The hash operation does not throw.
}

// src: reasoned from the non-reentrant lock's acquire and release operations
template <>
struct BSAutoLockDefaultPolicy<BSNonReentrantSpinLock> {
    static void Lock(BSNonReentrantSpinLock& lock)
    {
        unsigned int attempts = 0;
        while (_InterlockedCompareExchange(&lock.uiLock, 1, 0) != 0) {
            if (attempts < 10000) {
                ++attempts;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    static void Unlock(BSNonReentrantSpinLock& lock)
    {
        _mm_mfence();
        _InterlockedExchange(&lock.uiLock, 0);
    }
};

// src: reasoned from the clone pool table's key and collision chain
struct BSTScatterTableEntry;
class ClonePoolPtr;

struct ClonePoolTable {
    unsigned int freeEntries;
    unsigned int capacity;
    unsigned int freeIndex;
    BSTScatterTableEntry* end;
    uintptr_t allocatorContext;
    BSTScatterTableEntry* entries;

    BSTScatterTableEntry* Find(const uint64_t& key) const;
    bool GetAt(const uint64_t& key, ClonePoolPtr& pool) const;
    void RemoveAt(const uint64_t& key, unsigned int hash);
};

// src: PC_PDB_2019 0x1401ca410 for BSClonePools and ClonePool.
// Names of unmapped fields describe their use in looking up and trimming pools.
class BSClonePools {
public:
    class ClonePool {
    public:
        unsigned int uiRefCount;
        BSTArray<NiRefObject*, BSTArrayHeapAllocator> primaryClones;
        BSTArray<NiRefObject*, BSTArrayHeapAllocator> secondaryClones;
        NiAVObject* spBaseObject;
        unsigned int cloneLimit;

    };

    void KillClones(NiAVObject* apKey, unsigned int auiCloneRemoveCount);

private:
    uintptr_t singletonStorage;
    struct {
        uintptr_t allocatorState;
        ClonePoolTable table;
    } Pools;
    BSNonReentrantSpinLock Lock;
};

// src: PC_PDB_2019 0x1401cacd0 for the table's key and value types
struct BSTScatterTableEntry {
    uint64_t Key;
    BSClonePools::ClonePool* Value;
    BSTScatterTableEntry* pNext;
};

inline BSTScatterTableEntry* ClonePoolTable::Find(const uint64_t& key) const
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    BSTScatterTableEntry* entry = entries ? &entries[(capacity - 1) & static_cast<uint64_t>(hash)] : nullptr;
    BSTScatterTableEntry* found = entry;
    if (entry && entry->pNext) {
        found = nullptr;
        do {
            if (entry->Key == key) {
                found = entry;
                break;
            }
            entry = entry->pNext;
        } while (entry && entry != end);
    } else {
        found = nullptr;
    }
    return found;
}

bool BSTScatterTableKernel_ConditionalRemoveAt_BSClonePools(ClonePoolTable* table, BSTScatterTableEntry* entries, unsigned int hash,
                   const uint64_t& key, AlwaysMatchFunctor& match) throw(); // Q14: Pool removal does not throw.

// src: PC_PDB_2019 0x1401cc0a0
template <class T>
struct BSTSmartPointerIntrusiveRefCount;
template <>
struct BSTSmartPointerIntrusiveRefCount<BSClonePools::ClonePool> {
    static void Release(BSClonePools::ClonePool* pointer) throw(); // Q14: Reference release does not throw.
};

// src: reasoned from the pool's intrusive ownership operations
class ClonePoolPtr {
public:
    ClonePoolPtr() : pointer(nullptr) {}
    ~ClonePoolPtr() { BSTSmartPointerIntrusiveRefCount<BSClonePools::ClonePool>::Release(pointer); }

    void Assign(BSClonePools::ClonePool* const& pool)
    {
        if (pool != pointer) {
            BSClonePools::ClonePool* previous = pointer;
            pointer = pool;
            if (pointer) {
                _InterlockedIncrement(&pointer->uiRefCount);
            }
            BSTSmartPointerIntrusiveRefCount<BSClonePools::ClonePool>::Release(previous);
        }
    }

    BSClonePools::ClonePool* operator->() const { return pointer; }
    operator bool() const { return pointer != nullptr; }

private:
    BSClonePools::ClonePool* pointer;
};

// src: reasoned from the array's destruction of its last object reference
inline void RemoveLastClone(BSTArray<NiRefObject*, BSTArrayHeapAllocator>& clones) throw() // Q14: Releasing a clone does not throw.
{
    NiRefObject* clone = static_cast<NiRefObject**>(clones.data)[clones.size - 1];
    if (clone) {
        clone->DecRefCount();
    }
    --clones.size;
}

inline bool ClonePoolTable::GetAt(const uint64_t& key, ClonePoolPtr& pool) const
{
    const BSTScatterTableEntry* entry = Find(key);
    if (!entry) {
        return false;
    }
    pool.Assign(entry->Value);
    return true;
}

inline void ClonePoolTable::RemoveAt(const uint64_t& key, unsigned int hash)
{
    AlwaysMatchFunctor match;
    BSTScatterTableKernel_ConditionalRemoveAt_BSClonePools(this, entries, hash, key, match);
}

// src: reasoned from the bound on the number of clones that can be removed
inline unsigned int LimitRemovalCount(unsigned int limit, unsigned int requested)
{
    return limit < requested ? limit : requested;
}

// src: PC_PDB_2019 0x1401ca410
void BSClonePools::KillClones(NiAVObject* apKey, unsigned int auiCloneRemoveCount)
{
    if (apKey) {
        BSAutoLock<BSNonReentrantSpinLock> lock(Lock);
        const uint64_t lookupKey = reinterpret_cast<uint64_t>(apKey);
        const uint64_t poolKey = lookupKey;
        ClonePoolPtr pool;
        if (Pools.table.GetAt(lookupKey, pool) && pool) {
            pool->cloneLimit -= LimitRemovalCount(pool->cloneLimit, auiCloneRemoveCount);

            unsigned int cloneCount = pool->primaryClones.size + pool->secondaryClones.size;
            while (pool->primaryClones.size && cloneCount > pool->cloneLimit) {
                RemoveLastClone(pool->primaryClones);
                --cloneCount;
            }
            while (pool->secondaryClones.size && cloneCount > pool->cloneLimit) {
                RemoveLastClone(pool->secondaryClones);
                --cloneCount;
            }
            if (!pool->cloneLimit) {
                unsigned int hash;
                BSCRC32::GenerateCRC(hash, lookupKey, 0);
                Pools.table.RemoveAt(poolKey, hash);
            }
        }
    }
}
}   // namespace ns_BSClonePools_KillClones
#pragma pop_macro("NOMINMAX")

// @f4 0x1401ca600  shared/misc/BSClonePool.cpp:145
namespace ns_BSClonePools_RequestClone {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

namespace BSCRC32
{
// src: PC_PDB_2019 0x141b10830
void GenerateCRC(unsigned int& crc, unsigned __int64 key, unsigned int seed);
}

// src: PC_PDB_2019 (BSNonReentrantSpinLock)
class BSNonReentrantSpinLock
{
public:
    bool TryLock(long& expected)
    {
        const long previous = _InterlockedCompareExchange(&uiLock, 1, expected);
        if (previous == expected)
            return true;
        expected = previous;
        return false;
    }

    void Lock()
    {
        unsigned int spins = 0;
        long expected = 0;
        if (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
            do {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                expected = 0;
            } while (!TryLock(expected));
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

private:
    volatile long uiLock; // src: reasoned from the lock state transitions
};

// src: RTTI (NiRefObject and NiAVObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }

private:
    volatile long m_uiRefCount; // src: reasoned from the intrusive reference count
};

class NiAVObject : public NiRefObject
{
};

// src: PC_PDB_2019 (NiPointer layout)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& rhs)
    {
        T* oldObject = m_pObject;
        T* newObject = rhs.m_pObject;
        if (oldObject != newObject) {
            if (newObject)
                newObject->IncRefCount();
            m_pObject = newObject;
            if (oldObject)
                oldObject->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PC_PDB_2019 (NiAVObjectNiPtrArray::Add)
class NiAVObjectNiPtrArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool Empty() const { return size == 0; }

    NiPointer<NiAVObject>& Back()
    {
        return static_cast<NiPointer<NiAVObject>*>(data)[size - 1];
    }

    void PopBack()
    {
        Back().~NiPointer();
        --size;
    }

    unsigned int Add(const NiPointer<NiAVObject>& object);
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount and BSTSmartPointer)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
    static void Release(T* object);
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : object(nullptr) {}
    void Release() { RefCount<T>::Release(object); }

    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        T* previous = object;
        if (previous != rhs.object) {
            object = rhs.object;
            if (object)
                RefCount<T>::Acquire(object);
            RefCount<T>::Release(previous);
        }
        return *this;
    }

    T* operator->() const { return object; }

private:
    T* object;
};

// src: reasoned from the bucket mask and the collision chain
template <class Key, class Value>
class ClonePoolMap
{
    struct Entry
    {
        Key key;
        Value value;
        Entry* next;
    };

    const Entry* Find(Key key, unsigned int hash) const
    {
        const Entry* found = nullptr;
        if (const Entry* buckets = entries) {
            const Entry* entry = buckets + ((capacity - 1) & hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

public:
    bool GetAt(Key key, unsigned int hash, Value& value) const
    {
        const Entry* entry = Find(key, hash);
        const bool found = entry != nullptr;
        if (found)
            value = entry->value;
        return found;
    }

private:
    uint64_t tableState;
    unsigned int length;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    const Entry* sentinel;
    void* allocator;
    Entry* entries;
};

// src: PC_PDB_2019 (BSClonePools layout and ClonePool constructor)
class BSClonePools
{
public:
    class ClonePool
    {
    public:
        volatile long refCount; // src: reasoned from intrusive acquisition
        NiAVObjectNiPtrArray availableClones; // src: reasoned from removal at the end of the array
        NiAVObjectNiPtrArray activeClones; // src: reasoned from the array receiving requested clones
    };

    bool RequestClone(NiAVObject* apKey, NiPointer<NiAVObject>& aspClone);

private:
    bool singletonInitialized;
    ClonePoolMap<unsigned __int64, BSTSmartPointer<ClonePool>> Pools;
    BSNonReentrantSpinLock Lock;
};

bool BSClonePools::RequestClone(NiAVObject* apKey, NiPointer<NiAVObject>& aspClone) // src: PC_PDB_2019 0x1401ca600
{
    unsigned int hash;
    BSNonReentrantSpinLock* lock = &Lock;
    lock->Lock();
    BSTSmartPointer<ClonePool> sppool;
    const unsigned __int64 key = reinterpret_cast<unsigned __int64>(apKey);
    BSCRC32::GenerateCRC(hash, key, 0);
    if (Pools.GetAt(key, hash, sppool) && !sppool->availableClones.Empty()) {
        aspClone = sppool->availableClones.Back();
        sppool->availableClones.PopBack();
        sppool->activeClones.Add(aspClone);
    }
    const bool hasClone = aspClone != nullptr;
    sppool.Release();
    if (lock)
        lock->Unlock();
    return hasClone;
}
}   // namespace ns_BSClonePools_RequestClone

// @f4 0x1401ca790  shared/misc/BSClonePool.cpp:164
namespace ns_BSClonePools_ReleaseClone {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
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
  long uiLock;
  void acquire() throw() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
      spin.wait();
    }
    _mm_mfence();
  }
  void release() throw() {
    _mm_mfence();
    _InterlockedExchange(&uiLock, 0);
  }
};

struct QueueGuard {
  BSNonReentrantSpinLock *lock;
  QueueGuard(BSNonReentrantSpinLock &mutex) throw() : lock(&mutex) {
    lock->acquire();
  }
  ~QueueGuard() throw() {
    if (lock) {
      lock->release();
    }
  }
};

extern void BSCRC32_GenerateCRC_uint64(unsigned int &aiCRC, unsigned __int64 auiData,
                          unsigned int aInitialValue) throw();
template <class T> struct BSTSmartPointerIntrusiveRefCount {
  static void Release(T *) throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  void Attach(T *object) throw() {
    if (object)
      object->IncRefCount();
    ptr = object;
  }
  NiPointer(const NiPointer &rhs) throw() : ptr(rhs.ptr) { Attach(ptr); }
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
  unsigned Find(NiAVObject *clone) const {
    unsigned index = ~0u;
    for (unsigned i = 0; i < size && index == ~0u; ++i)
      if ((*this)[i].ptr == clone)
        index = i;
    return index;
  }
  __forceinline void RemoveAt(unsigned i) throw() {
    unsigned remaining = size - i - 1;
    unsigned count = remaining < 1 ? remaining : 1;
    (*this)[i].~T();
    MoveItems(data, i, size - count, count, sizeof(T));
    --size;
  }
  void Add(const T &item) throw() {
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    unsigned i = AddUninitialized(functor, capacity, sizeof(T));
    if (i != ~0u)
      new (&(*this)[i]) T(item);
  }
};

template <class T, template <class> class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer(const BSTSmartPointer &p) throw() : ptr(p.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~BSTSmartPointer() throw() { Policy<T>::Release(ptr); }
  BSTSmartPointer &operator=(const BSTSmartPointer &p) throw() {
    if (ptr != p.ptr) {
      BSTSmartPointer copy(p);
      T *old = ptr;
      ptr = copy.ptr;
      copy.ptr = old;
    }
    return *this;
  }
  T *operator->() const { return ptr; }
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry {
  K key;
  V pool;
  BSTScatterTableEntry *next;
};
template <class K, class V, class S, class H, class A, unsigned N>
struct BSTScatterTableTraits {
  typedef V Value;
  typedef BSTScatterTableEntry<K, V, S> Entry;
};
template <class Traits> class BSTScatterTableKernel {
public:
  typedef typename Traits::Entry Entry;
  typedef typename Traits::Value V;
  unsigned traits, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned Hash(size_t key) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, key, 0);
    return hash;
  }
  bool find(size_t key, Entry *&found) const {
    unsigned hash = Hash(key);
    found = 0;
    if (entries) {
      Entry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found != 0;
  }
  bool get(const size_t &key, V &pool) const {
    Entry *entry;
    bool found = find(key, entry);
    if (found)
      pool = entry->pool;
    return found;
  }
};
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {};
class BSClonePools {
public:
  class ClonePool;
  typedef BSTSmartPointer<ClonePool, BSTSmartPointerIntrusiveRefCount> PoolPtr;
  typedef BSTScatterTableEntry<size_t, PoolPtr, BSTScatterTableDefaultKVStorage>
      Entry;
  typedef BSTScatterTableTraits<size_t, PoolPtr,
                                BSTScatterTableDefaultKVStorage,
                                BSTScatterTableDefaultHashPolicy<size_t>,
                                BSTScatterTableHeapAllocator<Entry>, 8>
      Traits;
  typedef BSTScatterTableBase<Traits> Table;
  char singleton[8];
  struct {
    char policy[8];
    Table table;
  } Pools;
  BSNonReentrantSpinLock Lock;
  void ReleaseClone(NiAVObject *apKey, NiAVObject *apClone);
};
class BSClonePools::ClonePool {
public:
  long refCount;
  BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> AvailableClones,
      UsedClones;
  NiPointer<NiAVObject> spBaseObject;
  unsigned uiDesiredClones;
};

// src: PC_PDB_2019 0x1401ca790
void BSClonePools::ReleaseClone(NiAVObject *apKey, NiAVObject *apClone) {
  QueueGuard guard(Lock);
  PoolPtr sppool;
  if (Pools.table.get(reinterpret_cast<size_t>(apKey), sppool)) {
    unsigned index = sppool->UsedClones.Find(apClone);
    if (index != ~0u) {
      NiPointer<NiAVObject> clone = sppool->UsedClones[index];
      sppool->UsedClones.RemoveAt(index);
      sppool->AvailableClones.Add(clone);
    }
  }
}
}   // namespace ns_BSClonePools_ReleaseClone

// @f4 0x1401ca9c0  shared/misc/BSClonePool.cpp:193
namespace ns_BSCloneReserver_ctor {
extern const void* NiRefObject_vftable[];
extern const void* BSCloneReserver_vftable[];
extern long NiRefObject_ms_uiObjects;

struct CloneRegistry;
extern CloneRegistry* BSTSingletonSDMBase_pinstanceS_BSClonePools;

struct NiAVObject
{
    const void** vtable;
    long referenceCount;

    NiAVObject(const void** finalVtable) : referenceCount(0)
    {
        vtable = NiRefObject_vftable;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        vtable = finalVtable;
    }
};

void BSClonePools_MakeClones(CloneRegistry* registry, NiAVObject* source, uint32_t count);

struct NiPointer_NiAVObject
{
    NiAVObject* m_pObject;

    NiPointer_NiAVObject(NiAVObject* source) : m_pObject(source)
    {
        if (source)
            _InterlockedIncrement(&source->referenceCount);
    }
};

struct CloneReserver
{
    NiAVObject header;
    NiPointer_NiAVObject spModel;
    uint32_t iCloneCount;

    CloneReserver(NiAVObject* object, uint32_t reserveCount)
        : header(BSCloneReserver_vftable), spModel(object)
    {
        NiAVObject* reservedSource = spModel.m_pObject;
        iCloneCount = reserveCount;
        if (reservedSource && reserveCount)
            BSClonePools_MakeClones(BSTSingletonSDMBase_pinstanceS_BSClonePools, reservedSource, reserveCount);
    }

    CloneReserver* BSCloneReserver_ctor(NiAVObject* object, uint32_t reserveCount);
};

CloneReserver* CloneReserver::BSCloneReserver_ctor(NiAVObject* apKey, uint32_t aiCloneCount)
{
    this->CloneReserver::CloneReserver(apKey, aiCloneCount);
    return this;
}
}   // namespace ns_BSCloneReserver_ctor

// @f4 0x1401caa30  shared/misc/BSClonePool.cpp:202
namespace ns_BSCloneReserver_dtor {
struct ClonePool;
struct NiAVObject
{
    virtual void Destroy();
    virtual void Delete();

    long m_uiRefCount;

    void Release()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
        {
            Delete();
        }
    }
};

struct BSCloneReserver
{
    const void* virtualFunctions;
    long m_uiRefCount;
    NiAVObject* spModel;
    uint32_t iCloneCount;

    void BSCloneReserver_dtor();
};

extern const char BSCloneReserver_vftable;
extern const char NiRefObject_vftable;
extern ClonePool* BSTSingletonSDMBase_pinstanceS_BSClonePools;
extern long NiRefObject_ms_uiObjects;

void BSClonePools_KillClones(ClonePool* pool, NiAVObject* data, uint32_t count);

void BSCloneReserver::BSCloneReserver_dtor()
{
    NiAVObject* reserved = spModel;
    virtualFunctions = &BSCloneReserver_vftable;
    if (reserved && iCloneCount && BSTSingletonSDMBase_pinstanceS_BSClonePools)
    {
        BSClonePools_KillClones(BSTSingletonSDMBase_pinstanceS_BSClonePools, reserved, iCloneCount);
    }

    if (spModel)
    {
        spModel->Release();
    }
    virtualFunctions = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_BSCloneReserver_dtor

// @f4 0x1401cac60  bscore/BSTArray.inl:629

struct RefPointer {
    RefPointer(NiAVObject* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(&object->m_uiRefCount);
        }
    }
    NiAVObject* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_Add_NiAVObject(RefArray* array, NiAVObject* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[iindex]) RefPointer(item);
    }
    return iindex;
}

// @f4 0x1401cacd0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSClonePools {
// Releases the entry's value object.  src: reasoned (call on removal)
extern void BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release(void* value);

struct BSTScatterTableEntry
{
    uint64_t Key;
    void* Value;
    BSTScatterTableEntry* pNext;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    BSTScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, BSTScatterTableEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool bresult = false;
    if (apTable) {
        BSTScatterTableEntry* pentry = &apTable[auiHashValue & (table->capacity - 1)];
        if (pentry->pNext) {
            BSTScatterTableEntry* previous = 0;
            do {
                if (pentry->Key == *arKey) {
                    bresult = true;
                    BSTScatterTableEntry* pfree = pentry->pNext;
                    if (pfree == table->sentinel) {
                        if (previous)
                            previous->pNext = table->sentinel;
                        pentry->pNext = 0;
                        BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release(pentry->Value);
                    } else {
                        pentry->pNext = 0;
                        BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release(pentry->Value);
                        memcpy_s(pentry, sizeof(*pentry), pfree, sizeof(*pentry));
                        pfree->pNext = 0;
                    }
                    ++table->free;
                } else {
                    previous = pentry;
                    pentry = pentry->pNext;
                }
            } while (!bresult && pentry != table->sentinel);
        }
    }
    return bresult;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSClonePools

// @f4 0x1401cae00  bscore/bstarrayalg.h:197
struct Resource;
struct ResourceArray
{
    Resource** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    int32_t Find_BSClonePool(Resource* const& resource, uint32_t start, const ArrayEqualFunctor<NiPointer<NiAVObject>,NiAVObject*>& arFunctor) const;
};

int32_t ResourceArray::Find_BSClonePool(Resource* const& resource, uint32_t start,
    const ArrayEqualFunctor<NiPointer<NiAVObject>,NiAVObject*>& arFunctor) const
{
    int32_t found = -1;
    for (uint32_t index = start; index < count && found == -1; ++index)
    {
        if (entries[index] == resource)
            found = index;
    }
    return found;
}

// @f4 0x1401cae50  bscore/bstarrayalg.h:220
namespace ns_Find_NiPointer_NiAVObject_BSTArrayHeapAllocator_NiAVObject {
struct BSTArray_NiPointer_NiAVObject {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_NiPointer_NiAVObject_BSTArrayHeapAllocator_NiAVObject(BSTArray_NiPointer_NiAVObject* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_NiAVObject_BSTArrayHeapAllocator_NiAVObject

// @f4 0x1401caeb0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_BSClonePools {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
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

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
struct BSTSmartPointerIntrusiveRefCount;

// A pointer that holds a reference on its object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSClonePools {
// A pool of cloned objects.  src: modding community (Buffout 4 PDB, name)
class ClonePool;
}

// A hash table: ids to clone pools.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class BSTScatterTableBase {
public:
    struct Entry {
        uint64_t Key;
        BSTSmartPointer<BSClonePools::ClonePool> Value;
        Entry* pNext;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_0c6397cbc4d2c12be73796856fea242b_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_BSClonePools(F& functor);

    uint32_t pad00;
    uint32_t uiSize;
    uint8_t pad08[0x18];
    Entry* pTable;
};

// _lambda_0c6397cbc4d2c12be73796856fea242b_: the work done on each entry (its type has no name in C++).
struct Work0c6397cb {
    // _lambda_0c6397cbc4d2c12be73796856fea242b_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult BSClonePool_lambda_0c6397cb_operator_call(uint64_t key, BSTSmartPointer<BSClonePools::ClonePool>& value);

    BSContainer::ForEachResult operator()(uint64_t& key, BSTSmartPointer<BSClonePools::ClonePool>& value) { return BSClonePool_lambda_0c6397cb_operator_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void BSTScatterTableBase::BSTScatterTableBase_ForEachImpl_BSClonePools<Work0c6397cb>(Work0c6397cb& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (pTable) {
        last = pTable + uiSize;
        entry = pTable;
        bool found = false;
        while (!found && entry < last) {
            if (entry->pNext) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = pTable ? pTable + uiSize : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->Key, entry->Value);
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSClonePools

// @f4 0x1401caf50  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSClonePool {
struct BSTScatterTableEntry
{
    uint64_t Key;                     // 0x00
    struct Obj* Value;      // 0x08
    BSTScatterTableEntry* pNext;            // 0x10: null when the slot is empty
};

struct Obj
{
    volatile long uiRefCount;
};

struct BSTScatterTableKernel
{
    uint32_t pad00;
    uint32_t uiSize;                // 0x04
    char pad08[0x8];
    BSTScatterTableEntry* pTerminator;        // 0x10
};

void BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release(Obj* old);

static inline BSTScatterTableEntry* Find(BSTScatterTableKernel* table, BSTScatterTableEntry* entries, uint32_t hash, const uint64_t* key)
{
    BSTScatterTableEntry* result = 0;
    if (entries)
    {
        BSTScatterTableEntry* entry = &entries[hash & (table->uiSize - 1)];
        if (entry && entry->pNext)
        {
            do
            {
                if (entry->Key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pTerminator);
        }
    }
    return result;
}

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSClonePool(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable, uint32_t auiHashValue, const uint64_t* aKey, Obj** aValue)
{
    BSTScatterTableEntry* entry = Find(table, apTable, auiHashValue, aKey);
    bool found = entry ? true : false;
    if (found)
    {
        Obj* obj = entry->Value;
        Obj* old = *aValue;
        if (obj != old)
        {
            if (obj)
                _InterlockedIncrement(&obj->uiRefCount);
            *aValue = obj;
            BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release(old);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSClonePool

// @f4 0x1401cb110  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSClonePool {
struct BSTSmartPointer_BSClonePools_ClonePool;
extern "C" {
void BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release(RefObj* obj);
}

struct BSTSmartPointer_BSClonePools_ClonePool {
    RefObj* pPtr;
    __forceinline BSTSmartPointer_BSClonePools_ClonePool& operator=(const BSTSmartPointer_BSClonePools_ClonePool& other) {
        RefObj* p = other.pPtr;
        RefObj* old = pPtr;
        if (p != old) {
            if (p) { _InterlockedIncrement(&p->refCount); }
            pPtr = p;
            BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release(old);
        }
        return *this;
    }
    BSTSmartPointer_BSClonePools_ClonePool(const BSTSmartPointer_BSClonePools_ClonePool& other) : pPtr(other.pPtr) {
        if (other.pPtr) {
            _InterlockedIncrement(&other.pPtr->refCount);
        }
    }
};

struct BSTScatterTableEntry {
    uint64_t Key;
    BSTSmartPointer_BSClonePools_ClonePool Value;
    BSTScatterTableEntry* pNext;
    BSTScatterTableEntry(const uint64_t& newKey, const BSTSmartPointer_BSClonePools_ClonePool& newValue, BSTScatterTableEntry* nextEntry)
        : Key(newKey), Value(newValue), pNext(nextEntry) {}
};

struct ScatterTable;
extern BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BSClonePools(ScatterTable* table, BSTScatterTableEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;
    bool SetAt(BSTScatterTableEntry* entries, uint32_t hash, const uint64_t* key, const BSTSmartPointer_BSClonePools_ClonePool* value);
};

// src: PC_PDB_2019 0x1401cb110
bool ScatterTable::SetAt(BSTScatterTableEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const BSTSmartPointer_BSClonePools_ClonePool* aValue) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            new (phead) BSTScatterTableEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry* cur = phead;
            do {
                if (cur->Key == *aKey) {
                    cur->Value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);
            if (!result) {
                BSTScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSClonePools(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, phead->Key, 0);
                    BSTScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        new (freeEntry) BSTScatterTableEntry(*aKey, *aValue, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        pcoll->pNext = freeEntry;
                        new (phead) BSTScatterTableEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSClonePool

// @f4 0x1401cb2d0  bscore/BSTScatterTable.h:1058
void BSTScatterTableBase_Rehash_BSClonePools(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSClonePool(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BSClonePool(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSClonePool(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BSClonePools(table);
    }
}

// @f4 0x1401cb360  bscore/BSTArray.inl:56
namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_ctor_uint {
// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_ctor_uint(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_ctor_uint

// @f4 0x1401cb3c0  bscore/BSTScatterTable.h:1679
namespace ns_BSTDefaultScatterTable_ctor_uint64 {
void BSTScatterTableBase_ctor_BSClonePools(void* apThis, unsigned int);

void* BSTDefaultScatterTable_ctor_uint64(void* apThis, unsigned int auiSize)
{
	BSTScatterTableBase_ctor_BSClonePools(apThis, auiSize);
	return apThis;
}
}   // namespace ns_BSTDefaultScatterTable_ctor_uint64

// @f4 0x1401cb3e0  bscore/bsthashmap.h:455
void BSTScatterTableBase_ctor_BSClonePools(void*, unsigned int);

void* BSTHashMap_ctor_uint64(void* apArg1, unsigned int auiBaseSize)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSClonePools(ptr, auiBaseSize);
    return apArg1;
}

// @f4 0x1401cb400  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_BSClonePools {
void BSTScatterTableBase_ctor_BSClonePools(void*, unsigned int);

void* BSTHashMapBase_ctor_BSClonePools(void* apArg1, unsigned int auiBaseSize)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSClonePools(ptr, auiBaseSize);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BSClonePools

// @f4 0x1401cb420  bscore/BSTScatterTable.h:1593
void BSTScatterTableBase_ctor_BSClonePools(void* apThis, unsigned int);

void* BSTScatterTable_ctor_BSClonePools(void* apThis, unsigned int auiSize)
{
	BSTScatterTableBase_ctor_BSClonePools(apThis, auiSize);
	return apThis;
}

// @f4 0x1401cb440  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_BSClonePools {
extern char BSTScatterTableKernel_deadbeef_BSClonePools;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* manager, void* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct BSTScatterTableEntry {
    uint64_t Key;
    uint64_t Value;
    void* pNext;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    uint64_t field_18;
    BSTScatterTableEntry* pTable;
};

// Constructs a table with a power-of-two capacity and an entry array.
BSTScatterTableBase* BSTScatterTableBase_ctor_BSClonePools(BSTScatterTableBase* table, uint32_t auiSize)
{
    uint32_t capacity;
    if (auiSize != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < auiSize) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->uiSize = capacity;
    table->uiFree = capacity;
    table->uiLastFree = capacity;
    table->pTerminator = &BSTScatterTableKernel_deadbeef_BSClonePools;
    BSTScatterTableEntry* entries;
    if (auiSize != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = static_cast<BSTScatterTableEntry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, capacity * sizeof(BSTScatterTableEntry), 0, false));
    } else {
        entries = 0;
    }
    table->pTable = entries;
    if (auiSize != 0 && entries != 0) {
        uint32_t remaining = table->uiSize;
        if (remaining != 0) {
            BSTScatterTableEntry* entry = entries;
            do {
                entry->pNext = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace ns_BSTScatterTableBase_ctor_BSClonePools

// @f4 0x1401cb620  shared/misc/BSClonePool.cpp:31
namespace ns_BSClonePools_ClonePool_ctor {
// BSClonePools_ClonePool_ctor: constructs an object owning two 8-byte-element BSTArrays and
// a strong reference to a ref-counted provider (src: the allocator functor
// vtable and the inlined lock-add on the provider's +8 refcount).
extern "C" long _InterlockedIncrement(volatile long* addend);

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, uint32_t count, uint32_t itemSize);

// One array: heap block plus element count (src: shared BSTArray layout).
struct OwnedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    uint32_t pad;
};

// Ref-counted provider: vtable at +0, refcount at +8 (src: lock inc [reg+8]).
struct NiAVObject {
    void* vftable;
    volatile long m_uiRefCount;
};

struct ClonePool {
    uint32_t uiRefCount;               // +0x00
    OwnedArray AvailableClones;                   // +0x08
    OwnedArray UsedClones;                   // +0x20
    NiAVObject* spBaseObject;               // +0x38
    uint32_t uiDesiredClones;                      // +0x40
};

extern "C" ClonePool* BSClonePools_ClonePool_ctor(ClonePool* self, NiAVObject* apBaseObject, uint32_t uiInitialClones)
{
    self->uiRefCount = 0;

    OwnedArray* a1 = &self->AvailableClones;
    BSTArrayHeapAllocator_ctor(&a1->allocator);
    BSTArrayBase_ctor(&a1->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor1(&a1->allocator);
    BSTArrayBase_InitialReserve(&a1->base, &functor1, uiInitialClones, sizeof(void*));

    OwnedArray* a2 = &self->UsedClones;
    BSTArrayHeapAllocator_ctor(&a2->allocator);
    BSTArrayBase_ctor(&a2->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor2(&a2->allocator);
    BSTArrayBase_InitialReserve(&a2->base, &functor2, uiInitialClones, sizeof(void*));

    self->spBaseObject = apBaseObject;
    if (apBaseObject)
        _InterlockedIncrement(&apBaseObject->m_uiRefCount);
    self->uiDesiredClones = uiInitialClones;
    return self;
}
}   // namespace ns_BSClonePools_ClonePool_ctor

// @f4 0x1401cb800
namespace ns_BSClonePools_ClonePool_dtor {
extern "C" void BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor(void* self);

struct NiAVObject {
    void* vtable;
    volatile long m_uiRefCount;
};

struct ClonePool {
    uint64_t unk00;
    uint64_t AvailableClones_pBuffer;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t UsedClones_pBuffer;
    uint64_t unk28;
    uint64_t unk30;
    NiAVObject* spBaseObject;
};

extern "C" void BSClonePools_ClonePool_dtor(ClonePool* self)
{
    NiAVObject* ref = self->spBaseObject;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->m_uiRefCount) == 0) {
            typedef void (*ReleaseFunc)(NiAVObject*);
            ReleaseFunc func = *reinterpret_cast<ReleaseFunc*>(reinterpret_cast<uint8_t*>(ref->vtable) + 8);
            func(ref);
        }
    }
    BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);
    BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor(reinterpret_cast<uint8_t*>(self) + 8);
}
}   // namespace ns_BSClonePools_ClonePool_dtor

// @f4 0x1401cb850  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BSClonePool {
struct BSClonePools_ClonePool
{
    long uiRefCount;
};

struct BSTSmartPointer_BSClonePools_ClonePool
{
    BSClonePools_ClonePool* pPtr;
};

void BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release(BSClonePools_ClonePool* object);

BSTSmartPointer_BSClonePools_ClonePool* BSTSmartPointer_operator_assign_BSClonePool(BSTSmartPointer_BSClonePools_ClonePool* self, BSTSmartPointer_BSClonePools_ClonePool* aRhs)
{
    BSClonePools_ClonePool* newObject = aRhs->pPtr;
    BSClonePools_ClonePool* ptmp = self->pPtr;
    if (newObject != ptmp)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->uiRefCount);
        self->pPtr = newObject;
        BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release(ptmp);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSClonePool

// @f4 0x1401cb880  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BSClonePool_2 {
struct BSClonePools_ClonePool
{
    long uiRefCount;
};

struct BSTSmartPointer_BSClonePools_ClonePool
{
    BSClonePools_ClonePool* pPtr;
};

void BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release(BSClonePools_ClonePool* object);

BSTSmartPointer_BSClonePools_ClonePool* BSTSmartPointer_operator_assign_BSClonePool_2(BSTSmartPointer_BSClonePools_ClonePool* self, BSClonePools_ClonePool* apRhs)
{
    BSClonePools_ClonePool* ptmp = self->pPtr;
    if (apRhs != ptmp)
    {
        if (apRhs != NULL)
            _InterlockedIncrement(&apRhs->uiRefCount);
        self->pPtr = apRhs;
        BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release(ptmp);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSClonePool_2

// @f4 0x1401cb960
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSClonePools {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

// The object being destroyed: a link at +8 that is released, and a field at +0x10 that is cleared first.
struct BSTScatterTableEntry
{
    void* Key;
    void* Value;
    uint64_t pNext;
};

void BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release(void* link);

// Clears the field, releases the link and frees the object through the default
// allocator when the low flag bit is set.
BSTScatterTableEntry* BSTScatterTableEntry_scalar_deleting_dtor_BSClonePools(BSTScatterTableEntry* object, int flags)
{
    object->pNext = 0;
    BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release(object->Value);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }

    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSClonePools

// @f4 0x1401cba80
namespace ns_BSClonePools_ClonePool_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-ins (Q5 flagged until include/ has the classes).
class NiRefObject {
public:
    virtual void Slot0();
    virtual void DeleteThis();
    long m_uiRefCount;          // +0x08
};

class ClonePool {
public:
    void* unk00;        // +0x00
    uint64_t AvailableClones_pBuffer;       // +0x08
    uint64_t u10;       // +0x10
    uint64_t u18;       // +0x18
    uint64_t UsedClones_pBuffer;       // +0x20
    uint64_t u28;       // +0x28
    uint64_t u30;       // +0x30
    void* spBaseObject;          // +0x38

    ClonePool* BSClonePools_ClonePool_scalar_deleting_dtor(int flags);
};

extern void BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor(void*);

ClonePool* ClonePool::BSClonePools_ClonePool_scalar_deleting_dtor(int flags)
{
    void* p = spBaseObject;
    if (p != 0) {
        if (_InterlockedDecrement(&((NiRefObject*)p)->m_uiRefCount) == 0) {
            ((NiRefObject*)p)->DeleteThis();
        }
    }
    BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor(&UsedClones_pBuffer);
    BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor(&AvailableClones_pBuffer);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSClonePools_ClonePool_scalar_deleting_dtor

// @f4 0x1401cbb10  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSClonePools {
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

// BSTScatterTableEntry<unsigned___int64, BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry {
    uint64_t key;
    void* value;
    Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned___int64, BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>>>
struct Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BSClonePools(uint32_t count);
};

// Allocates the entry block for count entries.
void* Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BSClonePools(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(Unsigned___int64BSTSmartPointerBSClonePools_ClonePoolBSTSmartPointerIntrusiveRefCountEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSClonePools

// @f4 0x1401cbbd0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSClonePools {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSClonePools(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSClonePools

// @f4 0x1401cbc60  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BSClonePools {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSClonePool(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSClonePool(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_BSClonePools(TableOwner* owner, void* const& aKey, void*& aValue)
{
    return owner->table.Lookup(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSClonePools

// @f4 0x1401cbcc0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSClonePool_2 {
struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSClonePool_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSClonePool_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* presult = 0;
    if (apTable) {
        TableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->next) {
            uint64_t k = aKey;
            do {
                if (pentry->key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->next;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSClonePool_2

// @f4 0x1401cbd20  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSClonePools {
struct MapEntry;
struct MapValue;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);

// CRC of a pointer key.
inline uint32_t HashKey(void* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

// Hash map keyed by pointer; entries at 0x20.
struct BSTScatterTableBase
{
    uint8_t headerData[0x20];
    MapEntry* pTable;  // 0x20

    bool BSTScatterTableBase_GetAtImpl_BSClonePools(void* const* key, MapValue** value);
};

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSClonePool(BSTScatterTableBase* map, MapEntry* entries, uint32_t hash, void* const* key, MapValue** value);

// Looks the key up, storing its value when found; returns whether it was.
bool BSTScatterTableBase::BSTScatterTableBase_GetAtImpl_BSClonePools(void* const* aKey, MapValue** aValue)
{
    return BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSClonePool(this, pTable, HashKey(*aKey), aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSClonePools

// @f4 0x1401cbd90  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSClonePools {
// BSTScatterTableEntry<unsigned___int64, BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSTScatterTableEntry {
    uint64_t Key;
    void* Value;
    BSTScatterTableEntry* pNext;
};

// BSTScatterTableKernel for keys unsigned___int64 and values BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BSClonePools(BSTScatterTableEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetNewEntry_BSClonePools(BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSClonePools

// @f4 0x1401cbe60  bscore/BSTArray.inl:1486
extern const char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_InitialReserve(void* self, uint32_t index)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, index, 8);
}

// @f4 0x1401cbec0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_MoveItems {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_MoveItems(CharPtrArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(char*));
}
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_MoveItems

// @f4 0x1401cbef0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSClonePools {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_BSClonePools()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSClonePools

// @f4 0x1401cbf90  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BSClonePools {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSClonePool_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_BSClonePools(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* poldTable = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * uinewsize, 0, false));
    counts.capacity = uinewsize;
    counts.freeCount = uinewsize;
    entries = allocated;
    counts.freeOffset = uinewsize;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = uinewsize; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (poldTable) {
        Slot* slot = poldTable;
        for (uint32_t uioldsize = oldCapacity; uioldsize--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSClonePool_2(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSClonePools
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1401cc0a0  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release {
extern "C" void BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct ClonePool {
    volatile long uiRefCount;
    uint8_t unk04[4];
    uint8_t unk08[0x18];
    uint8_t unk20[0x18];
    void* spBaseObject;
};

extern "C" void BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release(ClonePool* self)
{
    if (self == nullptr) {
        return;
    }
    long old = _InterlockedDecrement(&self->uiRefCount);
    if (old != 0) {
        return;
    }
    void* p = self->spBaseObject;
    if (p != nullptr) {
        RefCounted* rc = static_cast<RefCounted*>(p);
        long o2 = _InterlockedDecrement(&rc->refCount);
        if (o2 == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor(&self->unk20);
    BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor(&self->unk08);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release

// @f4 0x1401cc110  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BSClonePools {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* pTable;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BSClonePools(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BSClonePools(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BSClonePools(table, table->pTable, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BSClonePools

// @f4 0x1401cc160  bscore/BSTScatterTable.h:691
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BSClonePools(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BSClonePools(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BSClonePools(self, apTable, auiHashValue, aKey, functor);
}

// @f4 0x1401cc180  bscore/BSTArray.inl:1146
namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_RemoveFast_uint {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A BSTArray of counted pointers.
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray::BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t aiIndex, uint32_t aiHowMany)
{
	uint32_t tail = size - aiIndex - aiHowMany;
	uint32_t iitemsToMove = tail < aiHowMany ? tail : aiHowMany;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + aiIndex;
	for (uint32_t i = 0; i < aiHowMany; ++i)
		items[i].Release();
	MoveItems(data, aiIndex, size - iitemsToMove, iitemsToMove, sizeof(NiPointer<NiRefObject>));
	size -= aiHowMany;
}
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x1401cc220  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BSClonePools {
struct HashRemovalContext {};

struct HashTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* endOfChain;
    void* allocator;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSClonePools(HashTable* table, HashEntry* entries, uint32_t hash,
                   const uint64_t* key, HashRemovalContext* context);

bool BSTScatterTableBase_RemoveImpl_BSClonePools(HashTable* table, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashRemovalContext context;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSClonePools(table, table->entries, hash, aKey, &context);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSClonePools

// @f4 0x1401cc270  bscore/BSTArray.inl:1173
struct Element
{
    virtual void unknown000();
    virtual void unknown008();
    long m_uiRefCount;
};

struct Container
{
    Element** pBuffer;
    uint8_t unknown008[8];
    uint32_t iSize;
};

void BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_RemoveLast(Container* container)
{
    uint32_t index = container->iSize - 1;
    Element* element = container->pBuffer[index];
    if (element != NULL)
    {
        if (_InterlockedDecrement(&element->m_uiRefCount) == 0)
            element->unknown008();
    }
    --container->iSize;
}

// @f4 0x1401cc2e0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSClonePool_2 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSClonePools(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSClonePool_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* phead = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* pentry = BSTScatterTableKernel_GetNewEntry_BSClonePools(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            HashEntry* pcoll = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead)
                    pcoll = pcoll->next;
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSClonePool_2

// @f4 0x1401cc430  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSClonePool(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSClonePools(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BSClonePool_2(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSClonePool(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BSClonePools(map);
}
