// Functions of shared/pathfinding/obstacle/NavMeshObstacleManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "TESForm.h"
#include "Setting.h"

// @f4 0x140757d30
namespace ns_NavMeshObstacleManager_Update {
class BSPathManager;
class BSReadWriteLock;
class NavMeshObstacleManager;
class BSPathManager {
public:
    static BSPathManager * QInstance();
    void RequestPause();
    bool QPaused();
    void Resume();
};
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};
class NavMeshObstacleManager {
public:
    void Update();
private:
    void ProcessLostCollisionObjects();
    void ProcessNewReferences();
    void ProcessRemovedReferences();
    void ProcessActivatedObstacles();
    void ProcessDeactivatedObstacles();
    void ProcessAllObstacles();
    void ProcessAllClosedDoors();
    void ProcessMovingReferences();
    void QueueTasks();
    bool SwapNavmeshes();
    bool DeleteCurrentTasks();
    void ProcessOpenDoors();
    void ProcessClosedDoors();
    void ProcessRemovedDoors();
    unsigned int GetBackgroundTaskCount();
    unsigned int GetProcessedTaskCount();
};

extern uint8_t UpdateLock_2;
extern float appTimer_fDelta;
extern __declspec(thread) uint32_t etMemContextS_2;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140757d30
void NavMeshObstacleManager::Update()
{
    uint8_t *self = (uint8_t *)this;
    uint32_t v5;
    uint32_t v6;

    MemoryContextScope ctx0(0x4b);
    ((BSReadWriteLock *)((uint8_t *)&UpdateLock_2))->LockForWrite();
    *(float *)(self + 0x2b0) = *(float *)(self + 0x2b0) - appTimer_fDelta;
    switch (*(int *)(self + 0x2a8)) {
    case 3:
        if (self[0x2ac] != 0) {
            ((BSPathManager *)(((uint8_t *)(BSPathManager::QInstance()))))->Resume();
            self[0x2ac] = 0;
        }
        break;
    case 2:
        if (((NavMeshObstacleManager *)(self))->GetBackgroundTaskCount() != 0) {
            v5 = ((NavMeshObstacleManager *)(self))->GetProcessedTaskCount();
            v6 = ((NavMeshObstacleManager *)(self))->GetBackgroundTaskCount();
            if (v5 != v6) break;
            if (self[0x2ac] == 0) {
                ((BSPathManager *)(((uint8_t *)(BSPathManager::QInstance()))))->RequestPause();
                self[0x2ac] = 1;
            }
            if (!((BSPathManager *)(((uint8_t *)(BSPathManager::QInstance()))))->QPaused()) break;
            ((NavMeshObstacleManager *)(self))->SwapNavmeshes();
            ((NavMeshObstacleManager *)(self))->DeleteCurrentTasks();
            if (self[0x2ac] != 0) {
                ((BSPathManager *)(((uint8_t *)(BSPathManager::QInstance()))))->Resume();
                self[0x2ac] = 0;
            }
        } else {
            ((NavMeshObstacleManager *)(self))->QueueTasks();
            if (((NavMeshObstacleManager *)(self))->GetBackgroundTaskCount() == 0) {
                *(uint32_t *)(self + 0x2a8) = 3;
            }
        }
        break;
    case 1:
        if (((BSPathManager *)(((uint8_t *)(BSPathManager::QInstance()))))->QPaused()) {
            ((NavMeshObstacleManager *)(self))->GetProcessedTaskCount();
            if (((NavMeshObstacleManager *)(self))->GetBackgroundTaskCount() != 0) {
                ((NavMeshObstacleManager *)(self))->SwapNavmeshes();
                ((NavMeshObstacleManager *)(self))->DeleteCurrentTasks();
            }
            ((NavMeshObstacleManager *)(self))->QueueTasks();
            if (self[0x2ac] != 0) {
                ((BSPathManager *)(((uint8_t *)(BSPathManager::QInstance()))))->Resume();
                self[0x2ac] = 0;
            }
            *(uint32_t *)(self + 0x2a8) = 0;
            *(uint32_t *)(self + 0x2b0) = 0x3f000000;
        }
        break;
    case 0:
        ((NavMeshObstacleManager *)(self))->ProcessLostCollisionObjects();
        ((NavMeshObstacleManager *)(self))->ProcessRemovedReferences();
        ((NavMeshObstacleManager *)(self))->ProcessNewReferences();
        ((NavMeshObstacleManager *)(self))->ProcessOpenDoors();
        ((NavMeshObstacleManager *)(self))->ProcessClosedDoors();
        ((NavMeshObstacleManager *)(self))->ProcessRemovedDoors();
        if (self[1] != 0) {
            ((NavMeshObstacleManager *)(self))->ProcessAllObstacles();
            ((NavMeshObstacleManager *)(self))->ProcessAllClosedDoors();
            self[1] = 0;
        } else {
            ((NavMeshObstacleManager *)(self))->ProcessDeactivatedObstacles();
            ((NavMeshObstacleManager *)(self))->ProcessActivatedObstacles();
        }
        ((NavMeshObstacleManager *)(self))->ProcessMovingReferences();
        v5 = ((NavMeshObstacleManager *)(self))->GetProcessedTaskCount();
        v6 = ((NavMeshObstacleManager *)(self))->GetBackgroundTaskCount();
        if ((int)(*(uint32_t *)(self + 0x24c) - *(uint32_t *)(self + 0x250)) != 0) {
            if (v6 != 0) goto chk;
            goto ready;
        } else {
            if (v6 == 0) break;
        }
    chk:
        if (v6 != v5) break;
    ready:
        if (0.0f >= *(float *)(self + 0x2b0)) {
            if (self[0x2ac] == 0) {
                ((BSPathManager *)(((uint8_t *)(BSPathManager::QInstance()))))->RequestPause();
                self[0x2ac] = 1;
            }
            *(uint32_t *)(self + 0x2a8) = 1;
        }
        break;
    }
    ((BSReadWriteLock *)((uint8_t *)&UpdateLock_2))->UnlockWrite();
}
}   // namespace ns_NavMeshObstacleManager_Update

// @f4 0x140757fe0
namespace ns_NavMeshObstacleManager_ForceUpdateAllObstacles {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

extern __declspec(thread) int32_t etMemContextS_2;

struct MemoryContextScope {
    MemoryContextScope(int32_t aiContext)
    {
        iPrevious = etMemContextS_2;
        etMemContextS_2 = aiContext;
    }
    ~MemoryContextScope() { etMemContextS_2 = iPrevious; }

    int32_t iPrevious;
};

// Counts the turns of a wait loop: yields the time slice for the first 10000 turns, then sleeps 1 ms per turn
struct BSSpinCount {
    BSSpinCount() : uiCount(0) {}
    void Yield()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    uint32_t uiCount;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

extern BSReadWriteLock UpdateLock_2;

class BSPathManager;

extern uint32_t BSPathManager_QInstance_local_static_guard;
extern BSPathManager BSPathManager_QInstance_instance;
void atexit_BSPathManager_QInstance_instance();

class BSPathManager {
public:
    BSPathManager();

    // Q14: the function-local static "instance" written out by hand, because the shared symbol map has no names for
    // it or its guard yet
    static BSPathManager* QInstance()
    {
        if (!(BSPathManager_QInstance_local_static_guard & 1)) {
            BSPathManager_QInstance_local_static_guard |= 1;
            new (&BSPathManager_QInstance_instance) BSPathManager;
            atexit(atexit_BSPathManager_QInstance_instance);
        }
        return &BSPathManager_QInstance_instance;
    }

    void Pause();
    void Resume();

    void* pImpl;
    __int64 iStartTime;
    __int64 iTimeLimit;
    bool bUnk18;
    bool bUnk19;
};

struct Unk40 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

struct Unk200 {
    Unk40 unk000;
    Unk40 unk040;
    Unk40 unk080;
    Unk40 unk0C0;
    Unk40 unk100;
    Unk40 unk140;
    Unk40 unk180;
    Unk40 unk1C0;
};

class NavMeshObstacleManager {
public:
    enum OBSTACLE_MANAGER_BACKGROUND_STATE {
        kIdle
    };

    void ForceUpdateAllObstacles();

private:
    void ProcessNewReferences();
    void ProcessRemovedReferences();
    void ProcessAllObstacles();
    void ProcessMovingReferences();
    void QueueTasks();
    bool SwapNavmeshes();
    bool DeleteCurrentTasks();
    void ProcessOpenDoors();
    void ProcessClosedDoors();
    void ProcessRemovedDoors();
    uint32_t GetBackgroundTaskCount();
    uint32_t GetProcessedTaskCount();

    // Blocks until the background tasks have all been processed
    __forceinline void WaitForTasks()
    {
        BSSpinCount spin;
        while (GetProcessedTaskCount() != GetBackgroundTaskCount())
            spin.Yield();
    }

    // Queues the pending tasks, waits for them and swaps in their results
    __forceinline void FlushTasks()
    {
        QueueTasks();
        uint32_t uiProcessed = GetProcessedTaskCount();
        BSSpinCount spin;
        while (uiProcessed != GetBackgroundTaskCount()) {
            spin.Yield();
            uiProcessed = GetProcessedTaskCount();
        }
        SwapNavmeshes();
        DeleteCurrentTasks();
    }

    Unk200 unk000;
    Unk40 unk200;
    Unk40 unk240;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2A0;
    OBSTACLE_MANAGER_BACKGROUND_STATE eState;
    bool bRequestedPathManagerPause;
    float fTimeToNextSwap;
};

// src: PC_PDB_2019 0x140757fe0
void NavMeshObstacleManager::ForceUpdateAllObstacles()
{
    MemoryContextScope scope(0x4b);
    BSAutoWriteLock lock(UpdateLock_2);
    WaitForTasks();
    BSPathManager::QInstance()->Pause();
    SwapNavmeshes();
    DeleteCurrentTasks();
    FlushTasks();
    ProcessRemovedReferences();
    ProcessNewReferences();
    ProcessAllObstacles();
    ProcessMovingReferences();
    ProcessOpenDoors();
    ProcessClosedDoors();
    ProcessRemovedDoors();
    FlushTasks();
    if (bRequestedPathManagerPause) {
        BSPathManager::QInstance()->Resume();
        bRequestedPathManagerPause = false;
    }
    eState = kIdle;
    fTimeToNextSwap = 0.5f;
    BSPathManager::QInstance()->Resume();
}
}   // namespace ns_NavMeshObstacleManager_ForceUpdateAllObstacles

// @f4 0x140759170
namespace ns_NavMeshObstacleManager_ProcessNewReferences {
class TESObjectREFR;

template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* p) : current(p) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return *current; }
    bool operator!=(const BSTArrayIterator& rhs) const { return current != rhs.current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    T* current;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator At(uint32_t i) {
        // Q14: handle the empty array first rather than using a conditional pointer expression.
        if (size == 0)
            return iterator(nullptr);
        return iterator(static_cast<T*>(this->data) + i);
    }
    iterator begin() { return At(0); }
    iterator end() { return At(size); }
    iterator RemoveFast(iterator it) {
        T* items = static_cast<T*>(this->data);
        uint32_t index = static_cast<uint32_t>(it.current - items);
        uint32_t remaining = size - index - 1;
        uint32_t count = remaining < 1 ? remaining : 1;
        MoveItems(items, index, size - count, count, sizeof(T));
        --size;
        return At(index);
    }
};

