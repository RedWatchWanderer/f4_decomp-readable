// Functions of bshavok/bhkCharProxyManager in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "hkPlanarPrelude.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/TableEntry.h"
#include "shared/ScatterTableEntry.h"
#include "shared/HashEntry.h"
#include "shared/hkTimerCommand.h"
#include "types/bhkIWorldStepListener.h"
#include "types/ScrapHeap.h"
#include "BSTArray.inl"
#include "BSTScatterTable.h"
#include "BSTHashMap.h"

template <class L, class R> struct ArrayEqualFunctor;
class bhkCharProxyController;

// @f4 0x141dd1f70  bshavok/bhkCharProxyManager.cpp:130
namespace ns_bhkCharProxyManager_RegisterCharProxyController {
struct BSTScatterTableDefaultKVStorage {};
template <class Key, class Value, class Storage> struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};
template <class Entry> struct BSTScatterTableHeapAllocator {};
class bhkCharProxyController;
class bhkCharProxyManager;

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
    friend class bhkCharProxyManager;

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


class bhkCharProxyManager {
public:
    bool RegisterCharProxyController(bhkCharProxyController* controller);

private:
    typedef bhkCharProxyController* Controller;
    typedef BSTScatterTableEntry<Controller, unsigned int, BSTScatterTableDefaultKVStorage> ControllerEntry;
    typedef BSTScatterTableTraits<Controller, unsigned int, BSTScatterTableDefaultKVStorage,
                                 BSTScatterTableDefaultHashPolicy<Controller>,
                                 BSTScatterTableHeapAllocator<ControllerEntry>, 8> ControllerIndexTraits;

    unsigned char managerState[0x10];
    BSTArray<Controller> ProxyControllersA;
    unsigned char indexState[8];
    BSTScatterTableBase<ControllerIndexTraits> controllerIndices;
};

// src: PC_PDB_2019 0x141dd4190
bool bhkCharProxyManager::RegisterCharProxyController(bhkCharProxyController* apController)
{
    const Controller registeredController = apController;
    const unsigned int index = ProxyControllersA.GetSize();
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
        ProxyControllersA.PushBack(registeredController);
    }
    return inserted;
}
}   // namespace ns_bhkCharProxyManager_RegisterCharProxyController

// @f4 0x141dd2070  bshavok/bhkCharProxyManager.cpp:146
namespace ns_bhkCharProxyManager_UnregisterCharProxyController {
class bhkCharProxyController;

namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}

struct BSTScatterTableEntry_bhkCharProxyController_ptr_unsigned_int {
  bhkCharProxyController *Key;
  unsigned int Value;
  BSTScatterTableEntry_bhkCharProxyController_ptr_unsigned_int *pNext;
  BSTScatterTableEntry_bhkCharProxyController_ptr_unsigned_int(bhkCharProxyController *const &k, const unsigned &v, BSTScatterTableEntry_bhkCharProxyController_ptr_unsigned_int *link)
      : Key(k), Value(v), pNext(link) {}
};

struct ControllerIndexTable {
  unsigned int hashPolicy;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiLastFree;
  BSTScatterTableEntry_bhkCharProxyController_ptr_unsigned_int *pSentinel;
  void *pAllocator;
  BSTScatterTableEntry_bhkCharProxyController_ptr_unsigned_int *pTable;

  bool BSTScatterTableKernel_SetAt_bhkCharProxyController_NoOpPreviousValueFunctor(BSTScatterTableEntry_bhkCharProxyController_ptr_unsigned_int *apTable, unsigned int auiHashValue,
                     bhkCharProxyController *const &aKey, const unsigned int &aValue,
                     NoOpPreviousValueFunctor &arPreviousValueHandler);
  void BSTScatterTableBase_Rehash_bhkCharProxyController();

  static unsigned int Hash(bhkCharProxyController *const &key) {
    unsigned int crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(key), 0);
    return crc;
  }
  __forceinline bool GetAndRemove(bhkCharProxyController *const &key, unsigned int &value) {
    unsigned int hash = Hash(key);
    if (pTable) {
      BSTScatterTableEntry_bhkCharProxyController_ptr_unsigned_int *entry = pTable + (hash & (uiCapacity - 1));
      if (entry->pNext) {
        BSTScatterTableEntry_bhkCharProxyController_ptr_unsigned_int *prev = 0;
        do {
          if (entry->Key == key) {
            BSTScatterTableEntry_bhkCharProxyController_ptr_unsigned_int *next = entry->pNext;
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
  __forceinline void SetAt(bhkCharProxyController *const &key, const unsigned int &value) {
    unsigned int hash = Hash(key);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_bhkCharProxyController_NoOpPreviousValueFunctor(pTable, hash, key, value, functor))
      BSTScatterTableBase_Rehash_bhkCharProxyController();
  }
};

// Entry allocation takes the table kernel and its slots separately.
extern BSTScatterTableEntry_bhkCharProxyController_ptr_unsigned_int *BSTScatterTableKernel_GetNewEntry_bhkCharProxyController(ControllerIndexTable *self, BSTScatterTableEntry_bhkCharProxyController_ptr_unsigned_int *apTable);

// @f4-second-body 0x141dd2bd0
bool ControllerIndexTable::BSTScatterTableKernel_SetAt_bhkCharProxyController_NoOpPreviousValueFunctor(BSTScatterTableEntry_bhkCharProxyController_ptr_unsigned_int *apTable, unsigned int auiHashValue,
                                         bhkCharProxyController *const &aKey,
                                         const unsigned int &aValue,
                                         NoOpPreviousValueFunctor &arPreviousValueHandler) {
  bool result = false;
  if (apTable) {
    BSTScatterTableEntry_bhkCharProxyController_ptr_unsigned_int *slot = &apTable[(uiCapacity - 1) & size_t(auiHashValue)];
    if (!slot->pNext) {
      new (slot) BSTScatterTableEntry_bhkCharProxyController_ptr_unsigned_int(aKey, aValue, pSentinel);
      --uiFree;
      result = true;
    } else {
      BSTScatterTableEntry_bhkCharProxyController_ptr_unsigned_int *current = slot;
      do {
        if (current->Key == aKey) {
          current->Value = aValue;
          result = true;
          break;
        }
        current = current->pNext;
      } while (current != pSentinel);
      if (!result) {
        BSTScatterTableEntry_bhkCharProxyController_ptr_unsigned_int *available = BSTScatterTableKernel_GetNewEntry_bhkCharProxyController(this, apTable);
        if (available) {
          unsigned hash;
          BSCRC32::GenerateCRC(hash, reinterpret_cast<size_t>(slot->Key), 0);
          BSTScatterTableEntry_bhkCharProxyController_ptr_unsigned_int *head = &apTable[(uiCapacity - 1) & size_t(hash)];
          if (slot == head) {
            new (available) BSTScatterTableEntry_bhkCharProxyController_ptr_unsigned_int(aKey, aValue, slot->pNext);
            slot->pNext = available;
          } else {
            while (head->pNext != slot)
              head = head->pNext;
            memcpy_s(available, sizeof(BSTScatterTableEntry_bhkCharProxyController_ptr_unsigned_int), slot, sizeof(BSTScatterTableEntry_bhkCharProxyController_ptr_unsigned_int));
            head->pNext = available;
            new (slot) BSTScatterTableEntry_bhkCharProxyController_ptr_unsigned_int(aKey, aValue, pSentinel);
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

  __forceinline bool GetAndRemove(bhkCharProxyController *const &key, unsigned int &value) {
    return kernel.GetAndRemove(key, value);
  }

  __forceinline void SetAt(bhkCharProxyController *const &key, const unsigned int &value) {
    kernel.SetAt(key, value);
  }
};

class ControllerArray : public BSTArray<bhkCharProxyController *, BSTArrayHeapAllocator> {
public:
  bhkCharProxyController *&operator[](unsigned int i) {
    return static_cast<bhkCharProxyController **>(data)[i];
  }
  __forceinline void RemoveFast(unsigned int auiIndex, bhkCharProxyController *&last) {
    unsigned int oldSize = size;
    last = (*this)[oldSize - 1];
    unsigned int count = oldSize - auiIndex - 1;
    unsigned int moved = count < 1 ? count : 1;
    MoveItems(data, auiIndex, oldSize - moved, moved, sizeof(bhkCharProxyController *));
    --size;
  }
};


class bhkCharProxyManager : public bhkIWorldStepListener {
public:
  bool UnregisterCharProxyController(bhkCharProxyController *apController);

  ControllerArray ProxyControllersA;
  ControllerIndexMap mProxyControllerIndex;
};

// src: PC_PDB_2019 0x141dd2070
bool bhkCharProxyManager::UnregisterCharProxyController(bhkCharProxyController *apController) {
  unsigned int index;
  bool success = false;
  if (mProxyControllerIndex.GetAndRemove(apController, index)) {
    bhkCharProxyController *plastController;
    ProxyControllersA.RemoveFast(index, plastController);
    success = true;
    if (plastController != apController)
      mProxyControllerIndex.SetAt(plastController, index);
  }
  return success;
}
}   // namespace ns_bhkCharProxyManager_UnregisterCharProxyController

// @f4 0x141dd2220  bshavok/bhkCharProxyManager.cpp:168
namespace ns_bhkCharProxyManager_IsCharProxyControllerRegistered {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

class bhkCharProxyController;

struct BSTScatterTableEntry_bhkCharProxyController_ptr_unsigned_int {
    bhkCharProxyController* Key;
    void* value;
    BSTScatterTableEntry_bhkCharProxyController_ptr_unsigned_int* pNext;
};

struct ProxyControllerIndexTable {
    uint8_t pad0[0x1c];
    uint32_t mProxyControllerIndex_uiSize;
    uint8_t pad20[8];
    BSTScatterTableEntry_bhkCharProxyController_ptr_unsigned_int* mProxyControllerIndex_pTerminator;
    uint8_t pad30[8];
    BSTScatterTableEntry_bhkCharProxyController_ptr_unsigned_int* mProxyControllerIndex_pTable;

    __forceinline BSTScatterTableEntry_bhkCharProxyController_ptr_unsigned_int* find(bhkCharProxyController* const& key) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, (uint64_t)key, 0);
        BSTScatterTableEntry_bhkCharProxyController_ptr_unsigned_int* result = 0;
        if (mProxyControllerIndex_pTable) {
            BSTScatterTableEntry_bhkCharProxyController_ptr_unsigned_int* entry = &mProxyControllerIndex_pTable[hash & (mProxyControllerIndex_uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->Key == key) { result = entry; break; }
                    entry = entry->pNext;
                } while (entry && entry != mProxyControllerIndex_pTerminator);
            }
        }
        return result;
    }
};

class bhkIWorldStepListener {
public:
    virtual ~bhkIWorldStepListener() {}
};

class bhkCharProxyManager : public bhkIWorldStepListener {
public:
    bool IsCharProxyControllerRegistered(bhkCharProxyController* apController) const;

private:
    uint8_t pad10[0x10];
    ProxyControllerIndexTable mProxyControllerIndex;
};

// src: PC_PDB_2019 0x141dd2220
bool bhkCharProxyManager::IsCharProxyControllerRegistered(bhkCharProxyController* apController) const
{
    return mProxyControllerIndex.find(apController) ? true : false;
}
}   // namespace ns_bhkCharProxyManager_IsCharProxyControllerRegistered

// @f4 0x141dd22b0  bshavok/bhkCharProxyManager.cpp:176
namespace ns_bhkCharProxyManager_UnregisterAllCharProxyControllers {
struct Item
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint64_t pNext;
};

struct bhkCharProxyManager
{
    uint8_t unknown000[0x10];
    uint64_t ProxyControllersA_pBuffer;
    uint8_t unknown018[0x8];
    uint32_t ProxyControllersA_iSize;
    uint8_t unknown024[0x10];
    uint32_t mProxyControllerIndex_uiSize;
    uint32_t mProxyControllerIndex_uiFree;
    uint32_t mProxyControllerIndex_uiLastFree;
    uint8_t unknown040[0x10];
    Item* mProxyControllerIndex_pTable;
    void UnregisterAllCharProxyControllers();
};

void BSTScatterTableKernel_NoOpFunctor_bhkCharProxyController(Item* item, void** data);

void bhkCharProxyManager::UnregisterAllCharProxyControllers()
{
    if (ProxyControllersA_pBuffer != 0)
        ProxyControllersA_iSize = 0;

    Item* items = mProxyControllerIndex_pTable;
    if (items != NULL)
    {
        for (uint32_t remaining = mProxyControllerIndex_uiSize; remaining-- != 0;)
        {
            if (items->pNext != 0)
            {
                BSTScatterTableKernel_NoOpFunctor_bhkCharProxyController(items, &items->unknown008);
                items->pNext = 0;
            }
            ++items;
        }
    }
    else
    {
        mProxyControllerIndex_uiSize = 0;
    }

    uint32_t finalCount = mProxyControllerIndex_uiSize;
    mProxyControllerIndex_uiFree = finalCount;
    mProxyControllerIndex_uiLastFree = finalCount;
}
}   // namespace ns_bhkCharProxyManager_UnregisterAllCharProxyControllers

// @f4 0x141dd2330  bshavok/bhkCharProxyManager.cpp:30
namespace ns_bhkCharProxyManager_DeferredHkObjectInteractionsCmd_ctor {
struct hkArr {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct DeferredHkObjectInteractionsCmd {
    void* pHkCharacterProxy;
    hkArr ObjectInteractionsA;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayBase_hknpCharacterProxy_ObjectInteraction_append(hkArr* arr, void* typeInfo, void* srcData, int32_t srcSize);

DeferredHkObjectInteractionsCmd* bhkCharProxyManager_DeferredHkObjectInteractionsCmd_ctor(DeferredHkObjectInteractionsCmd* self, const DeferredHkObjectInteractionsCmd* rhs)
{
    self->pHkCharacterProxy = rhs->pHkCharacterProxy;
    hkArr* a = &self->ObjectInteractionsA;
    a->m_data = 0;
    a->m_size = 0;
    a->m_capacityAndFlags = 0x80000000;
    hkArrayBase_hknpCharacterProxy_ObjectInteraction_append(a, &hkContainerHeapAllocator_s_alloc, rhs->ObjectInteractionsA.m_data, rhs->ObjectInteractionsA.m_size);
    return self;
}
}   // namespace ns_bhkCharProxyManager_DeferredHkObjectInteractionsCmd_ctor

// @f4 0x141dd2750  bshavok/bhkCharProxyManager.cpp:219
namespace ns_bhkCharProxyManager_BeforeWholePhysicsUpdate_FinishImpl {
// hkMonitorStream thread-local slot and the shared timer-end marker string (as in the verified 0x142010e50).
extern unsigned long hkMonitorStream_m_instance;

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    static hkMonitorStream* getInstance() { return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }

    void timerCommand(const char* commandAndMonitor)
    {
        if (m_end < m_capacityMinus16)
        {
            TimerCommand* command = reinterpret_cast<TimerCommand*>(m_end);
            command->m_commandAndMonitor = commandAndMonitor;
            command->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(command + 1);
        }
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

typedef BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator AlignedAllocator16;

// src: PC_PDB_2019 (BSTArray<T, Allocator>; Clear(bool) as in its kept copy 0x141d7abd0)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->pBuffer)[auiIndex]; }

    void Clear(bool abFreeMemory = true)
    {
        if (this->pBuffer)
        {
            DestructItems(0, size);
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }

private:
    // the game's is BSTAlignedHeapArrayAllocatorBase::Deallocate, which the shared header does not declare; never
    // reached here (Clear(false))
    void Deallocate();

    void DestructItems(uint32_t auiStart, uint32_t auiCount)
    {
        T* p = static_cast<T*>(this->pBuffer) + auiStart;
        for (uint32_t i = 0; i < auiCount; ++i)
            p[i].~T();
    }
};


class bhkCharProxyController;

class bhkCharProxyManager : public bhkIWorldStepListener
{
public:
    // src: reasoned name (one 48-byte interaction record)
    struct HkObjectInteraction
    {
        hkVector4f kUnk00;
        hkVector4f kUnk10;
        hkVector4f kUnk20;
    };

    // src: PC_PDB_2019 (bhkCharProxyManager::DeferredHkObjectInteractionsCmd, 0x18)
    struct DeferredHkObjectInteractionsCmd
    {
        bhkCharProxyController* pController;
        hkArray<HkObjectInteraction> kInteractions;
    };

    // src: PC_PDB_2019 (bhkCharProxyManager::ThreadLocalCharRBDeferredCmds, 0x60)
    struct ThreadLocalCharRBDeferredCmds
    {
        // element types of the first three arrays are not known; they are trivially destructible (Clear only resets size)
        BSTArray<bhkCharProxyController*, AlignedAllocator16> kCmdA;
        BSTArray<bhkCharProxyController*, AlignedAllocator16> kCmdB;
        BSTArray<bhkCharProxyController*, AlignedAllocator16> kCmdC;
        BSTArray<DeferredHkObjectInteractionsCmd, AlignedAllocator16> kInteractionCmds;
    };

    virtual void BeforeWholePhysicsUpdate_FinishImpl();

    char cUnk10[0x58 - 0x10];
    BSTArray<ThreadLocalCharRBDeferredCmds, AlignedAllocator16> DeferredCommandsA;   // 0x58
};

// bhkCharProxyController::BeforeWholePhysicsUpdate_Finish: by address, because the kit spells the allocator
// BSTAlignedHeapArrayAllocator_Allocator (its decorated name has ...Allocator@?$BSTAlignedHeapArrayAllocator@$0BA@)
void bhkCharProxyController_BeforeWholePhysicsUpdate_Finish(const BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds, AlignedAllocator16>* apCommands);

// src: PC_PDB_2019 0x141dd2750
void bhkCharProxyManager::BeforeWholePhysicsUpdate_FinishImpl()
{
    hkMonitorStream* monitor = hkMonitorStream::getInstance();
    monitor->timerCommand("TtbhkCharProxyManager-BeforeWholePhysicsUpdate_Finish");
    bhkCharProxyController_BeforeWholePhysicsUpdate_Finish(&DeferredCommandsA);
    for (uint32_t i = 0; i < DeferredCommandsA.size; ++i)
    {
        DeferredCommandsA[i].kCmdA.Clear(false);
        DeferredCommandsA[i].kCmdB.Clear(false);
        DeferredCommandsA[i].kCmdC.Clear(false);
        DeferredCommandsA[i].kInteractionCmds.Clear(false);
    }
    monitor->timerCommand("Et");
}
}   // namespace ns_bhkCharProxyManager_BeforeWholePhysicsUpdate_FinishImpl

// @f4 0x141dd28e0  bshavok/bhkCharProxyManager.cpp:238
namespace ns_bhkCharProxyManager_AfterWholePhysicsUpdate_GenerateGraphImpl {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMonitorStream_m_instance;

struct ProfileEntry {
    const char* label;
    uint32_t ticks;
};

struct ProfileStack {
    char field_00[8];
    ProfileEntry* top;
    char field_10[8];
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

struct CharProxy;
void bhkCharProxyController_AfterWholePhysicsUpdate(CharProxy* proxy);

class bhkCharProxyManager {
public:
    virtual void Slot0();
    virtual void BeforeWholePhysicsUpdate_GenerateGraphImpl();
    virtual void BeforeWholePhysicsUpdate_FinishImpl();
    virtual void BeforeAnyPhysicsStep_GenerateGraphImpl();
    virtual void BeforeAnyPhysicsStep_FinishImpl();
    virtual void BetweenPhysicsCollideAndSolve_GenerateGraphImpl();
    virtual void BetweenPhysicsCollideAndSolve_FinishImpl();
    virtual void AfterAnyPhysicsStep_GenerateGraphImpl();
    virtual void AfterAnyPhysicsStep_FinishImpl();
    virtual void AfterWholePhysicsUpdate();

    char field_08[8];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase proxies;
};

// src: RTTI (class, virtual function slot 9); method name from the timer label string in the executable
void bhkCharProxyManager::AfterWholePhysicsUpdate()
{
    ProfileStack* stack = static_cast<ProfileStack*>(TlsGetValue(hkMonitorStream_m_instance));
    stack->Push("TtbhkCharProxyManager-AfterWholePhysicsUpdate");

    for (uint32_t i = 0; i < proxies.size; ++i)
        bhkCharProxyController_AfterWholePhysicsUpdate(static_cast<CharProxy**>(allocator.data)[i]);

    stack->Push("Et");
}
}   // namespace ns_bhkCharProxyManager_AfterWholePhysicsUpdate_GenerateGraphImpl

// @f4 0x141dd2980  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_bhkCharProxyController_bhkCharProxyManager {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_bhkCharProxyController_bhkCharProxyManager: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_bhkCharProxyController_bhkCharProxyManager(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_bhkCharProxyController_bhkCharProxyManager

// @f4 0x141dd29a0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_bhkCharProxyController_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_bhkCharProxyController_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_bhkCharProxyController_BSIntToType

// @f4 0x141dd29c0  bscore/BSTScatterTable.h:606
template bool BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableEntry*, unsigned int, bhkCharProxyController* const&, BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableKernel::AlwaysMatchExtractValueFunctor&);

// @f4 0x141dd2ac0  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_bhkCharProxyController_ArrayEqualFunctor_NiPointer(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<bhkCharProxyController*,NiPointer<bhkCharProxyController> >& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}

// @f4 0x141dd2b10  bscore/bstarrayalg.h:220
namespace ns_Find_bhkCharProxyController_NiPointer_BSTArray {
// The same machine code as Find<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&) (0x14001cf40); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_bhkCharProxyController_NiPointer_BSTArray(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& arArray, BSTEventSinkMovementMessageUpdateRequestImmediate*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_bhkCharProxyController_NiPointer_BSTArray

// @f4 0x141dd2b60  bscore/BSTScatterTable.h:342
template bool BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableKernel::GetAt(const BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableEntry*, unsigned int, bhkCharProxyController* const&, BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableKernel::NoOpPreviousValueFunctor&) const;

// @f4 0x141dd2bd0  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableKernel::SetAt(BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableEntry*, unsigned int, bhkCharProxyController* const&, const unsigned int&, BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x141dd2eb0  bscore/BSTScatterTable.h:1098
template bool BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableBase::SetAtIfNotPresentImpl(bhkCharProxyController* const&, const unsigned int&, BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x141dd2f50  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableBase::SetAtImpl(bhkCharProxyController* const&, const unsigned int&, BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x141dd3040  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_AddDynamicBodyContactCmd {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTAlignedHeapArrayAllocatorBase_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_AddDynamicBodyContactCmd(RecordArray* self)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_AddDynamicBodyContactCmd

// @f4 0x141dd3060  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_DeferredHkObjectInteractionsCmd {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_DeferredHkObjectInteractionsCmd: construct the array allocator and base, then return it.
void* BSTArray_ctor_DeferredHkObjectInteractionsCmd(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_DeferredHkObjectInteractionsCmd

// @f4 0x141dd3080  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_bhkCharProxyManager_HandleBumpedCharacterCmd {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_bhkCharProxyManager_HandleBumpedCharacterCmd: construct the array allocator and base, then return it.
void* BSTArray_ctor_bhkCharProxyManager_HandleBumpedCharacterCmd(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_bhkCharProxyManager_HandleBumpedCharacterCmd

// @f4 0x141dd30a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_TriggerVolumeEventCmd {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_TriggerVolumeEventCmd: construct the array allocator and base, then return it.
void* BSTArray_ctor_TriggerVolumeEventCmd(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_TriggerVolumeEventCmd

// @f4 0x141dd3170
namespace ns_bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_ctor {
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
};

void BSTAlignedHeapArrayAllocatorBase_ctor(BSScrapArrayAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct ScrapArray {
    __forceinline void Construct() {
        BSTAlignedHeapArrayAllocatorBase_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct ThreadLocalCharRBDeferredCmds {
    ThreadLocalCharRBDeferredCmds* bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_ctor();

    ScrapArray arrays[4];
};

// Constructs the four scrap arrays in place.
ThreadLocalCharRBDeferredCmds* ThreadLocalCharRBDeferredCmds::bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_ctor() {
    arrays[0].Construct();
    arrays[1].Construct();
    arrays[2].Construct();
    arrays[3].Construct();
    return this;
}
}   // namespace ns_bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_ctor

// @f4 0x141dd3270
namespace ns_CharProxyBeforeWholePhysicsUpdateTask_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkMemoryAllocator
{
    virtual void* Allocate(int32_t size);
    virtual void* AllocateAligned(int32_t size);
    virtual void blockFree(void* memory, int32_t size);
};

struct HavokMemoryRouter
{
    struct AllocatorState { void* allocator; void* start; void* cursor; void* end; };
    AllocatorState stack;
    AllocatorState temporary;
    hkMemoryAllocator* debugAllocator;
    hkMemoryAllocator* solverAllocator;
    hkMemoryAllocator* timerAllocator;
    hkMemoryAllocator* heap;
};

struct CharProxyBeforeWholePhysicsUpdateTask
{
    void* dispatch;
    uint16_t references;
    uint16_t allocationSize;
    CharProxyBeforeWholePhysicsUpdateTask* CharProxyBeforeWholePhysicsUpdateTask_scalar_deleting_dtor(uint32_t flags);
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern void* hkBaseObject_vftable[];

CharProxyBeforeWholePhysicsUpdateTask* CharProxyBeforeWholePhysicsUpdateTask::CharProxyBeforeWholePhysicsUpdateTask_scalar_deleting_dtor(uint32_t flags)
{
    dispatch = hkBaseObject_vftable;
    if (flags & 1)
    {
        const uint16_t allocation = allocationSize;
        int32_t size = 0x30;
        if (allocation != 0xffff)
            size = allocation;
        HavokMemoryRouter* router = static_cast<HavokMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->heap->blockFree(this, size);
    }
    return this;
}
}   // namespace ns_CharProxyBeforeWholePhysicsUpdateTask_scalar_deleting_dtor

// @f4 0x141dd32d0
namespace ns_CharProxyBeforeWholePhysicsUpdateTriggerSeenTask_scalar_deleting_dtor {
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI CharProxyBeforeWholePhysicsUpdateTriggerSeenTask; REASONED destroys the object and conditionally releases its storage.
void* DeleteCharProxyBeforeWholePhysicsUpdateTriggerSeenTask(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 32 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_CharProxyBeforeWholePhysicsUpdateTriggerSeenTask_scalar_deleting_dtor

// @f4 0x141dd3330  bscore/BSTArray.inl:584
template unsigned int BSTArray<bhkCharProxyController*, BSTArrayHeapAllocator>::Add(bhkCharProxyController* const&);

// @f4 0x141dd3390  bscore/BSTArray.inl:731
template unsigned int BSTArray<bhkCharProxyController*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x141dd33d0  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<bhkCharProxyController*, unsigned int, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkCharProxyController*, unsigned int, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x141dd3450  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_bhkCharProxyManager {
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
    SubArr a3;
};
struct Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};
} // namespace bst_cdi

extern "C" void BSTArray_ConstructDefaultItems_bhkCharProxyManager(bst_cdi::Arr* self, uint32_t aiStartIndex, uint32_t aiCount) {
    using namespace bst_cdi;
    Elem* ploc = static_cast<Elem*>(self->alloc.data) + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i, ++ploc) {
        if (ploc) {
            ::new (ploc) Elem();
        }
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_bhkCharProxyManager

// @f4 0x141dd3510  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableEntry* BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableKernel::GetAt(const BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableEntry*, unsigned int, bhkCharProxyController* const&) const;

// @f4 0x141dd3580  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableEntry* BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableKernel::GetNewEntry(BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableEntry*);

// @f4 0x141dd35e0  bscore/BSTScatterTable.h:1634
template unsigned int BSTScatterTableDefaultHashPolicy<bhkCharProxyController*>::Hash(bhkCharProxyController* const&) const;

// @f4 0x141dd3670  bscore/BSTArray.inl:1478
template void BSTArray<bhkCharProxyController*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x141dd36b0  bscore/BSTScatterTable.h:360
template bool BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableKernel::QContainsKey(const BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableEntry*, unsigned int, bhkCharProxyController* const&) const;

// @f4 0x141dd3720  bscore/BSTScatterTable.h:1138
template bool BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableBase::QContainsKeyImpl(bhkCharProxyController* const&) const;

// @f4 0x141dd37b0  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableBase::Rehash();

// @f4 0x141dd38c0  bscore/bsthashmap.h:228
template bool BSTHashMap<bhkCharProxyController*, unsigned int>::MapBase::RemoveAt(bhkCharProxyController* const&, unsigned int&);

// @f4 0x141dd3920  bscore/BSTScatterTable.h:681
template bool BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableKernel::RemoveAt(BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableEntry*, unsigned int, bhkCharProxyController* const&, unsigned int&);

// @f4 0x141dd3950  bscore/BSTScatterTable.h:1150
template bool BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableBase::RemoveAtImpl(bhkCharProxyController* const&, unsigned int&);

// @f4 0x141dd39b0  bscore/BSTArray.inl:1146
template void BSTArray<bhkCharProxyController*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x141dd3a20  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableKernel::SetAt(BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableEntry*, unsigned int, BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableEntry*);

// @f4 0x141dd3b80  bscore/BSTScatterTable.h:1120
template bool BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableBase::SetAtIfNotPresentImpl(bhkCharProxyController* const&, const unsigned int&);

// @f4 0x141dd3c20  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<bhkCharProxyController*, unsigned int>::TableBase::SetAtImpl(bhkCharProxyController* const&, const unsigned int&);

// @f4 0x141dd3cb0  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_bhkCharProxyManager {
struct Item60;
void bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(Item60* item);

struct Item60 {
    __forceinline ~Item60() {
        bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(this);
    }

    uint8_t unk00[0x60];
};

struct BSTArray;
bool BSTAlignedHeapArrayAllocatorBase_Allocate(BSTArray* array, uint8_t alignment, uint32_t count, uint32_t itemSize);
bool BSTAlignedHeapArrayAllocatorBase_Reallocate(BSTArray* array, uint8_t alignment, uint32_t count, uint32_t oldCount, uint32_t frontCount, uint32_t shiftCount, uint32_t itemSize);
void BSTArray_DestructItems_bhkCharProxyManager_ThreadLocalCharRBDeferredCmds(BSTArray* array, uint32_t index, uint32_t count);
void BSTArray_ConstructDefaultItems_bhkCharProxyManager(BSTArray* array, uint32_t index, uint32_t count);

struct BSTArray {
    bool BSTArray_SetSize_bhkCharProxyManager(uint32_t newSize);

    __forceinline void Clear() {
        Item60* items = pBuffer;
        if (items) {
            uint32_t count = iSize;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~Item60();
            }
            iSize = 0;
        }
    }

    Item60* pBuffer;
    uint32_t iAllocSize;
    uint32_t unk0c;
    uint32_t iSize;
};

// Resizes the array, constructing or destroying items as needed.
bool BSTArray::BSTArray_SetSize_bhkCharProxyManager(uint32_t aiNewSize) {
    bool bres = true;
    if (aiNewSize == 0) {
        Clear();
    } else if (aiNewSize == iSize) {
        bres = true;
    } else if (aiNewSize > iAllocSize) {
        if (iAllocSize == 0) {
            bres = BSTAlignedHeapArrayAllocatorBase_Allocate(this, 0x10, aiNewSize, sizeof(Item60));
        } else {
            bres = BSTAlignedHeapArrayAllocatorBase_Reallocate(this, 0x10, aiNewSize, iSize, 0, 0, sizeof(Item60));
        }
        if (!bres) {
            goto done;
        }
        BSTArray_ConstructDefaultItems_bhkCharProxyManager(this, iSize, aiNewSize - iSize);
    } else if (aiNewSize < iSize) {
        BSTArray_DestructItems_bhkCharProxyManager_ThreadLocalCharRBDeferredCmds(this, aiNewSize, iSize - aiNewSize);
    } else {
        BSTArray_ConstructDefaultItems_bhkCharProxyManager(this, iSize, aiNewSize - iSize);
    }
    iSize = aiNewSize;
done:
    return bres;
}
}   // namespace ns_BSTArray_SetSize_bhkCharProxyManager

// @f4 0x141dd3ec0  bshavok/bhkCharProxyManager.cpp:63
void hkStringBuf_operator_assign_char(void*, const char*);

void CharProxyBeforeWholePhysicsUpdateTask_getName(void* apArg1, void* arNameOut)
{
    hkStringBuf_operator_assign_char(arNameOut, "Character Proxy BetweenCollideAndSolve");
}

// @f4 0x141dd3ed0  bshavok/bhkCharProxyManager.cpp:104
namespace ns_CharProxyBeforeWholePhysicsUpdateTriggerSeenTask_getName {
void hkStringBuf_operator_assign_char(void*, const char*);

void CharProxyBeforeWholePhysicsUpdateTriggerSeenTask_getName(void* apArg1, void* arNameOut)
{
    hkStringBuf_operator_assign_char(arNameOut, "Character Proxy BetweenCollideAndSolve ( Update Triggers Seen Only )");
}
}   // namespace ns_CharProxyBeforeWholePhysicsUpdateTriggerSeenTask_getName

// @f4 0x141dd3ee0  bshavok/bhkCharProxyManager.cpp:44
namespace ns_CharProxyBeforeWholePhysicsUpdateTask_process {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMonitorStream_m_instance;
extern "C" unsigned long hknpSimulationContext_getCurrentThreadNumber();
extern "C" void bhkCharProxyController_BeforeWholePhysicsUpdate(void* owner, void* element);
extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks[];

struct ProfileEvent {
    void* vftable;
    unsigned int ticks;
};

struct ProfileLog {
    unsigned __int64 unk00;
    ProfileEvent* current;
    unsigned __int64 unk10;
    ProfileEvent* end;
};

struct PhysicsRecord {
    unsigned char data[96];
};

struct ProxyRecord {
    unsigned char data[24];
};

struct bhkCharProxyController {
    unsigned char unk00[0x8b8];
    void* pDeferredCommands;
};

struct CharProxyBeforeWholePhysicsUpdateTask {
    unsigned char unk00[0x10];
    bhkCharProxyController* pCharProxyController;
    PhysicsRecord** pDeferredCommandsA;
    ProxyRecord** pDeferredReleaseColObjs;
    void process();
};

void CharProxyBeforeWholePhysicsUpdateTask::process()
{
    ProfileLog* log = (ProfileLog*)TlsGetValue(hkMonitorStream_m_instance);
    if (log->current < log->end) {
        ProfileEvent* h = log->current;
        h->vftable = "TtbhkCharProxyManager-CharProxyBeforeWholePhysicsUpdateTask";
        h->ticks = (unsigned int)__rdtsc();
        log->current = h + 1;
    }

    bhkAutoWorldMark_UseEmptyMarks[0] = 1;

    unsigned long index = hknpSimulationContext_getCurrentThreadNumber();
    pCharProxyController->pDeferredCommands = &(*pDeferredCommandsA)[index];
    bhkCharProxyController_BeforeWholePhysicsUpdate(pCharProxyController, &(*pDeferredReleaseColObjs)[index]);
    pCharProxyController->pDeferredCommands = 0;

    bhkAutoWorldMark_UseEmptyMarks[0] = 0;

    if (log->current < log->end) {
        ProfileEvent* event = log->current;
        event->vftable = "Et";
        event->ticks = (unsigned int)__rdtsc();
        log->current = event + 1;
    }
}
}   // namespace ns_CharProxyBeforeWholePhysicsUpdateTask_process

// @f4 0x141dd3fd0  bshavok/bhkCharProxyManager.cpp:85
namespace ns_CharProxyBeforeWholePhysicsUpdateTriggerSeenTask_process {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned int hkMonitorStream_m_instance;              // TLS index of the monitor stream
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;   // thread flag at TLS offset 0x1539


struct hkMonitorStream {
    // Field names follow the Havok monitor stream layout (assumed).
    char* m_start;                              // +0x00
    char* m_end;                                // +0x08
    char* m_capacity;                           // +0x10
    char* m_capacityMinus16;                    // +0x18

    void addTimer(const char* apTag)
    {
        if (m_end < m_capacityMinus16) {
            hkTimerCommand* pCommand = (hkTimerCommand*)m_end;
            pCommand->m_commandAndMonitor = apTag;
            pCommand->m_time0 = (unsigned int)__rdtsc();
            m_end = (char*)(pCommand + 1);
        }
    }
};

struct hknpSimulationContext { static int getCurrentThreadNumber(); };

struct ThreadLocalCharRBDeferredCmds { char unknown00[0x60]; };

struct bhkCharProxyController {
    char unknown00[0x8B8];
    ThreadLocalCharRBDeferredCmds* pThreadData;                // +0x8B8
    void BeforeWholePhysicsUpdate_UpdateTriggersSeen();
};

struct hknpThreadDataArray { ThreadLocalCharRBDeferredCmds* pFirst; };

namespace {
class CharProxyBeforeWholePhysicsUpdateTriggerSeenTask {
public:
    unsigned long long uiUnknown08;      // meaning unknown
    bhkCharProxyController* pController;        // +0x10
    hknpThreadDataArray* pThreadDatas;          // +0x18

    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void process();
};

// src: PC_PDB_2019 0x141dd3fd0
void CharProxyBeforeWholePhysicsUpdateTriggerSeenTask::process()
{
    hkMonitorStream* pStream = (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
    pStream->addTimer("TtbhkCharProxyManager-CharProxyBeforeWholePhysicsUpdateTriggerSeenTask");
    bhkAutoWorldMark_UseEmptyMarks = true;
    pController->pThreadData = pThreadDatas->pFirst + (unsigned int)hknpSimulationContext::getCurrentThreadNumber();
    pController->BeforeWholePhysicsUpdate_UpdateTriggersSeen();
    pController->pThreadData = 0;
    bhkAutoWorldMark_UseEmptyMarks = false;
    pStream->addTimer("Et");
}
}
}   // namespace ns_CharProxyBeforeWholePhysicsUpdateTriggerSeenTask_process

// @f4 0x142af9290  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharProxyManager {
extern float fHk2BSScaleSC_bhkCharProxyManager;
extern float fBS2HkScaleSC_bhkCharProxyManager;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkCharProxyManager()
{
    fBS2HkScaleSC_bhkCharProxyManager = 1.0f / fHk2BSScaleSC_bhkCharProxyManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharProxyManager

// @f4 0x142af92b0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCharProxyManager {
extern float fBS2HkScaleSC_bhkCharProxyManager;
extern float vBS2HkScaleSC_bhkCharProxyManager;
extern float vBS2HkScaleSC_m128_f32_1_bhkCharProxyManager;
extern float vBS2HkScaleSC_m128_f32_2_bhkCharProxyManager;

void init_bhkConvert_vBS2HkScaleSC_bhkCharProxyManager()
{
	vBS2HkScaleSC_bhkCharProxyManager = fBS2HkScaleSC_bhkCharProxyManager;
	vBS2HkScaleSC_m128_f32_1_bhkCharProxyManager = fBS2HkScaleSC_bhkCharProxyManager;
	vBS2HkScaleSC_m128_f32_2_bhkCharProxyManager = fBS2HkScaleSC_bhkCharProxyManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCharProxyManager
