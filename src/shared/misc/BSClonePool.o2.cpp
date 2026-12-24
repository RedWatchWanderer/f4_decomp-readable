// Functions of shared/misc/BSClonePool in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSNonReentrantSpinLock.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include <algorithm>
#include <windows.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1401ca040
namespace ns_BSClonePools_dtor {
extern uint8_t BSTScatterTableKernel_NoOpFunctor_BSClonePool;
extern void* BSTSingletonSDMBase_pinstanceS_51;

void BSTScatterTableBase_KillTable_BSClonePool(void* arg0, void* arg1, bool arg2);

void BSClonePools_dtor(uint8_t* object)
{
    BSTScatterTableBase_KillTable_BSClonePool(object + 0x10, &BSTScatterTableKernel_NoOpFunctor_BSClonePool, true);
    BSTSingletonSDMBase_pinstanceS_51 = 0;
}
}   // namespace ns_BSClonePools_dtor

// @f4 0x1401ca410
#pragma push_macro("NOMINMAX")
namespace ns_BSClonePools_KillClones {
#define NOMINMAX

class NiAVObject; // src: PC_PDB_2019 0x1401ca410

namespace BSCRC32 { // src: PC_PDB_2019 0x141b10830
void GenerateCRC(unsigned int& crc, unsigned __int64 key, unsigned int seed) throw(); // Q14: The hash operation does not throw.
}

// src: reasoned from the non-reentrant lock's acquire and release operations
template <>
struct BSAutoLockDefaultPolicy<BSNonReentrantSpinLock> {
    static void Lock(BSNonReentrantSpinLock& lock)
    {
        unsigned int attempts = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&lock.uiLock), 1, 0) != 0) {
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
        _InterlockedExchange(reinterpret_cast<long*>(&lock.uiLock), 0);
    }
};

// src: reasoned from the clone pool table's key and collision chain
struct ClonePoolEntry;
class ClonePoolPtr;

struct ClonePoolTable {
    unsigned int freeEntries;
    unsigned int capacity;
    unsigned int freeIndex;
    ClonePoolEntry* end;
    uintptr_t allocatorContext;
    ClonePoolEntry* entries;

    ClonePoolEntry* Find(const uint64_t& key) const;
    bool GetAt(const uint64_t& key, ClonePoolPtr& pool) const;
    void RemoveAt(const uint64_t& key, unsigned int hash);
};

// src: PC_PDB_2019 0x1401ca410 for BSClonePools and ClonePool.
// Names of unmapped fields describe their use in looking up and trimming pools.
class BSClonePools {
public:
    class ClonePool {
    public:
        unsigned int refCount;
        BSTArray<NiRefObject*, BSTArrayHeapAllocator> primaryClones;
        BSTArray<NiRefObject*, BSTArrayHeapAllocator> secondaryClones;
        NiAVObject* source;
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
struct ClonePoolEntry {
    uint64_t key;
    BSClonePools::ClonePool* pool;
    ClonePoolEntry* next;
};

inline ClonePoolEntry* ClonePoolTable::Find(const uint64_t& key) const
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    ClonePoolEntry* entry = entries ? &entries[(capacity - 1) & static_cast<uint64_t>(hash)] : nullptr;
    ClonePoolEntry* found = entry;
    if (entry && entry->next) {
        found = nullptr;
        do {
            if (entry->key == key) {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != end);
    } else {
        found = nullptr;
    }
    return found;
}

// src: PC_PDB_2019 0x1401cacd0
struct AlwaysMatchFunctor {};
bool BSTScatterTableKernel_ConditionalRemoveAt_BSClonePool(ClonePoolTable* table, ClonePoolEntry* entries, unsigned int hash,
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
                _InterlockedIncrement(reinterpret_cast<long*>(&pointer->refCount));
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
    const ClonePoolEntry* entry = Find(key);
    if (!entry) {
        return false;
    }
    pool.Assign(entry->pool);
    return true;
}

inline void ClonePoolTable::RemoveAt(const uint64_t& key, unsigned int hash)
{
    AlwaysMatchFunctor match;
    BSTScatterTableKernel_ConditionalRemoveAt_BSClonePool(this, entries, hash, key, match);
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

// @f4 0x1401ca600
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
        const long previous = _InterlockedCompareExchange(&state, 1, expected);
        if (previous == expected)
            return true;
        expected = previous;
        return false;
    }

