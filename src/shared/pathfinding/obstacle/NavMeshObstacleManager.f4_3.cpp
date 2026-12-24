// Functions of shared/pathfinding/obstacle/NavMeshObstacleManager in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <new>
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "BSTSingletonSDM.h"
#include <intrin.h>

// @f4 0x140757450
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_NavMeshObstacleManager_OnDoorOpen {
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned int etMemContextS_2;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~AutoMemContext() { etMemContextS_2 = previous; }

    uint32_t previous;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }

    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t tail = size - index - count;
        uint32_t moved = tail < count ? tail : count;
        MoveItems(this->data, index, size - moved, moved, sizeof(T));
        size -= count;
    }

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

template <class T, class Allocator, class U>
uint32_t Find(BSTArray<T, Allocator>& array, const U& item)
{
    uint32_t found = 0xffffffff;
    uint32_t count = array.size;
    for (uint32_t i = 0; i < count && found == 0xffffffff; ++i) {
        if (array[i] == item)
            found = i;
    }
    return found;
}

// @f4-second-body 0x14021ed80
template <class T, class Allocator>
uint32_t AddUnique(BSTArray<T, Allocator>& array, const T& item)
{
    uint32_t index = Find(array, item);
    if (index == 0xffffffff)
        index = array.Add(item);
    return index;
}

// @f4-second-body 0x140760bc0
template <class T, class Allocator, class U>
bool RemoveFirstEqualFast(BSTArray<T, Allocator>& array, const U& item)
{
    uint32_t index = Find(array, item);
    if (index != 0xffffffff)
        array.RemoveFast(index, 1);
    return index != 0xffffffff;
}

struct BSTScatterTableDefaultKVStorage {
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool HasKey(const typename Kernel::Key& key) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key) != 0;
    }
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool HasKey(const K& key) const { return table.HasKey(key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class TESBoundObject : public TESForm {
};

class TESObjectDOOR : public TESBoundObject {
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint8_t cFlags;
};

__declspec(align(16)) class NiPoint3A : public NiPoint3 {
};

class OBJ_REFR {
public:
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR : public TESForm {
public:
    unsigned int GetFormID() const { return iFormID; }
    TESBoundObject* GetObjectReference() const { return data.pObjectReference; }

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    class TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

class BSNavmeshReferenceObstacleArray;

class NavMeshObstacleManager {
public:
    void OnDoorOpen(TESObjectREFR* apDoorRef);
    void OnDoorClose(TESObjectREFR* apDoorRef);
    void AddObstacleForReference(TESObjectREFR* apReference);
    void RemoveObstacleForReference(TESObjectREFR* apReference);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> QueuedClosedDoorA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> QueuedOpenDoorA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> QueuedRemovedDoorA;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> OpenDoorMap;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> ClosedDoorMap;
};

extern BSReadWriteLock UpdateLock_2;

// src: PC_PDB_2019 0x140757450
void NavMeshObstacleManager::OnDoorOpen(TESObjectREFR* apDoorRef)
{
    AutoMemContext context(0x4b);
    BSAutoWriteLock lock(UpdateLock_2);

    unsigned int id = apDoorRef->GetFormID();
    TESBoundObject* object = apDoorRef->GetObjectReference();
    if (object->cFormType == 0x20) {
        if (!(static_cast<TESObjectDOOR*>(object)->cFlags & 0x10))
            AddObstacleForReference(apDoorRef);
        if (!ClosedDoorMap.HasKey(id))
            RemoveFirstEqualFast(QueuedClosedDoorA, apDoorRef);
        if (!OpenDoorMap.HasKey(id))
            AddUnique(QueuedOpenDoorA, id);
    }
}
}   // namespace ns_NavMeshObstacleManager_OnDoorOpen
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1407575b0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_NavMeshObstacleManager_OnDoorClose {
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned int etMemContextS_2;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~AutoMemContext() { etMemContextS_2 = previous; }

    uint32_t previous;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }

    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t tail = size - index - count;
        uint32_t moved = tail < count ? tail : count;
        MoveItems(this->data, index, size - moved, moved, sizeof(T));
        size -= count;
    }

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

template <class T, class Allocator, class U>
uint32_t Find(BSTArray<T, Allocator>& array, const U& item)
{
    uint32_t found = 0xffffffff;
    uint32_t count = array.size;
    for (uint32_t i = 0; i < count && found == 0xffffffff; ++i) {
        if (array[i] == item)
            found = i;
    }
    return found;
}

// @f4-second-body 0x14021ef30
template <class T, class Allocator>
uint32_t AddUnique(BSTArray<T, Allocator>& array, const T& item)
{
    uint32_t index = Find(array, item);
    if (index == 0xffffffff)
        index = array.Add(item);
    return index;
}

// @f4-second-body 0x140760a80
template <class T, class Allocator, class U>
bool RemoveFirstEqualFast(BSTArray<T, Allocator>& array, const U& item)
{
    uint32_t index = Find(array, item);
    if (index != 0xffffffff)
        array.RemoveFast(index, 1);
    return index != 0xffffffff;
}

struct BSTScatterTableDefaultKVStorage {
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool HasKey(const typename Kernel::Key& key) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key) != 0;
    }
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool HasKey(const K& key) const { return table.HasKey(key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class TESBoundObject : public TESForm {
};

class TESObjectDOOR : public TESBoundObject {
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint8_t cFlags;
};

__declspec(align(16)) class NiPoint3A : public NiPoint3 {
};

class OBJ_REFR {
public:
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR : public TESForm {
public:
    unsigned int GetFormID() const { return iFormID; }
    TESBoundObject* GetObjectReference() const { return data.pObjectReference; }

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    class TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

class BSNavmeshReferenceObstacleArray;

class NavMeshObstacleManager {
public:
    void OnDoorOpen(TESObjectREFR* apDoorRef);
    void OnDoorClose(TESObjectREFR* apDoorRef);
    void AddObstacleForReference(TESObjectREFR* apReference);
    void RemoveObstacleForReference(TESObjectREFR* apReference);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> QueuedClosedDoorA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> QueuedOpenDoorA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> QueuedRemovedDoorA;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> OpenDoorMap;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> ClosedDoorMap;
};

extern BSReadWriteLock UpdateLock_2;

// src: PC_PDB_2019 0x1407575b0
void NavMeshObstacleManager::OnDoorClose(TESObjectREFR* apDoorRef)
{
    AutoMemContext context(0x4b);
    BSAutoWriteLock lock(UpdateLock_2);

    unsigned int id = apDoorRef->GetFormID();
    TESBoundObject* object = apDoorRef->GetObjectReference();
    if (object->cFormType == 0x20) {
        if (!(static_cast<TESObjectDOOR*>(object)->cFlags & 0x10))
            RemoveObstacleForReference(apDoorRef);
        if (!OpenDoorMap.HasKey(id))
            RemoveFirstEqualFast(QueuedOpenDoorA, id);
        if (!ClosedDoorMap.HasKey(id))
            AddUnique(QueuedClosedDoorA, apDoorRef);
    }
}
}   // namespace ns_NavMeshObstacleManager_OnDoorClose
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140759c60
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_NavMeshObstacleManager_QueueTasks {
#define BSTARRAY_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SafeSleep {
  unsigned spins;
  SafeSleep() : spins(0) {}
  void Wait() {
    if (spins < 10000) {
      ++spins;
      Sleep(0);
    } else
      Sleep(1);
  }
};
class BSTaskJobber {
public:
  void Flush();

  char data[0x58];
};

class ObstacleTaskData;
// The folded cleanup call receives the key and value addresses of this task map.
extern void BSTScatterTableKernel_NoOpFunctor_u_int_ObstacleTaskData(const uint32_t &key, ObstacleTaskData *const &value);

class ObstacleTaskData {
public:
  virtual ~ObstacleTaskData();
  virtual void Release();
};

extern bool bBackgroundNavmeshUpdate_uValue_str;

class ObstacleTaskArray : public BSTArray<ObstacleTaskData *, BSTArrayHeapAllocator> {
public:
  __forceinline void Push(ObstacleTaskData *task) {
    uint32_t allocSize = capacity;
    uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this),
                                      allocSize, sizeof(task));
    if (index != 0xffffffff)
      new (&static_cast<ObstacleTaskData **>(data)[index]) ObstacleTaskData *(task);
  }
};

struct TaskEntry {
  uint32_t key;
  ObstacleTaskData *value;
  TaskEntry *next;
};

struct TaskIterator {
  TaskEntry *cur;
  TaskEntry *limit;
};
static __forceinline void Advance(TaskEntry **cursor, TaskEntry *limit) {
  TaskEntry *&cur = *cursor;
  do {
    ++cur;
  } while (cur < limit && !cur->next);
}
class TaskTable {
public:
  __forceinline TaskIterator Begin() const {
    TaskIterator iter = {0, 0};
    if (entries) {
      iter.limit = entries + capacity;
      iter.cur = entries;
      bool found = false;
      while (!found && iter.cur < iter.limit) {
        if (iter.cur->next)
          found = true;
        else
          ++iter.cur;
      }
    }
    return iter;
  }

  __forceinline TaskIterator End() const {
    TaskEntry *end = entries ? entries + capacity : 0;
    TaskIterator iter = {end, end};
    return iter;
  }

  __forceinline void Clear() {
    if (entries) {
      TaskEntry *entry = entries;
      uint32_t remaining = capacity;
      while (remaining) {
        --remaining;
        if (entry->next) {
          BSTScatterTableKernel_NoOpFunctor_u_int_ObstacleTaskData(entry->key, entry->value);
          entry->next = 0;
        }
        ++entry;
      }
    } else {
      capacity = 0;
    }
    freeList = capacity;
    freeCount = capacity;
  }

  char tablePolicies[12];
  uint32_t capacity;
  uint32_t freeList;
  uint32_t freeCount;
  void *sentinel;
  void *allocator;
  TaskEntry *entries;
};

static __forceinline void Acquire(BSSpinLock &lock) {
  unsigned thread = GetCurrentThreadId();
  long *count = reinterpret_cast<long *>(const_cast<uint32_t *>(&lock.lockCount));
  if (lock.owningThread == thread) {
    _InterlockedIncrement(count);
  } else {
    SafeSleep backoff;
    while (_InterlockedCompareExchange(count, 1, 0))
      backoff.Wait();
    lock.owningThread = thread;
    _mm_mfence();
  }
}

class NavMeshObstacleManager
    : public BSTSingletonSDM<NavMeshObstacleManager, BSTSingletonSDMOpStaticBuffer> {
private:
  bool PushTask(ObstacleTaskData *apTaskData);
  void QueueTasks();

  bool bUpdateAllObstacles;
  char obstacleState[0x1e8 - 2];
  BSTaskJobber ObstacleTaskletJobber;
  TaskTable CurrentNavMeshTaskMap;
  ObstacleTaskArray BackgroundTasks;
  BSTArray<ObstacleTaskData *, BSTArrayHeapAllocator> ProcessedTasks;
  BSSpinLock ProcessedTaskLock;
};

// src: PC_PDB_2019 0x140759c60
void NavMeshObstacleManager::QueueTasks() {
  TaskIterator end = CurrentNavMeshTaskMap.End();
  ObstacleTaskData *task = 0;
  TaskIterator begin = CurrentNavMeshTaskMap.Begin();
  TaskIterator iter = {begin.cur, begin.limit};
  while (iter.cur != end.cur) {
    if (iter.cur)
      task = iter.cur->value;
    if (bBackgroundNavmeshUpdate_uValue_str) {
      PushTask(task);
    } else {
      Acquire(ProcessedTaskLock);
      BackgroundTasks.Push(task);
      ProcessedTaskLock.Unlock();
      task->Release();
    }
    Advance(&iter.cur, iter.limit);
  }
  ObstacleTaskletJobber.Flush();
  CurrentNavMeshTaskMap.Clear();
}
}   // namespace ns_NavMeshObstacleManager_QueueTasks
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
