// Functions of bspathfinding/BSPathEventManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <string.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "shared/AlwaysMatchFunctor.h"
#include "shared/BSTArrayIterator.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "shared/TableEntry.h"
#include "shared/BSPathingRequest.h"
#include "enums/BSContainer.h"

// @f4 0x1425329c0  bspathfinding/BSPathEventManager.cpp:30
namespace ns_BSPathEventManager_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*) throw();
void BSTArrayBase_ctor(BSTArrayBase*) throw();
extern char BSTScatterTableKernel_deadbeef_BSPathingRequest_BSTArray[];            // "deadbeef" sentinel entry

struct ZeroSpinLock : BSSpinLock {
    ZeroSpinLock() throw() { owningThread = 0; lockCount = 0; }
};

struct EventSinkArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
    EventSinkArray() throw() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&count);
    }
};

struct BSPathEvent;

template<class Event> struct BSTEventSource {
    ZeroSpinLock lock;
    EventSinkArray registeredSinks;
    EventSinkArray pendingAdditions;
    EventSinkArray pendingRemovals;
    bool sending;
    BSTEventSource() throw() : sending(false) {}
};

class BSPathEventManager;
extern BSPathEventManager* BSTSingletonSDMBase_pinstanceS_BSPathEventManager;       // BSPathEventManager::pinstanceS

struct BSTSingletonSDM_BSPathEventManager {
    char pad;
    BSTSingletonSDM_BSPathEventManager() throw();
};

// BSTHashMap<BSPathingRequest const*, BSTArray<unsigned int>*, BSTDefaultScatterTable>
struct PathingCallbackTable {
    PathingCallbackTable() throw() : tableA(0), tableB(0), tableC(0), tableEntries(BSTScatterTableKernel_deadbeef_BSPathingRequest_BSTArray), tableTail(0) {}
    char pad68[0xc];
    uint32_t tableA;                    // 0x74
    uint32_t tableB;                    // 0x78
    uint32_t tableC;                    // 0x7c
    void* tableEntries;                 // 0x80
    char pad88[8];
    void* tableTail;                    // 0x90
};

class BSPathEventManager : public BSTSingletonSDM_BSPathEventManager, public BSTEventSource<BSPathEvent>
{
public:
    BSPathEventManager() throw();
    virtual ~BSPathEventManager();

    PathingCallbackTable PathingCallbacks;      // 0x68
    uint32_t uiNextUniqueID;            // 0x98
};

inline BSTSingletonSDM_BSPathEventManager::BSTSingletonSDM_BSPathEventManager() throw()
{
    BSTSingletonSDMBase_pinstanceS_BSPathEventManager = static_cast<BSPathEventManager*>(this);
}

// src: PC_PDB_2019 0x1425329c0
BSPathEventManager::BSPathEventManager() throw()
    : uiNextUniqueID(0)
{
}
}   // namespace ns_BSPathEventManager_ctor

// @f4 0x142532d60  bspathfinding/BSPathEventManager.cpp:79
namespace ns_BSPathEventManager_TriggerEvents {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void BSCRC32_GenerateCRC_uint64(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue) throw();
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager* self, void* apMem, bool abAlignmentRequired) throw();
extern void BSTArrayBase_dtor(BSTArrayBase* self) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self) throw();

struct BSPathEvent {
  unsigned int iEventId;
  bool bResult;
};

template <class T> class BSTEventSource {
public:
  void Notify(const T& arEvent) throw();
  char data[0x58];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  ~BSTArray() throw() {
    if (this->data) {
      this->Deallocate();
      this->size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
  static void operator delete(void* p) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), p, false);
  }
};

template <class K, class V> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry* next;
};

template <class K, class V> class BSTScatterTable {
public:
  typedef BSTScatterTableEntry<K, V> Entry;
  char policy[8];
  unsigned traits, capacity, freeCount, lastFree;
  Entry* sentinel;
  void* allocator;
  Entry* entries;
  static unsigned Hash(const K& key) throw() {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, *reinterpret_cast<const unsigned __int64*>(&key), 0);
    return hash;
  }
  __forceinline Entry* Find(const K& key) const throw() {
    unsigned hash = Hash(key);
    Entry* found = 0;
    if (entries) {
      Entry* entry = entries + (hash & (capacity - 1));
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
  __forceinline bool GetAt(const K& key, V& value) const throw() {
    Entry* entry = Find(key);
    bool found = entry != 0;
    if (found)
      value = entry->value;
    return found;
  }
  __forceinline bool Remove(const K& key) throw() {
    unsigned hash = Hash(key);
    if (!entries)
      return false;
    Entry* entry = entries + (hash & (capacity - 1));
    if (!entry->next)
      return false;
    Entry* prev = 0;
    do {
      if (entry->key == key) {
        Entry* next = entry->next;
        if (next == sentinel) {
          if (prev)
            prev->next = sentinel;
          entry->next = 0;
        } else {
          entry->next = 0;
          memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
          next->next = 0;
        }
        ++freeCount;
        return true;
      }
      prev = entry;
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
};

class BSPathEventManager {
public:
  typedef BSTArray<unsigned int, BSTArrayHeapAllocator> CallbackArray;
  void TriggerEvents(const BSPathingRequest* apRequest, bool abResult);

  char vtableAndSingleton[0x10];
  BSTEventSource<BSPathEvent> source;
  BSTScatterTable<const BSPathingRequest*, CallbackArray*> PathingCallbacks;
  unsigned int uiNextUniqueID;
};

// src: PC_PDB_2019 0x142532d60
void BSPathEventManager::TriggerEvents(const BSPathingRequest* apRequest, bool abResult)
{
  if (apRequest) {
    CallbackArray* pcallbacks;
    if (PathingCallbacks.GetAt(apRequest, pcallbacks)) {
      if (pcallbacks) {
        BSPathEvent theEvent;
        theEvent.bResult = abResult;
        for (unsigned int i = 0; i < pcallbacks->size; ++i) {
          theEvent.iEventId = static_cast<unsigned int*>(pcallbacks->data)[i];
          source.Notify(theEvent);
        }
        delete pcallbacks;
      }
      PathingCallbacks.Remove(apRequest);
    }
  }
}
}   // namespace ns_BSPathEventManager_TriggerEvents

// @f4 0x142532f60  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BSPathingRequest_BSPathEventManager: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BSPathingRequest_BSPathEventManager(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}

// @f4 0x142532f80  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BSPathingRequest_BSIntToType_BSPathEventManager {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_BSPathingRequest_BSIntToType_BSPathEventManager(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_BSPathingRequest_BSIntToType_BSPathEventManager

// @f4 0x142532fe0  bscore/BSTScatterTable.h:606
// src: PDB 1.10.155 name BSTScatterTableKernel::ConditionalRemoveAt.
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// description (ours): BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool BSTScatterTableKernel_BSPathingRequest_ptr_BSTArray_ptr_unsigned_int_ConditionalRemoveAt_AlwaysMatchFunctor(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* pentry = &entries[hash & (table->capacity - 1)];
        if (pentry->next) {
            ScatterTableEntry64* pprev = 0;
            do {
                if (pentry->key == *key) {
                    ScatterTableEntry64* pfree = pentry->next;
                    removed = true;
                    if (pfree == table->sentinel) {
                        if (pprev) {
                            pprev->next = table->sentinel;
                        }
                        pentry->next = 0;
                    } else {
                        pentry->next = 0;
                        memcpy_s(pentry, sizeof(ScatterTableEntry64), pfree, sizeof(ScatterTableEntry64));
                        pfree->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    pprev = pentry;
                    pentry = pentry->next;
                }
            } while (!removed && pentry != table->sentinel);
        }
    }
    return removed;
}

// @f4 0x1425330b0  bscore/BSTScatterTable.h:342
struct Node {
    uint64_t Key;
    uint64_t Value;
    Node* pNext;
};

struct Map {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t unk08;
    Node* pTerminator;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPathingRequest_BSTArray_BSPathEventManager(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPathingRequest_BSTArray_BSPathEventManager(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(uiSize - 1) & hash];
        if (nd && nd->pNext) {
            do {
                if (nd->Key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->pNext;
            } while (nd && nd != pTerminator);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->Value;
    }
    return ok;
}

// @f4 0x142533120  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSPathingRequest_BSTArray_uint {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BSPathingRequest_BSTArray_uint(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* pentry = owner->entries;
    if (pentry != 0) {
        uint32_t uisize = owner->count;
        while (uisize != 0) {
            uisize--;
            if (pentry->handle != 0) {
                aFunctor(pentry, pentry->payload);
                pentry->handle = 0;
            }
            pentry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSPathingRequest_BSTArray_uint

// @f4 0x1425331e0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSPathingRequest_BSTArray_BSContainer {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct ArrayHolder {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTScatterTableEntry {
    uint64_t Key;
    ArrayHolder* Value;
    void* pNext;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint64_t pTerminator;
    uint64_t field_18;
    BSTScatterTableEntry* pTable;
};

// Releases the arrays owned by the table's entries and optionally the entry storage.
void BSTScatterTableBase_KillTable_BSPathingRequest_BSTArray_BSContainer(BSTScatterTableBase* table, int aFunctor, bool abFreeMemory) {
    BSTScatterTableEntry* entries = table->pTable;
    if (entries) {
        uint32_t uisize = table->uiSize;
        if (uisize != 0) {
            BSTScatterTableEntry* entry = entries;
            do {
                --uisize;
                if (entry->pNext) {
                    ArrayHolder* holder = entry->Value;
                    if (holder) {
                        if (holder->allocator.data) {
                            holder->allocator.Deallocate();
                            holder->base.size = 0;
                        }
                        BSTArrayBase_dtor(&holder->base);
                        BSTArrayHeapAllocator_dtor(&holder->allocator);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, holder, false);
                    }
                    entry->pNext = 0;
                }
                ++entry;
            } while (uisize != 0);
        }
        if (abFreeMemory) {
            void* memory = table->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
            table->uiSize = 0;
            table->pTable = 0;
        }
    } else {
        table->uiSize = 0;
    }
    table->uiFree = table->uiSize;
    table->uiLastFree = table->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSPathingRequest_BSTArray_BSContainer

// @f4 0x142533300  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSPathingRequest_BSTArray_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BSPathingRequest_BSTArray(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BSPathingRequest_BSTArray_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSPathingRequest_BSTArray_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->next) {
            phead->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = phead;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSPathingRequest_BSTArray(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, phead->key, 0);
                    ScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        freeEntry->Set(*aKey, *aValue, phead->next);
                        phead->next = freeEntry;
                    } else {
                        while (pcoll->next != phead) {
                            pcoll = pcoll->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            phead,
                            sizeof(ScatterTableEntry));
                        pcoll->next = freeEntry;
                        phead->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSPathingRequest_BSTArray_NoOpPreviousValueFunctor

// @f4 0x142533470  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSPathingRequest_BSTArray_uint_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BSPathingRequest_BSTArray(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSPathingRequest_BSTArray_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSPathingRequest_BSTArray_uint_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSPathingRequest_BSTArray_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_BSTArray(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSPathingRequest_BSTArray_uint_BSTScatterTableKernel

// @f4 0x142533500  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSTEventSink_BSPathEvent_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSTEventSink_BSPathEvent_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x142533560  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSPathEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_BSPathEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_BSPathEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_BSPathEvent::BSTEventSource_BSPathEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_BSPathEvent_ctor

// @f4 0x142533740  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_BSPathEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkBSPathEvent;  // BSTEventSink<BSPathEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSPathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSPathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_BSPathEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSPathEventPtrArray::BSTArray_BSTEventSink_BSPathEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_BSPathEvent_BSTArrayHeapAllocator_dtor

// @f4 0x1425337b0
namespace ns_BSTEventSource_BSPathEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTEventSource_BSPathEvent {
    void* vtable;
    ArrayStorage pSinksA;
    ArrayStorage pPendingRegistersA;
    ArrayStorage pPendingUnregistersA;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSPathEvent_dtor(BSTEventSource_BSPathEvent* object) {
    {
        ArrayStorage& array = object->pPendingUnregistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pPendingRegistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pSinksA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSPathEvent_dtor

// @f4 0x142533880  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSPathingRequest_BSTArray {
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

void BSTScatterTableKernel_NoOpFunctor_BSPathingRequest_BSTArray(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BSPathingRequest_BSTArray(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        for (uint32_t count = object->size; count-- != 0;) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BSPathingRequest_BSTArray(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_BSPathingRequest_BSTArray

// @f4 0x1425339f0  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_BSPathingRequest {
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Alloc {
    void* pBuffer;
    uint32_t iAllocSize;
    uint32_t pad0c;
    BSTArrayBase base;
    uint32_t unk14;
};

extern "C" int BSContainer_HashMapDeleter_operator_call_BSPathingRequest(Alloc* self, void* unused, Alloc* apItem)
{
    if (apItem != nullptr) {
        if (apItem->pBuffer != nullptr) {
            BSTArrayHeapAllocator_Deallocate(reinterpret_cast<BSTArrayHeapAllocator*>(apItem));
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(apItem) + 0x10) = 0;
        }
        BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(apItem) + 0x10);
        BSTArrayHeapAllocator_dtor(apItem);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apItem, false);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_BSPathingRequest

// @f4 0x142533a70
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPathingRequest_BSTArray {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct BSTScatterTableEntry {
    void* Key;  // 00
    char pad08[8];
    void* pNext;     // 10

    BSTScatterTableEntry* BSTScatterTableEntry_scalar_deleting_dtor_BSPathingRequest_BSTArray(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
BSTScatterTableEntry* BSTScatterTableEntry::BSTScatterTableEntry_scalar_deleting_dtor_BSPathingRequest_BSTArray(uint32_t flags)
{
    pNext = NULL;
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPathingRequest_BSTArray

// @f4 0x142533ac0
namespace ns_BSPathEventManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPathEventManager_dtor(void*, int);

void* BSPathEventManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPathEventManager_dtor(apArg1, apArg2);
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
}   // namespace ns_BSPathEventManager_scalar_deleting_dtor

// @f4 0x142533b20  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSPathingRequest_BSTArray {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSPathingRequest_BSTArray(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSPathingRequest_BSTArray

// @f4 0x142533b70  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_BSPathEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkBSPathEvent;  // BSTEventSink<BSPathEvent>

// BSTArray<BSTEventSink<BSPathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSPathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSPathEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_BSPathEvent_BSTArrayHeapAllocator_Clear

// @f4 0x142533bc0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSPathingRequest_BSTArray {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSPathingRequest_BSTArray(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSPathingRequest_BSTArray

// @f4 0x142533c20  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPathingRequest_BSTArray_BSPathEventManager_2 {
struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPathingRequest_BSTArray_BSPathEventManager_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPathingRequest_BSTArray_BSPathEventManager_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPathingRequest_BSTArray_BSPathEventManager_2

// @f4 0x142533c80  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSPathingRequest_BSTArray {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct BSTScatterTableEntry {
    const void *Key;    // +0x00
    uint64_t Value;     // +0x08
    BSTScatterTableEntry *pNext;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct BSTScatterTableBase {
    uint32_t unk000;      // +0x00
    uint32_t uiSize;        // +0x04
    uint32_t uiFree;      // +0x08
    uint32_t uiLastFree;      // +0x0c
    BSTScatterTableEntry *pTerminator;       // +0x10
    uint64_t unk018;      // +0x18
    BSTScatterTableEntry *pTable;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_BSPathingRequest_BSTArray(BSTScatterTableBase *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    BSTScatterTableEntry *found = 0;
    BSTScatterTableEntry *buckets = table->pTable;
    if (buckets) {
        uint64_t index = (table->uiSize - 1) & (uint64_t)hash;
        BSTScatterTableEntry *entry = &buckets[index];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
                if (!entry)
                    break;
            } while (entry != table->pTerminator);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->Value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSPathingRequest_BSTArray

// @f4 0x142533d20  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<BSPathingRequest*, BSTArray<uint,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct BSPathingRequestBSTArrayUintBSTArrayHeapAllocatorEntry {
    void* Key;
    void* Value;
    BSPathingRequestBSTArrayUintBSTArrayHeapAllocatorEntry* pNext;
};

// BSTScatterTableKernel for keys BSPathingRequest* and values BSTArray<uint,BSTArrayHeapAllocator>*: the counts of a hash table.
struct BSPathingRequestBSTArrayUintBSTArrayHeapAllocatorEntryKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPathingRequestBSTArrayUintBSTArrayHeapAllocatorEntry* GetNewEntry(BSPathingRequestBSTArrayUintBSTArrayHeapAllocatorEntry* apTable);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPathingRequestBSTArrayUintBSTArrayHeapAllocatorEntry* BSPathingRequestBSTArrayUintBSTArrayHeapAllocatorEntryKernel::GetNewEntry(BSPathingRequestBSTArrayUintBSTArrayHeapAllocatorEntry* apTable)
{
    BSPathingRequestBSTArrayUintBSTArrayHeapAllocatorEntry* presult = nullptr;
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

// @f4 0x142533d80  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BSPathingRequest_Hash_BSPathEventManager {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_BSPathingRequest_Hash_BSPathEventManager(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BSPathingRequest_Hash_BSPathEventManager

// @f4 0x142533e10  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSPathingRequest_BSTArray()
{
}

// @f4 0x142533e20  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSPathEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class BSTEventSource_BSPathEvent;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, BSTEventSource_BSPathEvent* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_BSPathEvent {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_BSPathEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_BSPathEvent::BSTEventSource_BSPathEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_BSPathEvent_Notify

// @f4 0x142534170  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSPathingRequest_BSTArray {

struct BSTScatterTableEntry
{
	void* Key;
	void* Value;
	BSTScatterTableEntry* pNext;
};

struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	uint32_t uiFree;
	uint32_t uiLastFree;
	BSTScatterTableEntry* pTerminator;
	void* unk18;
	BSTScatterTableEntry* pTable;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSPathingRequest_BSTArray_BSTScatterTableHeapAllocator(BSTScatterTableBase* table, BSTScatterTableEntry* entries, uint32_t hash, BSTScatterTableEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BSPathingRequest_BSTArray(BSTScatterTableBase* table)
{
	uint32_t oldCapacity = table->uiSize;
	BSTScatterTableEntry* poldTable = table->pTable;
	uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	BSTScatterTableEntry* entries = static_cast<BSTScatterTableEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, uinewsize * sizeof(BSTScatterTableEntry), 0, false));
	table->uiSize = uinewsize;
	table->uiFree = uinewsize;
	table->pTable = entries;
	table->uiLastFree = uinewsize;
	if (entries)
	{
		BSTScatterTableEntry* slot = entries;
		for (uint32_t n = uinewsize; n != 0; --n)
		{
			slot->pNext = NULL;
			++slot;
		}
	}
	if (!poldTable)
		return;
	BSTScatterTableEntry* pentry = poldTable;
	uint32_t uioldsize = oldCapacity;
	while (uioldsize)
	{
		--uioldsize;
		if (pentry->pNext)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, pentry->Key, 0);
			BSTScatterTableKernel_SetAt_BSPathingRequest_BSTArray_BSTScatterTableHeapAllocator(table, table->pTable, hash, pentry);
		}
		++pentry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSPathingRequest_BSTArray

// @f4 0x142534280  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BSPathingRequest_BSTArray {
// BSTHashMapBase<BSTHashMapTraits<BSPathingRequest const *, BSTArray<unsigned int, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<BSPathingRequest const *, BSTArray<unsigned int, BSTArrayHeapAllocator> *> > >::Remove  // src: PDB 1.10.155

struct PathingRequest
{
    void* pUnused;
};

struct BSTDefaultScatterTable
{
    char m_pad0[0x20];
    void* pTable;
};

struct PathingRequestHashMap
{
    char m_pad0[8];
    BSTDefaultScatterTable ScatterTable;
};

void BSCRC32_GenerateCRC_uint64(unsigned int* apCRC, unsigned __int64 aData, unsigned int aSeed);
bool BSTScatterTableKernel_BSPathingRequest_ptr_BSTArray_ptr_unsigned_int_ConditionalRemoveAt_AlwaysMatchFunctor(BSTDefaultScatterTable* apKernel, void* apEntries, unsigned int aCRC,
                   const PathingRequest** apKey, const AlwaysMatchFunctor& aFunctor);

void BSTHashMapBase_Remove_BSPathingRequest_BSTArray(PathingRequestHashMap* apThis, const PathingRequest** aKey)
{
    AlwaysMatchFunctor functor;
    unsigned int aiCRC;
    BSTDefaultScatterTable* kernel = &apThis->ScatterTable;

    BSCRC32_GenerateCRC_uint64(&aiCRC, (unsigned __int64)*aKey, 0);
    BSTScatterTableKernel_BSPathingRequest_ptr_BSTArray_ptr_unsigned_int_ConditionalRemoveAt_AlwaysMatchFunctor(kernel, kernel->pTable, aiCRC, aKey, functor);
}
}   // namespace ns_BSTHashMapBase_Remove_BSPathingRequest_BSTArray

// @f4 0x1425342d0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BSPathingRequest_BSTArray {
uintptr_t BSTScatterTableKernel_BSPathingRequest_ptr_BSTArray_ptr_unsigned_int_ConditionalRemoveAt_AlwaysMatchFunctor(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BSPathingRequest_BSTArray(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_BSPathingRequest_ptr_BSTArray_ptr_unsigned_int_ConditionalRemoveAt_AlwaysMatchFunctor(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSPathingRequest_BSTArray

// @f4 0x1425342f0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BSPathingRequest_BSTArray {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_BSPathingRequest_ptr_BSTArray_ptr_unsigned_int_ConditionalRemoveAt_AlwaysMatchFunctor(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BSPathingRequest_BSTArray(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_BSPathingRequest_ptr_BSTArray_ptr_unsigned_int_ConditionalRemoveAt_AlwaysMatchFunctor(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSPathingRequest_BSTArray

// @f4 0x142534350  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSPathingRequest_BSTArray_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSPathingRequest_BSTArray(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSPathingRequest_BSTArray_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* phead = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* pentry = BSTScatterTableKernel_GetNewEntry_BSPathingRequest_BSTArray(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSPathingRequest_BSTArray_BSTScatterTableHeapAllocator

// @f4 0x1425344a0  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSPathingRequest_BSTArray_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSPathingRequest_BSTArray(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSPathingRequest_BSTArray_uint_BSTScatterTableHeapAllocator(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSPathingRequest_BSTArray_NoOpPreviousValueFunctor(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BSPathingRequest_BSTArray(map);
}