    void Lock()
    {
        unsigned int spins = 0;
        long expected = 0;
        if (_InterlockedCompareExchange(&state, 1, 0) != 0) {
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
        _InterlockedExchange(&state, 0);
    }

private:
    volatile long state; // src: reasoned from the lock state transitions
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
    BSTSmartPointer<ClonePool> pool;
    const unsigned __int64 key = reinterpret_cast<unsigned __int64>(apKey);
    BSCRC32::GenerateCRC(hash, key, 0);
    if (Pools.GetAt(key, hash, pool) && !pool->availableClones.Empty()) {
        aspClone = pool->availableClones.Back();
        pool->availableClones.PopBack();
        pool->activeClones.Add(aspClone);
    }
    const bool hasClone = aspClone != nullptr;
    pool.Release();
    if (lock)
        lock->Unlock();
    return hasClone;
}
}   // namespace ns_BSClonePools_RequestClone

// @f4 0x1401ca790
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

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int &aiCRC, unsigned __int64 auiData,
                          unsigned int aInitialValue) throw();
template <class T> struct BSTSmartPointerIntrusiveRefCount {
  static void Release(T *) throw();
};
class NiAVObject : public NiRefObject {};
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

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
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
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, key, 0);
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

// @f4 0x1401ca9c0
namespace ns_BSCloneReserver_ctor {
extern const void* NiRefObject_vftable[];
extern const void* BSCloneReserver_vftable[];
extern long NiRefObject_ms_uiObjects;

struct CloneRegistry;
extern CloneRegistry* BSTSingletonSDMBase_pinstanceS_51;

struct CloneSource
{
    const void** vtable;
    long referenceCount;

    CloneSource(const void** finalVtable) : referenceCount(0)
    {
        vtable = NiRefObject_vftable;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        vtable = finalVtable;
    }
};

void BSClonePools_MakeClones(CloneRegistry* registry, CloneSource* source, uint32_t count);

struct CloneSourcePointer
{
    CloneSource* object;

    CloneSourcePointer(CloneSource* source) : object(source)
    {
        if (source)
            _InterlockedIncrement(&source->referenceCount);
    }
};

struct CloneReserver
{
    CloneSource header;
    CloneSourcePointer source;
    uint32_t count;

    CloneReserver(CloneSource* object, uint32_t reserveCount)
        : header(BSCloneReserver_vftable), source(object)
    {
        CloneSource* reservedSource = source.object;
        count = reserveCount;
        if (reservedSource && reserveCount)
            BSClonePools_MakeClones(BSTSingletonSDMBase_pinstanceS_51, reservedSource, reserveCount);
    }

    CloneReserver* BSCloneReserver_ctor(CloneSource* object, uint32_t reserveCount);
};

CloneReserver* CloneReserver::BSCloneReserver_ctor(CloneSource* object, uint32_t reserveCount)
{
    this->CloneReserver::CloneReserver(object, reserveCount);
    return this;
}
}   // namespace ns_BSCloneReserver_ctor

// @f4 0x1401caa30
namespace ns_BSCloneReserver_dtor {
struct ClonePool;
struct CloneData
{
    virtual void Destroy();
    virtual void Delete();

    long references;

    void Release()
    {
        if (_InterlockedDecrement(&references) == 0)
        {
            Delete();
        }
    }
};

struct CloneReservation
{
    const void* virtualFunctions;
    long references;
    CloneData* data;
    uint32_t reservedCount;

    void BSCloneReserver_dtor();
};

extern const char BSCloneReserver_vftable;
extern const char NiRefObject_vftable;
extern ClonePool* BSTSingletonSDMBase_pinstanceS_51;
extern long NiRefObject_ms_uiObjects;

void BSClonePools_KillClones(ClonePool* pool, CloneData* data, uint32_t count);

void CloneReservation::BSCloneReserver_dtor()
{
    CloneData* reserved = data;
    virtualFunctions = &BSCloneReserver_vftable;
    if (reserved && reservedCount && BSTSingletonSDMBase_pinstanceS_51)
    {
        BSClonePools_KillClones(BSTSingletonSDMBase_pinstanceS_51, reserved, reservedCount);
    }

    if (data)
    {
        data->Release();
    }
    virtualFunctions = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_BSCloneReserver_dtor

// @f4 0x1401cac60
namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_Add_NiAVObject {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_Add_NiAVObject(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_Add_NiAVObject

// @f4 0x1401cacd0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSClonePool {
// Releases the entry's value object.  src: reasoned (call on removal)
extern void BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release(void* value);

struct ScatterTableEntry
{
    uint64_t key;
    void* value;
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

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint64_t* key)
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
                        BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release(entry->value);
                    } else {
                        entry->next = 0;
                        BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release(entry->value);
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSClonePool

// @f4 0x1401cae00
namespace ns_Find_BSClonePool {
struct Resource;
struct ResourceArray
{
    Resource** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    int32_t Find_BSClonePool(Resource* const& resource, uint32_t start) const;
};

int32_t ResourceArray::Find_BSClonePool(Resource* const& resource, uint32_t start) const
{
    int32_t found = -1;
    for (uint32_t index = start; index < count && found == -1; ++index)
    {
        if (entries[index] == resource)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_BSClonePool

// @f4 0x1401cae50
namespace ns_Find_NiPointer_NiAVObject_BSTArrayHeapAllocator_NiAVObject {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_NiPointer_NiAVObject_BSTArrayHeapAllocator_NiAVObject(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_NiAVObject_BSTArrayHeapAllocator_NiAVObject

// @f4 0x1401caeb0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_0c6397cb {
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

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
struct BSTSmartPointerIntrusiveRefCount;

// A pointer that holds a reference on its object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

    T* ptr;
};

namespace BSClonePools {
// A pool of cloned objects.  src: modding community (Buffout 4 PDB, name)
class ClonePool;
}

// A hash table: ids to clone pools.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ClonePoolTable {
public:
    struct Entry {
        uint64_t key;
        BSTSmartPointer<BSClonePools::ClonePool> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_0c6397cbc4d2c12be73796856fea242b_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_0c6397cb(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_0c6397cbc4d2c12be73796856fea242b_: the work done on each entry (its type has no name in C++).
struct Work0c6397cb {
    // _lambda_0c6397cbc4d2c12be73796856fea242b_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult lambda_0c6397cb_operator_call(uint64_t key, BSTSmartPointer<BSClonePools::ClonePool>& value);

    BSContainer::ForEachResult operator()(uint64_t& key, BSTSmartPointer<BSClonePools::ClonePool>& value) { return lambda_0c6397cb_operator_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void ClonePoolTable::BSTScatterTableBase_ForEachImpl_lambda_0c6397cb<Work0c6397cb>(Work0c6397cb& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_0c6397cb

// @f4 0x1401caf50
namespace ns_BSTScatterTableKernel_GetAt_BSClonePool {
struct Entry
{
    uint64_t key;                     // 0x00
    struct Obj* value;      // 0x08
    Entry* next;            // 0x10: null when the slot is empty
};

struct Obj
{
    volatile long refCount;
};

struct Table
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    char pad08[0x8];
    Entry* sentinel;        // 0x10
};

void BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release(Obj* old);

static inline Entry* Find(Table* table, Entry* entries, uint32_t hash, const uint64_t* key)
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
    return result;
}

bool BSTScatterTableKernel_GetAt_BSClonePool(Table* table, Entry* entries, uint32_t hash, const uint64_t* key, Obj** out)
{
    Entry* entry = Find(table, entries, hash, key);
    bool found = entry ? true : false;
    if (found)
    {
        Obj* obj = entry->value;
        Obj* old = *out;
        if (obj != old)
        {
            if (obj)
                _InterlockedIncrement(&obj->refCount);
            *out = obj;
            BSTSmartPointerIntrusiveRefCount_BSClonePools_ClonePool_Release(old);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSClonePool
