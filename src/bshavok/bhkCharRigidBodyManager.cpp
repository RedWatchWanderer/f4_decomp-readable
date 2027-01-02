// Functions of bshavok/bhkCharRigidBodyManager in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSTArray_inst.h"
#include <intrin.h>
#include <stdint.h>
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include "BSSpinLock.h"
#include "shared/HashMap.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/TableEntry.h"
#include "NiPointer.h"
#include "shared/ScatterTableEntry.h"
#include "shared/HashEntry.h"
#include "MemoryManager.h"
#include "types/bhkIWorldStepListener.h"
#include "types/hkTaskGraph.h"
#include "types/bhkNPCollisionObject.h"
#include "BSTArray.inl"
#include "BSTScatterTable.h"
#include "BSTHashMap.h"

// @f4 0x141dd4190  bshavok/bhkCharRigidBodyManager.cpp:91
namespace ns_bhkCharRigidBodyManager_RegisterCharRigidBodyController {
struct BSTScatterTableDefaultKVStorage {};
template <class Key, class Value, class Storage> struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};
template <class Entry> struct BSTScatterTableHeapAllocator {};
class bhkCharRigidBodyController;
class bhkCharRigidBodyManager;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 pointer, unsigned int seed);
}

template <class Key> struct BSTScatterTableDefaultHashPolicy;

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned InitialSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
};

template <class Traits> class BSTScatterTableKernel {
protected:
    typedef typename Traits::Entry Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    unsigned int allocatorState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    const Entry* endOfChain;
    unsigned char tableState[8];
    Entry* entries;

public:
    struct NoOpPreviousValueFunctor {};

    template <class PreviousValueFunctor>
    int SetAtIfNotPresent(Entry* entries, unsigned int hash, const Key& key, const Value& value,
                          PreviousValueFunctor& previousValue);
};

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    friend class bhkCharRigidBodyManager;

    void Rehash();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }

    void PushBack(const T& value)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        const unsigned int slot = AddUninitialized(allocator, this->capacity, sizeof(T));
        if (slot != static_cast<unsigned int>(-1)) {
            new (static_cast<T*>(this->data) + slot) T(value);
        }
    }
};


class bhkCharRigidBodyManager {
public:
    bool RegisterCharRigidBodyController(bhkCharRigidBodyController* controller);

private:
    typedef bhkCharRigidBodyController* Controller;
    typedef BSTScatterTableEntry<Controller, unsigned int, BSTScatterTableDefaultKVStorage> ControllerEntry;
    typedef BSTScatterTableTraits<Controller, unsigned int, BSTScatterTableDefaultKVStorage,
                                 BSTScatterTableDefaultHashPolicy<Controller>,
                                 BSTScatterTableHeapAllocator<ControllerEntry>, 8> ControllerIndexTraits;

    unsigned char managerState[0x10];
    BSTArray<Controller> RigidBodyControllersA;
    unsigned char indexState[8];
    BSTScatterTableBase<ControllerIndexTraits> controllerIndices;
};

// src: PC_PDB_2019 0x141dd4190
bool bhkCharRigidBodyManager::RegisterCharRigidBodyController(bhkCharRigidBodyController* apController)
{
    const Controller registeredController = apController;
    const unsigned int index = RigidBodyControllersA.GetSize();
    BSTScatterTableBase<ControllerIndexTraits>& indices = controllerIndices;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(apController), 0);
    const unsigned int controllerHash = hash;
    BSTScatterTableKernel<ControllerIndexTraits>::NoOpPreviousValueFunctor previousValue;
    int result = indices.SetAtIfNotPresent(indices.entries, controllerHash, apController, index, previousValue);
    while (result == 0) {
        indices.Rehash();
        result = indices.SetAtIfNotPresent(indices.entries, controllerHash, apController, index, previousValue);
    }
    const bool inserted = result == 1;
    if (inserted) {
        RigidBodyControllersA.PushBack(registeredController);
    }
    return inserted;
}
}   // namespace ns_bhkCharRigidBodyManager_RegisterCharRigidBodyController

// @f4 0x141dd4290  bshavok/bhkCharRigidBodyManager.cpp:107
namespace ns_bhkCharRigidBodyManager_UnregisterCharRigidBodyController {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-2 (kylechoidev)

class bhkCharRigidBodyController;

namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}

struct BSTScatterTableEntry_bhkCharRigidBodyController_ptr_unsigned_int {
  bhkCharRigidBodyController *key;
  unsigned int Value;
  BSTScatterTableEntry_bhkCharRigidBodyController_ptr_unsigned_int *pNext;
  BSTScatterTableEntry_bhkCharRigidBodyController_ptr_unsigned_int(bhkCharRigidBodyController *const &k, const unsigned &v, BSTScatterTableEntry_bhkCharRigidBodyController_ptr_unsigned_int *link)
      : key(k), Value(v), pNext(link) {}
};

struct ControllerIndexTable {
  unsigned int hashPolicy;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiLastFree;
  BSTScatterTableEntry_bhkCharRigidBodyController_ptr_unsigned_int *pSentinel;
  void *pAllocator;
  BSTScatterTableEntry_bhkCharRigidBodyController_ptr_unsigned_int *pTable;

  bool BSTScatterTableKernel_SetAt_bhkCharRigidBodyController_NoOpPreviousValueFunctor(BSTScatterTableEntry_bhkCharRigidBodyController_ptr_unsigned_int *apTable, unsigned int auiHashValue,
                     bhkCharRigidBodyController *const &aKey, const unsigned int &aValue,
                     NoOpPreviousValueFunctor &arPreviousValueHandler);
  void BSTScatterTableBase_Rehash_bhkCharRigidBodyController();

  static unsigned int Hash(bhkCharRigidBodyController *const &key) {
    unsigned int crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(key), 0);
    return crc;
  }
  __forceinline bool GetAndRemove(bhkCharRigidBodyController *const &key, unsigned int &value) {
    int hash = Hash(key);
    if (pTable) {
      BSTScatterTableEntry_bhkCharRigidBodyController_ptr_unsigned_int *entry = pTable + (hash & (uiCapacity - 1));
      if (entry->pNext) {
        BSTScatterTableEntry_bhkCharRigidBodyController_ptr_unsigned_int *prev = 0;
        do {
          if (entry->key == key) {
            BSTScatterTableEntry_bhkCharRigidBodyController_ptr_unsigned_int *next = entry->pNext;
            value = entry->Value;
            if (next == pSentinel) {
              if (prev)
                prev->pNext = pSentinel;
              entry->pNext = 0;
            } else {
              entry->pNext = 0;
              memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
              next->pNext = 0;
            }
            ++uiFree;
            return true;
          }
          prev = entry;
          entry = entry->pNext;
        } while (entry != pSentinel);
      }
    }
    return false;
  }
  __forceinline void SetAt(bhkCharRigidBodyController *const &key, const unsigned int &value) {
    unsigned int hash = Hash(key);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_bhkCharRigidBodyController_NoOpPreviousValueFunctor(pTable, hash, key, value, functor))
      BSTScatterTableBase_Rehash_bhkCharRigidBodyController();
  }
};

// Entry allocation takes the table kernel and its slots separately.
extern BSTScatterTableEntry_bhkCharRigidBodyController_ptr_unsigned_int *BSTScatterTableKernel_GetNewEntry_bhkCharProxyController(ControllerIndexTable *self, BSTScatterTableEntry_bhkCharRigidBodyController_ptr_unsigned_int *apTable);

// @f4-second-body 0x141dd2bd0
bool ControllerIndexTable::BSTScatterTableKernel_SetAt_bhkCharRigidBodyController_NoOpPreviousValueFunctor(BSTScatterTableEntry_bhkCharRigidBodyController_ptr_unsigned_int *apTable, unsigned int auiHashValue,
                                         bhkCharRigidBodyController *const &aKey,
                                         const unsigned int &aValue,
                                         NoOpPreviousValueFunctor &arPreviousValueHandler) {
  bool result = false;
  if (apTable) {
    BSTScatterTableEntry_bhkCharRigidBodyController_ptr_unsigned_int *slot = &apTable[(uiCapacity - 1) & size_t(auiHashValue)];
    if (!(&slot->pNext)[0]) {
      --uiFree;
      new (slot) BSTScatterTableEntry_bhkCharRigidBodyController_ptr_unsigned_int(aKey, aValue, pSentinel);
      result = true;
    } else {
      BSTScatterTableEntry_bhkCharRigidBodyController_ptr_unsigned_int *current = slot;
      do {
        if (current->key == aKey) {
          current->Value = aValue;
          result = true;
          break;
        }
        current = current->pNext;
      } while (current != pSentinel);
      if (!result) {
        BSTScatterTableEntry_bhkCharRigidBodyController_ptr_unsigned_int *available = BSTScatterTableKernel_GetNewEntry_bhkCharProxyController(this, apTable);
        if (available) {
          unsigned hash;
          BSCRC32::GenerateCRC(hash, reinterpret_cast<size_t>((&slot->key)[0]), 0);
          BSTScatterTableEntry_bhkCharRigidBodyController_ptr_unsigned_int *head = &apTable[(uiCapacity - 1) & size_t(hash)];
          if (slot != head) {
            while (head->pNext != slot)
              head = head->pNext;
            memcpy_s(available, sizeof(BSTScatterTableEntry_bhkCharRigidBodyController_ptr_unsigned_int), slot, sizeof(BSTScatterTableEntry_bhkCharRigidBodyController_ptr_unsigned_int));
            head->pNext = available;
            new (slot) BSTScatterTableEntry_bhkCharRigidBodyController_ptr_unsigned_int(aKey, aValue, pSentinel);
          } else {
            new (available) BSTScatterTableEntry_bhkCharRigidBodyController_ptr_unsigned_int(aKey, aValue, slot->pNext);
            slot->pNext = available;
          }
          result = true;
        }
      }
    }
  }
  return result;
}

struct ControllerIndexMap {
  void *pAllocator;
  ControllerIndexTable kernel;

  __forceinline bool GetAndRemove(bhkCharRigidBodyController *const &key, unsigned int &value) {
    return kernel.GetAndRemove(key, value);
  }

  __forceinline void SetAt(bhkCharRigidBodyController *const &key, const unsigned int &value) {
    kernel.SetAt(key, value);
  }
};

class ControllerArray : public BSTArray<bhkCharRigidBodyController *, BSTArrayHeapAllocator> {
public:
  bhkCharRigidBodyController *&operator[](unsigned int i) {
    return static_cast<bhkCharRigidBodyController **>(data)[i];
  }
  __forceinline void RemoveFast(unsigned int auiIndex, bhkCharRigidBodyController *&last) {
    unsigned int oldSize = size;
    last = (*this)[oldSize - 1];
    unsigned int count = oldSize - auiIndex - 1;
    int moved = count < 1 ? count : 1;
    MoveItems(data, auiIndex, oldSize - moved, moved, sizeof(bhkCharRigidBodyController *));
    --size;
  }
};


class bhkCharRigidBodyManager : public bhkIWorldStepListener {
public:
  bool UnregisterCharProxyController(bhkCharRigidBodyController *apController);

  ControllerArray RigidBodyControllersA;
  ControllerIndexMap mRigidBodyControllerIndex;
};

// src: PC_PDB_2019 0x141dd4290
bool bhkCharRigidBodyManager::UnregisterCharProxyController(bhkCharRigidBodyController *apController) {
  unsigned int index;
  bool success = false;
  if (mRigidBodyControllerIndex.GetAndRemove(apController, index)) {
    bhkCharRigidBodyController *plastController;
    RigidBodyControllersA.RemoveFast(index, plastController);
    success = true;
    if (plastController != apController)
      mRigidBodyControllerIndex.SetAt(plastController, index);
  }
  return success;
}
}   // namespace ns_bhkCharRigidBodyManager_UnregisterCharRigidBodyController

// @f4 0x141dd4440  bshavok/bhkCharRigidBodyManager.cpp:129
namespace ns_bhkCharRigidBodyManager_IsCharRigidBodyControllerRegistered {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct bhkCharRigidBodyController;

struct BSTScatterTableEntry_bhkCharRigidBodyController_ptr_unsigned_int {
    bhkCharRigidBodyController* Key;
    uint32_t Value;
    uint8_t pad0C[4];
    BSTScatterTableEntry_bhkCharRigidBodyController_ptr_unsigned_int* pNext;
};

struct BSTDefaultScatterTable {
    uint8_t pad0[4];
    uint32_t uiSize;
    uint8_t pad8[8];
    BSTScatterTableEntry_bhkCharRigidBodyController_ptr_unsigned_int* pTerminator;
    uint8_t pad18[8];
    BSTScatterTableEntry_bhkCharRigidBodyController_ptr_unsigned_int* pTable;

    __forceinline BSTScatterTableEntry_bhkCharRigidBodyController_ptr_unsigned_int* find(const uint64_t& key) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        BSTScatterTableEntry_bhkCharRigidBodyController_ptr_unsigned_int* result = 0;
        if (pTable) {
            BSTScatterTableEntry_bhkCharRigidBodyController_ptr_unsigned_int* e = &pTable[hash & (uiSize - 1)];
            if (e && e->pNext) {
                do {
                    if (e->Key == (bhkCharRigidBodyController*)key) { result = e; break; }
                    e = e->pNext;
                } while (e && e != pTerminator);
            }
        }
        return result;
    }
};


class bhkCharRigidBodyManager : public bhkIWorldStepListener {
public:
    uint8_t pad10[28];
    BSTDefaultScatterTable mRigidBodyControllerIndex;
    uint8_t pad58[48];

    bool IsCharRigidBodyControllerRegistered(bhkCharRigidBodyController* apController) const;
};

// src: PC_PDB_2019 0x141dd4440
bool bhkCharRigidBodyManager::IsCharRigidBodyControllerRegistered(bhkCharRigidBodyController* apController) const
{
    return mRigidBodyControllerIndex.find((uint64_t)apController) ? true : false;
}
}   // namespace ns_bhkCharRigidBodyManager_IsCharRigidBodyControllerRegistered

// @f4 0x141dd44d0  bshavok/bhkCharRigidBodyManager.cpp:137
namespace ns_bhkCharRigidBodyManager_UnregisterAllCharRigidBodyControllers {
struct Item
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint64_t pNext;
};

struct bhkCharRigidBodyManager
{
    uint8_t unknown000[0x10];
    uint64_t RigidBodyControllersA_pBuffer;
    uint8_t unknown018[0x8];
    uint32_t RigidBodyControllersA_iSize;
    uint8_t unknown024[0x10];
    uint32_t mRigidBodyControllerIndex_uiSize;
    uint32_t mRigidBodyControllerIndex_uiFree;
    uint32_t mRigidBodyControllerIndex_uiLastFree;
    uint8_t unknown040[0x10];
    Item* mRigidBodyControllerIndex_pTable;
    void UnregisterAllCharRigidBodyControllers();
};

void BSTScatterTableKernel_NoOpFunctor_bhkCharRigidBodyController(Item* item, void** data);

void bhkCharRigidBodyManager::UnregisterAllCharRigidBodyControllers()
{
    if (RigidBodyControllersA_pBuffer != 0)
        RigidBodyControllersA_iSize = 0;

    Item* items = mRigidBodyControllerIndex_pTable;
    if (items != NULL)
    {
        for (uint32_t remaining = mRigidBodyControllerIndex_uiSize; remaining-- != 0;)
        {
            if (items->pNext != 0)
            {
                BSTScatterTableKernel_NoOpFunctor_bhkCharRigidBodyController(items, &items->unknown008);
                items->pNext = 0;
            }
            ++items;
        }
    }
    else
    {
        mRigidBodyControllerIndex_uiSize = 0;
    }

    uint32_t finalCount = mRigidBodyControllerIndex_uiSize;
    mRigidBodyControllerIndex_uiFree = finalCount;
    mRigidBodyControllerIndex_uiLastFree = finalCount;
}
}   // namespace ns_bhkCharRigidBodyManager_UnregisterAllCharRigidBodyControllers

// @f4 0x141dd4550  bshavok/bhkCharRigidBodyManager.cpp:146
namespace ns_bhkCharRigidBodyManager_BeforeWholePhysicsUpdate_GenerateGraphImpl {
// src: PC_PDB_2019 0x141dd4550
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned int hkMonitorStream_m_instance;  // TLS slot of the thread's monitor stream

struct hkMonitorStream
{
    struct TimerCommand
    {
        void setTime() { ticks = (unsigned int)__rdtsc(); }
        const char* command;
        unsigned int ticks;
        unsigned int pad0c;
    };
    void* m_start_m_storage;
    char* current; // +0x08
    void* m_capacity_m_storage;
    char* end;     // +0x18

    void Marker(const char* name)
    {
        if (current < end)
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(current);
            h->command = name;
            h->setTime();
            current = reinterpret_cast<char*>(h + 1);
        }
    }
};

class bhkCharRigidBodyController
{
public:
    void BeforeWholePhysicsUpdate();
};

class bhkIWorldStepListener
{
public:
    virtual ~bhkIWorldStepListener();
};