class NavMeshObstacleManager {
    bool singletonStorage;
    bool bUpdateAllObstacles;
    __declspec(align(8)) uint8_t FormIDMap[48];
    BSTArray<TESObjectREFR*> QueuedRefsToAddA;
    void ProcessNewReferences();
};

namespace BSContainer {
    enum ForEachResult { kStop, kContinue };
}

// src: PC_PDB_2019 0x14075de00 (ProcessNewReferences lambda)
BSContainer::ForEachResult lambda_700f89ad_operator_call(NavMeshObstacleManager* const*, TESObjectREFR*&, bool&);

// src: PC_PDB_2019 0x140759170
void NavMeshObstacleManager::ProcessNewReferences()
{
    NavMeshObstacleManager* manager = this;
    // Q14: initialize the iterator before the loop result.
    BSTArray<TESObjectREFR*>::iterator it = QueuedRefsToAddA.begin();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (it != QueuedRefsToAddA.end() && result == BSContainer::kContinue) {
        bool remove = false;
        result = lambda_700f89ad_operator_call(&manager, *it, remove);
        if (remove)
            it = QueuedRefsToAddA.RemoveFast(it);
        else
            ++it;
    }
}
}   // namespace ns_NavMeshObstacleManager_ProcessNewReferences

// @f4 0x140759280
namespace ns_NavMeshObstacleManager_ProcessRemovedReferences {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& other)
    {
        if (m_pObject != other.m_pObject) {
            T* old = m_pObject;
            m_pObject = other.m_pObject;
            if (m_pObject)
                m_pObject->IncRefCount();
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    bool operator==(const NiPointer& other) const { return m_pObject == other.m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { if (!size) return 0; return static_cast<T*>(this->data); }
    T* end() { if (!size) return 0; return static_cast<T*>(this->data) + size; }
    class iterator {
    public:
        iterator(T* apItem) : item(apItem) {}
        T& operator*() const { return *item; }
        bool operator!=(const iterator& other) const { return item != other.item; }
        iterator& operator++()
        {
            ++item;
            return *this;
        }

        T* item;
    };

    iterator ibegin() { return iterator(begin()); }
    iterator iend() { return iterator(end()); }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }

    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t tail = size - index - count;
        uint32_t moved = tail < count ? tail : count;
        for (uint32_t i = 0; i < count; ++i)
            static_cast<T*>(this->data)[index + i].~T();
        MoveItems(this->data, index, size - moved, moved, sizeof(T));
        size -= count;
    }
    void Clear()
    {
        if (this->data)
            size = 0;
    }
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

template <class T, class Allocator, class U>
bool RemoveFirstEqualFast(BSTArray<T, Allocator>& array, const U& item)
{
    uint32_t index = Find(array, item);
    if (index != 0xffffffff)
        array.RemoveFast(index, 1);
    return index != 0xffffffff;
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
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

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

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

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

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

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }


private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class BSNavmeshObstacleData : public NiRefObject {
};

class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
    uint64_t unk10;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstacleA;
};

class TESObjectREFR;

class NavMeshObstacleManager {
public:
    void ProcessRemovedReferences();

private:
    void ReallyRemoveObstaclesForReference(unsigned int auiFormID);

public:
    bool unk00;
    bool bUpdateAllObstacles;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> FormIDMap;
    BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> QueuedRefsToAddA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> QueuedRefsToRemoveA;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstaclesUpdateA;
};

// src: PC_PDB_2019 0x140759280
void NavMeshObstacleManager::ProcessRemovedReferences()
{
    unsigned int* it = QueuedRefsToRemoveA.begin();
    unsigned int* itEnd = QueuedRefsToRemoveA.end();
    unsigned int*& iter = it;   // Q14: the walk goes through a reference
    for (; iter != itEnd; ++iter) {
        unsigned int uiFormID = *iter;
        NiPointer<BSNavmeshReferenceObstacleArray> spArray;
        if (FormIDMap.GetAt(uiFormID, spArray)) {
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator it2 = spArray->ObstacleA.ibegin();
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator itEnd2 = spArray->ObstacleA.iend();
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator& iter2 = it2;   // Q14: the walk goes through a reference
            for (; iter2 != itEnd2; ++iter2)
                RemoveFirstEqualFast(ObstaclesUpdateA, *iter2);
        }
        ReallyRemoveObstaclesForReference(uiFormID);
    }
    QueuedRefsToRemoveA.Clear();
}
}   // namespace ns_NavMeshObstacleManager_ProcessRemovedReferences

// @f4 0x1407594e0
namespace ns_NavMeshObstacleManager_ProcessActivatedObstacles {
class bhkNPCollisionObject;
class BSNavmeshObstacleData {
public:
    virtual ~BSNavmeshObstacleData();
    virtual void DeleteThis();
    long refCount;
    void DecRefCount() { long count = _InterlockedDecrement(&refCount); if (!count) DeleteThis(); }
};
template<class T> struct NiPointer {
    T *ptr;
    NiPointer() : ptr(0) {}
    NiPointer(const NiPointer& rhs) : ptr(rhs.ptr) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
        ptr = rhs.ptr;
    }
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
    void Set(T *next) {
        if (ptr != next) {
            T *old = ptr;
            ptr = next;
            if (next) _InterlockedIncrement(&next->refCount);
            if (old) old->DecRefCount();
        }
    }
};
typedef NiPointer<BSNavmeshObstacleData> ObstaclePtr;
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
struct ObstacleMap {
    struct Entry { const bhkNPCollisionObject *key; ObstaclePtr value; Entry *next; };
    char policy[12];
    unsigned capacity;
    unsigned freeCount, freeOffset;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    bool GetAt(const bhkNPCollisionObject *const &key, ObstaclePtr &out) {
        unsigned crc;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(crc, reinterpret_cast<size_t>(key), 0);
        Entry *found = 0;
        if (entries) {
            Entry *entry = &entries[crc & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) { found = entry; break; }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool success = found != 0;
        if (success) out.Set(found->value.ptr);
        return success;
    }
};
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
struct HeapFunctor {
    const void **vtable;
    BSTArrayHeapAllocator *allocator;
};
template<class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    T& operator[](unsigned i) { return static_cast<T*>(data)[i]; }
    void AddUnique(const T& item) {
        unsigned index = -1;
        for (unsigned i = 0; i < size && index == -1; ++i)
            if ((*this)[i].ptr == item.ptr) index = i;
        if (index == -1) {
            HeapFunctor functor = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
            index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
            if (index != -1)
                new (&(*this)[index]) T(item);
        }
    }
};
extern BSSpinLock AddObstaclesLock_2;
class NavMeshObstacleManager {
    char managerData[0x68];
    BSTArray<ObstaclePtr> ObstaclesUpdateA;
    BSTArray<const bhkNPCollisionObject*> ObstaclesToAddToUpdateA, ObstaclesToRemoveFromUpdateA;
    ObstacleMap ColObjToObstacleMap;
    void ProcessActivatedObstacles();
};
// src: PC_PDB_2019 0x1407594e0
void NavMeshObstacleManager::ProcessActivatedObstacles()
{
    BSAutoLock<BSSpinLock> lock(AddObstaclesLock_2);
    unsigned count = ObstaclesToAddToUpdateA.size;
    for (unsigned i = 0; i < count; ++i) {
        ObstaclePtr spObstacle;
        if (ColObjToObstacleMap.GetAt(ObstaclesToAddToUpdateA[i], spObstacle))
            ObstaclesUpdateA.AddUnique(spObstacle);
    }
    if (ObstaclesToAddToUpdateA.data)
        ObstaclesToAddToUpdateA.size = 0;
}
}   // namespace ns_NavMeshObstacleManager_ProcessActivatedObstacles

// @f4 0x1407596e0
namespace ns_NavMeshObstacleManager_ProcessDeactivatedObstacles {
class bhkNPCollisionObject;
class TESObjectREFR;
class BSNavmeshReferenceObstacleArray;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&uiRefCount);
        if (lRefCount == 0)
            DeleteSelf();
        return lRefCount;
    }

    long uiRefCount;
};

class BSNavmeshObstacleData : public NiRefObject
{
public:
    bool CheckMoved() const;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer& operator=(const NiPointer& arPointer)
    {
        if (m_pObject != arPointer.m_pObject)
        {
            T* pOld = m_pObject;
            NiPointer kTemp(arPointer.m_pObject);
            m_pObject = kTemp.m_pObject;
            kTemp.m_pObject = pOld;
        }
        return *this;
    }
    bool operator==(const NiPointer& arPointer) const { return m_pObject == arPointer.m_pObject; }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(this->data); }

    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pEntry = GetData() + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i)
        {
            pEntry->~T();
            ++pEntry;
        }
    }

    // Destroys the entries and fills their place with the ones from the end.
    void RemoveFast(uint32_t auiIndex, uint32_t auiNum)
    {
        uint32_t uiAfter = size - auiIndex - auiNum;
        uint32_t uiCount = uiAfter < auiNum ? uiAfter : auiNum;
        DestructItems(auiIndex, auiNum);
        MoveItems(this->data, auiIndex, size - uiCount, uiCount, sizeof(T));
        size -= auiNum;
    }

    void Clear(bool abFreeMemory)
    {
        if (this->data)
        {
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};

// Compares an array entry with the searched value.
template <class T, class Value>
struct ArrayEqualFunctor
{
    bool operator()(const T& arItem, const Value& arValue) const { return arItem == arValue; }
};

// Index of the first entry from auiStart on that the functor accepts, or -1.
template <class T, class Functor, class Allocator, class Value>
uint32_t Find(const BSTArray<T, Allocator>& arArray, const Value& arValue, uint32_t auiStart, const Functor& arFunctor)
{
    uint32_t uiIndex = 0xFFFFFFFF;
    for (uint32_t i = auiStart; i < arArray.size && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (arFunctor(arArray.GetData()[i], arValue))
            uiIndex = i;
    }
    return uiIndex;
}

struct BSTDefaultScatterTable;

// Entry names are the real ones; the table fields named uiUnknown are guesses. Offsets are the real ones.
template <class K, class V>
struct BSTScatterTableEntry
{
    K Key;
    V Value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    const Entry* GetAt(const Entry* apTable, unsigned int auiHash, const Key& arKey) const
    {
        const Entry* pFound = 0;
        if (apTable)
        {
            const Entry* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    bool GetAtImpl(const Key& arKey, Value& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey, 0);
        const Entry* pEntry = GetAt(pTable, uiHash, arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    uint64_t uiUnknown00;     // meaning unknown
    unsigned int uiUnknown08; // meaning unknown
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    uint64_t uiAllocator;     // meaning unknown (allocator state)
    Entry* pTable;
};

extern BSSpinLock RemoveObstaclesLock_2;   // RemoveObstaclesLock

class NavMeshObstacleManager
{
private:
    void UpdateObstacle(NiPointer<BSNavmeshObstacleData>& spObstacle);
    void ProcessDeactivatedObstacles();

public:
    uint8_t uiUnknown00;   // meaning unknown (the BSTSingletonSDM base)
    bool bUpdateAllObstacles;
    BSTHashMap<uint32_t, NiPointer<BSNavmeshReferenceObstacleArray> > FormIDMap;
    BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> QueuedRefsToAddA;
    BSTArray<uint32_t, BSTArrayHeapAllocator> QueuedRefsToRemoveA;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstaclesUpdateA;
    BSTArray<const bhkNPCollisionObject*, BSTArrayHeapAllocator> ObstaclesToAddToUpdateA;
    BSTArray<const bhkNPCollisionObject*, BSTArrayHeapAllocator> ObstaclesToRemoveFromUpdateA;
    BSTHashMap<const bhkNPCollisionObject*, NiPointer<BSNavmeshObstacleData> > ColObjToObstacleMap;
};

// src: PC_PDB_2019 0x1407596e0
void NavMeshObstacleManager::ProcessDeactivatedObstacles()
{
    RemoveObstaclesLock_2.Lock();
    const uint32_t uiCount = ObstaclesToRemoveFromUpdateA.size;
    for (uint32_t i = 0; i < uiCount; ++i)
    {
        const bhkNPCollisionObject* pCollisionObject = ObstaclesToRemoveFromUpdateA.GetData()[i];
        NiPointer<BSNavmeshObstacleData> spObstacle;
        if (ColObjToObstacleMap.GetAtImpl(pCollisionObject, spObstacle))
        {
            if (spObstacle->CheckMoved())
                UpdateObstacle(spObstacle);
            uint32_t uiIndex = Find(ObstaclesUpdateA, spObstacle, 0,
                ArrayEqualFunctor<NiPointer<BSNavmeshObstacleData>, NiPointer<BSNavmeshObstacleData> >());
            if (uiIndex != 0xFFFFFFFF)
                ObstaclesUpdateA.RemoveFast(uiIndex, 1);
        }
    }
    ObstaclesToRemoveFromUpdateA.Clear(false);
    RemoveObstaclesLock_2.Unlock();
}
}   // namespace ns_NavMeshObstacleManager_ProcessDeactivatedObstacles

// @f4 0x140759930
namespace ns_NavMeshObstacleManager_ProcessAllObstacles {
class BSNavmeshObstacleData : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& other)
    {
        if (m_pObject != other.m_pObject) {
            T* old = m_pObject;
            m_pObject = other.m_pObject;
            if (m_pObject)
                m_pObject->IncRefCount();
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class BSTArray {
public:
    T& operator[](uint32_t i) { return data[i]; }
    uint32_t GetSize() const { return size; }

    T* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
};

class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
    uint64_t unk10;
    BSTArray<NiPointer<BSNavmeshObstacleData> > ObstacleA;
};

template <class K, class V>
struct BSTScatterTableEntry {
    K first;
    V second;
    BSTScatterTableEntry* next;
    bool IsEmpty() const { return !next; }
};

template <class E>
class BSTScatterTableIterator {
public:
    BSTScatterTableIterator(E* apEntry, E* apLast) : entry(apEntry), last(apLast) {}

    BSTScatterTableIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && entry->IsEmpty());
        return *this;
    }
    bool operator!=(const BSTScatterTableIterator& other) const { return entry != other.entry; }
    E* operator->() const { return entry; }

    E* entry;
    E* last;
};
template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<K, V> Entry;
    typedef BSTScatterTableIterator<Entry> iterator;

    static bool IsValidEntry(const Entry* e, const Entry* l) { return e >= l || !e->IsEmpty(); }
    iterator begin() const
    {
        Entry* entry = 0;
        Entry* last = 0;
        if (entries) {
            entry = entries;
            last = entries + size;
            while (!IsValidEntry(entry, last))
                ++entry;
        }
        return iterator(entry, last);
    }
    iterator end() const { Entry* e = entries ? entries + size : 0; return iterator(e, e); }
    void GetAt(const iterator& aIter, V& aValue) const
    {
        if (aIter.entry)
            aValue = aIter.entry->second;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t size;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
    uint64_t unk20;
    Entry* entries;
};


class NavMeshObstacleManager {
public:
    void ProcessAllObstacles();

private:
    void UpdateObstacle(NiPointer<BSNavmeshObstacleData>& apObstacle);

public:
    bool unk00;
    bool bUpdateAllObstacles;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray> > FormIDMap;
};

// src: PC_PDB_2019 0x140759930
void NavMeshObstacleManager::ProcessAllObstacles()
{
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray> >::iterator itEnd = FormIDMap.end();
    NiPointer<BSNavmeshReferenceObstacleArray> spArray;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray> >::iterator it = FormIDMap.begin();
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray> >::iterator& iter = it;   // Q14: the walk goes through a reference
    for (; iter != itEnd; ++iter) {
        FormIDMap.GetAt(iter, spArray);
        BSTArray<NiPointer<BSNavmeshObstacleData> >& obstacles = spArray->ObstacleA;
        for (uint32_t i = 0; i < obstacles.GetSize(); ++i)
            UpdateObstacle(obstacles[i]);
    }
}
}   // namespace ns_NavMeshObstacleManager_ProcessAllObstacles

// @f4 0x14075de00
namespace ns_lambda_700f89ad_operator_call {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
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

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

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

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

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

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue,
};
}

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->DecRef();
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                object->IncRef();
            pPtr = object;
            if (previous)
                previous->DecRef();
        }
        return *this;
    }

    T* pPtr;
};

class NiAVObject;
class BGSKeyword;
class TBO_InstanceData;

struct hknpBodyId {
    bool isValid() const { return m_serialAndIndex != 0x7fffffff; }

    unsigned int m_serialAndIndex;
};

class hknpBody {
public:
    bool IsAddedToWorld() const { return unk6C + 1 != 0; }

    uint64_t unk00[13];
    unsigned int unk68;
    unsigned int unk6C;
};

class bhkNPCollisionObject {
public:
    hknpBodyId GetBodyId() const;
    const hknpBody* GetBody() const;
};

class BSNavmeshObstacleData {
public:
    BSNavmeshObstacleData();
    virtual ~BSNavmeshObstacleData();

    uint64_t unk08;
    bhkNPCollisionObject* pCollisionObject;
    uint64_t unk18[33];
    uint16_t unk120;
    bool bAlwaysCut;
    uint8_t unk123;
    uint32_t unk124;
    uint64_t unk128[4];
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class TESObjectREFR : public TESForm {
public:
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void Unk07C();
    virtual void Unk07D();
    virtual void Unk07E();
    virtual void Unk07F();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08A();
    virtual void Unk08B();
    virtual NiAVObject* Get3D() const;
    virtual void Unk08D();
    virtual void Unk08E();
    virtual void Unk08F();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk09A();
    virtual void Unk09B();
    virtual void Unk09C();
    virtual void Unk09D();
    virtual void Unk09E();
    virtual void Unk09F();
    virtual void Unk0A0();
    virtual void Unk0A1();
    virtual void Unk0A2();
    virtual void Unk0A3();
    virtual void Unk0A4();
    virtual void Unk0A5();
    virtual void Unk0A6();
    virtual void Unk0A7();
    virtual void Unk0A8();
    virtual void Unk0A9();
    virtual void Unk0AA();
    virtual void Unk0AB();
    virtual void Unk0AC();
    virtual void Unk0AD();
    virtual void Unk0AE();
    virtual void Unk0AF();
    virtual void Unk0B0();
    virtual void Unk0B1();
    virtual void Unk0B2();
    virtual void Unk0B3();
    virtual void Unk0B4();
    virtual void Unk0B5();
    virtual void Unk0B6();
    virtual void Unk0B7();
    virtual void Unk0B8();
    virtual void Unk0B9();
    virtual void Unk0BA();
    virtual void Unk0BB();
    virtual void Unk0BC();
    virtual void Unk0BD();
    virtual void Unk0BE();
    virtual void Unk0BF();
    virtual bool IsDynamic(bool abCheck);

    uint64_t unk20[6];
    IKeywordFormBase keywords;
};

extern "C" bool TESForm_IsCreated(const TESForm* apForm);
struct CollisionVisitor;
extern "C" void BSVisit_TraverseScenegraphNPCollision_lambda_ba8eb634(NiAVObject* apRoot, const CollisionVisitor& arFunctor);

extern "C" BGSKeyword* PowerArmor_GetFurnitureKeyword();
extern "C" BGSKeyword* InteractionUtils_GetCutNavmeshWhenLandedKeyword();

class ObstacleRefData {
public:
    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    virtual ~ObstacleRefData();
    virtual void DeleteThis();

    volatile long refCount;
};

struct AddObstaclesFunctor;

class NavMeshObstacleManager {
    friend struct AddObstaclesFunctor;

public:
    virtual ~NavMeshObstacleManager();

private:
    void UpdateObstaclesForReference(unsigned int auiFormID, TESObjectREFR* apRef);
    void ReallyAddObstaclesForReference(TESObjectREFR* apRef);

    BSTHashMap<unsigned int, BSTSmartPointer<ObstacleRefData>, BSTDefaultScatterTable> RefMap;
};

struct CollisionVisitor {
    CollisionVisitor(BSNavmeshObstacleData& arData) : tempData(arData) {}

    BSNavmeshObstacleData& tempData;
};

struct AddObstaclesFunctor {
    BSContainer::ForEachResult lambda_700f89ad_operator_call(TESObjectREFR* const& pref, bool& abRemove) const;

    NavMeshObstacleManager* pManager;
};

// src: PC_PDB_2019 0x14075de00
BSContainer::ForEachResult AddObstaclesFunctor::lambda_700f89ad_operator_call(TESObjectREFR* const& pref, bool& abRemove) const
{
    BSTSmartPointer<ObstacleRefData> spData;
    unsigned int uiformID = pref->iFormID;
    if (pManager->RefMap.GetAt(uiformID, spData)) {
        pManager->UpdateObstaclesForReference(pref->iFormID, pref);
        abRemove = true;
    } else if (pref->Get3D()) {
        BSNavmeshObstacleData tempData;
        if (pref->keywords.HasKeyword(PowerArmor_GetFurnitureKeyword(), 0)
            || (!pref->IsDynamic(false) && pref->keywords.HasKeyword(InteractionUtils_GetCutNavmeshWhenLandedKeyword(), 0)))
            tempData.bAlwaysCut = true;
        else {
            tempData.bAlwaysCut = false;
            tempData.bAlwaysCut = TESForm_IsCreated(pref) && !pref->IsDynamic(false);
        }
        NiAVObject* p3D = pref->Get3D();
        BSVisit_TraverseScenegraphNPCollision_lambda_ba8eb634(p3D, CollisionVisitor(tempData));
        bool bAdd = false;
        if (!tempData.pCollisionObject) {
            if (tempData.bAlwaysCut)
                goto add;
        } else {
            if (tempData.pCollisionObject->GetBodyId().isValid())
                bAdd = tempData.pCollisionObject->GetBody()->IsAddedToWorld();
            if (bAdd || tempData.bAlwaysCut) {
add:
                pManager->ReallyAddObstaclesForReference(pref);
                abRemove = true;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_lambda_700f89ad_operator_call

// @f4 0x140761ee0
namespace ns_BSNavmeshReferenceObstacleArray_ctor {
// src: PC_PDB_2019 0x140761ee0
// Shared/Pathfinding/Obstacle/NavMeshObstacleManager.cpp

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet; see there)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* pAllocator);
void BSTArrayBase_ctor(BSTArrayBase* pBase);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // The real constructor runs both base constructors; they are called by placeholder (see BSTArray.h).
    // __assume stands in for base-subobject construction, which never null-checks this.
    BSTArray()
    {
        __assume(this != 0);
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
};

extern unsigned int NiRefObject_ms_uiObjects;  // NiRefObject::ms_uiObjects

class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(reinterpret_cast<long*>(&NiRefObject_ms_uiObjects)); }
    virtual ~NiRefObject();

    unsigned int m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class BSNavmeshObstacleData;

class BSNavmeshReferenceObstacleArray : public NiRefObject
{
public:
    BSNavmeshReferenceObstacleArray();
    virtual ~BSNavmeshReferenceObstacleArray();

    unsigned int SourceFormID;
    float SourceScale;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> Obstacles;
};

BSNavmeshReferenceObstacleArray::BSNavmeshReferenceObstacleArray() : SourceFormID(0xFFFFFFFF), SourceScale(1.0f)
{
}
}   // namespace ns_BSNavmeshReferenceObstacleArray_ctor

// @f4 0x140762710
namespace ns_BSNavmeshReferenceObstacleArray_dtor {
extern volatile long NiRefObject_ms_uiObjects; // NiRefObject's count of live objects

// src: RTTI (NiRefObject)
class NiRefObject {
public:
    // Counts the object out.
    virtual ~NiRefObject() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }

    uint32_t m_uiRefCount;
};

// The member destroyed by BSNavmeshReferenceObstacleArray's destructor.  src: reasoned
struct BSNavmeshReferenceObstacleArrayMember {
    void* data;
};

// destructor of the member
void BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_dtor(BSNavmeshReferenceObstacleArrayMember* member);

// src: RTTI (BSNavmeshReferenceObstacleArray)
class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
    virtual ~BSNavmeshReferenceObstacleArray();
    uint8_t unk10[0x8];
    BSNavmeshReferenceObstacleArrayMember member;
};

// src: RTTI (BSNavmeshReferenceObstacleArray vtable, then NiRefObject's)
BSNavmeshReferenceObstacleArray::~BSNavmeshReferenceObstacleArray()
{
    BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_dtor(&member);
}
}   // namespace ns_BSNavmeshReferenceObstacleArray_dtor

// @f4 0x140762db0
namespace ns_DebugTextPrinterFunctor_operator_call_u_int_NiPointer_BSNavmeshReferenceObstacleArray {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    uint32_t GetSize() const { return size; }
};

inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void DecRefCount()
    {
        if (AtomicDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& rhs);
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class TESForm {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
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
    virtual const char* GetFormEditorID() const;   // slot 0x1d0/8
    char pad08[0x14 - 0x8];
    uint32_t formID;    // 0x14
    uint32_t GetFormID() const { return formID; }
};

class Pathing {
public:
    TESForm* GetFormByNumericID(unsigned int auiFormID) const;
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_3;   // Pathing::pinstanceS

struct NavMeshEntry {
    uint32_t uiNavMeshID;
};

struct ObstacleData {
    char pad00[0x128];
    BSTArray<NavMeshEntry*> NavMeshArray;   // 0x128
};

class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
    char pad10[0x18 - 0x10];
    BSTArray<ObstacleData*> ObstacleArray;   // 0x18
};

class DebugTextPrinter {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void Print(int a, int b, const char* format, ...);   // slot 0x30/8
};

namespace BSContainer {
enum ForEachResult { STOP = 0, CONTINUE = 1 };
}

class DebugTextPrinterFunctor {
public:
    BSContainer::ForEachResult DebugTextPrinterFunctor_operator_call_u_int_NiPointer_BSNavmeshReferenceObstacleArray(unsigned int auiFormID, NiPointer<BSNavmeshReferenceObstacleArray> arspArray);
    DebugTextPrinter* pPrinter;
};

// src: PC_PDB_2019 0x140762db0  `anonymous namespace'::DebugTextPrinterFunctor::operator()
BSContainer::ForEachResult DebugTextPrinterFunctor::DebugTextPrinterFunctor_operator_call_u_int_NiPointer_BSNavmeshReferenceObstacleArray(unsigned int auiFormID, NiPointer<BSNavmeshReferenceObstacleArray> arspArray)
{
    TESForm* pform = BSTSingletonSDMBase_pinstanceS_3->GetFormByNumericID(auiFormID);
    if (pform)
        pPrinter->Print(1, 3, "Reference: %s(%08x)", pform->GetFormEditorID(), pform->GetFormID());
    for (uint32_t i = 0; i < arspArray->ObstacleArray.GetSize(); ++i) {
        for (uint32_t j = 0; j < arspArray->ObstacleArray[i]->NavMeshArray.GetSize(); ++j)
            pPrinter->Print(1, 3, "Navmesh %08x", arspArray->ObstacleArray[i]->NavMeshArray[j]->uiNavMeshID);
    }
    return BSContainer::CONTINUE;
}
}   // namespace ns_DebugTextPrinterFunctor_operator_call_u_int_NiPointer_BSNavmeshReferenceObstacleArray

// @f4 0x142a64e40
namespace ns_init_bBackgroundNavmeshUpdate {
// src: PC_PDB_2019 0x142a64e40: bBackgroundNavmeshUpdate. One definition, two functions: its dynamic initializer 0x142a64e40 and its atexit
// destructor 0x142bbdd30.
SettingT<INISettingCollection> bBackgroundNavmeshUpdate("bBackgroundNavmeshUpdate:Pathfinding", true);
}   // namespace ns_init_bBackgroundNavmeshUpdate

// @f4 0x142a64ea0
namespace ns_init_bCutDoors {
// src: PC_PDB_2019 0x142a64ea0: bCutDoors. One definition, two functions: its dynamic initializer 0x142a64ea0 and its atexit
// destructor 0x142bbdd70.
SettingT<INISettingCollection> bCutDoors("bCutDoors:Pathfinding", true);
}   // namespace ns_init_bCutDoors

// @f4 0x142bbdd30
namespace ns_atexit_bBackgroundNavmeshUpdate {
// src: PC_PDB_2019 0x142a64e40: bBackgroundNavmeshUpdate. One definition, two functions: its dynamic initializer 0x142a64e40 and its atexit
// destructor 0x142bbdd30.
SettingT<INISettingCollection> bBackgroundNavmeshUpdate("bBackgroundNavmeshUpdate:Pathfinding", true);
}   // namespace ns_atexit_bBackgroundNavmeshUpdate

// @f4 0x142bbdd70
namespace ns_atexit_bCutDoors {
// src: PC_PDB_2019 0x142a64ea0: bCutDoors. One definition, two functions: its dynamic initializer 0x142a64ea0 and its atexit
// destructor 0x142bbdd70.
SettingT<INISettingCollection> bCutDoors("bCutDoors:Pathfinding", true);
}   // namespace ns_atexit_bCutDoors

// @f4 0x142bbde30
namespace ns_atexit_fObstacleUpdateDeltaWhenMoving {
// src: PC_PDB_2019 0x142a65020: fObstacleUpdateDeltaWhenMoving. One definition, two functions: its dynamic initializer 0x142a65020 and its atexit
// destructor 0x142bbde30.
SettingT<INISettingCollection> fObstacleUpdateDeltaWhenMoving("fObstacleUpdateDeltaWhenMoving:Pathfinding", 1.0f);
}   // namespace ns_atexit_fObstacleUpdateDeltaWhenMoving

// @f4 0x142bbde70
namespace ns_atexit_fObstacleUpdateDeltaWhenUnknown {
// src: PC_PDB_2019 0x142a65090: fObstacleUpdateDeltaWhenUnknown. One definition, two functions: its dynamic initializer 0x142a65090 and its atexit
// destructor 0x142bbde70.
SettingT<INISettingCollection> fObstacleUpdateDeltaWhenUnknown("fObstacleUpdateDeltaWhenUnknown:Pathfinding", 5.0f);
}   // namespace ns_atexit_fObstacleUpdateDeltaWhenUnknown