class bhkCharRigidBodyManager : public bhkIWorldStepListener
{
public:
    virtual void BeforeWholePhysicsUpdate_GenerateGraphImpl(int, hkTaskGraph*);
    char pad08[8];
    bhkCharRigidBodyController** RigidBodyControllersA_pBuffer; // +0x10
    char pad18[8];
    unsigned int RigidBodyControllersA_iSize;             // +0x20
};

void bhkCharRigidBodyManager::BeforeWholePhysicsUpdate_GenerateGraphImpl(int, hkTaskGraph*)
{
    hkMonitorStream& stream = *(hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
    stream.Marker("TtbhkCharRigidBodyManager-BeforeWholePhysicsUpdate");
    for (unsigned int i = 0; i < RigidBodyControllersA_iSize; ++i)
        RigidBodyControllersA_pBuffer[i]->BeforeWholePhysicsUpdate();
    stream.Marker("Et");
}
}   // namespace ns_bhkCharRigidBodyManager_BeforeWholePhysicsUpdate_GenerateGraphImpl

// @f4 0x141dd4600  bshavok/bhkCharRigidBodyManager.cpp:163
namespace ns_bhkCharRigidBodyManager_BetweenPhysicsCollideAndSolve_GenerateGraphImpl {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

extern uint32_t hkMonitorStream_m_instance;
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc;
extern void* CharRigidBodyBetweenCollideAndSolveTask_vftable;

void BSTArray_SetSize_bhkCharRigidBodyManager(void*, int32_t);
void hkArrayUtil_reserveMore(void*, void*, int32_t);

struct TlsProfileEntry {
    const char* name;
    uint32_t time;
    uint32_t pad;
};

struct TlsProfile {
    void* pad;
    TlsProfileEntry* cur;
    void* pad2;
    TlsProfileEntry* end;
};

struct TlsAlloc {
    void* pad[11];
    struct Allocator {
        virtual void f0() {}
        virtual void* blockAlloc(int32_t size) { return 0; }
    }* alloc;
};

struct SubObj {
    uint8_t pad0[0xa8];
    uint8_t flag;
};

struct bhkCharRigidBodyController {
    uint8_t pad0[0x470];
    SubObj* CharRigidBody_spCharRigidObject;
};

struct hkTask {
    void* vtbl;
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long memSizeAndRefCount;
    };

    hkTask() : memSizeAndRefCount(static_cast<long>(0xffff0001u)) {}
    void Destroy() {
        typedef void (*Fn)(hkTask*);
        ((Fn*)vtbl)[3](this);
    }
};

struct CharRigidBodyBetweenCollideAndSolveTask : hkTask {
    bhkCharRigidBodyController* item;
    void* arg4;
    void* field58;
    void* field8;

    CharRigidBodyBetweenCollideAndSolveTask(bhkCharRigidBodyController* item_, void* arg4_, void* field58_, void* field8_) {
        ((void**)this)[0] = &CharRigidBodyBetweenCollideAndSolveTask_vftable;
        item = item_;
        arg4 = arg4_;
        field58 = field58_;
        field8 = field8_;
    }
};

struct TaskInfo {
    hkTask* m_task;
    int32_t m_multiplicity;
    int32_t pad;

    TaskInfo() : m_task(0) {}
};

struct hkTaskGraph {
    TaskInfo* m_tasks_m_data;
    int32_t m_tasks_m_size;
    int32_t m_tasks_m_capacityAndFlags;
};

struct bhkCharRigidBodyManager {
    void* pad0;
    void* pDeferredReleaseColObjs;
    bhkCharRigidBodyController** RigidBodyControllersA_pBuffer;
    uint32_t RigidBodyControllersA_iAllocSize;
    uint8_t pad1c[0x4];
    uint32_t RigidBodyControllersA_iSize;
    uint8_t pad24[0x34];
    uint8_t DeferredCommandsA;

    void bhkCharRigidBodyManager_BetweenPhysicsCollideAndSolve_GenerateGraphImpl(int32_t arg2, hkTaskGraph* arr, void* arg4);
};

void bhkCharRigidBodyManager::bhkCharRigidBodyManager_BetweenPhysicsCollideAndSolve_GenerateGraphImpl(int32_t aiNumThreads, hkTaskGraph* apTaskGraphOut, void* apSolverData)
{
    TlsProfile* prof = (TlsProfile*)TlsGetValue(hkMonitorStream_m_instance);
    if (prof->cur < prof->end) {
        TlsProfileEntry* h = prof->cur;
        h->name = "TtbhkCharRigidBodyManager-BetweenPhysicsCollideAndSolve_GenerateGraph";
        h->time = (uint32_t)__rdtsc();
        prof->cur = h + 1;
    }

    BSTArray_SetSize_bhkCharRigidBodyManager(&this->DeferredCommandsA, aiNumThreads + 1);

    for (uint32_t i = 0; i < this->RigidBodyControllersA_iSize; ++i) {
        bhkCharRigidBodyController* pcontroller = this->RigidBodyControllersA_pBuffer[i];
        if (pcontroller->CharRigidBody_spCharRigidObject->flag != 0) {
            TlsAlloc* tlsAlloc = (TlsAlloc*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
            void* mem = tlsAlloc->alloc->blockAlloc(0x30);
            CharRigidBodyBetweenCollideAndSolveTask* task = new (mem) CharRigidBodyBetweenCollideAndSolveTask(pcontroller, apSolverData, &this->DeferredCommandsA, this->pDeferredReleaseColObjs);

            if (apTaskGraphOut->m_tasks_m_size == (apTaskGraphOut->m_tasks_m_capacityAndFlags & 0x3fffffff)) {
                hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, apTaskGraphOut, 0x10);
            }
            new (&apTaskGraphOut->m_tasks_m_data[apTaskGraphOut->m_tasks_m_size]) TaskInfo();
            TaskInfo& elem = apTaskGraphOut->m_tasks_m_data[apTaskGraphOut->m_tasks_m_size++];

            hkTask* old = elem.m_task;
            if (old && old != task) {
                if (old->memSizeAndFlags != 0) {
                    long oldVal;
                    long newVal;
                    do {
                        oldVal = old->memSizeAndRefCount;
                        newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xffff);
                    } while (_InterlockedCompareExchange(&old->memSizeAndRefCount, newVal, oldVal) != oldVal);
                    if ((uint16_t)newVal == 0) {
                        old->Destroy();
                    }
                }
            }
            elem.m_task = task;
            elem.m_multiplicity = 1;
        }
    }

    if (prof->cur < prof->end) {
        TlsProfileEntry* cur = prof->cur;
        cur->name = "Et";
        cur->time = (uint32_t)__rdtsc();
        prof->cur = cur + 1;
    }
}
}   // namespace ns_bhkCharRigidBodyManager_BetweenPhysicsCollideAndSolve_GenerateGraphImpl

// @f4 0x141dd4810  bshavok/bhkCharRigidBodyManager.cpp:189
namespace ns_bhkCharRigidBodyManager_BetweenPhysicsCollideAndSolve_FinishImpl {
struct hkMonitorStream_TimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

struct MonitorStream {
    hkMonitorStream_TimerCommand* begin;
    hkMonitorStream_TimerCommand* head;
    hkMonitorStream_TimerCommand* limit;
    hkMonitorStream_TimerCommand* end;

    void Record(const char* name) {
        hkMonitorStream_TimerCommand* entry = head;
        if (entry < end) {
            entry->m_commandAndMonitor = name;
            entry->m_time0 = static_cast<uint32_t>(__rdtsc());
            head = entry + 1;
        }
    }
};

struct bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds {
    void* SetCharRBLinVelCmdA_pBuffer;           // 0x00
    char pad08[8];
    uint32_t SetCharRBLinVelCmdA_iSize;       // 0x10
    char pad14[4];
    void* AddConstraintImmCmdA_pBuffer;          // 0x18
    char pad20[8];
    uint32_t AddConstraintImmCmdA_iSize;       // 0x28
    char pad2c[4];
    void* HandleBumpedCharacterCmdA_pBuffer;          // 0x30
    char pad38[8];
    uint32_t HandleBumpedCharacterCmdA_iSize;       // 0x40
    char pad44[4];
};

struct BSTArray {
    bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds* pBuffer;   // 0x00
    uint32_t iAllocSize;      // 0x08
    char pad0c[4];
    uint32_t iSize;          // 0x10
};

struct bhkCharRigidBodyManager {
    char pad00[0x58];
    BSTArray bodies;  // 0x58

    void bhkCharRigidBodyManager_BetweenPhysicsCollideAndSolve_FinishImpl();
};

extern uint32_t hkMonitorStream_m_instance;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

void hknpBSCharacterRigidBody_BetweenPhysicsCollideAndSolve_Finish(BSTArray* list);

void bhkCharRigidBodyManager::bhkCharRigidBodyManager_BetweenPhysicsCollideAndSolve_FinishImpl() {
    MonitorStream* stream = static_cast<MonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    {
        hkMonitorStream_TimerCommand* h = stream->head;
        if (h < stream->end) {
            h->m_commandAndMonitor = "TtbhkCharRigidBodyManager-BetweenPhysicsCollideAndSolve_Finish";
            uint32_t t = static_cast<uint32_t>(__rdtsc());
            h->m_time0 = t;
            stream->head = h + 1;
        }
    }
    hknpBSCharacterRigidBody_BetweenPhysicsCollideAndSolve_Finish(&bodies);
    for (uint32_t i = 0; i < bodies.iSize; ++i) {
        if (bodies.pBuffer[i].AddConstraintImmCmdA_pBuffer != 0)
            bodies.pBuffer[i].AddConstraintImmCmdA_iSize = 0;
        if (bodies.pBuffer[i].SetCharRBLinVelCmdA_pBuffer != 0)
            bodies.pBuffer[i].SetCharRBLinVelCmdA_iSize = 0;
        if (bodies.pBuffer[i].HandleBumpedCharacterCmdA_pBuffer != 0)
            bodies.pBuffer[i].HandleBumpedCharacterCmdA_iSize = 0;
    }
    stream->Record("Et");
}
}   // namespace ns_bhkCharRigidBodyManager_BetweenPhysicsCollideAndSolve_FinishImpl

// @f4 0x141dd48f0  bshavok/bhkCharRigidBodyManager.cpp:207
namespace ns_bhkCharRigidBodyManager_AfterWholePhysicsUpdate_GenerateGraphImpl {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMonitorStream_m_instance;



template<class T, class Allocator>
class BSTArray
{
public:
    T* data;
    uint32_t size;
    uint32_t capacity;
    uint64_t pad10;
};

typedef BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> CollisionArray;

struct ProfileEntry
{
    const char* label;
    uint32_t ticks;
};

struct ProfileStack
{
    uint8_t pad0[8];
    ProfileEntry* top;
    uint8_t pad10[8];
    ProfileEntry* limit;

    void Push(const char* label)
    {
        if (top < limit) {
            ProfileEntry* entry = top;
            entry->label = label;
            entry->ticks = static_cast<uint32_t>(__rdtsc());
            top = entry + 1;
        }
    }
};

class hknpSimulationContext
{
public:
    static int getCurrentThreadNumber();
};

class bhkCharRigidBodyController
{
public:
    void AfterWholePhysicsUpdate(CollisionArray* arrays);
};

struct bhkCharRigidBodyManager
{
    uint8_t pad0[8];
    BSTArray<CollisionArray, BSTArrayHeapAllocator>* pDeferredReleaseColObjs;
    bhkCharRigidBodyController** RigidBodyControllersA_pBuffer;
    uint8_t pad18[8];
    uint32_t RigidBodyControllersA_iSize;
};

// src: PC_PDB_2019 0x141dd48f0
void bhkCharRigidBodyManager_AfterWholePhysicsUpdate_GenerateGraphImpl(
    bhkCharRigidBodyManager* manager,
    int __formal,
    hkTaskGraph* taskGraph)
{
    ProfileStack* stack = static_cast<ProfileStack*>(TlsGetValue(hkMonitorStream_m_instance));
    stack->Push("TtbhkCharRigidBodyManager-AfterWholePhysicsUpdate");

    uint32_t threadNumber = hknpSimulationContext::getCurrentThreadNumber();

    for (uint32_t i = 0; i < manager->RigidBodyControllersA_iSize; ++i) {
        manager->RigidBodyControllersA_pBuffer[i]->AfterWholePhysicsUpdate(
            &manager->pDeferredReleaseColObjs->data[threadNumber]);
    }

    stack->Push("Et");
}
}   // namespace ns_bhkCharRigidBodyManager_AfterWholePhysicsUpdate_GenerateGraphImpl

// @f4 0x141dd49c0  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_bhkCharRigidBodyController_bhkCharRigidBodyManager {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_bhkCharRigidBodyController_bhkCharRigidBodyManager: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_bhkCharRigidBodyController_bhkCharRigidBodyManager(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_bhkCharRigidBodyController_bhkCharRigidBodyManager

// @f4 0x141dd49e0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_bhkCharRigidBodyController_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_bhkCharRigidBodyController_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_bhkCharRigidBodyController_BSIntToType

// @f4 0x141dd4a00  bscore/BSTScatterTable.h:606
class bhkCharRigidBodyController;
template bool BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableEntry*, unsigned int, bhkCharRigidBodyController* const&, BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableKernel::AlwaysMatchExtractValueFunctor&);

// @f4 0x141dd4b00  bscore/BSTScatterTable.h:342
class bhkCharRigidBodyController;
template bool BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableKernel::GetAt(const BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableEntry*, unsigned int, bhkCharRigidBodyController* const&, BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableKernel::NoOpPreviousValueFunctor&) const;

// @f4 0x141dd4b70  bscore/BSTScatterTable.h:438
class bhkCharRigidBodyController;
template bool BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableKernel::SetAt(BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableEntry*, unsigned int, bhkCharRigidBodyController* const&, const unsigned int&, BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x141dd4e50  bscore/BSTScatterTable.h:1098
class bhkCharRigidBodyController;
template bool BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableBase::SetAtIfNotPresentImpl(bhkCharRigidBodyController* const&, const unsigned int&, BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x141dd4ef0  bscore/BSTScatterTable.h:1058
class bhkCharRigidBodyController;
template bool BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableBase::SetAtImpl(bhkCharRigidBodyController* const&, const unsigned int&, BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x141dd4f80  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_AddConstraintImmediateCmd {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_AddConstraintImmediateCmd: construct the array allocator and base, then return it.
void* BSTArray_ctor_AddConstraintImmediateCmd(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_AddConstraintImmediateCmd

// @f4 0x141dd4fa0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_bhkCharRigidBodyManager_HandleBumpedCharacterCmd {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_bhkCharRigidBodyManager_HandleBumpedCharacterCmd: construct the array allocator and base, then return it.
void* BSTArray_ctor_bhkCharRigidBodyManager_HandleBumpedCharacterCmd(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_bhkCharRigidBodyManager_HandleBumpedCharacterCmd

// @f4 0x141dd4fc0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_SetCharRBLinVelCmd {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_SetCharRBLinVelCmd: construct the array allocator and base, then return it.
void* BSTArray_ctor_SetCharRBLinVelCmd(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_SetCharRBLinVelCmd

// @f4 0x141dd5050
namespace ns_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_ctor {
// The allocator base is not declared in the shared headers yet; declare the layout
// needed to construct the three deferred-command arrays.
// src: PC_PDB_2019 0x141dd5050
struct BSTAlignedHeapArrayAllocatorBase {
    BSTAlignedHeapArrayAllocatorBase();
    char data[0x10];
};

void BSTArrayBase_ctor(BSTArrayBase*);

struct bhkCharRigidBodyManager {
    struct ThreadLocalCharRBDeferredCmds {
        ThreadLocalCharRBDeferredCmds();

        struct ArrayStorage {
            BSTAlignedHeapArrayAllocatorBase allocator;
            BSTArrayBase array;
            char padding[4];
            ArrayStorage() { BSTArrayBase_ctor(&array); }
        };

        ArrayStorage setCharRBLinVelCmdA;
        ArrayStorage addConstraintImmCmdA;
        ArrayStorage handleBumpedCharacterCmdA;
    };
};

// src: PC_PDB_2019 0x141dd5050
bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds::ThreadLocalCharRBDeferredCmds() {}
}   // namespace ns_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_ctor

// @f4 0x141dd50f0
namespace ns_CharRigidBodyBetweenCollideAndSolveTask_scalar_deleting_dtor {
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI CharRigidBodyBetweenCollideAndSolveTask; REASONED destroys the object and conditionally releases its storage.
void* DeleteCharRigidBodyBetweenCollideAndSolveTask(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 48 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_CharRigidBodyBetweenCollideAndSolveTask_scalar_deleting_dtor

// @f4 0x141dd5150  bscore/BSTArray.inl:584
class bhkCharRigidBodyController;
template unsigned int BSTArray<bhkCharRigidBodyController*, BSTArrayHeapAllocator>::Add(bhkCharRigidBodyController* const&);

// @f4 0x141dd51b0  bscore/BSTArray.inl:731
class bhkCharRigidBodyController;
template unsigned int BSTArray<bhkCharRigidBodyController*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x141dd51f0  bscore/BSTScatterTable.h:1665
class bhkCharRigidBodyController;
template BSTScatterTableEntry<bhkCharRigidBodyController*, unsigned int, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkCharRigidBodyController*, unsigned int, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x141dd5270  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_bhkCharRigidBodyManager {
extern "C" void BSTAlignedHeapArrayAllocatorBase_ctor(void* alloc);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);

namespace bst_cdi {
struct SubArr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    __forceinline SubArr() {
        BSTAlignedHeapArrayAllocatorBase_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};
struct Elem {
    SubArr a0;
    SubArr a1;
    SubArr a2;
};
struct Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};
} // namespace bst_cdi

extern "C" void BSTArray_ConstructDefaultItems_bhkCharRigidBodyManager(bst_cdi::Arr* self, uint32_t aiStartIndex, uint32_t aiCount) {
    using namespace bst_cdi;
    Elem* ploc = static_cast<Elem*>(self->alloc.data) + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i, ++ploc) {
        if (ploc) {
            ::new (ploc) Elem();
        }
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_bhkCharRigidBodyManager

// @f4 0x141dd5310  bscore/BSTScatterTable.h:301
class bhkCharRigidBodyController;
template const BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableEntry* BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableKernel::GetAt(const BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableEntry*, unsigned int, bhkCharRigidBodyController* const&) const;

// @f4 0x141dd5380  bscore/BSTScatterTable.h:236
class bhkCharRigidBodyController;
template BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableEntry* BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableKernel::GetNewEntry(BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableEntry*);

// @f4 0x141dd53e0  bscore/BSTScatterTable.h:1634
class bhkCharRigidBodyController;
template unsigned int BSTScatterTableDefaultHashPolicy<bhkCharRigidBodyController*>::Hash(bhkCharRigidBodyController* const&) const;

// @f4 0x141dd5470  bscore/BSTArray.inl:1478
// src: REASONED moves the requested elements in the array’s allocated storage.
class bhkCharRigidBodyController;
template void BSTArray<bhkCharRigidBodyController*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x141dd54c0  bscore/BSTScatterTable.h:360
class bhkCharRigidBodyController;
template bool BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableKernel::QContainsKey(const BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableEntry*, unsigned int, bhkCharRigidBodyController* const&) const;

// @f4 0x141dd5530  bscore/BSTScatterTable.h:1138
class bhkCharRigidBodyController;
template bool BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableBase::QContainsKeyImpl(bhkCharRigidBodyController* const&) const;

// @f4 0x141dd55c0  bscore/BSTScatterTable.h:916
class bhkCharRigidBodyController;
template void BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableBase::Rehash();

// @f4 0x141dd56d0  bscore/bsthashmap.h:228
class bhkCharRigidBodyController;
template bool BSTHashMap<bhkCharRigidBodyController*, unsigned int>::MapBase::RemoveAt(bhkCharRigidBodyController* const&, unsigned int&);

// @f4 0x141dd5730  bscore/BSTScatterTable.h:681
class bhkCharRigidBodyController;
template bool BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableKernel::RemoveAt(BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableEntry*, unsigned int, bhkCharRigidBodyController* const&, unsigned int&);

// @f4 0x141dd5760  bscore/BSTScatterTable.h:1150
class bhkCharRigidBodyController;
template bool BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableBase::RemoveAtImpl(bhkCharRigidBodyController* const&, unsigned int&);

// @f4 0x141dd57c0  bscore/BSTArray.inl:1146
class bhkCharRigidBodyController;
template void BSTArray<bhkCharRigidBodyController*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x141dd5830  bscore/BSTScatterTable.h:370
class bhkCharRigidBodyController;
template bool BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableKernel::SetAt(BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableEntry*, unsigned int, BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableEntry*);

// @f4 0x141dd5990  bscore/BSTScatterTable.h:1120
class bhkCharRigidBodyController;
template bool BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableBase::SetAtIfNotPresentImpl(bhkCharRigidBodyController* const&, const unsigned int&);

// @f4 0x141dd5a30  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_bhkCharRigidBodyController_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_bhkCharRigidBodyController(HashMap* map);
class bhkCharRigidBodyController;
template bool BSTDefaultScatterTable<bhkCharRigidBodyController*, unsigned int>::TableBase::SetAtImpl(bhkCharRigidBodyController* const&, const unsigned int&);

// @f4 0x141dd5ac0  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_bhkCharRigidBodyManager {
struct Element_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor
{
    ~Element_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor() throw();
    char pad[0x48];
};

struct Array : BSTArrayHeapAllocator
{
    BSTArrayBase base;                  // 0x10

    bool BSTArray_SetSize_bhkCharRigidBodyManager(uint32_t newSize);
};

bool BSTAlignedHeapArrayAllocatorBase_Allocate(Array* self, uint8_t alignment, uint32_t count, uint32_t itemSize);
bool BSTAlignedHeapArrayAllocatorBase_Reallocate(Array* self, uint8_t alignment, uint32_t count, uint32_t oldCount,
                   uint32_t a, uint32_t b, uint32_t itemSize);
void BSTArray_ConstructDefaultItems_bhkCharRigidBodyManager(Array* self, uint32_t first, uint32_t count);
void BSTArray_DestructItems_bhkCharRigidBodyManager(Array* self, uint32_t first, uint32_t count);

bool Array::BSTArray_SetSize_bhkCharRigidBodyManager(uint32_t aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0)
    {
        Element_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor* e = (Element_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor*)data;
        if (e)
        {
            uint32_t n = base.size;
            for (uint32_t i = 0; i < n; ++i)
                e[i].~Element_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor();
            base.size = 0;
        }
    }
    else if (aiNewSize == base.size)
    {
        bres = true;
    }
    else
    {
        if (aiNewSize > capacity)
        {
            if (capacity == 0)
                bres = BSTAlignedHeapArrayAllocatorBase_Allocate(this, 0x10, aiNewSize, 0x48);
            else
                bres = BSTAlignedHeapArrayAllocatorBase_Reallocate(this, 0x10, aiNewSize, base.size, 0, 0, 0x48);
            if (bres)
                BSTArray_ConstructDefaultItems_bhkCharRigidBodyManager(this, base.size, aiNewSize - base.size);
        }
        else if (aiNewSize < base.size)
            BSTArray_DestructItems_bhkCharRigidBodyManager(this, aiNewSize, base.size - aiNewSize);
        else
            BSTArray_ConstructDefaultItems_bhkCharRigidBodyManager(this, base.size, aiNewSize - base.size);
    }
    if (bres)
        base.size = aiNewSize;
    return bres;
}
}   // namespace ns_BSTArray_SetSize_bhkCharRigidBodyManager

// @f4 0x141dd5be0  bshavok/bhkCharRigidBodyManager.cpp:61
void hkStringBuf_operator_assign_char(void*, const char*);

void CharRigidBodyBetweenCollideAndSolveTask_getName(void* apArg1, void* arNameOut)
{
    hkStringBuf_operator_assign_char(arNameOut, "Character Rigid Body BetweenCollideAndSolve");
}

// @f4 0x141dd5bf0  bshavok/bhkCharRigidBodyManager.cpp:38
namespace ns_CharRigidBodyBetweenCollideAndSolveTask_process {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" unsigned long hkMonitorStream_m_instance;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index)
    {
        return static_cast<T*>(this->data)[index];
    }
};

class hknpSolverData
{
    uint64_t storage[9];
};


struct hknpSimulationContext
{
    static int __cdecl getCurrentThreadNumber();
};

struct bhkCharRigidBodyController
{
    uint64_t unk00[0x470 / 8];
    struct ContextData
    {
        uint64_t unk00[0xb0 / 8];
        hknpSolverData* solverData;
    }* contextData;

    void BetweenPhysicsCollideAndSolve(hknpSolverData& solverData, BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>* collisionObjects);
};

struct MonitorStream
{
    struct TimerCommand
    {
        const char* name;
        uint32_t timer;
        uint32_t secondTimer;

        void SetTime() { timer = static_cast<uint32_t>(__rdtsc()); }
    };

    uint8_t* start;
    uint8_t* current;
    uint8_t* capacity;
    uint8_t* capacityMinusCommandSize;

    bool MemoryAvailable() const { return current < capacityMinusCommandSize; }
    TimerCommand* GetCurrentCommand() const { return reinterpret_cast<TimerCommand*>(current); }
    void SetCurrentCommand(TimerCommand* command) { current = reinterpret_cast<uint8_t*>(command); }
};

namespace {

class CharRigidBodyBetweenCollideAndSolveTask
{
public:
    uint64_t unk08;
    bhkCharRigidBodyController* controller;
    hknpSolverData* solverData;
    BSTArray<hknpSolverData>* solverDataArray;
    BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> >* collisionObjectArray;

    virtual void process();
};

// src: PC_PDB_2019 0x141dd5bf0
void CharRigidBodyBetweenCollideAndSolveTask::process()
{
    MonitorStream* stream = static_cast<MonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    if (stream->MemoryAvailable()) {
        MonitorStream::TimerCommand* h = stream->GetCurrentCommand();
        h->name = "TtbhkCharRigidBodyManager-CharRigidBodyBetweenCollideAndSolveTask";
        h->SetTime();
        stream->SetCurrentCommand(h + 1);
    }

    bhkAutoWorldMark_UseEmptyMarks = true;

    bhkCharRigidBodyController::ContextData* pbsCharRB = controller->contextData;
    uint32_t threadNum = hknpSimulationContext::getCurrentThreadNumber();
    pbsCharRB->solverData = &(*solverDataArray)[threadNum];
    controller->BetweenPhysicsCollideAndSolve(*solverData, &(*collisionObjectArray)[threadNum]);
    pbsCharRB->solverData = 0;

    bhkAutoWorldMark_UseEmptyMarks = false;

    if (stream->MemoryAvailable()) {
        MonitorStream::TimerCommand* command = stream->GetCurrentCommand();
        command->name = "Et";
        command->SetTime();
        stream->SetCurrentCommand(command + 1);
    }
}

}
}   // namespace ns_CharRigidBodyBetweenCollideAndSolveTask_process

// @f4 0x142af92e0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharRigidBodyManager {
extern float fHk2BSScaleSC_bhkCharRigidBodyManager;
extern float fBS2HkScaleSC_bhkCharRigidBodyManager;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkCharRigidBodyManager()
{
    fBS2HkScaleSC_bhkCharRigidBodyManager = 1.0f / fHk2BSScaleSC_bhkCharRigidBodyManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharRigidBodyManager

// @f4 0x142af9300  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCharRigidBodyManager {
extern float fBS2HkScaleSC_bhkCharRigidBodyManager;
extern float vBS2HkScaleSC_bhkCharRigidBodyManager;
extern float vBS2HkScaleSC_m128_f32_1_bhkCharRigidBodyManager;
extern float vBS2HkScaleSC_m128_f32_2_bhkCharRigidBodyManager;

void init_bhkConvert_vBS2HkScaleSC_bhkCharRigidBodyManager()
{
	vBS2HkScaleSC_bhkCharRigidBodyManager = fBS2HkScaleSC_bhkCharRigidBodyManager;
	vBS2HkScaleSC_m128_f32_1_bhkCharRigidBodyManager = fBS2HkScaleSC_bhkCharRigidBodyManager;
	vBS2HkScaleSC_m128_f32_2_bhkCharRigidBodyManager = fBS2HkScaleSC_bhkCharRigidBodyManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCharRigidBodyManager
