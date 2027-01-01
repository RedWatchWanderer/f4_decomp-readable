// Functions of game/script/eventhandlers/BGSGameScriptCustomEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include <atomic>
#include <stdint.h>
#include <string.h>
#include "shared/ChainNode.h"
#include "shared/ChainTable.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "shared/FixedStr.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/InstancePool.h"
#include "shared/InternedString.h"
#include "shared/MessageObject.h"
#include "shared/PoolState.h"
#include "shared/RefCountedBlock.h"
#include "shared/RefObj.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/StringHandle.h"
#include "shared/TableEntry.h"
#include "BSTArray_inst.h"
#include "shared/FixedString.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSStringT.h"
#include "enums/BSContainer.h"
#include "BSScript_IVirtualMachine.h"
#include "types/BSScript_IVMSaveLoadInterface.h"
#include "enums/BSStorageDefs.h"
#include "layout/BSTSmartPointer_Object.h"

// @f4 0x1413129c0  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:479
namespace ns_GameScript_CustomEventHandler_ctor {
// The vftable installed into the handler at +0x00.  src: RTTI
extern "C" char GameScript_CustomEventHandler_vftable[];
// The vftable of the embedded handler object at +0x38.  src: RTTI
extern "C" char BSTScatterTableKernel_deadbeef_CustomEventRelay[];

// Singleton slot recorded when a handler is constructed.
extern void* BSTSingletonSDMBase_pinstanceS_CustomEventHandler;
// Global game object; the pointer it exposes at +0xb0 is adopted by the handler.
extern void* volatile BSTSingletonSDMBase_pinstanceS_GameVM;

// Refcounted game object: hidden vfptr at +0x00, refcount at +0x08.  src: RTTI
struct IVirtualMachine {
    volatile long uiRefCount; // +0x08
    virtual ~IVirtualMachine();
};

namespace GameScript {

class CustomEventHandler {
public:
    void* volatile vfptr;         // +0x00
    uint64_t unk08;               // +0x08
    IVirtualMachine* volatile pVM; // +0x10
    union {
        struct {
            volatile uint32_t unk18; // +0x18
            volatile uint32_t unk1c; // +0x1c
        };
        volatile uint64_t unk18Pair; // +0x18
    };
    uint32_t unk20;               // +0x20
    uint32_t unk24;               // +0x24
    uint32_t unk28;               // +0x28
    uint32_t CustomEventRelays_uiSize;               // +0x2c
    uint32_t CustomEventRelays_uiFree;               // +0x30
    uint32_t CustomEventRelays_uiLastFree;               // +0x34
    void* volatile CustomEventRelays_pTerminator;    // +0x38
    uint32_t unk40;               // +0x40
    uint32_t unk44;               // +0x44
    uint32_t unk48;               // +0x48
    uint32_t unk4c;               // +0x4c

    CustomEventHandler();
};

// src: RTTI (??_7CustomEventHandler@GameScript@@6B@)
CustomEventHandler::CustomEventHandler() {
    void* selfPtr = &unk08;
    BSTSingletonSDMBase_pinstanceS_CustomEventHandler = selfPtr ? (char*)selfPtr - 8 : nullptr;

    vfptr = &GameScript_CustomEventHandler_vftable;
    pVM = nullptr;
    unk18 = 0;
    unk1c = 0;
    uint64_t observed = unk18Pair;
    (void)observed;
    CustomEventRelays_uiSize = 0;
    CustomEventRelays_uiFree = 0;
    CustomEventRelays_uiLastFree = 0;
    unk48 = 0;
    unk4c = 0;
    CustomEventRelays_pTerminator = &BSTScatterTableKernel_deadbeef_CustomEventRelay;

    void* owner = BSTSingletonSDMBase_pinstanceS_GameVM;
    IVirtualMachine* prev = pVM;
    IVirtualMachine* next = *(IVirtualMachine**)((char*)owner + 0xb0);
    if (next != prev) {
        if (next)
            _InterlockedIncrement(&next->uiRefCount);
        pVM = next;
        if (prev) {
            if (_InterlockedDecrement(&prev->uiRefCount) == 0)
                delete prev;
        }
    }
}

} // namespace GameScript
}   // namespace ns_GameScript_CustomEventHandler_ctor

// @f4 0x141312a60  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:485
namespace ns_GameScript_CustomEventHandler_dtor {
void BSTScatterTableBase_dtor_CustomEventRelay(char*);
extern char GameScript_CustomEventHandler_vftable[];
extern char* BSTSingletonSDMBase_pinstanceS_CustomEventHandler;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_CustomEventHandler_dtor(char* self)
{
    *reinterpret_cast<char**>(((self + 0x28) - 0x28)) = GameScript_CustomEventHandler_vftable;
    BSTScatterTableBase_dtor_CustomEventRelay((self + 0x28));
    char* value2 = *reinterpret_cast<char**>((self + 0x10));
    if (value2 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>((value2 + 0x8)));
        if (interlockedDecrement == 0) {
            delete reinterpret_cast<BSScript::IVirtualMachine*>(value2);
        }
    }
    BSTSingletonSDMBase_pinstanceS_CustomEventHandler = 0;
}
}   // namespace ns_GameScript_CustomEventHandler_dtor

// @f4 0x141312ab0  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:491
namespace ns_GameScript_CustomEventHandler_DropAllRunningData {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(0); }
    ~BSAutoLock() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

namespace BSScript { class Object; }
namespace GameScript { namespace Internal { class CustomEventRelay; } }
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class P> class BSTSmartPointer;

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    ~BSTScatterTableDefaultKVStorage() throw();
};

typedef BSTScatterTableDefaultKVStorage<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
    BSTSmartPointer<GameScript::Internal::CustomEventRelay, BSTSmartPointerIntrusiveRefCount> > RelayStorage;

struct Entry
{
    void* key;                  // 0x00
    void* value;                // 0x08
    Entry* next;      // 0x10
};

void BSTScatterTableKernel_NoOpFunctor_CustomEventRelay(Entry* entry, void** value) throw();

namespace GameScript
{
    class CustomEventHandler
    {
    public:
        void DropAllRunningData();

        void* vtable;               // 0x00
        char pad08[0x10];
        BSSpinLock CustomEventLock; // 0x18
        char pad20[0x0c];
        uint32_t CustomEventRelays_uiSize;              // 0x2c
        uint32_t CustomEventRelays_uiFree;         // 0x30
        uint32_t CustomEventRelays_uiLastFree;          // 0x34
        char pad38[0x10];
        Entry* CustomEventRelays_pTable;   // 0x48
    };

    // src: PC_PDB_2019 0x141312ab0
    void CustomEventHandler::DropAllRunningData()
    {
        ScopedMemoryContext memoryContext(0x12);
        BSAutoLock lock(&CustomEventLock);
        Entry* entry = CustomEventRelays_pTable;
        if (entry)
        {
            uint32_t remaining = CustomEventRelays_uiSize;
            if (remaining)
            {
                do
                {
                    --remaining;
                    if (entry->next)
                    {
                        BSTScatterTableKernel_NoOpFunctor_CustomEventRelay(entry, &entry->value);
                        entry->next = 0;
                        ((RelayStorage*)entry)->~RelayStorage();
                    }
                    ++entry;
                } while (remaining);
            }
        }
        else
        {
            CustomEventRelays_uiSize = 0;
        }
        CustomEventRelays_uiFree = CustomEventRelays_uiSize;
        CustomEventRelays_uiLastFree = CustomEventRelays_uiSize;
    }
}
}   // namespace ns_GameScript_CustomEventHandler_DropAllRunningData

// @f4 0x141313320  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:656
namespace ns_GameScript_CustomEventHandler_RegisterForCustomEvent {
struct BSTSmartPointerIntrusiveRefCount {};
namespace BSScript {
class IVirtualMachine;
class Object {
public:
  void IncRef() throw();
  void DecRef() throw();
};
} // namespace BSScript
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
  BSTSmartPointer(const BSTSmartPointer &p) : pPtr(p.pPtr) {
    if (pPtr)
      pPtr->IncRef();
  }
  __forceinline ~BSTSmartPointer() {
    if (pPtr)
      pPtr->DecRef();
  }
  const BSTSmartPointer &operator=(T *replacement) {
    T *old = pPtr;
    if (replacement != old) {
      if (replacement)
        replacement->IncRef();
      pPtr = replacement;
      if (old)
        old->DecRef();
    }
    return *this;
  }
  const BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    if (pPtr != rhs.pPtr) {
      BSTSmartPointer copy(rhs);
      T *old = pPtr;
      pPtr = copy.pPtr;
      copy.pPtr = old;
    }
    return *this;
  }
  bool operator==(const BSTSmartPointer &rhs) const { return pPtr == rhs.pPtr; }
};
typedef BSTSmartPointer<BSScript::Object> ObjectPtr;

extern const BSFixedString &BSFixedString_QEmptyString() throw();
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned) throw();
extern char BSTScatterTableKernel_deadbeef_CustomEventTargets;
extern void BSTScatterTableKernel_NoOpFunctor_CustomEventTargets(const BSFixedString &, const void *) throw();
extern void BSTScatterTableBase_KillTable_CustomEventTargets(void *, decltype(BSTScatterTableKernel_NoOpFunctor_CustomEventTargets) &, bool) throw();

struct BSIntrusiveRefCounted {
  long refCount;
  BSIntrusiveRefCounted() : refCount(0) {}
  void IncRef() { _InterlockedIncrement(&refCount); }
};
namespace GameScript {
namespace Internal {
class CustomEventRelay : public BSIntrusiveRefCounted {
public:
  struct Table {
    unsigned flags, capacity, freeCount, freeOffset;
    const void *sentinel;
    void *allocation;
    void *entries;
    Table()
        : capacity(0), freeCount(0), freeOffset(0), sentinel(&BSTScatterTableKernel_deadbeef_CustomEventTargets),
          entries(0) {}
    ~Table() { BSTScatterTableBase_KillTable_CustomEventTargets(this, BSTScatterTableKernel_NoOpFunctor_CustomEventTargets, true); }
  };
  struct EventsHashMap {
    void *policy;
    Table kernel;
  } EventsMap;
  __forceinline void DecRef() {
    if (!_InterlockedDecrement(&refCount))
      delete this;
  }

  static void operator delete(void *p) {
    MemoryManager::Instance().Deallocate(p, false);
  }
  void AddRelay(const BSFixedString &, const ObjectPtr &) throw();
};
} // namespace Internal
typedef Internal::CustomEventRelay Relay;
typedef BSTSmartPointer<Relay> RelayPtr;
} // namespace GameScript
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry *next;
  BSTScatterTableEntry(const K &k, const V &value, BSTScatterTableEntry *n)
      : key(k), value(value), next(n) {}
  void Init(const K &k, const V &value, BSTScatterTableEntry *n) {
    new (this) BSTScatterTableEntry(k, value, n);
  }
};
template <class K, class V, class S, class H, class A, unsigned N>
struct BSTScatterTableTraits {
  typedef K Key;
  typedef V Value;
  typedef BSTScatterTableEntry<K, V, S> Entry;
};
template <class Traits> class BSTScatterTableKernel {
public:
  typedef typename Traits::Entry Entry;
  typedef typename Traits::Value V;
  typedef typename Traits::Key Key;
  struct NoOpPreviousValueFunctor {};
  unsigned traits, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned Hash(const Key &key) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<uint64_t>(key.pPtr), 0);
    return hash;
  }
  Entry *GetNewEntry(Entry *);
  __forceinline bool find(const Key &key, Entry *&found) const {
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
  __forceinline bool get(const Key &key, V &value) const {
    Entry *entry;
    bool found = find(key, entry);
    if (found)
      value = entry->value;
    return found;
  }

  template <class Previous>
  bool SetAt(Entry *table, unsigned hash, const Key &key, const V &value,
             Previous &previous) {
    if (!table)
      return false;
    Entry *target = &table[hash & (capacity - 1)];
    if (!target->next) {
      target->Init(key, value, sentinel);
      --freeCount;
      return true;
    }
    for (Entry *entry = target; entry != sentinel; entry = entry->next) {
      if (entry->key == key) {
        entry->value = value;
        return true;
      }
    }
    Entry *fresh = GetNewEntry(table);
    if (!fresh)
      return false;
    Entry *home = &table[Hash(target->key) & (capacity - 1)];
    if (home == target) {
      fresh->Init(key, value, target->next);
      target->next = fresh;
    } else {
      while (home->next != target)
        home = home->next;
      memcpy_s(fresh, sizeof(*fresh), target, sizeof(*target));
      home->next = fresh;
      target->Init(key, value, sentinel);
    }
    return true;
  }
};
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
  typedef BSTScatterTableKernel<Traits> Kernel;
  void Rehash();

public:
  __forceinline void set(const typename Traits::Key &key,
                         const typename Traits::Value &value) {
    unsigned hash = Kernel::Hash(key);
    typename Kernel::NoOpPreviousValueFunctor previous;
    while (!this->SetAt(this->entries, hash, key, value, previous))
      Rehash();
  }
};
namespace GameScript {
typedef BSTScatterTableDefaultKVStorage Storage;
typedef BSTScatterTableEntry<ObjectPtr, RelayPtr, Storage> RelayEntry;
typedef BSTScatterTableTraits<ObjectPtr, RelayPtr, Storage,
                              BSTScatterTableDefaultHashPolicy<ObjectPtr>,
                              BSTScatterTableHeapAllocator<RelayEntry>, 8>
    RelayTraits;
typedef BSTScatterTableBase<RelayTraits> RelayTable;
class CustomEventHandler {
public:
  char singleton[16];
  BSTSmartPointer<BSScript::IVirtualMachine> pVM;
  BSSpinLock CustomEventLock;
  struct {
    void *allocator;
    RelayTable kernel;
  } CustomEventRelays;
  void RegisterForCustomEvent(const ObjectPtr &, const BSFixedString &,
                              const ObjectPtr &) throw();
};
// src: PC_PDB_2019 0x141313320
void CustomEventHandler::RegisterForCustomEvent(
    const ObjectPtr &apEventSource, const BSFixedString &asEventName,
    const ObjectPtr &apEventTarget) throw() {
  if (!apEventSource.pPtr || !apEventTarget.pPtr ||
      asEventName.pData == BSFixedString_QEmptyString().pData)
    return;
  BSAutoLock<BSSpinLock> lock(CustomEventLock);
  RelayPtr prelay;
  if (!CustomEventRelays.kernel.get(apEventSource, prelay) || !prelay.pPtr) {
    prelay = new Relay;
    CustomEventRelays.kernel.set(apEventSource, prelay);
  }
  prelay.pPtr->AddRelay(asEventName, apEventTarget);
}
} // namespace GameScript
}   // namespace ns_GameScript_CustomEventHandler_RegisterForCustomEvent

// @f4 0x1413136f0  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:695
namespace ns_GameScript_CustomEventHandler_UnregisterForAllCustomEvents {
void BSTScatterTableBase_ConditionalRemoveImpl_CustomEventRelay(void* list, void** item);

struct CustomEventHandler {
    uint8_t unk00[0x18];
    BSSpinLock CustomEventLock;
    uint8_t unk20[8];
    uint8_t list28;
    void UnregisterForAllCustomEvents(layout::BSTSmartPointer_Object* item);
};

void CustomEventHandler::UnregisterForAllCustomEvents(layout::BSTSmartPointer_Object* item)
{
    if (item->pPtr == 0)
        return;

    BSSpinLock* lock = &this->CustomEventLock;
    lock->Lock(0);

    void* local = item;
    BSTScatterTableBase_ConditionalRemoveImpl_CustomEventRelay(&list28, &local);

    if (lock != 0)
    {
        uint32_t current = lock->lockCount;
        uint32_t remaining = current - 1;
        if (remaining == 0)
        {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, remaining, current);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace ns_GameScript_CustomEventHandler_UnregisterForAllCustomEvents

// @f4 0x141313770  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:718
namespace ns_GameScript_CustomEventHandler_SendCustomEvent {
namespace BSScript
{
    class Object;
    class IVirtualMachine;
    class Variable;
}

// The intrusive reference-count policy of BSTSmartPointer.  // src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount;

// BSTSmartPointer<T, RefCountPolicy>  // src: PC_PDB_2019
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;    // 0x00
};

// BSScrapArray<T>  // src: PC_PDB_2019
template <class T>
class BSScrapArray;

// A relay of custom events to the script objects that listen for them.  // src: PC_PDB_2019
namespace GameScript
{
    namespace Internal
    {
        struct CustomEventRelay
        {
            void RelayEvent(const BSTSmartPointer<BSScript::Object>& apEventSource,
                            const BSFixedString& asEventName,
                            const BSScrapArray<BSScript::Variable>& aArgsA,
                            BSScript::IVirtualMachine& arVM) const;    // 0x141313f40

            long uiRefCount;          // 0x00
            uint32_t uiReserved;      // 0x04
            uint64_t uiReserved2;     // 0x08
            char EventsMap[0x30];     // 0x10  the map of event names to the targets that listen for them
        };
    }
}

// One bucket entry of the custom event relay map.  // src: PC_PDB_2019
struct BSTScatterTableEntry
{
    BSScript::Object* Key;                                         // 0x00
    BSTSmartPointer<GameScript::Internal::CustomEventRelay> Value;   // 0x08
    BSTScatterTableEntry* pNext;                                              // 0x10
};

// The relay map of a custom event handler: a scatter table keyed by the script object.  // src: PC_PDB_2019
struct BSTHashMap
{
    char pad00[0x0c];
    uint32_t uiSize;            // 0x0c
    char pad10[0x08];
    BSTScatterTableEntry* pTerminator;    // 0x18
    char pad20[0x08];
    BSTScatterTableEntry* pTable;         // 0x28

    bool Find(uint32_t auiHash, const BSTSmartPointer<BSScript::Object>& apKey, BSTScatterTableEntry*& apEntry) const
    {
        apEntry = 0;
        BSTScatterTableEntry* entries = pTable;
        if (entries)
        {
            BSTScatterTableEntry* entry = &entries[auiHash & (uiSize - 1)];
            if (entry && entry->pNext)
            {
                do
                {
                    if (entry->Key == apKey.pPtr)
                    {
                        apEntry = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return apEntry != 0;
    }
};

namespace GameScript
{
    class CustomEventHandler
    {
    public:
        void SendCustomEvent(const BSTSmartPointer<BSScript::Object>& apEventSource,
                             const BSFixedString& asEventName,
                             const BSScrapArray<BSScript::Variable>& aArgsA) const;    // 0x141313770

        char pad00[0x10];
        BSTSmartPointer<BSScript::IVirtualMachine> pVM;    // 0x10
        mutable BSSpinLock CustomEventLock;                // 0x18
        BSTHashMap CustomEventRelays;             // 0x20
    };
}

// Calls the memory manager's protected first-use set-up.  // src: PC_PDB_2019
class MemoryManagerAccess : public MemoryManager
{
public:
    static void InitState(char* apBuffer, unsigned int* apInitFence)
    {
        MemoryManager::UpdateInitState(apBuffer, apInitFence);
    }
};

// The empty string published by BSFixedString::QEmptyString, with its init guard and its atexit destructor.
extern BSFixedString BSFixedString_QEmptyString_empty;      // 0x1458d4170
extern unsigned int BSFixedString_QEmptyString_local_static_guard;       // 0x1458d4178

// BSFixedString::BSFixedString  // src: PC_PDB_2019
extern void BSFixedString_ctor_char(BSFixedString* apString, const char* apText);
extern __int64 atexit_atonexit(void (*apDestructor)());
extern void atexit_BSFixedString_QEmptyString_empty();

// The memory manager's own buffer and first-use fence.  // src: PC_PDB_2019
extern char MemoryManager_Instance_cbuffer[];             // 0x1438cc980
extern unsigned int MemoryManager_Instance_uiinitFence;       // 0x1438cce00

// BSCRC32::GenerateCRC  // src: PC_PDB_2019
namespace BSCRC32
{
    void GenerateCRC(uint32_t& aruiCRC, uint64_t auiValue, uint32_t auiSeed);
}

// BSTScatterTableBase<...>::KillTable  // src: PC_PDB_2019
extern void BSTScatterTableBase_KillTable_CustomEventTargets(void* apTable, void (*apFunctor)(), bool abDeallocate);
extern void BSTScatterTableKernel_NoOpFunctor_CustomEventTargets();

// GameScript::CustomEventHandler::SendCustomEvent  // src: PC_PDB_2019 0x141313770
void GameScript::CustomEventHandler::SendCustomEvent(const BSTSmartPointer<BSScript::Object>& apEventSource,
                                                     const BSFixedString& asEventName,
                                                     const BSScrapArray<BSScript::Variable>& aArgsA) const
{
    if (apEventSource.pPtr == nullptr)
        return;

    // The empty string of BSFixedString::QEmptyString is built on its first use.
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1u;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }

    if (asEventName.pData == BSFixedString_QEmptyString_empty.pData)
        return;

    BSSpinLock* pLock = &this->CustomEventLock;
    pLock->Lock();

    uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(apEventSource.pPtr), 0);

    BSTScatterTableEntry* pEntry;
    const bool bHasRelay = CustomEventRelays.Find(uiHash, apEventSource, pEntry);
    // Q14: the doubled operand keeps the compiler from folding the lookup's bool result away.
    if ((bHasRelay & bHasRelay) != 0)
    {
        Internal::CustomEventRelay* pRelay = pEntry->Value.pPtr;
        if (pRelay != nullptr)
        {
            _InterlockedIncrement(&pRelay->uiRefCount);
            pRelay->RelayEvent(apEventSource, asEventName, aArgsA, *this->pVM.pPtr);
            if (_InterlockedDecrement(&pRelay->uiRefCount) == 0)
            {
                BSTScatterTableBase_KillTable_CustomEventTargets(&pRelay->EventsMap, BSTScatterTableKernel_NoOpFunctor_CustomEventTargets, true);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManagerAccess::InitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(pRelay, false);
            }
        }
    }

    if (pLock != nullptr)
    {
        const long lockCount = static_cast<long>(pLock->lockCount);
        const long remaining = lockCount - 1;
        if (remaining == 0)
        {
            pLock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&pLock->lockCount, 0, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&pLock->lockCount);
        }
    }
}
}   // namespace ns_GameScript_CustomEventHandler_SendCustomEvent

// @f4 0x141313910  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:734
namespace ns_GameScript_CustomEventHandler_DumpPersistenceInformationToLog {
struct Object
{
    const char* pData;
};

extern "C" Object BSFixedString_QEmptyString_empty;
extern "C" uint32_t BSFixedString_QEmptyString_local_static_guard;
extern "C" uint8_t atexit_BSFixedString_QEmptyString_empty_address;

void BSFixedString_ctor_char(void* object, const char* text);
void atexit_atonexit(void* target);
bool GameScript_CustomEventHandler_DumpInformationToLogImpl(void* object, bool flag, void* arg2, void* arg3, Object* name, void* arg4);

bool GameScript_CustomEventHandler_DumpPersistenceInformationToLog(void* object, void* apLinePrefix, void* aObject, void* arLogger)
{
    uint32_t flags = BSFixedString_QEmptyString_local_static_guard;
    Object* name = &BSFixedString_QEmptyString_empty;

    if ((flags & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = flags | 1;
        BSFixedString_ctor_char(name, "");
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty_address);
    }

    return GameScript_CustomEventHandler_DumpInformationToLogImpl(object, true, apLinePrefix, aObject, name, arLogger);
}
}   // namespace ns_GameScript_CustomEventHandler_DumpPersistenceInformationToLog

// @f4 0x1413139b0  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:744
namespace ns_GameScript_CustomEventHandler_DumpEventInformationToLog {
void GameScript_CustomEventHandler_DumpInformationToLogImpl(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void GameScript_CustomEventHandler_DumpEventInformationToLog(unsigned __int64 auiArg0, unsigned __int64 apLinePrefix, unsigned __int64 aObject, unsigned __int64 aScriptName, unsigned __int64 arLogger)
{
	GameScript_CustomEventHandler_DumpInformationToLogImpl(auiArg0, 0, apLinePrefix, aObject, aScriptName, arLogger);
}
}   // namespace ns_GameScript_CustomEventHandler_DumpEventInformationToLog

// @f4 0x1413139e0  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:756
namespace ns_GameScript_CustomEventHandler_DumpInformationToLogImpl {
// src: modding community (BSFixedString)
class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString() throw();

    const char* pData;
};

// src: PC_PDB_2019 (FixedLengthMemoryManagementPol: the characters live inside the string object)


namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

void BSScript_ICachedErrorMessage_ctor(void* apMessage) throw();   // BSScript::ICachedErrorMessage::ICachedErrorMessage
void BSScript_ICachedErrorMessage_dtor(void* apMessage) throw();   // BSScript::ICachedErrorMessage::~ICachedErrorMessage

namespace BSScript
{
    class Object;

    // src: RTTI (BSScript::ICachedErrorMessage, modelled with its vtable pointer as a field)
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage(const void* apVftable)
        {
            BSScript_ICachedErrorMessage_ctor(this);
            vftable = apVftable;
        }
        ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

        const void* vftable;   // 00
    };

    namespace Internal
    {
        class CustomEventRelay;

        // src: RTTI (BSScript::Internal::CachedErrorMessageImpl<lambda> vtable for the handler's header line)
        extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_56f6ce5b_vftable[];

        // src: RTTI (BSScript::Internal::CachedErrorMessageImpl<F>: formats the message lazily through F)
        template <class F>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(const F& arFunctor) : ICachedErrorMessage(BSScript_Internal_CachedErrorMessageImpl_lambda_56f6ce5b_vftable), rFunctor(arFunctor) {}

            const F& rFunctor;          // 08
            BSFixedString kMessage;     // 10
        };
    }

    // src: PC_PDB_2019 (BSScript::ErrorLogger)
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };

        template <class F>
        void PostError(const F& arFunctor, Severity aeSeverity)
        {
            PostCachedError(Internal::CachedErrorMessageImpl<F>(arFunctor), aeSeverity);
        }

    private:
        void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity) throw();
    };
}

namespace GameScript
{
    namespace Internal
    {
        class CustomEventRelay;
    }

    // src: PC_PDB_2019 (BSTHashMap<BSTSmartPointer<Object>, BSTSmartPointer<CustomEventRelay>> entry)
    struct CustomEventRelayEntry
    {
        BSScript::Object* Key;                  // 00 key
        Internal::CustomEventRelay* Value;         // 08 value
        CustomEventRelayEntry* pNext;               // 10 chain link, null when the slot is free
    };

    // src: PC_PDB_2019 (BSTHashMap<..., BSTDefaultScatterTable>; only the parts used here)
    struct CustomEventRelayMap
    {
        uint32_t pad00[3];
        uint32_t uiSize;                        // 0c
        char pad10[0x28 - 0x10];
        CustomEventRelayEntry* pTable;            // 28

        CustomEventRelayEntry* End() const { return pTable ? pTable + uiSize : 0; }
    };

    // Reasoned: the header line's message lambda (captures the line prefix).
    struct HeaderMessage
    {
        const char* pLinePrefix;
    };

    // Reasoned: the per-relay lambda's captures.
    struct RelayDumper
    {
        bool aIncludePersistenceInfo;               // 00
        unsigned __int64 aObject;                  // 08
        const BSFixedString& aScriptName;           // 10
        BSScript::ErrorLogger& arLogger;             // 18
        BSStringT<char, 64, FixedLengthMemoryManagementPol>& indentedPrefix;   // 20
    };

    // src: PC_PDB_2019 (GameScript::CustomEventHandler; only the parts used here)
    class CustomEventHandler
    {
    public:
        char pad00[0x18];
        BSSpinLock CustomEventLock;                 // 18
        CustomEventRelayMap CustomEventRelays;      // 20

    private:
        void DumpInformationToLogImpl(bool aIncludePersistenceInfo, const char* apLinePrefix, unsigned __int64 aObject,
                                      const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
    };
}

// <lambda_f2366b676a57d018914eecf0c87ae936>::operator(): logs one relay.
BSContainer::ForEachResult BGSGameScriptCustomEventHandler_lambda_f2366b67_operator_call(const GameScript::RelayDumper* apDumper, BSScript::Object* const& arpObject,
                                         GameScript::Internal::CustomEventRelay* const& arpRelay) throw();

// "%s\t": the indented line prefix.

// src: PC_PDB_2019 0x1413139e0 (Game/Script/EventHandlers/BGSGameScriptCustomEventHandler.cpp)
// Logs a header line, then every custom event relay of the given object.
void GameScript::CustomEventHandler::DumpInformationToLogImpl(bool aIncludePersistenceInfo, const char* apLinePrefix,
                                                              unsigned __int64 aObject, const BSFixedString& aScriptName,
                                                              BSScript::ErrorLogger& arLogger) const
{
    BSStringT<char, 64, FixedLengthMemoryManagementPol> indentedPrefix;
    indentedPrefix.SPrintF("%s\t", apLinePrefix);
    HeaderMessage kHeader = { apLinePrefix };
    arLogger.PostError(kHeader, BSScript::ErrorLogger::kInfo);

    BSAutoLock<BSSpinLock> kLock(const_cast<BSSpinLock&>(CustomEventLock));
    RelayDumper kDumper = { aIncludePersistenceInfo, aObject, aScriptName, arLogger, indentedPrefix };
    CustomEventRelayEntry* pEntries = CustomEventRelays.pTable;
    CustomEventRelayEntry* pEntry = 0;
    CustomEventRelayEntry* pScanEnd = 0;
    if (pEntries)
    {
        pEntry = pEntries;
        pScanEnd = pEntries + CustomEventRelays.uiSize;
        bool bFound = false;
        while (!bFound && pEntry < pScanEnd)
        {
            if (pEntry->pNext)
                bFound = true;
            else
                ++pEntry;
        }
    }
    CustomEventRelayEntry* pEnd = CustomEventRelays.End();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    while (pEntry != pEnd && eResult == BSContainer::kContinue)
    {
        eResult = BGSGameScriptCustomEventHandler_lambda_f2366b67_operator_call(&kDumper, pEntry->Key, pEntry->Value);
        do
            ++pEntry;
        while (pEntry < pScanEnd && !pEntry->pNext);
    }
}
}   // namespace ns_GameScript_CustomEventHandler_DumpInformationToLogImpl

// @f4 0x141313b80  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:91
namespace ns_GameScript_Internal_CustomEventRelay_CustomEventToFunctionName {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string) throw();

    const char* pData;
};


struct BSStaticStringT_1024
{
    char pMemberString[0x400];     // 0x000
    char* pString;          // 0x400
    uint32_t length;        // 0x408
};

const char* BSFixedString_QString(void* name);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(BSStaticStringT_1024* out, const char* format, const char* arg);

void GameScript_Internal_CustomEventRelay_CustomEventToFunctionName(void* asEventName, BSFixedString* arsFunctionName)
{
    BSStaticStringT_1024 sbuffer;
    sbuffer.pString = 0;
    sbuffer.length = 0;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&sbuffer, "::remote_%s", BSFixedString_QString(asEventName));
    *arsFunctionName = sbuffer.pString ? sbuffer.pString : "";
}
}   // namespace ns_GameScript_Internal_CustomEventRelay_CustomEventToFunctionName

// @f4 0x141313f10  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:132
namespace ns_GameScript_Internal_CustomEventRelay_RemoveAllRelays {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x10.  src: reasoned name
struct CustomEventRelay {
    char unknown000[0x10];
    Member member;

    void GameScript_Internal_CustomEventRelay_RemoveAllRelays(Arg* arg);
};

void BSTScatterTableBase_ConditionalRemoveImpl_CustomEventTargets(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void CustomEventRelay::GameScript_Internal_CustomEventRelay_RemoveAllRelays(Arg* apDestObj)
{
    Arg* copy = apDestObj;
    BSTScatterTableBase_ConditionalRemoveImpl_CustomEventTargets(&member, &copy);
}
}   // namespace ns_GameScript_Internal_CustomEventRelay_RemoveAllRelays

// @f4 0x141314120  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:220
namespace ns_GameScript_Internal_CustomEventRelay_PreSave {
extern "C" void BSScript_Internal_WritableStringTable_AddToStringTable(void* a, void* b);

struct Entry {
    uint64_t key;
    uint64_t value;
    Entry* next;
};

struct TableIterator {
    Entry* cur;
    Entry* end;

    TableIterator(Entry* c, Entry* e) : cur(c), end(e) {}

    TableIterator& operator++() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
        return *this;
    }

    bool operator!=(const TableIterator& rhs) const {
        return cur != rhs.cur;
    }
};

struct GameScript_Internal_CustomEventRelay {
    uint32_t pad0[5];
    uint32_t EventsMap_uiSize;
    uint32_t pad18[6];
    Entry* EventsMap_pTable;

    TableIterator begin() const {
        TableIterator it(0, 0);
        if (EventsMap_pTable) {
            it.cur = EventsMap_pTable;
            it.end = EventsMap_pTable + EventsMap_uiSize;
            while (it.cur < it.end ? !it.cur->next : false) {
                ++it.cur;
            }
        }
        return it;
    }

    TableIterator end() const {
        if (!EventsMap_pTable) {
            return TableIterator(0, 0);
        }
        Entry* last = EventsMap_pTable + EventsMap_uiSize;
        return TableIterator(last, last);
    }
};

struct IVMSaveLoadInterface;

struct SaveLoadInterfaceVtbl {
    uint64_t pad[0xa0 / 8];
    void* (*getScriptObject)(IVMSaveLoadInterface* self);
};

struct IVMSaveLoadInterface {
    SaveLoadInterfaceVtbl* vtbl;
};

struct CustomEventRelay {
    GameScript_Internal_CustomEventRelay events;
    void PreSave(IVMSaveLoadInterface* arSaveLoadInterface) const;
};

void CustomEventRelay::PreSave(IVMSaveLoadInterface* arSaveLoadInterface) const
{
    TableIterator it = events.begin();
    TableIterator last = events.end();
    while (it != last) {
        SaveLoadInterfaceVtbl* vtbl = arSaveLoadInterface->vtbl;
        void* scriptObject = vtbl->getScriptObject(arSaveLoadInterface);
        BSScript_Internal_WritableStringTable_AddToStringTable(scriptObject, it.cur);
        ++it;
    }
}
}   // namespace ns_GameScript_Internal_CustomEventRelay_PreSave

// @f4 0x1413141d0  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:252
namespace ns_GameScript_Internal_CustomEventRelay_Save {
namespace BSStorageDefs {
enum ErrorCode { kSuccess = 0 };
struct StreamBuffer {
  uint64_t  Capacity;
  void *Buffer;
  char *pHead;
};
} // namespace BSStorageDefs
class BSStorage {
public:
  virtual ~BSStorage();
  virtual void FUN_vslot1();
  virtual void FUN_vslot2();
  virtual void FUN_vslot3();
  virtual void FUN_vslot4();
  virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiSize, const void *apData);

  BSStorageDefs::ErrorCode WriteData(unsigned __int64 auiSize, const void *apData) {
    BSStorageDefs::ErrorCode eResult;
    if (UseStreamBuffer && upStreamBuffer) {
      eResult = PrepareStreamBuffer(auiSize);
      if (eResult == BSStorageDefs::kSuccess) {
        BSStorageDefs::StreamBuffer *pBuffer = upStreamBuffer;
        *reinterpret_cast<unsigned int *>(pBuffer->pHead) = *static_cast<const unsigned int *>(apData);
        pBuffer->pHead += auiSize;
      }
    } else {
      eResult = Write(auiSize, apData);
    }
    return eResult;
  }

protected:
  BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
  BSIntrusiveRefCounted kRefCount;
  BSStorageDefs::StreamBuffer *upStreamBuffer;
  bool UseStreamBuffer;
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pPtr;
};
namespace BSScript {
class Object;
class IVirtualMachine;
class IVMSaveLoadInterface {
public:
  virtual ~IVMSaveLoadInterface();
};
} // namespace BSScript

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}
template <class Key, class Value> struct BSTScatterTableEntry {
  Key kKey;
  Value kValue;
  BSTScatterTableEntry *pNext;
};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Key, class Value> class BSTScatterTable {
public:
  typedef BSTScatterTableEntry<Key, Value> entry_type;
  class const_iterator {
  public:
    const_iterator(entry_type *apData, unsigned int auiCapacity) : pEntry(0), pEnd(0) {
      if (apData) {
        pEntry = apData;
        pEnd = apData + auiCapacity;
        while (!Done())
          ++pEntry;
      }
    }
    bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
    const_iterator &operator++() {
      do {
        ++pEntry;
      } while (pEntry < pEnd && !pEntry->pNext);
      return *this;
    }
    bool operator!=(const const_iterator &rhs) const { return pEntry != rhs.pEntry; }
    // The end position.
    const_iterator(entry_type *apEntry) : pEntry(apEntry), pEnd(apEntry) {}
    entry_type *pEntry;
    entry_type *pEnd;
  };
  template <class F> __forceinline void ForEach(F &arFunctor) const {
    const_iterator it = begin();
    const_iterator itEnd = end();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
      eResult = arFunctor(it.pEntry->kKey, it.pEntry->kValue);
  }
  const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
  const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
  unsigned int QSize() const { return uiCapacity - uiFree; }

  unsigned int uiPad00;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  entry_type *pSentinel;
  unsigned __int64 uiAllocatorPad;
  entry_type *pEntries;
};
template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTable<Key, Value> {};

namespace GameScript {
namespace Internal {
// The map's value type (`anonymous namespace'::CustomEventTargets in the game).
class CustomEventTargets;
class CustomEventRelay : public BSIntrusiveRefCounted {
public:
  // The Save lambda's captures; its call operator is out of line (a lambda type cannot be named here).
  struct SaveEventFunctor {
    BSContainer::ForEachResult BGSGameScriptCustomEventHandler_lambda_1605deb1_operator_call(const BSFixedString &arEventName,
                                             const BSTSmartPointer<CustomEventTargets> &arspTargets) const;
    BSContainer::ForEachResult operator()(const BSFixedString &arEventName, const BSTSmartPointer<CustomEventTargets> &arspTargets) const {
      return BGSGameScriptCustomEventHandler_lambda_1605deb1_operator_call(arEventName, arspTargets);
    }
    bool *pbResult;
    const BSScript::IVMSaveLoadInterface *pSaveLoadInterface;
    BSStorage *pStorage;
  };

  bool Save(BSStorage &arStorage, const BSScript::IVMSaveLoadInterface &aSaveLoadInterface) const;

  BSTHashMap<BSFixedString, BSTSmartPointer<CustomEventTargets> > EventsMap;
};

// src: PC_PDB_2019 0x1413141d0
bool CustomEventRelay::Save(BSStorage &arStorage, const BSScript::IVMSaveLoadInterface &aSaveLoadInterface) const {
  unsigned int uiCount = EventsMap.QSize();
  bool bretVal = arStorage.WriteData(4, &uiCount) == BSStorageDefs::kSuccess;
  if (bretVal) {
    SaveEventFunctor saveRelayFunctor = {&bretVal, &aSaveLoadInterface, &arStorage};
    EventsMap.ForEach(saveRelayFunctor);
  }
  return bretVal;
}
} // namespace Internal
} // namespace GameScript
}   // namespace ns_GameScript_Internal_CustomEventRelay_Save

// @f4 0x141314310  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:319
namespace ns_GameScript_Internal_CustomEventRelay_SaveEmpty {
struct StreamBuffer
{
    uint8_t unknown000[0x10];
    int* pHead;
};

class BSStorage
{
public:
    virtual void unknown000();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual int Write(int count, int* value);

    uint8_t unknown008Bytes[0x8];
    StreamBuffer* upStreamBuffer;
    uint8_t UseStreamBuffer;
};

int BSStorage_PrepareStreamBuffer(BSStorage* object, int count);

bool GameScript_Internal_CustomEventRelay_SaveEmpty(BSStorage& arStorage)
{
    int value = 0;
    if (arStorage.UseStreamBuffer == 0 || arStorage.upStreamBuffer == 0)
        return arStorage.Write(4, &value) == 0;

    int result = BSStorage_PrepareStreamBuffer(&arStorage, 4);
    if (result == 0)
    {
        StreamBuffer* buffer = arStorage.upStreamBuffer;
        *buffer->pHead = value;
        ++buffer->pHead;
    }
    return result == 0;
}
}   // namespace ns_GameScript_Internal_CustomEventRelay_SaveEmpty

// @f4 0x141314b10  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:400
void BSTScatterTableBase_ForEachImpl_lambda_d3568c71(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_Internal_CustomEventRelay_DumpReceiversToLog(char* self, char* apLinePrefix, char* arLogger)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f0 = apLinePrefix;
    out1.f8 = arLogger;
    BSTScatterTableBase_ForEachImpl_lambda_d3568c71((self + 0x10), &out1);
}

// @f4 0x141314b40  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:435
namespace ns_GameScript_Internal_CustomEventRelay_DumpEventInformationToLog {
struct Params {
    uint64_t apLinePrefix;
    uint64_t aspSender;
    uint64_t aTargetObj;
    uint64_t aScriptName;
    uint64_t arLogger;
};

int BGSGameScriptCustomEventHandler_lambda_c1605bc3_operator_call(Params* p, uint64_t* key, uint64_t* value);

struct Entry {
    uint64_t key;
    uint64_t value;
    Entry* next;
};

struct TableIterator {
    Entry* cur;
    Entry* end;

    TableIterator(Entry* c, Entry* e) : cur(c), end(e) {}

    TableIterator& operator++() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
        return *this;
    }

    bool operator!=(const TableIterator& rhs) const {
        return cur != rhs.cur;
    }
};

struct CustomEventRelay {
    uint32_t pad0[5];
    uint32_t capacity;
    uint32_t pad18[6];
    Entry* entries;

    TableIterator begin() const {
        TableIterator it(0, 0);
        if (entries) {
            it.cur = entries;
            it.end = entries + capacity;
            while (it.cur < it.end ? !it.cur->next : false) {
                ++it.cur;
            }
        }
        return it;
    }

    TableIterator end() const {
        if (!entries) {
            return TableIterator(0, 0);
        }
        Entry* last = entries + capacity;
        return TableIterator(last, last);
    }
    int DumpEventInformationToLog(uint64_t a, uint64_t b, uint64_t c, uint64_t d, uint64_t e);
};

int CustomEventRelay::DumpEventInformationToLog(uint64_t apLinePrefix, uint64_t aspSender, uint64_t aTargetObj, uint64_t aScriptName, uint64_t arLogger)
{
    Params p;
    p.apLinePrefix = apLinePrefix;
    p.aspSender = aspSender;
    p.aTargetObj = aTargetObj;
    p.aScriptName = aScriptName;
    p.arLogger = arLogger;

    TableIterator it = begin();
    TableIterator last = end();
    int result = 1;
    while (it != last && result == 1) {
        result = BGSGameScriptCustomEventHandler_lambda_c1605bc3_operator_call(&p, &it.cur->key, &it.cur->value);
        ++it;
    }
    return result;
}
}   // namespace ns_GameScript_Internal_CustomEventRelay_DumpEventInformationToLog

// @f4 0x141314c20  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:134
namespace ns_BGSGameScriptCustomEventHandler_lambda_285bdf1b_operator_call {
// src: reasoned name. Visitor step adding a pointer key to a hash set (BSTScatterTable-style: hash = CRC-32 of the
// pointer): done at once when there is no set; otherwise inserts the key and reports done when the table's size
// (capacity - free count) is zero. Always continues.

struct KeyObject;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const KeyObject* key, uint32_t seed);   // BSCRC32 of a pointer

struct PointerSetTable
{
    uint32_t unk00;
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08

    uint32_t size() const { return capacity - freeCount; }
    char unk0c[0x20 - 0x0c];
    void* entries;        // 20
};

bool BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy(PointerSetTable* table, void* entries, uint32_t hash, KeyObject* const* key, char* inserted);

struct PointerSet
{
    char unk00[0x10];
    PointerSetTable table;   // 10
};

struct AddKeyToSetFunctor
{
    KeyObject* const* apDestObj;

    int operator()(void* unused, PointerSet*& set, bool& done) const;
};

int AddKeyToSetFunctor::operator()(void* unused, PointerSet*& set, bool& done) const
{
    done = set == 0;
    if (!done) {
        KeyObject* const* k = apDestObj;
        PointerSet* s = set;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, *k, 0);
        char inserted;
        BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy(&s->table, s->table.entries, hash, k, &inserted);
        done = set->table.size() == 0;
    }
    return 1;
}
}   // namespace ns_BGSGameScriptCustomEventHandler_lambda_285bdf1b_operator_call

// @f4 0x1413150e0  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:197
namespace ns_BGSGameScriptCustomEventHandler_lambda_b71d28fc_operator_call {
namespace BSScript {

struct Object {};
struct ObjectTypeInfo {};
struct IVirtualMachine {};

template <class T>
struct SmartPtr {
    T* ptr;
};

struct Variable {
    union {
        uint64_t all;
        uint32_t type;
    };
    uint64_t value;

    Variable() { all = 0; type = 0; value = 0; }
};

} // namespace BSScript

struct ScrapVarArray {
    uint64_t unk0;
    BSScript::Variable* data;
    uint32_t capacity;
    uint32_t size;
};

struct LambdaCtx {
    BSScript::SmartPtr<BSScript::Object>* pcastedEventSource;
    BSScript::SmartPtr<BSScript::ObjectTypeInfo>* prootType;
    ScrapVarArray* aArgsA;
    BSScript::IVirtualMachine* arVM;
};

bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(ScrapVarArray* array, unsigned int newSize);
void BSScript_Variable_FromObject_ObjectTypeInfo(BSScript::Variable* var, const BSScript::SmartPtr<BSScript::Object>* obj,
                   const BSScript::SmartPtr<BSScript::ObjectTypeInfo>* ti);
void BSScript_ArrayWrapper_ReplaceArray(BSScript::Variable* var, const ScrapVarArray* array, BSScript::IVirtualMachine* vm);
void BSScript_Variable_Assign(BSScript::Variable* var, const BSScript::Variable* src);
void BSScript_Variable_Cleanup(BSScript::Variable* var);

// src: PC_PDB_2019 0x1413150e0
bool BGSGameScriptCustomEventHandler_lambda_b71d28fc_operator_call(LambdaCtx* ctx, ScrapVarArray* arArgs)
{
    bool bretVal = ctx->pcastedEventSource->ptr != nullptr;
    if (bretVal) {
        BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arArgs, 2);

        BSScript::Variable sourceObj;
        BSScript_Variable_FromObject_ObjectTypeInfo(&sourceObj, ctx->pcastedEventSource, ctx->prootType);
        BSScript_Variable_Assign(&arArgs->data[0], &sourceObj);

        BSScript::Variable v2;
        BSScript_ArrayWrapper_ReplaceArray(&v2, ctx->aArgsA, ctx->arVM);

        BSScript::Variable v3;
        BSScript_Variable_Assign(&v3, &v2);
        BSScript_Variable_Cleanup(&v2);

        BSScript::Variable* elems = arArgs->data;
        union { uint64_t u; } t;
        t.u = v3.all;
        v3.all = elems[1].all;
        elems[1].all = t.u;
        uint64_t* qa = &v3.value;
        uint64_t* qb = &elems[1].value;
        uint64_t u = *qa;
        *qa = *qb;
        *qb = u;
        BSScript_Variable_Cleanup(&v3);
        BSScript_Variable_Cleanup(&sourceObj);
    }
    return bretVal;
}
}   // namespace ns_BGSGameScriptCustomEventHandler_lambda_b71d28fc_operator_call

// @f4 0x141315200  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:222
namespace ns_BGSGameScriptCustomEventHandler_lambda_529dcc57_operator_call {
void BSScript_Internal_WritableStringTable_AddToStringTable(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSGameScriptCustomEventHandler_lambda_529dcc57_operator_call(char* self, char* asEventName)
{
    char* value1 = *reinterpret_cast<char**>(self);
    char* result3 = reinterpret_cast<char*>(&reinterpret_cast<BSScript::IVMSaveLoadInterface*>(value1)->GetWritableStringTable());
    BSScript_Internal_WritableStringTable_AddToStringTable(result3, asEventName);
    return BSContainer::Continue;
}
}   // namespace ns_BGSGameScriptCustomEventHandler_lambda_529dcc57_operator_call

// @f4 0x141315260  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:258
namespace ns_BGSGameScriptCustomEventHandler_lambda_1605deb1_operator_call {

namespace BSContainer
{
enum ForEachResult
{
    kForEachStop = 0,
    kForEachContinue = 1,
};
}

namespace BSStorageDefs
{
enum ErrorCode
{
    kSuccess = 0,
    kFailure = 1,
};

struct StreamBuffer
{
    unsigned __int64 Capacity;   // 0x00
    void* Buffer;               // 0x08
    unsigned __int8* pHead;      // 0x10
};
}

class BSStorage
{
public:
    virtual ~BSStorage();                                                                             // 0x00
    virtual unsigned __int64 GetSize();                                                               // 0x08
    virtual unsigned __int64 GetPosition();                                                           // 0x10
    virtual BSStorageDefs::ErrorCode Seek();                                                          // 0x18
    virtual BSStorageDefs::ErrorCode Read();                                                          // 0x20
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 a_size, const unsigned __int8* ap_data);  // 0x28

    template <class T>
    BSStorageDefs::ErrorCode Write(T a_value)
    {
        if (UseStreamBuffer && upStreamBuffer)
        {
            BSStorageDefs::ErrorCode eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::kSuccess)
            {
                BSStorageDefs::StreamBuffer* pStreamBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pStreamBuffer->pHead) = a_value;
                pStreamBuffer->pHead += sizeof(T);
                return BSStorageDefs::kSuccess;
            }
            return eResult;
        }
        return Write(sizeof(T), reinterpret_cast<const unsigned __int8*>(&a_value));
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 a_size);

public:
    unsigned int uiRefCount;                      // 0x08
    unsigned int uiUnk0C;                         // 0x0C
    BSStorageDefs::StreamBuffer* upStreamBuffer;  // 0x10
    bool UseStreamBuffer;                         // 0x18
};

// The unit's out-of-line instantiation of the write template.
template <>
BSStorageDefs::ErrorCode BSStorage::Write<unsigned int>(unsigned int a_value);

namespace BSScript
{
namespace Internal
{
class WritableStringTable
{
public:
    bool WriteString(BSStorage& arStorage, const BSFixedString& arName) const;
};
}
}

// src: PDB 1.10.155
class IVMSaveLoadInterface
{
public:
    virtual void Dtor();                                      // 0x00
    virtual bool SaveGame();                                  // 0x08
    virtual bool LoadGame();                                  // 0x10
    virtual void MarkSaveInvalid();                           // 0x18
    virtual unsigned __int16 GetSaveGameVersion();            // 0x20
    virtual void CleanupSave();                               // 0x28
    virtual void CleanupLoad();                               // 0x30
    virtual void DropAllRunningData();                        // 0x38
    virtual unsigned __int64 GetSaveHandleForObject();        // 0x40
    virtual void SetSaveHandleForObject();                    // 0x48
    virtual bool GetObjectBySaveHandle();                     // 0x50
    virtual bool GetObjectBySaveHandle_2();                   // 0x58
    virtual unsigned __int64 GetSaveHandleForStruct();        // 0x60
    virtual void SetSaveHandleForStruct();                    // 0x68
    virtual bool GetStructBySaveHandle();                     // 0x70
    virtual unsigned __int64 GetSaveHandleForArray();         // 0x78
    virtual void SetSaveHandleForArray();                     // 0x80
    virtual bool GetArrayBySaveHandle();                      // 0x88
    virtual bool GetStackByID();                              // 0x90
    virtual const BSScript::Internal::WritableStringTable* GetWritableStringTable();  // 0x98
};

struct TargetEntry
{
    void* pValue;                            // 0x00
    TargetEntry* pNext;            // 0x08
};

struct TargetIterator
{
    TargetEntry* pCurr;
    TargetEntry* pEnd;

    TargetEntry* operator*() const { return pCurr; }

    TargetIterator& operator++()
    {
        do
            ++pCurr;
        while (pCurr < pEnd && !pCurr->pNext);
        return *this;
    }

    bool operator!=(const TargetIterator& arOther) const { return pCurr != arOther.pCurr; }
};

struct SaveTargetFunctor
{
    bool* bretVal;                                   // 0x00
    BSStorage* pStorage;                              // 0x08
    IVMSaveLoadInterface* aSaveLoadInterface;         // 0x10

    BSContainer::ForEachResult operator()(TargetEntry* apEntry) const;
};

BSContainer::ForEachResult BGSGameScriptCustomEventHandler_lambda_28cbda7f_operator_call(const SaveTargetFunctor* apFunctor, TargetEntry* apEntry);

inline BSContainer::ForEachResult SaveTargetFunctor::operator()(TargetEntry* apEntry) const
{
    return BGSGameScriptCustomEventHandler_lambda_28cbda7f_operator_call(this, apEntry);
}

// src: PDB 1.10.155 (CustomEventTargets, field layout of its target set)
struct EventTargets
{
    unsigned __int64 unk00;                  // 0x00
    unsigned __int64 unk08;                  // 0x08
    unsigned int unk10;                      // 0x10
    unsigned int uiSize;                     // 0x14
    unsigned int uiFree;                     // 0x18
    unsigned int unk1c;                      // 0x1C
    unsigned __int64 unk20;                  // 0x20
    unsigned __int64 unk28;                  // 0x28
    TargetEntry* pTable;           // 0x30

    TargetIterator begin() const
    {
        TargetIterator it;
        it.pCurr = 0;
        it.pEnd = 0;
        if (pTable)
        {
            it.pCurr = pTable;
            it.pEnd = it.pCurr + uiSize;
            bool bOccupied = false;
            while (!bOccupied && it.pCurr < it.pEnd)
            {
                if (it.pCurr->pNext)
                    bOccupied = true;
                else
                    ++it.pCurr;
            }
        }
        return it;
    }

    TargetIterator end() const
    {
        TargetIterator it;
        it.pCurr = pTable ? pTable + uiSize : 0;
        it.pEnd = 0;
        return it;
    }
};

struct EventTargetsPtr
{
    EventTargets* pPtr;
};

// src: PC_PDB_2019 0x141315260
class SaveEventFunctor
{
public:
    BSContainer::ForEachResult operator()(const BSFixedString& asEventName, const EventTargetsPtr& apTargetList) const;

    bool* bretVal;                            // 0x00
    IVMSaveLoadInterface* aSaveLoadInterface;  // 0x08
    BSStorage* pStorage;                       // 0x10
};

BSContainer::ForEachResult SaveEventFunctor::operator()(const BSFixedString& asEventName, const EventTargetsPtr& apTargetList) const
{
    *bretVal = *bretVal &&
        aSaveLoadInterface->GetWritableStringTable()->WriteString(*pStorage, asEventName);

    if (apTargetList.pPtr)
    {
        *bretVal = *bretVal &&
            pStorage->Write<unsigned int>(apTargetList.pPtr->uiSize - apTargetList.pPtr->uiFree) == BSStorageDefs::kSuccess;

        SaveTargetFunctor saveTargetFunctor;
        saveTargetFunctor.bretVal = bretVal;
        saveTargetFunctor.pStorage = pStorage;
        saveTargetFunctor.aSaveLoadInterface = aSaveLoadInterface;

        BSContainer::ForEachResult eResult = BSContainer::kForEachContinue;
        for (TargetIterator it = apTargetList.pPtr->begin(), itEnd = apTargetList.pPtr->end();
            it != itEnd; ++it)
        {
            if (eResult != BSContainer::kForEachContinue)
                break;
            eResult = saveTargetFunctor(*it);
        }
    }
    else
    {
        *bretVal = *bretVal && (pStorage->Write(0) == BSStorageDefs::kSuccess);
    }

    return *bretVal ? BSContainer::kForEachContinue : BSContainer::kForEachStop;
}
}   // namespace ns_BGSGameScriptCustomEventHandler_lambda_1605deb1_operator_call

// @f4 0x141315440  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:265
namespace ns_BGSGameScriptCustomEventHandler_lambda_28cbda7f_operator_call {
struct IVMSaveLoadInterface {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual __int64 GetSaveHandleForObject(__int64);
};

int BSStorage_PrepareStreamBuffer(__int64, int);

int BGSGameScriptCustomEventHandler_lambda_28cbda7f_operator_call(__int64 self, __int64 apObj)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1014;
    __int64 v1023;
    __int64 v_lh0;
    unsigned int v1024;
    __int64 v1025;
    unsigned int prepareStreamBuffer;
    __int64 v1039;
    __int64 v1040;
    __int64 v1041;
    unsigned int v1042;
    __int64 v1043;
    __int64 v1044;
    unsigned int v1045;
    __int64 v1046;
    unsigned int v1051;
    __int64 v1060;
    __int64 v1062;
    unsigned int v1063;
    unsigned int v1064;
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(self))));
    v1005 = (unsigned int)((unsigned int)0);
    v1006 = (__int64)((__int64)(self));
    if ((unsigned char)*(unsigned char*)((char*)(v1004)) != (unsigned char)(v1005)) {
        v1007 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 16));
        v1008 = (__int64)(*(__int64*)((char*)((__int64)(apObj))));
        v1009 = (__int64)(*(__int64*)((char*)(v1007)));
        v1014 = (__int64)((IVMSaveLoadInterface*)(v1007))->GetSaveHandleForObject((__int64)(v1008));
        v1023 = (__int64)(*(__int64*)((char*)(v1006) + 8));
        v_lh0 = (__int64)(v1014);
        if ((unsigned char)*(unsigned char*)((char*)(v1023) + 24) != (unsigned char)(v1005)) {
            if ((__int64)*(__int64*)((char*)(v1023) + 16) != v1005) {
                v1024 = (unsigned int)((unsigned int)(v1005) + (unsigned int)8);
                v1025 = (__int64)(v1023);
                prepareStreamBuffer = (int)BSStorage_PrepareStreamBuffer((__int64)(v1025), (int)((int)(v1024)));
                if (prepareStreamBuffer != (unsigned int)0) goto LocalL;
                v1039 = (__int64)(*(__int64*)((char*)(v1023) + 16));
                v1040 = (__int64)(v_lh0);
                v1041 = (__int64)(*(__int64*)((char*)(v1039) + 16));
                *(__int64*)((char*)(v1041)) = (__int64)(v1040);
                *(__int64*)((char*)(v1039) + 16) += (__int64)8;
                v1042 = (unsigned int)((unsigned int)(v1005) + (unsigned int)1);
                goto LCopy;
            }
        }
        v1043 = (__int64)(*(__int64*)((char*)(v1023)));
        v1044 = (__int64)((__int64)&v_lh0);
        v1045 = (unsigned int)((int)8);
        v1046 = (__int64)(v1023);
        v1051 = (int)((int (*)(__int64, int, __int64))(*(__int64*)((char*)(v1043) + 40)))((__int64)(v1046), (int)((int)(v1045)), (__int64)(v1044));
        if (v1051 == (unsigned int)0) {
            std::atomic_signal_fence(std::memory_order_seq_cst); v1042 = (unsigned int)((int)1);
            goto LCopy;
        }
    }
    LocalL:;
    v1042 = (unsigned int)((unsigned int)(v1005));
    LCopy:;
    v1060 = (__int64)(*(__int64*)((char*)(v1006)));
    *(unsigned char*)((char*)(v1060)) = (unsigned char)((unsigned char)(v1042));
    v1062 = (__int64)(*(__int64*)((char*)(v1006)));
    v1063 = (unsigned int)((unsigned char)*(unsigned char*)((char*)(v1062)) != (unsigned char)(v1005));
    v1064 = (unsigned int)(v1063);
    return (int)((int)(v1064));
}
}   // namespace ns_BGSGameScriptCustomEventHandler_lambda_28cbda7f_operator_call

// @f4 0x141315500  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:362
namespace ns_BGSGameScriptCustomEventHandler_lambda_a57a479d_operator_call {
extern "C" {
    void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* buf, const char* fmt, void* arg);
    void BSFixedString_operator_shl(void* dst, const char* s);
}

struct BSStaticStringT_1024 {
    char pMemberString[0x400];
    const char* pString;
    uint32_t f408;
    BSStaticStringT_1024() : pString(0), f408(0) {}
    const char* CStr() const { return pString ? pString : ""; }
};

// Formats the object tag string into a stack buffer and assigns the destination string.
// src: reasoned name
void FormatLabel(void*** a, void* arsError) {
    BSStaticStringT_1024 sbuffer;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&sbuffer, "Object save handle 0x%016I64X doesn't exist, custom event relay target will be dropped", **a);
    BSFixedString_operator_shl(arsError, sbuffer.CStr());
}
}   // namespace ns_BGSGameScriptCustomEventHandler_lambda_a57a479d_operator_call

// @f4 0x141315580  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:402
namespace ns_BGSGameScriptCustomEventHandler_lambda_d3568c71_operator_call {
uint64_t BSTScatterTableBase_ForEachImpl_lambda_6a5e608e(uint64_t, uint64_t, uint64_t, uint64_t);

uint32_t BGSGameScriptCustomEventHandler_lambda_d3568c71_operator_call(uint64_t self, uint64_t aEventName, uint64_t aspTargets)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(aspTargets);
    if (value1 == 0) {
        return BSContainer::Continue;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    localState1.value3 = aEventName;
    localState1.value1 = value2;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    localState1.value2 = value5;
    localState2 = reinterpret_cast<uintptr_t>(&localState1);
    BSTScatterTableBase_ForEachImpl_lambda_6a5e608e((value1 + 16), reinterpret_cast<uintptr_t>(&localState2), aspTargets, self);
    return BSContainer::Continue;
}
}   // namespace ns_BGSGameScriptCustomEventHandler_lambda_d3568c71_operator_call

// @f4 0x1413155f0  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:406
namespace ns_BGSGameScriptCustomEventHandler_lambda_6a5e608e_operator_call {
// src: RTTI / symbols in the executable
extern "C" void BSScript_ICachedErrorMessage_ctor(void* self);
extern "C" void BSFixedString_ctor(void* self);
extern "C" void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, const void* error, uint32_t severity);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* self);
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_vftable[];

struct Copy
{
    uint64_t a, b, c;
};
struct CachedError
{
    void*    vptr;
    void*    data;
    uint64_t str;
};

int BGSGameScriptCustomEventHandler_lambda_6a5e608e_operator_call(const void* src, const void* aspTargetObj)
{
    if (!*(const void**)aspTargetObj)
        return BSContainer::Continue;
    void* logger = *(void**)((const char*)src + 8);
    Copy payload;
    payload.a = *(const uint64_t*)src;
    payload.b = *(const uint64_t*)((const char*)src + 0x10);
    payload.c = (uint64_t)aspTargetObj;
    CachedError err;
    BSScript_ICachedErrorMessage_ctor(&err);
    err.vptr = BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_vftable;
    err.data = &payload;
    BSFixedString_ctor(&err.str);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &err, BSScript::ErrorLogger::ERR_INFO);
    BSFixedString_dtor(&err.str);
    BSScript_ICachedErrorMessage_dtor(&err);
    return BSContainer::Continue;
}
}   // namespace ns_BGSGameScriptCustomEventHandler_lambda_6a5e608e_operator_call

// @f4 0x1413156a0  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:410
namespace ns_BGSGameScriptCustomEventHandler_lambda_d238acb2_operator_call {

class BSFixedString {
public:
    const char* QString() const;
    BSFixedString& operator=(const char* str);
};

namespace BSScript {
class Object {
public:
    void CastToString(char* buffer, uint32_t size, bool flag) const;
};
}

struct EventLambda {
    const char* apLinePrefix;
    BSFixedString* aEventName;
    BSScript::Object** aspTargetObj;
};

// src: PC_PDB_2019 0x1413156a0
void BGSGameScriptCustomEventHandler_lambda_d238acb2_operator_call(EventLambda* self, BSFixedString* arMessage)
{
    char targetName[0x400];
    (*self->aspTargetObj)->CastToString(targetName, 0x400, false);
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> buffer;
    buffer.SPrintF("%s%s listening for event %s", self->apLinePrefix, targetName, self->aEventName->QString());
    *arMessage = buffer.c_str();
}
}   // namespace ns_BGSGameScriptCustomEventHandler_lambda_d238acb2_operator_call

// @f4 0x141315770  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:437
namespace ns_BGSGameScriptCustomEventHandler_lambda_c1605bc3_operator_call {
enum ForEachResult {
    kAbort = 0,
    kContinue = 1
};

struct ScatterEntry {
    uint64_t value;
    ScatterEntry* next;
};

struct TargetScatterTable {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t TargetsSet_uiSize;
    uint64_t unk18;
    uint64_t TargetsSet_pTerminator;
    uint64_t unk28;
    ScatterEntry* TargetsSet_pTable;

    struct iterator {
        ScatterEntry* cur;
        ScatterEntry* end;

        iterator() : cur(0), end(0) {}

        void Start(ScatterEntry* apFirst, ScatterEntry* apLast) {
            cur = apFirst;
            end = apLast;
            bool bFound = false;
            while (!bFound && cur < end) {
                if (cur->next) {
                    bFound = true;
                } else {
                    ++cur;
                }
            }
        }

        iterator& operator++() {
            do {
                ++cur;
            } while (cur < end && !cur->next);
            return *this;
        }

        ScatterEntry& operator*() const {
            return *cur;
        }

        bool operator!=(const iterator& arOther) const {
            return cur != arOther.cur;
        }
    };

    iterator begin() {
        iterator it;
        if (TargetsSet_pTable) {
            it.Start(TargetsSet_pTable, TargetsSet_pTable + TargetsSet_uiSize);
        }
        return it;
    }

    iterator end() {
        iterator it;
        if (TargetsSet_pTable) {
            it.cur = TargetsSet_pTable + TargetsSet_uiSize;
            it.end = it.cur;
        }
        return it;
    }
};

struct InnerEventFunctor {
    void* apLinePrefix;
    void* aspSender;
    void* aTargetObj;
    void* aScriptName;
    void* arLogger;
    void* eventName;

    InnerEventFunctor(void* ap00, void* ap08, void* ap10, void* ap18, void* ap20, void* apEventName)
        : apLinePrefix(ap00), aspSender(ap08), aTargetObj(ap10), aScriptName(ap18), arLogger(ap20), eventName(apEventName) {}

    ForEachResult operator()(ScatterEntry& arEntry) const;
};

extern "C" ForEachResult BGSGameScriptCustomEventHandler_lambda_2e810bba_operator_call(const InnerEventFunctor* apFunctor, ScatterEntry* apEntry);

inline ForEachResult InnerEventFunctor::operator()(ScatterEntry& arEntry) const {
    return BGSGameScriptCustomEventHandler_lambda_2e810bba_operator_call(this, &arEntry);
}

struct lambda_c1605bc3cec6599c0d8359859eef75f5 {
    void* apLinePrefix;
    void* aspSender;
    void* aTargetObj;
    void* aScriptName;
    void* arLogger;

    ForEachResult operator()(void* aEventName, TargetScatterTable** aspTargets) const;
};

// src: PC_PDB_2019 0x141315770
ForEachResult lambda_c1605bc3cec6599c0d8359859eef75f5::operator()(void* aEventName, TargetScatterTable** aspTargets) const {
    TargetScatterTable* pTargets = *aspTargets;
    if (pTargets) {
        InnerEventFunctor functor(apLinePrefix, aspSender, aTargetObj, aScriptName, arLogger, aEventName);
        TargetScatterTable::iterator it = pTargets->begin();
        TargetScatterTable::iterator last = pTargets->end();
        ForEachResult eResult = kContinue;
        for (; it != last && eResult == kContinue; ++it) {
            eResult = functor(*it);
        }
    }
    return kContinue;
}
}   // namespace ns_BGSGameScriptCustomEventHandler_lambda_c1605bc3_operator_call

// @f4 0x1413158a0  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:441
namespace ns_BGSGameScriptCustomEventHandler_lambda_2e810bba_operator_call {
extern "C" const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_vftable[];

extern "C" void* BSScript_Object_GetHandle(void* value);
extern "C" int BSFixedString_QLength(void* target);
extern "C" bool BSScript_IsTypeOrParentType(void* target, void* value);
extern "C" void BSScript_ICachedErrorMessage_ctor(void* report);
extern "C" void BSFixedString_ctor(void* string);
extern "C" void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* target, void* report, void* reserved);
extern "C" void BSFixedString_dtor(void* string);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* report);

struct BSTSmartPointer_BSScript_Object {
    void* pPtr;
};

struct Context {
    void* apLinePrefix;
    void* aspSender;
    void* aTargetObj;
    void* aScriptName;
    void* arLogger;
    void* aEventName;
};

struct ErrorReport {
    const void* const* vtable;
    void* captured;
    void* stringData;
    void* first;
    void* second;
    void* third;
    void* fourth;
};

int BGSGameScriptCustomEventHandler_lambda_2e810bba_operator_call(Context* context, BSTSmartPointer_BSScript_Object* aspTargetObj)
{
    void* value = aspTargetObj->pPtr;
    if (value == 0)
        return BSContainer::Continue;

    if (BSScript_Object_GetHandle(value) != context->aTargetObj)
        return BSContainer::Continue;

    if (BSFixedString_QLength(context->aScriptName) != 0) {
        if (!BSScript_IsTypeOrParentType(context->aScriptName, aspTargetObj->pPtr))
            return BSContainer::Continue;
    }

    ErrorReport report;
    report.fourth = aspTargetObj;
    report.first = context->apLinePrefix;
    report.second = context->aEventName;
    report.third = context->aspSender;
    void* target = context->arLogger;

    BSScript_ICachedErrorMessage_ctor(&report);
    report.vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_vftable;
    report.captured = &report.first;
    BSFixedString_ctor(&report.stringData);

    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(target, &report, 0);

    BSFixedString_dtor(&report.stringData);
    BSScript_ICachedErrorMessage_dtor(&report);

    return BSContainer::Continue;
}
}   // namespace ns_BGSGameScriptCustomEventHandler_lambda_2e810bba_operator_call

// @f4 0x1413159a0  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:447
namespace ns_BGSGameScriptCustomEventHandler_lambda_e2db3016_operator_call {
// Builds the description "%s%s listening for event %s from %s" of an event registration in stack buffers and stores
// the resulting string in a_result.  src: string in the executable

class BSFixedString  // src: RTTI
{
public:
	BSFixedString& operator=(const char* a_string);

	const char* pData;  // 00
};

struct BSStaticStringT_1024
{
	void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(const char* a_format, ...);

	char pMemberString[0x400];  // 000
	const char* pString;          // 400
	uint32_t length;           // 408
};

void BSScript_Object_CastToString(void* a_source, char* a_buffer, uint32_t a_size, uint32_t a_flags);
const char* BSFixedString_QString(void* a_source);


struct Registration
{
	void BGSGameScriptCustomEventHandler_lambda_e2db3016_operator_call(BSFixedString* a_result);

	const char* apLinePrefix;  // 00
	void* aEventName;       // 08
	void** aspSender;      // 10
	void** aspTargetObj;       // 18
};

void Registration::BGSGameScriptCustomEventHandler_lambda_e2db3016_operator_call(BSFixedString* arMessage)
{
	char targetName[0x400];
	char sourceName[0x400];
	BSScript_Object_CastToString(*aspTargetObj, targetName, 0x400, 0);
	if (*aspSender)
		BSScript_Object_CastToString(*aspSender, sourceName, 0x400, 0);
	else
		strcpy_s(sourceName, 0x400, "<unknown>");
	BSStaticStringT_1024 buffer;
	buffer.pString = 0;
	buffer.length = 0;
	buffer.BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF("%s%s listening for event %s from %s", apLinePrefix, targetName, BSFixedString_QString(aEventName), sourceName);
	*arMessage = buffer.pString ? buffer.pString : "";
}
}   // namespace ns_BGSGameScriptCustomEventHandler_lambda_e2db3016_operator_call

// @f4 0x141315aa0  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:505
void GameScript_Internal_CustomEventRelay_PreSave(void *first, void *second);

int BGSGameScriptCustomEventHandler_lambda_72a093e9_operator_call(void *object, void *, void *const *source) {
  void *first = *reinterpret_cast<void **>(object);
  void *second = *source;
  GameScript_Internal_CustomEventRelay_PreSave(second, first);
  return 1;
}

// @f4 0x141315ae0  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:545
namespace ns_BGSGameScriptCustomEventHandler_lambda_a4d89a26_operator_call {
// src: PC_PDB_2019 0x141315ae0
// <lambda_a4d89a26f962cac32b5596663deeb125>::operator()(apObject, apRelay) in
// Game/Script/EventHandlers/BGSGameScriptCustomEventHandler.cpp: the per-entry save step of the custom event relay
// map; writes the object's save handle, then the relay (or an empty-relay marker), and stops at the first failure.
// The lambda's closure (captures by reference) is modelled as RelaySaveCaptures.

namespace BSStorageDefs
{
    // src: PC_PDB_2019
    enum ErrorCode
    {
        kSuccess = 0
    };

    enum SeekMode
    {
    };
}

namespace BSContainer
{
    // src: PC_PDB_2019
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (BSStorage, reduced to the stream buffer used by the inline writers)
class BSStorage
{
public:
    struct StreamBuffer
    {
        char* Capacity;      // 00
        char* Buffer;        // 08
        char* pHead;    // 10
    };

    virtual ~BSStorage();
    virtual size_t GetSize() const;
    virtual size_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(size_t auiOffset, BSStorageDefs::SeekMode aeMode) const;
    virtual BSStorageDefs::ErrorCode Read(size_t auiBytes, char* apBuffer) const;
    virtual BSStorageDefs::ErrorCode Write(size_t auiBytes, const char* apBuffer);

    template <class T>
    __forceinline bool SaveData(T aData)
    {
        if (UseStreamBuffer && upStreamBuffer)
        {
            if (PrepareStreamBuffer(sizeof(T)) != ::BSStorageDefs::NONE)
                return false;
            StreamBuffer* pBuffer = upStreamBuffer;
            *(T*)pBuffer->pHead = aData;
            pBuffer->pHead += sizeof(T);
            return true;
        }
        return Write(sizeof(T), (const char*)&aData) == BSStorageDefs::kSuccess;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t auiBytes);

public:
    uint32_t uiRefCount;            // 08
    StreamBuffer* upStreamBuffer;    // 10
    bool UseStreamBuffer;          // 18
};

namespace BSScript
{
    class Object;

    // src: PC_PDB_2019 (BSScript::IVMSaveLoadInterface); virtual names from the modding community
    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual uint64_t GetSaveHandleForObject(const Object* apObject) const;   // 08
    };
}

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 (GameScript::Internal::CustomEventRelay)
        class CustomEventRelay
        {
        public:
            bool Save(BSStorage& arStorage, const BSScript::IVMSaveLoadInterface& arSaveLoad) const;
            static bool SaveEmpty(BSStorage& arStorage);
        };
    }
}

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>, reduced)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

// The lambda's closure: everything captured by reference.
struct RelaySaveCaptures
{
    bool* bretVal;                                 // 00
    BSStorage* arStorage;                               // 08
    const BSScript::IVMSaveLoadInterface* aSaveLoadInterface;   // 10
};

// src: PC_PDB_2019 0x141315ae0
BSContainer::ForEachResult BGSGameScriptCustomEventHandler_lambda_a4d89a26_operator_call(const RelaySaveCaptures* apCaptures, BSScript::Object* const& apObject,
                                         const BSTSmartPointer<GameScript::Internal::CustomEventRelay>& apRelay)
{
    *apCaptures->bretVal = *apCaptures->bretVal && apCaptures->arStorage->SaveData(apCaptures->aSaveLoadInterface->GetSaveHandleForObject(apObject));
    if (apRelay)
        *apCaptures->bretVal = *apCaptures->bretVal && apRelay->Save(*apCaptures->arStorage, *apCaptures->aSaveLoadInterface);
    else
        *apCaptures->bretVal = *apCaptures->bretVal && GameScript::Internal::CustomEventRelay::SaveEmpty(*apCaptures->arStorage);
    return *apCaptures->bretVal ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace ns_BGSGameScriptCustomEventHandler_lambda_a4d89a26_operator_call

// @f4 0x141315bf0  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:618
namespace ns_BGSGameScriptCustomEventHandler_lambda_ba104fb8_operator_call {
extern "C" {
    void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* buf, const char* fmt, void* arg);
    void BSFixedString_operator_shl(void* dst, const char* s);
}

struct BSStaticStringT_1024 {
    char pMemberString[0x400];
    const char* pString;
    uint32_t f408;
    BSStaticStringT_1024() : pString(0), f408(0) {}
    const char* CStr() const { return pString ? pString : ""; }
};

// Formats the object tag string into a stack buffer and assigns the destination string.
// src: reasoned name
void FormatLabel(void*** a, void* arsError) {
    BSStaticStringT_1024 sbuffer;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&sbuffer, "Object with save ID 0x%016I64X is missing, discarding custom event relay", **a);
    BSFixedString_operator_shl(arsError, sbuffer.CStr());
}
}   // namespace ns_BGSGameScriptCustomEventHandler_lambda_ba104fb8_operator_call

// @f4 0x141315c60  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:701
namespace ns_BGSGameScriptCustomEventHandler_lambda_0fad5b1f_operator_call {
struct RemoveTargetFunctor
{
    void* apDestObj;
};

struct TargetTable
{
    uint32_t QSize() const { return uiCapacity - uiFree; }
    bool empty() const { return QSize() == 0; }

    uint32_t uiPad00;
    uint32_t uiCapacity;    // 0x04
    uint32_t uiFree;        // 0x08
};

void BSTScatterTableBase_ConditionalRemoveImpl_CustomEventTargets(TargetTable* table, RemoveTargetFunctor* functor);

struct CustomEventTargets
{
    char pad00[0x10];
    TargetTable Targets;  // 0x10
};

struct Lambda
{
    void* apEventTarget;
};

// src: PC_PDB_2019 0x141315c60 (lambda operator() in BGSGameScriptCustomEventHandler.cpp)
int BGSGameScriptCustomEventHandler_lambda_0fad5b1f_operator_call(Lambda* self, const void* __formal, CustomEventTargets* const& apRelay, bool& arbRemove)
{
    arbRemove = apRelay == 0;
    if (!arbRemove)
    {
        RemoveTargetFunctor functor = { self->apEventTarget };
        BSTScatterTableBase_ConditionalRemoveImpl_CustomEventTargets(&apRelay->Targets, &functor);
        arbRemove = apRelay->Targets.empty();
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSGameScriptCustomEventHandler_lambda_0fad5b1f_operator_call

// @f4 0x141315cd0  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:762
namespace ns_BGSGameScriptCustomEventHandler_lambda_56f6ce5b_operator_call {
struct lambda_56f6ce5b { const char* apLinePrefix; };   // the members used here

class BSFixedString
{
public:
    BSFixedString& operator=(const char* a_string);
};

// Fixed 1 KB text buffer filled by a printf-style formatter.
struct BSStaticStringT_1024
{
    char        pMemberString[0x400];
    const char* pString;
    int         length;

    BSStaticStringT_1024() : pString(0), length(0) {}
};

void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(BSStaticStringT_1024* a_buffer, const char* a_format, ...);

// Builds the "Animation Events:" header line, prefixed by the owner's indent string.
void BGSGameScriptCustomEventHandler_lambda_56f6ce5b_operator_call(const lambda_56f6ce5b* a_prefix, BSFixedString* arMessage)
{
    BSStaticStringT_1024 buffer;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, "%sCustom Events:", a_prefix->apLinePrefix);
    *arMessage = buffer.pString ? buffer.pString : "";
}
}   // namespace ns_BGSGameScriptCustomEventHandler_lambda_56f6ce5b_operator_call

// @f4 0x141315d60  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:770
namespace ns_BGSGameScriptCustomEventHandler_lambda_f2366b67_operator_call {
class BSFixedString {
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    static const BSFixedString& QEmptyString() throw();

    const char* pData;
};

template <class T, uint32_t N, class AllocPolicy>
class BSStringT {
public:
    BSStringT() throw() : pString(0), uiLenAndMax(0) {}

    int SPrintF(const char* apFormat, ...) throw();
    const char* Get() const throw() { return pString; }

    char pMemberString[N];
    char* pString;
    uint32_t uiLenAndMax;
};

struct Table;
struct Visitor {
    const char* apLinePrefix;
    void* arLogger;
};
void Traverse(Table* apTable, Visitor* apVisitor) throw();

extern "C" {
    extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_68ae5d28_vftable[];
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
};

struct CustomEventLogFunctor;

namespace BSScript {
class Object {
public:
    uint64_t GetHandle() const throw();
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage() throw();
    virtual ~ICachedErrorMessage() throw();
};

class ErrorLogger {
public:
    enum Severity {
        kSeverity_Info = 0
    };

    template <class T>
    void PostError(const T& arData, Severity aeSeverity) throw();

private:
    void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity) throw();
};

namespace Internal {
struct CachedErrorMessageBase {
    CachedErrorMessageBase() throw() {
        *reinterpret_cast<void**>(&inner) = BSScript_Internal_CachedErrorMessageImpl_lambda_68ae5d28_vftable;
    }

    ICachedErrorMessage inner;
};

template <class T>
struct CachedErrorMessageLambda {
    explicit CachedErrorMessageLambda(const T& arData) throw() : base(), m_data(arData) {}

    CachedErrorMessageBase base;
    const T& m_data;
    BSFixedString m_cachedMsg;
};
}

template <class T>
void ErrorLogger::PostError(const T& arData, Severity aeSeverity) throw() {
    Internal::CachedErrorMessageLambda<T> msg(arData);
    PostCachedError(msg.base.inner, aeSeverity);
}
}

namespace GameScript {
namespace Internal {

struct CustomEventInfo {
    uint8_t pad00[0x40];
    const char* pString;
};

class CustomEventRelay {
public:
    void DumpEventInformationToLog(
        const char* apEventName,
        const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& aspSender,
        uint64_t auiHandle,
        const BSFixedString& arStateName,
        BSScript::ErrorLogger& arLogger) const throw();

    uint8_t pad00[0x10];
    uint8_t targets[8];
};

}
}

struct SenderErrorCapture {
    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>* ppSender;
    const GameScript::Internal::CustomEventInfo* pEventInfo;
};

struct CustomEventLogFunctor {
    bool aIncludePersistenceInfo;                                          // 0x00
    uint64_t aObject;                                    // 0x08
    const BSFixedString* aScriptName;                            // 0x10
    BSScript::ErrorLogger* pLogger;                             // 0x18
    const GameScript::Internal::CustomEventInfo* indentedPrefix;    // 0x20

    int operator()(
        const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& aspSender,
        const BSTSmartPointer<GameScript::Internal::CustomEventRelay, BSTSmartPointerIntrusiveRefCount>& aspReceivers) const throw();
};

// src: PC_PDB_2019 0x141315d60
int CustomEventLogFunctor::operator()(
    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& aspSender,
    const BSTSmartPointer<GameScript::Internal::CustomEventRelay, BSTSmartPointerIntrusiveRefCount>& aspReceivers) const throw() {
    if (aIncludePersistenceInfo && aspSender.pObject && aspSender.pObject->GetHandle() == aObject) {
        {
            SenderErrorCapture errCapture = { &aspSender, indentedPrefix };
            pLogger->PostError(errCapture, BSScript::ErrorLogger::kSeverity_Info);
        }

        if (aspReceivers.pObject) {
            BSStringT<char, 64, FixedLengthMemoryManagementPol> receiverIndent;
            receiverIndent.SPrintF("%s\t", indentedPrefix->pString ? indentedPrefix->pString : "");
            Visitor visitor = {
                receiverIndent.Get() ? receiverIndent.Get() : "",
                pLogger
            };
            Traverse(reinterpret_cast<Table*>(aspReceivers.pObject->targets), &visitor);
        }
    }

    if (aspReceivers.pObject) {
        aspReceivers.pObject->DumpEventInformationToLog(
            indentedPrefix->pString ? indentedPrefix->pString : "",
            aspSender,
            aObject,
            aIncludePersistenceInfo ? BSFixedString::QEmptyString() : *aScriptName,
            *pLogger);
    }

    return 1;
}
}   // namespace ns_BGSGameScriptCustomEventHandler_lambda_f2366b67_operator_call

// @f4 0x141315f20  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:776
namespace ns_BGSGameScriptCustomEventHandler_lambda_68ae5d28_operator_call {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* text);
    const char* pData;
};

struct BSStaticStringT_64
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    const char* pString;
};

struct EventSource
{
    void** aspSender;
    BSStaticStringT_64* indentedPrefix;
};

// Text built by the engine's formatter: inline characters, then the heap pointer and length.
struct BSStaticStringT_1024
{
    char pMemberString[0x400];
    char* pString;
    uint32_t size;
};

void BSScript_Object_CastToString(void* object, char* buffer, uint32_t size, uint32_t flags);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(BSStaticStringT_1024* text, const char* format, ...);

void BGSGameScriptCustomEventHandler_lambda_68ae5d28_operator_call(EventSource* source, BSFixedString* arMessage)
{
    char senderName[0x400];
    BSScript_Object_CastToString(*source->aspSender, senderName, 0x400, 0);
    BSStaticStringT_1024 buffer;
    buffer.pString = 0;
    buffer.size = 0;
    const char* name = source->indentedPrefix->pString;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, "%s%s has the following listening for events:", name ? name : "", senderName);
    *arMessage = buffer.pString ? buffer.pString : "";
}
}   // namespace ns_BGSGameScriptCustomEventHandler_lambda_68ae5d28_operator_call

// @f4 0x141316230  bsscript/bsscriptarraywrapper.h:40
namespace ns_BSScript_ArrayWrapper_BSScript_Variable_ctor_BSScrapArrayAllocator {
void BSScript_ArrayWrapper_ReplaceArray(void*);

void* BSScript_ArrayWrapper_BSScript_Variable_ctor_BSScrapArrayAllocator(void* apArg1)
{
    *(uintptr_t*)apArg1 = 0;
    *(int*)apArg1 = 0;
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    BSScript_ArrayWrapper_ReplaceArray(apArg1);
    return apArg1;
}
}   // namespace ns_BSScript_ArrayWrapper_BSScript_Variable_ctor_BSScrapArrayAllocator

// @f4 0x1413162b0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_CustomEventRelay {
// Pooled key handle: equality compares the pointers; destroyed out of line.  src: reasoned (layout from use)
struct BSTSmartPointer_BSScript_Object {
    bool operator==(const BSTSmartPointer_BSScript_Object& other) const { return pPtr == other.pPtr; }
    const void* pPtr;
};
extern void BSTScatterTableDefaultKVStorage_dtor_CustomEventRelay(BSTSmartPointer_BSScript_Object* key);

struct BSTScatterTableEntry
{
    BSTSmartPointer_BSScript_Object Key;
    uint64_t Value;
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

// src: reasoned name (BSTScatterTable remove keyed by a pooled handle: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, BSTScatterTableEntry* apTable, uint32_t auiHashValue, const BSTSmartPointer_BSScript_Object* arKey)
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
                        BSTScatterTableDefaultKVStorage_dtor_CustomEventRelay(&pentry->Key);
                    } else {
                        pentry->pNext = 0;
                        BSTScatterTableDefaultKVStorage_dtor_CustomEventRelay(&pentry->Key);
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_CustomEventRelay

// @f4 0x1413163b0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_CustomEventTargets {
// Pooled key handle: equality compares the pointers; destroyed out of line.  src: reasoned (layout from use)
struct BSFixedString {
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }
    const void* pData;
};
extern void BSTScatterTableDefaultKVStorage_dtor_CustomEventTargets(BSFixedString* key);

struct ScatterTableEntry
{
    BSFixedString Key;
    uint64_t Value;
    ScatterTableEntry* pNext;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by a pooled handle: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const BSFixedString* arKey)
{
    bool bresult = false;
    if (apTable) {
        ScatterTableEntry* pentry = &apTable[auiHashValue & (table->capacity - 1)];
        if (pentry->pNext) {
            ScatterTableEntry* previous = 0;
            do {
                if (pentry->Key == *arKey) {
                    bresult = true;
                    ScatterTableEntry* pfree = pentry->pNext;
                    if (pfree == table->sentinel) {
                        if (previous)
                            previous->pNext = table->sentinel;
                        pentry->pNext = 0;
                        BSTScatterTableDefaultKVStorage_dtor_CustomEventTargets(&pentry->Key);
                    } else {
                        pentry->pNext = 0;
                        BSTScatterTableDefaultKVStorage_dtor_CustomEventTargets(&pentry->Key);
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_CustomEventTargets

// @f4 0x1413168e0  bscore/bstset.h:95
namespace ns_BSTSetBase_ForEach_lambda_28cbda7f {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct BSTSetBase {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t uiSize;
    uint64_t field_10;
    uint64_t pTerminator;
    uint64_t field_20;
    Slot* pTable;
};

extern int BGSGameScriptCustomEventHandler_lambda_28cbda7f_operator_call(void* context, Slot* slot);
int BSTSetBase_ForEach_lambda_28cbda7f(BSTSetBase* table, void* arFunctor) {
    Slot* begin = table->pTable;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->uiSize;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->uiSize;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = BGSGameScriptCustomEventHandler_lambda_28cbda7f_operator_call(arFunctor, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace ns_BSTSetBase_ForEach_lambda_28cbda7f

// @f4 0x141316990  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_2e810bba {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct BSTSetBase {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t uiSize;
    uint64_t field_10;
    uint64_t pTerminator;
    uint64_t field_20;
    Slot* pTable;
};

extern int BGSGameScriptCustomEventHandler_lambda_2e810bba_operator_call(void* context, Slot* slot);
int BSTSetBase_ForEach_lambda_2e810bba(BSTSetBase* table, void* arFunctor) {
    Slot* begin = table->pTable;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->uiSize;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->uiSize;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = BGSGameScriptCustomEventHandler_lambda_2e810bba_operator_call(arFunctor, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace ns_BSTSetBase_ForEach_lambda_2e810bba

// @f4 0x141316a40  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_b16fa452 {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct BSTSetBase {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t uiSize;
    uint64_t field_10;
    uint64_t pTerminator;
    uint64_t field_20;
    Slot* pTable;
};

extern int BGSGameScriptCustomEventHandler_lambda_b16fa452_operator_call(void* context, Slot* slot);
int BSTSetBase_ForEach_lambda_b16fa452(BSTSetBase* table, void* arFunctor) {
    Slot* begin = table->pTable;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->uiSize;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->uiSize;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = BGSGameScriptCustomEventHandler_lambda_b16fa452_operator_call(arFunctor, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace ns_BSTSetBase_ForEach_lambda_b16fa452

// @f4 0x141316b10  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_6a5e608e {
void BSTScatterTableBase_ForEachImpl_lambda_6a5e608e(void* self, void** value);

void BSTSetBase_ForEach_lambda_6a5e608e(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_lambda_6a5e608e((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_6a5e608e

// @f4 0x141316b30  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_1605deb1 {
int BGSGameScriptCustomEventHandler_lambda_1605deb1_operator_call(void* context, void* key, void* value);

struct Entry {
    uint64_t Key;
    uint64_t Value;
    void* pNext;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->pNext == 0; }

struct Table {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    uint64_t field_18;
    Entry* pTable;

    Entry* end() const
    {
        return pTable ? pTable + uiSize : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_lambda_1605deb1(Table* table, void* aFunctor)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->pTable) {
        current = table->pTable;
        limit = table->pTable + table->uiSize;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = BGSGameScriptCustomEventHandler_lambda_1605deb1_operator_call(aFunctor, current, &current->Value);
        do {
            ++current;
        } while (current < limit && current->pNext == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_1605deb1

// @f4 0x141316bd0  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_529dcc57 {
// One entry of the array: a value plus the object it publishes.  src: reasoned name
struct Entry {
    unsigned char unknown00[0x10];
    void* pNext;  // +0x10
};

// The array the entries live in.  src: reasoned name
class EntryArray {
public:
    unsigned char unknown00[4];
    uint32_t uiSize;    // +0x04
    unsigned char unknown08[0x18];
    Entry* pTable;    // +0x20
};

// The object the entries are handed to; the target is its twentieth virtual
// function.  src: reasoned name
struct EntrySinkVtbl {
    void* pUnk00[0x14];                    // 0x00
    void* (*GetTarget)(void* apSink);      // 0xa0
};

struct EntrySink {
    EntrySinkVtbl* vtbl;  // +0x00
};

struct EntryVisitor {
    EntrySink* arSaveLoadInterface;  // +0x00
};

extern "C" void BSScript_Internal_WritableStringTable_AddToStringTable(void* apTarget, Entry* apEntry);

// True while there is more of the array to scan and the entry is unset.
// src: reasoned name
inline bool EntryArray_MoreToSkip(Entry* apEntry, Entry* apEnd)
{
    return apEntry < apEnd && !apEntry->pNext;
}

// Hands every published entry to the visitor's current target.  src: reasoned name
void EntryArray_Publish(EntryArray* self, EntryVisitor* aFunctor)
{
    Entry* end = 0;
    Entry* it = 0;
    Entry* skipEnd = 0;
    if (self->pTable)
    {
        it = self->pTable;
        skipEnd = self->pTable + self->uiSize;
        while (EntryArray_MoreToSkip(it, skipEnd))
            ++it;
    }
    if (self->pTable)
        end = self->pTable + self->uiSize;
    while (it != end)
    {
        BSScript_Internal_WritableStringTable_AddToStringTable(aFunctor->arSaveLoadInterface->vtbl->GetTarget(aFunctor->arSaveLoadInterface), it);
        ++it;
        while (EntryArray_MoreToSkip(it, skipEnd))
            ++it;
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_529dcc57

// @f4 0x141316c80  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_72a093e9 {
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
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

    T* ptr;
};

namespace BSScript {
// A script object.  src: RTTI
class Object;
// The save and load interface of the script machine.  src: RTTI
class IVMSaveLoadInterface;
}

namespace GameScript {
namespace Internal {
// The relay of a custom script event.  src: RTTI
class CustomEventRelay {
public:
    // GameScript::Internal::CustomEventRelay::PreSave  // src: modding community (Buffout 4 PDB)
    void PreSave(BSScript::IVMSaveLoadInterface& saveLoad);
};
}
}

// A hash table: script objects to custom event relays.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class BSTScatterTableBase {
public:
    struct Entry {
        BSTSmartPointer<BSScript::Object> Key;
        BSTSmartPointer<GameScript::Internal::CustomEventRelay> Value;
        Entry* pNext;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_72a093e9e23d85592e027e0a0107e4e1_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_72a093e9(F& functor);

    uint32_t pad00;
    uint32_t uiSize;
    uint8_t pad08[0x18];
    Entry* pTable;
};

// _lambda_72a093e9e23d85592e027e0a0107e4e1_: gets each relay ready to save (its type has no name in C++).
struct PreSave72a093e9 {
    BSContainer::ForEachResult operator()(BSTSmartPointer<BSScript::Object>& object,
                                          BSTSmartPointer<GameScript::Internal::CustomEventRelay>& relay)
    {
        relay->PreSave(saveLoad);
        return BSContainer::kContinue;
    }

    BSScript::IVMSaveLoadInterface& saveLoad;
};

// Calls the functor on each used entry until it says to stop.
template <>
void BSTScatterTableBase::BSTScatterTableBase_ForEachImpl_lambda_72a093e9<PreSave72a093e9>(PreSave72a093e9& functor)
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
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_72a093e9

// @f4 0x141316d20  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a4d89a26 {
int BGSGameScriptCustomEventHandler_lambda_a4d89a26_operator_call(void* context, void* key, void* value);

struct BSTScatterTableEntry {
    uint64_t Key;
    uint64_t Value;
    void* pNext;
};

static bool IsEmpty(const BSTScatterTableEntry* current, const BSTScatterTableEntry* limit) { return current < limit && current->pNext == 0; }

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    uint64_t field_18;
    BSTScatterTableEntry* pTable;

    BSTScatterTableEntry* end() const
    {
        return pTable ? pTable + uiSize : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_lambda_a4d89a26(BSTScatterTableBase* table, void* aFunctor)
{
    BSTScatterTableEntry* current = 0;
    BSTScatterTableEntry* limit = 0;
    if (table->pTable) {
        current = table->pTable;
        limit = table->pTable + table->uiSize;
        while (IsEmpty(current, limit))
            ++current;
    }
    BSTScatterTableEntry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = BGSGameScriptCustomEventHandler_lambda_a4d89a26_operator_call(aFunctor, current, &current->Value);
        do {
            ++current;
        } while (current < limit && current->pNext == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a4d89a26

// @f4 0x141316dc0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_c1605bc3 {
int BGSGameScriptCustomEventHandler_lambda_c1605bc3_operator_call(void* context, void* key, void* value);

struct Entry {
    uint64_t Key;
    uint64_t Value;
    void* pNext;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->pNext == 0; }

struct Table {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    uint64_t field_18;
    Entry* pTable;

    Entry* end() const
    {
        return pTable ? pTable + uiSize : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_lambda_c1605bc3(Table* table, void* aFunctor)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->pTable) {
        current = table->pTable;
        limit = table->pTable + table->uiSize;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = BGSGameScriptCustomEventHandler_lambda_c1605bc3_operator_call(aFunctor, current, &current->Value);
        do {
            ++current;
        } while (current < limit && current->pNext == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_c1605bc3

// @f4 0x141316e60  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_d3568c71 {
struct Entry {
    uint64_t Key;
    uint8_t* Value;
    Entry* pNext;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->pNext) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->pNext);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t uiSize;
    uint8_t pad1[0x18];
    Entry* pTable;

    Iter Begin() const {
        return Iter(pTable, uiSize);
    }

    Entry* End() const {
        return pTable ? pTable + uiSize : 0;
    }
};

struct Visitor {
    void* apLinePrefix;
    void* arLogger;
};
struct SubCtx {
    void* a;
    void* b;
    Entry* entry;
};
extern "C" void __fastcall BSTScatterTableBase_ForEachImpl_lambda_6a5e608e(void* target, SubCtx** ppCtx);

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x141316e60
void Traverse(Table* table, Visitor* aFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    while (it.cur != end) {
        uint8_t* v = it.cur->Value;
        if (v) {
            SubCtx ctx;
            ctx.a = aFunctor->apLinePrefix;
            ctx.b = aFunctor->arLogger;
            ctx.entry = it.cur;
            SubCtx* pCtx = &ctx;
            BSTScatterTableBase_ForEachImpl_lambda_6a5e608e(v + 0x10, &pCtx);
        }
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_d3568c71

// @f4 0x141316f30  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_f2366b67 {
int BGSGameScriptCustomEventHandler_lambda_f2366b67_operator_call(void* context, void* key, void* value);

struct BSTScatterTableEntry {
    uint64_t Key;
    uint64_t Value;
    void* pNext;
};

static bool IsEmpty(const BSTScatterTableEntry* current, const BSTScatterTableEntry* limit) { return current < limit && current->pNext == 0; }

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    uint64_t field_18;
    BSTScatterTableEntry* pTable;

    BSTScatterTableEntry* end() const
    {
        return pTable ? pTable + uiSize : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_lambda_f2366b67(BSTScatterTableBase* table, void* aFunctor)
{
    BSTScatterTableEntry* current = 0;
    BSTScatterTableEntry* limit = 0;
    if (table->pTable) {
        current = table->pTable;
        limit = table->pTable + table->uiSize;
        while (IsEmpty(current, limit))
            ++current;
    }
    BSTScatterTableEntry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = BGSGameScriptCustomEventHandler_lambda_f2366b67_operator_call(aFunctor, current, &current->Value);
        do {
            ++current;
        } while (current < limit && current->pNext == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_f2366b67

// @f4 0x141316fd0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_2e810bba {
struct Slot {
    void* key;
    void* next;
};

struct BSTScatterTableBase {
    uint32_t field_0;
    uint32_t uiSize;
    uint8_t field_8[0x18];
    Slot* pTable;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const BSTScatterTableBase* table)
    {
        current = 0;
        limit = 0;
        if (table->pTable) {
            current = table->pTable;
            limit = table->pTable + table->uiSize;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int BGSGameScriptCustomEventHandler_lambda_2e810bba_operator_call(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void BSTScatterTableBase_ForEachImpl_lambda_2e810bba(BSTScatterTableBase* table, void** aFunctor)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->pTable) {
        end = table->pTable + table->uiSize;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = BGSGameScriptCustomEventHandler_lambda_2e810bba_operator_call(*aFunctor, iterator.current);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_2e810bba

// @f4 0x141317070  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_b16fa452 {
struct Slot {
    void* key;
    void* next;
};

struct BSTScatterTableBase {
    uint32_t field_0;
    uint32_t uiSize;
    uint8_t field_8[0x18];
    Slot* pTable;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const BSTScatterTableBase* table)
    {
        current = 0;
        limit = 0;
        if (table->pTable) {
            current = table->pTable;
            limit = table->pTable + table->uiSize;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int BGSGameScriptCustomEventHandler_lambda_b16fa452_operator_call(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void BSTScatterTableBase_ForEachImpl_lambda_b16fa452(BSTScatterTableBase* table, void** aFunctor)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->pTable) {
        end = table->pTable + table->uiSize;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = BGSGameScriptCustomEventHandler_lambda_b16fa452_operator_call(*aFunctor, iterator.current);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_b16fa452

// @f4 0x141317110  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_6a5e608e {
// src: PC_PDB_2019 0x141317110

extern "C" char BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_vftable[];

struct BSTScatterTableEntry { void* Item; void* pNext; };
struct BSTScatterTableBase { char pad0[4]; unsigned int uiSize; char pad1[0x18]; BSTScatterTableEntry* pTable; };
static_assert(sizeof(BSTScatterTableBase) == 40, "layout");
struct Lam { void* apLinePrefix; void* arLogger; void* aEventName; };
struct Functor { Lam* rFunctor; };
struct Capture { void* first; void* second; BSTScatterTableEntry* entry; };
struct Msg { void* vtable; Capture* capture; void* text; };

void BSScript_ICachedErrorMessage_ctor(void* msg);
void BSScript_ICachedErrorMessage_dtor(void* msg);
void BSFixedString_ctor(void* text);
void BSFixedString_dtor(void* text);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* msg, bool sev);

void BSTScatterTableBase_ForEachImpl_lambda_6a5e608e(BSTScatterTableBase* table, Functor const& aFunctor)
{
    BSTScatterTableEntry* entries = table->pTable;
    BSTScatterTableEntry* end = 0;
    BSTScatterTableEntry* it = end;
    BSTScatterTableEntry* fence = end;
    if (entries)
    {
        it = entries;
        fence = entries + table->uiSize;
        bool stop = false;
        while (!stop) {
            if (it >= fence) stop = true;
            else if (it->pNext) stop = true;
            else ++it;
        }
    }
    if (table->pTable)
        end = table->pTable + table->uiSize;
    if (it == end)
        return;

    void* vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_vftable;
    for (;;)
    {
        Lam* lam = aFunctor.rFunctor;
        if (it->Item)
        {
            Capture cap;
            cap.entry = it;
            cap.first = lam->apLinePrefix;
            cap.second = lam->aEventName;
            void* logger = lam->arLogger;

            Msg msg;
            BSScript_ICachedErrorMessage_ctor(&msg);
            msg.capture = &cap;
            msg.vtable = vtable;

            BSFixedString_ctor(&msg.text);
            BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &msg, false);
            BSFixedString_dtor(&msg.text);
            BSScript_ICachedErrorMessage_dtor(&msg);
        }
        do { ++it; if (it >= fence) break; if (it->pNext) break; } while (it < fence);
        if (it == end)
            return;
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_6a5e608e

// @f4 0x141317230  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_28cbda7f {
struct SetForEachShimFunctor { void* rFunctor; };   // the members used here

struct Slot {
    void* key;
    void* next;
};

struct BSTScatterTableBase {
    uint32_t field_0;
    uint32_t uiSize;
    uint8_t field_8[0x18];
    Slot* pTable;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const BSTScatterTableBase* table)
    {
        current = 0;
        limit = 0;
        if (table->pTable) {
            current = table->pTable;
            limit = table->pTable + table->uiSize;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int BGSGameScriptCustomEventHandler_lambda_28cbda7f_operator_call(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void BSTScatterTableBase_ForEachImpl_lambda_28cbda7f(BSTScatterTableBase* table, SetForEachShimFunctor* aFunctor)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->pTable) {
        end = table->pTable + table->uiSize;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = BGSGameScriptCustomEventHandler_lambda_28cbda7f_operator_call(aFunctor->rFunctor, iterator.current);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_28cbda7f

// @f4 0x1413172d0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCustomEventHandler {
void BSTSmartPointer_operator_assign_CustomEventRelay(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCustomEventHandler(ChainTable* table, ChainNode* apTable, uint32_t auiHashValue, const layout::BSTSmartPointer_Object* aKey, void* aValue) {
    ChainNode* found = 0;
    if (apTable != 0) {
        ChainNode* node = &apTable[(table->bucket_count - 1) & auiHashValue];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == reinterpret_cast<uint64_t>(aKey->pPtr)) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool result = found != 0;
    if (result) {
        BSTSmartPointer_operator_assign_CustomEventRelay(aValue, &found->value);
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCustomEventHandler

// @f4 0x141317340  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptCustomEventHandler {
struct RegistryRecord;
struct RegistryKey;

struct RecordPtr
{
    RegistryRecord* pPtr;
};

void BSTSmartPointer_operator_assign_CustomEventTargets(RecordPtr* destination, const RecordPtr* source);

struct RegistryEntry
{
    const RegistryKey* Key;
    RecordPtr Value;
    RegistryEntry* pNext;
};

struct RegistryTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    RegistryEntry* endOfChain;

    RegistryEntry* Find(RegistryEntry* entries, uint32_t hash, const RegistryKey* const& key) const
    {
        RegistryEntry* found = 0;
        if (entries)
        {
            size_t bucket = static_cast<size_t>(capacity - 1) & static_cast<size_t>(hash);
            RegistryEntry* entry = &entries[bucket];
            if (entry && entry->pNext)
            {
                const RegistryKey* match = key;
                do
                {
                    if (entry->Key == match)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != endOfChain);
            }
        }
        return found;
    }

    bool BSTScatterTableKernel_GetAt_BGSGameScriptCustomEventHandler(RegistryEntry* entries, uint32_t hash, const RegistryKey* const& key, RecordPtr* result) const;
};

bool RegistryTable::BSTScatterTableKernel_GetAt_BGSGameScriptCustomEventHandler(RegistryEntry* apTable, uint32_t auiHashValue, const RegistryKey* const& aKey, RecordPtr* aValue) const
{
    RegistryEntry* entry = Find(apTable, auiHashValue, aKey);
    bool result = entry != 0;
    if (result)
        BSTSmartPointer_operator_assign_CustomEventTargets(aValue, &entry->Value);
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptCustomEventHandler

// @f4 0x1413173b0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_CustomEventRelay {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    void* field_18;
    Slot* pTable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSTScatterTableDefaultKVStorage_dtor_CustomEventRelay(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_CustomEventRelay(BSTScatterTableBase* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* pentry = container->pTable;
    if (pentry) {
        uint32_t uisize = container->uiSize;
        if (uisize != 0) {
            do {
                --uisize;
                if (pentry->field_10) {
                    aFunctor(pentry, &pentry->field_08);
                    pentry->field_10 = 0;
                    BSTScatterTableDefaultKVStorage_dtor_CustomEventRelay(pentry);
                }
                ++pentry;
            } while (uisize != 0);
        }
        if (abFreeMemory) {
            void* memory = container->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->uiSize = 0;
            container->pTable = 0;
        }
    } else {
        container->uiSize = 0;
    }
    container->uiFree = container->uiSize;
    container->uiLastFree = container->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_CustomEventRelay

// @f4 0x141317470  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_CustomEventTargets {
// Generic shapes for a table of named, reference-counted entries.
struct BSFixedString {
    uint64_t pData;
    ~BSFixedString();
};

struct CustomEventTargets {
    uint32_t uiRefCount;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
};

struct TableEntry {
    BSFixedString Key;
    CustomEventTargets* Value;
    uint64_t pNext;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    TableEntry* entries;
};

typedef void (*EntryCallback)(TableEntry* entry, CustomEventTargets** value);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* guard);
extern void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(void* object, void (*handler)(), bool flag);
extern void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy();

inline void ReleaseStorage(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}

void BSTScatterTableBase_KillTable_CustomEventTargets(EntryTable* table, EntryCallback aFunctor, bool abFreeMemory)
{
    TableEntry* pentry = table->entries;
    if (pentry) {
        uint32_t uisize = table->count;
        if (uisize != 0) {
            do {
                --uisize;
                if (pentry->pNext != 0) {
                    aFunctor(pentry, &pentry->Value);
                    CustomEventTargets* value = pentry->Value;
                    pentry->pNext = 0;
                    if (value) {
                        if (_InterlockedDecrement(reinterpret_cast<long*>(&value->uiRefCount)) == 0) {
                            BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(&value->field_10, BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true);
                            ReleaseStorage(value);
                        }
                    }
                    pentry->Key.~BSFixedString();
                }
                ++pentry;
            } while (uisize != 0);
        }
        if (abFreeMemory) {
            ReleaseStorage(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_CustomEventTargets

// @f4 0x1413175a0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_56f6ce5b {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_56f6ce5b_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_56f6ce5b(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_56f6ce5b_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_56f6ce5b

// @f4 0x141317620  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_68ae5d28 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_68ae5d28_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_68ae5d28(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_68ae5d28_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_68ae5d28

// @f4 0x1413176a0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_d238acb2 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_d238acb2(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_d238acb2

// @f4 0x141317720  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_e2db3016 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_e2db3016(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_e2db3016

// @f4 0x1413177a0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_49_BGSGameScriptCustomEventHandler {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_49_BGSGameScriptCustomEventHandler

// @f4 0x141317820  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_a57a479d {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_a57a479d_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_a57a479d_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_a57a479d

// @f4 0x1413178a0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_ba104fb8 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_ba104fb8_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_ba104fb8_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_ba104fb8

// @f4 0x141317ad0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCustomEventHandler {
struct Object { uint64_t unk00; };
extern "C" void BSScript_Object_IncRef(Object* obj);

struct BSTSmartPointer_BSScript_Object {
    Object* pPtr;
    __forceinline BSTSmartPointer_BSScript_Object(const BSTSmartPointer_BSScript_Object& other) : pPtr(other.pPtr) {
        if (other.pPtr) {
            BSScript_Object_IncRef(other.pPtr);
        }
    }
};

struct BSTSmartPointer_GameScript_Internal_CustomEventRelay {
    RefObj* pPtr;
    __forceinline BSTSmartPointer_GameScript_Internal_CustomEventRelay(const BSTSmartPointer_GameScript_Internal_CustomEventRelay& other) : pPtr(other.pPtr) {
        if (other.pPtr) {
            _InterlockedIncrement(&other.pPtr->refCount);
        }
    }
};

extern "C" void BSTSmartPointer_operator_assign_CustomEventRelay(BSTSmartPointer_GameScript_Internal_CustomEventRelay* dst, const BSTSmartPointer_GameScript_Internal_CustomEventRelay* src);

struct BSTScatterTableEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_CustomEventRelay(BSTScatterTableEntry* dst, BSTScatterTableEntry* next, const BSTSmartPointer_BSScript_Object* key, const BSTSmartPointer_GameScript_Internal_CustomEventRelay* value);

struct BSTScatterTableEntry {
    BSTSmartPointer_BSScript_Object Key;
    BSTSmartPointer_GameScript_Internal_CustomEventRelay Value;
    BSTScatterTableEntry* pNext;

    __forceinline BSTScatterTableEntry(BSTScatterTableEntry* nextEntry, const BSTSmartPointer_BSScript_Object& newKey, const BSTSmartPointer_GameScript_Internal_CustomEventRelay& newValue)
        : Key(newKey), Value(newValue), pNext(nextEntry) {}
};

struct ScatterTable;
extern BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_CustomEventRelay(ScatterTable* table, BSTScatterTableEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, Object* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;
    bool SetAt(BSTScatterTableEntry* entries, uint32_t hash, const BSTSmartPointer_BSScript_Object* key, const BSTSmartPointer_GameScript_Internal_CustomEventRelay* value);
};

// src: PC_PDB_2019 0x141317ad0
bool ScatterTable::SetAt(BSTScatterTableEntry* entries, uint32_t auiHashValue, const BSTSmartPointer_BSScript_Object* aKey, const BSTSmartPointer_GameScript_Internal_CustomEventRelay* aValue) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->pNext) {
            new (entry) BSTScatterTableEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry* cur = entry;
            do {
                if (cur->Key.pPtr == aKey->pPtr) {
                    BSTSmartPointer_operator_assign_CustomEventRelay(&cur->Value, aValue);
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);
            if (!result) {
                BSTScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CustomEventRelay(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->Key.pPtr, 0);
                    BSTScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (entry == pcoll) {
                        BSTScatterTableKernel_ConstructEntry_CustomEventRelay(freeEntry, entry->pNext, aKey, aValue);
                        entry->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != entry) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry), entry, sizeof(BSTScatterTableEntry));
                        pcoll->pNext = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_CustomEventRelay(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCustomEventHandler

// @f4 0x141317c50  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler {
struct SmartPtr {
    RefObj* pPtr;
    __forceinline SmartPtr(const SmartPtr& other) : pPtr(other.pPtr) {
        if (other.pPtr) {
            _InterlockedIncrement(&other.pPtr->refCount);
        }
    }
};

extern "C" {
void BSFixedString_ctor_2(FixedStr* dst, const FixedStr* src);
void BSTSmartPointer_operator_assign_CustomEventTargets(SmartPtr* dst, const SmartPtr* src);
}

extern "C" void BSTScatterTableKernel_ConstructEntry_CustomEventTargets(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const SmartPtr* value);


struct BSFixedString {
    void* pData;
    __forceinline BSFixedString(const BSFixedString& o) {
        BSFixedString_ctor_2((FixedStr*)this, (const FixedStr*)&o);
    }
};

struct ScatterEntryB {
    BSFixedString Key;
    SmartPtr Value;
    ScatterEntryB* pNext;

    __forceinline ScatterEntryB(ScatterEntryB* nextEntry, const BSFixedString& newKey, const SmartPtr& newValue)
        : Key(newKey), Value(newValue), pNext(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntryB* BSTScatterTableKernel_GetNewEntry_CustomEventTargets(ScatterTable* table, ScatterEntryB* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntryB* sentinel;
    bool SetAt(ScatterEntryB* entries, uint32_t hash, const BSFixedString* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x141317c50
bool ScatterTable::SetAt(ScatterEntryB* entries, uint32_t auiHashValue, const BSFixedString* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntryB* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->pNext) {
            new (entry) ScatterEntryB(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntryB* cur = entry;
            do {
                if (cur->Key.pData == aKey->pData) {
                    BSTSmartPointer_operator_assign_CustomEventTargets(&cur->Value, aValue);
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntryB* freeEntry = BSTScatterTableKernel_GetNewEntry_CustomEventTargets(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->Key.pData, 0);
                    ScatterEntryB* pcoll = &entries[existingHash & (capacity - 1)];
                    if (entry == pcoll) {
                        BSTScatterTableKernel_ConstructEntry_CustomEventTargets((ScatterEntry*)freeEntry, (ScatterEntry*)entry->pNext, (const FixedStr*)aKey, aValue);
                        entry->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != entry) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntryB), entry, sizeof(ScatterEntryB));
                        pcoll->pNext = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_CustomEventTargets((ScatterEntry*)entry, (ScatterEntry*)sentinel, (const FixedStr*)aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler

// @f4 0x141317dd0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCustomEventHandler {
void BSTScatterTableBase_Rehash_CustomEventRelay(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCustomEventHandler(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCustomEventHandler(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCustomEventHandler(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_CustomEventRelay(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCustomEventHandler

// @f4 0x141317e60  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptCustomEventHandler {
void BSTScatterTableBase_Rehash_CustomEventTargets(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSGameScriptCustomEventHandler(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_CustomEventTargets(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptCustomEventHandler

// @f4 0x1413180f0  bscore/BSTScatterTable.h:1679
namespace ns_BSTDefaultScatterTable_ctor_CustomEventTargets {
void BSTScatterTableBase_ctor_CustomEventTargets(void* apThis);

void* BSTDefaultScatterTable_ctor_CustomEventTargets(void* apThis)
{
	BSTScatterTableBase_ctor_CustomEventTargets(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScatterTable_ctor_CustomEventTargets

// @f4 0x141318150  bscore/bsthashmap.h:455
namespace ns_BSTHashMap_ctor_CustomEventTargets {
void BSTScatterTableBase_ctor_CustomEventTargets(void*);

void* BSTHashMap_ctor_CustomEventTargets(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_CustomEventTargets(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMap_ctor_CustomEventTargets

// @f4 0x1413181b0  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_CustomEventTargets {
void BSTScatterTableBase_ctor_CustomEventTargets(void*);

void* BSTHashMapBase_ctor_CustomEventTargets(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_CustomEventTargets(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_CustomEventTargets

// @f4 0x1413181f0  bscore/BSTScatterTable.h:1593
namespace ns_BSTScatterTable_ctor_Object {
void BSTScatterTableBase_ctor_Object(void* apThis);

void* BSTScatterTable_ctor_Object(void* apThis)
{
	BSTScatterTableBase_ctor_Object(apThis);
	return apThis;
}
}   // namespace ns_BSTScatterTable_ctor_Object

// @f4 0x141318230  bscore/BSTScatterTable.h:1593
void BSTScatterTableBase_ctor_CustomEventTargets(void* apThis);

void* BSTScatterTable_ctor_CustomEventTargets(void* apThis)
{
	BSTScatterTableBase_ctor_CustomEventTargets(apThis);
	return apThis;
}

// @f4 0x141318270  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_Object {
extern "C" {
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_Object_BSTSetKeyValuePolicy[];
void MemoryManager_UpdateInitState(void* allocator, void* state);
void* MemoryManager_Allocate(void* allocator, size_t bytes, uint32_t a3, uint32_t a4);
}

// A two-word slot in the backing store; its link field is cleared on construction.
struct BSTScatterTableEntry {
    void* Item;
    void* pNext;
};

struct BSTScatterTableBase {
    uint32_t reserved0;   // 0x00
    uint32_t uiSize;    // 0x04
    uint32_t uiFree;       // 0x08
    uint32_t uiLastFree;       // 0x0c
    void* pTerminator;      // 0x10
    uint8_t pad[0x08];    // 0x18
    void* pTable;        // 0x20
};

static_assert(offsetof(BSTScatterTableBase, pTable) == 0x20, "layout");

// Clears the link field of every slot in a freshly allocated block.
static void clearSlots(BSTScatterTableEntry* slot, uint32_t n)
{
    while (n--) {
        slot->pNext = nullptr;
        ++slot;
    }
}

BSTScatterTableBase* BSTScatterTableBase_ctor_Object(BSTScatterTableBase* self, uint32_t auiSize)
{
    uint32_t cap;
    if (auiSize != 0) {
        cap = 1;
        uint32_t bit = 31;
        while (cap < auiSize && bit--)
            cap <<= 1;
    } else {
        cap = 0;
    }

    self->uiSize = cap;
    self->uiFree = cap;
    self->uiLastFree = cap;
    self->pTerminator = BSTScatterTableKernel_deadbeef_Object_BSTSetKeyValuePolicy;

    void* storage;
    if (auiSize != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, static_cast<size_t>(cap) * 16, 0, 0);
    } else {
        storage = nullptr;
    }
    self->pTable = storage;

    if (auiSize != 0 && storage != nullptr) {
        uint32_t n = self->uiSize;
        if (n != 0)
            clearSlots(static_cast<BSTScatterTableEntry*>(storage), n);
    }
    return self;
}
}   // namespace ns_BSTScatterTableBase_ctor_Object

// @f4 0x141318370  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_CustomEventTargets {
extern char BSTScatterTableKernel_deadbeef_CustomEventTargets;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* manager, void* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t Key;
    uint64_t Value;
    void* pNext;
};

struct Table {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    uint64_t field_18;
    Entry* pTable;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* BSTScatterTableBase_ctor_CustomEventTargets(Table* table, uint32_t auiSize)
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
    table->pTerminator = &BSTScatterTableKernel_deadbeef_CustomEventTargets;
    Entry* entries;
    if (auiSize != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = static_cast<Entry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->pTable = entries;
    if (auiSize != 0 && entries != 0) {
        uint32_t remaining = table->uiSize;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->pNext = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace ns_BSTScatterTableBase_ctor_CustomEventTargets

// @f4 0x141318470  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_CustomEventRelay {
extern "C" void BSScript_Object_IncRef(void* ptr);

struct CustomEventRelay {
    volatile long uiRefCount;
};

struct BSTScatterTableDefaultKVStorage {
    void* Key;
    CustomEventRelay* Value;
};

extern "C" BSTScatterTableDefaultKVStorage* BSTScatterTableDefaultKVStorage_ctor_CustomEventRelay(BSTScatterTableDefaultKVStorage* self, layout::BSTSmartPointer_Object* aKey, CustomEventRelay** aValue)
{
    void* v = aKey->pPtr;
    self->Key = v;
    void* v2 = aKey->pPtr;
    if (v2 != nullptr) {
        BSScript_Object_IncRef(v2);
    }
    CustomEventRelay* r = *aValue;
    self->Value = r;
    CustomEventRelay* r2 = *aValue;
    if (r2 != nullptr) {
        _InterlockedIncrement(&r2->uiRefCount);
    }
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_CustomEventRelay

// @f4 0x1413184c0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_CustomEventTargets {
class CustomEventTargets;
struct BSTSmartPointer { CustomEventTargets* pPtr; };   // the members used here

struct TargetObject
{
    uint8_t unknown000[0x8];
    void* Value;
};

void BSFixedString_ctor_2(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* BSTScatterTableDefaultKVStorage_ctor_CustomEventTargets(TargetObject* object, void* aKey, BSTSmartPointer* aValue)
{
    BSFixedString_ctor_2(object, aKey);
    object->Value = aValue->pPtr;
    if (aValue->pPtr != NULL)
        _InterlockedIncrement((long*)aValue->pPtr);
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_CustomEventTargets

// @f4 0x141318500  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_CustomEventRelay {
// Atomic increment of a 32-bit reference count.
extern "C" long _InterlockedIncrement(long* value);

// The object whose lifetime is tracked by a reference-counted handle.
struct CustomEventRelay {
    uint32_t uiRefCount;
};

// A handle: an object pointer, a reference-count block, and an owner value.
struct BSTScatterTableEntry {
    void* Key;       // +0x00
    CustomEventRelay* Value;   // +0x08
    void* pNext;        // +0x10
};

void BSScript_Object_IncRef(void* object);

// Copies a handle, acquiring a reference on the counted block.
BSTScatterTableEntry* BSTScatterTableEntry_ctor_CustomEventRelay(BSTScatterTableEntry* self, void* apNext, layout::BSTSmartPointer_Object* aKey, CustomEventRelay** aValue)
{
    self->Key = aKey->pPtr;
    if (aKey->pPtr)
        BSScript_Object_IncRef(aKey->pPtr);

    self->Value = *aValue;
    if (*aValue)
        _InterlockedIncrement(reinterpret_cast<long*>(&(*aValue)->uiRefCount));

    self->pNext = apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_CustomEventRelay

// @f4 0x141318560  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_CustomEventTargets {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);


struct CustomEventTargets {
    volatile long uiRefCount;
};

struct Result {
    BSFixedString str;
    CustomEventTargets* Value;
    void* pNext;
};

extern "C" Result* BSTScatterTableEntry_ctor_CustomEventTargets(Result* self, void* apNext, const void* aKey, CustomEventTargets** aValue)
{
    BSFixedString_ctor_2(&self->str, aKey);
    self->Value = *aValue;
    CustomEventTargets* ref = *aValue;
    if (ref != nullptr) {
        _InterlockedIncrement(&ref->uiRefCount);
    }
    self->pNext = apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_CustomEventTargets

// @f4 0x1413186b0  bscore/bstset.h:192
namespace ns_BSTSet_ctor_BSTSmartPointer {
void BSTScatterTableBase_ctor_Object(void*);

void* BSTSet_ctor_BSTSmartPointer(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_Object(ptr);
    return apArg1;
}
}   // namespace ns_BSTSet_ctor_BSTSmartPointer

// @f4 0x1413186d0  bscore/bstset.h:60
namespace ns_BSTSetBase_ctor_BSTSmartPointer {
void BSTScatterTableBase_ctor_Object(void*);

void* BSTSetBase_ctor_BSTSmartPointer(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_Object(ptr);
    return apArg1;
}
}   // namespace ns_BSTSetBase_ctor_BSTSmartPointer

// @f4 0x141318810  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_56f6ce5b_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_56f6ce5b_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* Functor;
    void* sCachedValue;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_56f6ce5b_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->Functor = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_56f6ce5b_vftable;
    BSFixedString_ctor(&object->sCachedValue);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_56f6ce5b_ctor

// @f4 0x141318850  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_68ae5d28_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_68ae5d28_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* Functor;
    void* sCachedValue;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_68ae5d28_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->Functor = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_68ae5d28_vftable;
    BSFixedString_ctor(&object->sCachedValue);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_68ae5d28_ctor

// @f4 0x141318890  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a57a479d_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_a57a479d_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* Functor;
    void* sCachedValue;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_a57a479d_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->Functor = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_a57a479d_vftable;
    BSFixedString_ctor(&object->sCachedValue);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a57a479d_ctor

// @f4 0x1413188d0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ba104fb8_ctor {
struct ScriptErrorContext;
struct CachedErrorMessage;


extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_ba104fb8_vftable[];
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* error);
void BSFixedString_ctor(FixedString* text);

struct CachedErrorMessage
{
    const void* dispatch;
    const ScriptErrorContext* Functor;
    FixedString sCachedValue;

    CachedErrorMessage* BSScript_Internal_CachedErrorMessageImpl_lambda_ba104fb8_ctor(const ScriptErrorContext* source);
};

CachedErrorMessage* CachedErrorMessage::BSScript_Internal_CachedErrorMessageImpl_lambda_ba104fb8_ctor(const ScriptErrorContext* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(this);
    Functor = aFunctor;
    dispatch = BSScript_Internal_CachedErrorMessageImpl_lambda_ba104fb8_vftable;
    BSFixedString_ctor(&sCachedValue);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ba104fb8_ctor

// @f4 0x141318910  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* Functor;
    void* sCachedValue;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->Functor = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_vftable;
    BSFixedString_ctor(&object->sCachedValue);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_ctor

// @f4 0x141318950  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* Functor;
    void* sCachedValue;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->Functor = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_vftable;
    BSFixedString_ctor(&object->sCachedValue);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_ctor

// @f4 0x141318c10  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_CustomEventRelay {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct BSTScatterTableBase
{
    uint32_t unknown000;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint8_t unknown010[0x10];
    TableEntry* pTable;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_CustomEventRelay(TableEntry* entry, void** value);
void BSTScatterTableDefaultKVStorage_dtor_CustomEventRelay(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_CustomEventRelay(BSTScatterTableBase* table)
{
    TableEntry* entry = table->pTable;
    if (entry != NULL)
    {
        uint32_t remaining = table->uiSize;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_CustomEventRelay(entry, &entry->value);
                entry->next = NULL;
                BSTScatterTableDefaultKVStorage_dtor_CustomEventRelay(entry);
            }
            ++entry;
        }

        FreeMemory(table->pTable);
        table->uiSize = 0;
        table->uiFree = 0;
        table->pTable = NULL;
        table->uiLastFree = 0;
    }
    else
    {
        table->uiSize = 0;
        table->uiFree = 0;
        table->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_CustomEventRelay

// @f4 0x141318cf0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_CustomEventRelay {
extern "C" void BSTScatterTableBase_KillTable_CustomEventTargets(void* self, void* fn, uint8_t flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int BSScript_Object_DecRef(void* self);
extern "C" void BSScript_Object_dtor(void* self);
extern "C" void BSTScatterTableKernel_NoOpFunctor_CustomEventTargets();
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" int MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
};

struct BSTScatterTableDefaultKVStorage {
    void* Key;
    void* Value;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor_CustomEventRelay(BSTScatterTableDefaultKVStorage* self)
{
    void* rbx = self->Value;
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(rbx)->refCount) == 0) {
            BSTScatterTableBase_KillTable_CustomEventTargets(reinterpret_cast<uint8_t*>(rbx) + 0x10, BSTScatterTableKernel_NoOpFunctor_CustomEventTargets, 1);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
        }
    }
    rbx = self->Key;
    if (rbx != nullptr) {
        if (BSScript_Object_DecRef(rbx) == 0) {
            BSScript_Object_dtor(rbx);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
        }
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_CustomEventRelay

// @f4 0x141318db0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_CustomEventTargets {
extern "C" void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(void* self, void* fn, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy();
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct CustomEventTargets {
    volatile long uiRefCount;
};

struct Cls {
    uint64_t Key;
    CustomEventTargets* Value;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor_CustomEventTargets(Cls* self)
{
    CustomEventTargets* rbx = self->Value;
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->uiRefCount) == 0) {
            BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(reinterpret_cast<uint8_t*>(rbx) + 0x10, &BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
        }
    }
    BSFixedString_dtor(self);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_CustomEventTargets

// @f4 0x141318eb0  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_BSScript_Array_BSTSmartPointerIntrusiveRefCount_dtor {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSScript_Array_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void*,uint32_t*);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_BSScript_Array_BSTSmartPointerIntrusiveRefCount_dtor(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BSScript_Array_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, (uint32_t*)&MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSTSmartPointer_BSScript_Array_BSTSmartPointerIntrusiveRefCount_dtor

// @f4 0x141318f10  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_CustomEventRelay {

struct CustomEventRelay
{
    long uiRefCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct BSTSmartPointer_GameScript_Internal_CustomEventRelay
{
    CustomEventRelay* pPtr;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_CustomEventTargets_address[];
extern MemoryManager MemoryManager_Instance_cbuffer;

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable_CustomEventTargets(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTSmartPointer_dtor_CustomEventRelay(BSTSmartPointer_GameScript_Internal_CustomEventRelay* reference)
{
    CustomEventRelay* object = reference->pPtr;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->uiRefCount) != 0)
        return;
    BSTScatterTableBase_KillTable_CustomEventTargets(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_CustomEventTargets_address, true);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
}
}   // namespace ns_BSTSmartPointer_dtor_CustomEventRelay

// @f4 0x141318f70  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_CustomEventTargets_BSTSmartPointerIntrusiveRefCount_dtor {

struct CustomEventTargets
{
    long uiRefCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    CustomEventTargets* pPtr;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy_address[];
extern MemoryManager MemoryManager_Instance_cbuffer;

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTSmartPointer_CustomEventTargets_BSTSmartPointerIntrusiveRefCount_dtor(Reference* reference)
{
    CustomEventTargets* object = reference->pPtr;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->uiRefCount) != 0)
        return;
    BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy_address, true);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
}
}   // namespace ns_BSTSmartPointer_CustomEventTargets_BSTSmartPointerIntrusiveRefCount_dtor

// @f4 0x141318fe0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString sCachedValue;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_dtor()
{
    BSFixedString_dtor(&sCachedValue);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_dtor

// @f4 0x141319000
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_56f6ce5b_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString sCachedValue;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_56f6ce5b_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_56f6ce5b_dtor()
{
    BSFixedString_dtor(&sCachedValue);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_56f6ce5b_dtor

// @f4 0x141319020
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_68ae5d28_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString sCachedValue;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_68ae5d28_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_68ae5d28_dtor()
{
    BSFixedString_dtor(&sCachedValue);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_68ae5d28_dtor

// @f4 0x141319040
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a57a479d_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString sCachedValue;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_a57a479d_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_a57a479d_dtor()
{
    BSFixedString_dtor(&sCachedValue);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a57a479d_dtor

// @f4 0x141319060
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString sCachedValue;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_dtor()
{
    BSFixedString_dtor(&sCachedValue);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_dtor

// @f4 0x141319080
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ba104fb8_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString sCachedValue;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_ba104fb8_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_ba104fb8_dtor()
{
    BSFixedString_dtor(&sCachedValue);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ba104fb8_dtor

// @f4 0x141319130  bscore/BSTScatterTable.h:75
namespace ns_BSTScatterTableEntry_operator_assign_CustomEventRelay {
struct HeadPart
{
    uint64_t data;
};

struct BodyPart
{
    uint64_t pPtr;
};

struct Composite;

void BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(Composite* target, const Composite* source);
void BSTSmartPointer_operator_assign_CustomEventRelay(BodyPart* target, const BodyPart* source);

// Three-part value copied part by part.
struct Composite
{
    HeadPart head;    // 0x00
    BodyPart body;    // 0x08
    uint64_t extra;   // 0x10

    Composite& BSTScatterTableEntry_operator_assign_CustomEventRelay(const Composite& other);
};

// Copy assignment: copies the head and body through their own copy routines, then the trailing word.
Composite& Composite::BSTScatterTableEntry_operator_assign_CustomEventRelay(const Composite& aRhs)
{
    BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(this, &aRhs);
    BSTSmartPointer_operator_assign_CustomEventRelay(&body, &aRhs.body);
    extra = aRhs.extra;
    return *this;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_CustomEventRelay

// @f4 0x141319170  bscore/BSTScatterTable.h:75
namespace ns_BSTScatterTableEntry_operator_assign_CustomEventTargets {
extern "C" void BSFixedString_operator_assign(void* self);
extern "C" void BSTSmartPointer_operator_assign_CustomEventTargets(void* self, void* other);

extern "C" void* BSTScatterTableEntry_operator_assign_CustomEventTargets(void* self, void* aRhs)
{
    uint8_t* dst = reinterpret_cast<uint8_t*>(self);
    uint8_t* src = reinterpret_cast<uint8_t*>(aRhs);
    BSFixedString_operator_assign(self);
    BSTSmartPointer_operator_assign_CustomEventTargets(dst + 8, src + 8);
    *reinterpret_cast<uint64_t*>(dst + 0x10) = *reinterpret_cast<uint64_t*>(src + 0x10);
    return self;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_CustomEventTargets

// @f4 0x1413191d0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_CustomEventRelay {
// BSTSmartPointer_operator_assign_CustomEventRelay: assignment of a shared map handle. Takes a reference to the new block and
// drops the old one; the last reference clears the old block's map and returns the block to
// the pool.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct SharedMapData
{
    unsigned char pad00[0x28];
};

typedef void (*EntryVisitor)(void* a_entry, void* a_key);

void BSTScatterTableKernel_NoOpFunctor_CustomEventTargets(void* a_entry, void* a_key);
void BSTScatterTableBase_KillTable_CustomEventTargets(SharedMapData* a_map, EntryVisitor a_visitor, bool a_release);

struct GameScript_Internal_CustomEventRelay
{
    volatile long uiRefCount;
    unsigned int pad04;
    void* unk08;
    SharedMapData map;
};

struct BSTSmartPointer_GameScript_Internal_CustomEventRelay
{
    BSTSmartPointer_GameScript_Internal_CustomEventRelay& BSTSmartPointer_operator_assign_CustomEventRelay(const BSTSmartPointer_GameScript_Internal_CustomEventRelay& a_rhs);

    GameScript_Internal_CustomEventRelay* pPtr;
};

BSTSmartPointer_GameScript_Internal_CustomEventRelay& BSTSmartPointer_GameScript_Internal_CustomEventRelay::BSTSmartPointer_operator_assign_CustomEventRelay(const BSTSmartPointer_GameScript_Internal_CustomEventRelay& aRhs)
{
    GameScript_Internal_CustomEventRelay* newBlock = aRhs.pPtr;
    GameScript_Internal_CustomEventRelay* ptmp = pPtr;
    if (newBlock != ptmp) {
        if (newBlock) {
            _InterlockedIncrement(&newBlock->uiRefCount);
        }
        pPtr = newBlock;
        if (ptmp && _InterlockedDecrement(&ptmp->uiRefCount) == 0) {
            BSTScatterTableBase_KillTable_CustomEventTargets(&ptmp->map, BSTScatterTableKernel_NoOpFunctor_CustomEventTargets, true);
            if (MemoryManager_Instance_uiinitFence.state != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptmp, 0);
        }
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_CustomEventRelay

// @f4 0x141319270  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_CustomEventTargets {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy;

struct SharedBlock {
    int32_t uiRefCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(void* payload, void* info, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** BSTSmartPointer_operator_assign_CustomEventTargets(SharedBlock** self, SharedBlock** aRhs)
{
    SharedBlock* block = *aRhs;
    SharedBlock* ptmp = *self;
    if (block != ptmp) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->uiRefCount));
        *self = block;
        if (ptmp && _InterlockedDecrement(reinterpret_cast<long*>(&ptmp->uiRefCount)) == 0) {
            BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(ptmp->payload, &BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptmp, 0);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_CustomEventTargets

// @f4 0x141319510
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CustomEventRelay {
struct BSTScatterTableEntry { char pad00[0x10]; BSTScatterTableEntry* pNext; };   // the members used here

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableDefaultKVStorage_dtor_CustomEventRelay(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_CustomEventRelay(BSTScatterTableEntry* apArg1, int apArg2)
{
    apArg1->pNext = nullptr;
    BSTScatterTableDefaultKVStorage_dtor_CustomEventRelay(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CustomEventRelay

// @f4 0x141319570
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CustomEventTargets {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableDefaultKVStorage_dtor_CustomEventTargets(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_CustomEventTargets(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSTScatterTableDefaultKVStorage_dtor_CustomEventTargets(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CustomEventTargets

// @f4 0x1413195d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_56f6ce5b {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* Functor;
    void* sCachedValue;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&sCachedValue);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_56f6ce5b

// @f4 0x141319640
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_68ae5d28 {
struct MemoryManager;
struct CachedErrorMessage;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSFixedString_dtor(InternedString* text);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);

struct CachedErrorMessage
{
    const void* vtable;
    const void* Functor;
    InternedString sCachedValue;

    CachedErrorMessage* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_68ae5d28(uint32_t flags);
};

CachedErrorMessage* CachedErrorMessage::BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_68ae5d28(uint32_t flags)
{
    BSFixedString_dtor(&sCachedValue);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_68ae5d28

// @f4 0x1413196b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_a57a479d {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* Functor;
    void* sCachedValue;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&sCachedValue);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_a57a479d

// @f4 0x141319720
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_ba104fb8 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* Functor;
    void* sCachedValue;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&sCachedValue);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_ba104fb8

// @f4 0x141319790
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_d238acb2 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* Functor;
    void* sCachedValue;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&sCachedValue);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_d238acb2

// @f4 0x141319800
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_e2db3016 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* Functor;
    void* sCachedValue;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&sCachedValue);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_e2db3016

// @f4 0x141319870
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_b71d28fc(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x1413198c0
namespace ns_BSScript_Array_scalar_deleting_dtor {
struct MemoryManager;
struct Array;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);
void BSScript_Array_dtor(Array* function);

struct Array
{
    Array* BSScript_Array_scalar_deleting_dtor(uint32_t deleteFlags);
};

Array* Array::BSScript_Array_scalar_deleting_dtor(uint32_t deleteFlags)
{
    BSScript_Array_dtor(this);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }

    return this;
}
}   // namespace ns_BSScript_Array_scalar_deleting_dtor

// @f4 0x141319920
namespace ns_GameScript_CustomEventHandler_scalar_deleting_dtor {
struct CustomEventHandler;
struct IVirtualMachine;

struct CustomEventHandler
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    IVirtualMachine* pVM; // +0x10
    uint8_t pad18[0x10];
    unsigned char m28; // +0x28
};

struct IVirtualMachine
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char GameScript_CustomEventHandler_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_CustomEventHandler;
void* BSTScatterTableBase_dtor_CustomEventRelay(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* GameScript_CustomEventHandler_scalar_deleting_dtor(CustomEventHandler* apArg1, int apArg2)
{
    apArg1->m0 = GameScript_CustomEventHandler_vftable;
    BSTScatterTableBase_dtor_CustomEventRelay(&apArg1->m28, apArg2);
    if (apArg1->pVM != 0)
    {
        IVirtualMachine* value2 = apArg1->pVM;
        if (_InterlockedDecrement((long*)&apArg1->pVM->uiRefCount) == 0)
        {
            value2->vf0(1);
        }
    }
    BSTSingletonSDMBase_pinstanceS_CustomEventHandler = 0;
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
}   // namespace ns_GameScript_CustomEventHandler_scalar_deleting_dtor

// @f4 0x1413199b0
namespace ns_GameScript_Internal_CustomEventRelay_scalar_deleting_dtor {
struct CustomEventRelay {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSTScatterTableKernel_NoOpFunctor_CustomEventTargets(void* member);
void BSTScatterTableBase_KillTable_CustomEventTargets(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* GameScript_Internal_CustomEventRelay_scalar_deleting_dtor(CustomEventRelay* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable_CustomEventTargets(object->members, BSTScatterTableKernel_NoOpFunctor_CustomEventTargets, true);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_GameScript_Internal_CustomEventRelay_scalar_deleting_dtor

// @f4 0x141319a20
namespace ns_CustomEventTargets_scalar_deleting_dtor {
struct CustomEventTargets {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy(void* member);
void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* CustomEventTargets_scalar_deleting_dtor(CustomEventTargets* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(object->members, BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_CustomEventTargets_scalar_deleting_dtor

// @f4 0x141319ab0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_CustomEventRelay {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_CustomEventRelay(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_CustomEventRelay

// @f4 0x141319b00  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_CustomEventTargets {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_CustomEventTargets(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_CustomEventTargets

// @f4 0x141319c80  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_CustomEventRelay {
class CustomEventRelay;
struct BSTSmartPointer_GameScript_Internal_CustomEventRelay { CustomEventRelay* pPtr; };   // the members used here

// Initializes a handle object that keeps two reference-counted resources alive.
struct BSTScatterTableEntry {
    void* Key;   // offset 0
    void* Value;  // offset 8
    void* pNext;   // offset 0x10
};

extern "C" void BSScript_Object_IncRef(void* resource);

void BSTScatterTableKernel_ConstructEntry_CustomEventRelay(BSTScatterTableEntry* apEntry, void* apNext, layout::BSTSmartPointer_Object* aKey, BSTSmartPointer_GameScript_Internal_CustomEventRelay* aValue)
{
    if (!apEntry)
        return;
    apEntry->Key = aKey->pPtr;
    if (aKey->pPtr)
        BSScript_Object_IncRef(aKey->pPtr);
    apEntry->Value = aValue->pPtr;
    if (aValue->pPtr)
        _InterlockedIncrement((long*)aValue->pPtr);
    apEntry->pNext = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_CustomEventRelay

// @f4 0x141319ce0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_CustomEventTargets {
struct BSTSmartPointer_CustomEventTargets {
    void *pPtr;
};

struct BSTScatterTableEntry_CustomEventTargets {
    BSFixedString Key;
    BSTSmartPointer_CustomEventTargets Value;
    BSTScatterTableEntry_CustomEventTargets *pNext;
};

void __fastcall BSFixedString_ctor_2(BSFixedString *dst, const BSFixedString *src);

void __fastcall BSTScatterTableKernel_ConstructEntry_CustomEventTargets(
    BSTScatterTableEntry_CustomEventTargets *apEntry,
    BSTScatterTableEntry_CustomEventTargets *apNext,
    const BSFixedString *aKey,
    const BSTSmartPointer_CustomEventTargets *aValue)
{
    if (apEntry != nullptr) {
        BSFixedString_ctor_2(&apEntry->Key, aKey);
        apEntry->Value.pPtr = aValue->pPtr;
        if (aValue->pPtr != nullptr) {
            _InterlockedIncrement((long *)aValue->pPtr);
        }
        apEntry->pNext = apNext;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_CustomEventTargets

// @f4 0x141319d30  bsscript/bsscripttypetraitsarray.inl:56
namespace ns_BSScript_TypeTraits_CreateVarFromValue_Variable {
uint64_t BSScript_Variable_Assign();
uint64_t BSScript_Variable_Cleanup(uint64_t);

uint64_t BSScript_TypeTraits_CreateVarFromValue_Variable(uint64_t akValue, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(akValue) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(akValue) = 0;
    *reinterpret_cast<uint64_t*>(akValue + 0x8) = static_cast<uint64_t>(0);
    BSScript_Variable_Assign();
    BSScript_Variable_Cleanup(arg2);
    return akValue;
}
}   // namespace ns_BSScript_TypeTraits_CreateVarFromValue_Variable

// @f4 0x141319e40  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_CustomEventRelay {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_CustomEventRelay(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_CustomEventRelay

// @f4 0x141319e80  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_CustomEventTargets {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_CustomEventTargets(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_CustomEventTargets

// @f4 0x141319fd0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCustomEventHandler_2 {
struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCustomEventHandler_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCustomEventHandler_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCustomEventHandler_2

// @f4 0x14131a030  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptCustomEventHandler_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_BGSGameScriptCustomEventHandler_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSGameScriptCustomEventHandler_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptCustomEventHandler_2

// @f4 0x14131a090  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_CustomEventRelay {
struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint64_t m_next;
    HashEntry* pTerminator;
    uint64_t field_18;
    HashEntry* pTable;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_operator_assign_CustomEventRelay(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_CustomEventRelay(BSTScatterTableBase* table, layout::BSTSmartPointer_Object* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, reinterpret_cast<uint64_t>(aKey->pPtr), 0);

    HashEntry* found = 0;
    if (table->pTable) {
        HashEntry* entry = &table->pTable[hash & (table->uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == reinterpret_cast<uint64_t>(aKey->pPtr)) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->pTerminator);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_operator_assign_CustomEventRelay(aValue, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_CustomEventRelay

// @f4 0x14131a130  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_CustomEventTargets {
struct HashTable {
    uint32_t field_00;
    uint32_t uiSize;
    uint64_t m_next;
    HashEntry* pTerminator;
    uint64_t field_18;
    HashEntry* pTable;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_operator_assign_CustomEventTargets(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_CustomEventTargets(HashTable* table, BSFixedString* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, reinterpret_cast<uint64_t>(aKey->pData), 0);

    HashEntry* found = 0;
    if (table->pTable) {
        HashEntry* entry = &table->pTable[hash & (table->uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == reinterpret_cast<uint64_t>(aKey->pData)) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->pTerminator);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_operator_assign_CustomEventTargets(aValue, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_CustomEventTargets

// @f4 0x14131a1f0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_56f6ce5b_GetErrorMsg {
struct BSFixedString {
    const char* pData;
    bool operator==(const BSFixedString& rhs) const { return pData == rhs.pData; }
};

extern "C" {
    extern uint32_t BSFixedString_QEmptyString_local_static_guard;
    extern BSFixedString BSFixedString_QEmptyString_empty;
    void atexit_BSFixedString_QEmptyString_empty();
    int atexit(void (*fn)());
    BSFixedString* BSFixedString_ctor_char(BSFixedString* self, const char* s);
    void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* buf, const char* fmt, const char* arg);
    BSFixedString* BSFixedString_operator_shl(BSFixedString* self, const char* s);
    BSFixedString* BSFixedString_operator_assign(BSFixedString* self, const BSFixedString& rhs);
}

struct BSStringT {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : ""; }
};

struct CachedErrorMessageImpl {
    void* vtbl;
    const char** Functor;
    BSFixedString sCachedValue;

    // Formats and caches the error message string on first query.
    // src: PC_PDB_2019 0x14131a1f0
    void GetErrorMsg(BSFixedString* arMessage) const;
};

void CachedErrorMessageImpl::GetErrorMsg(BSFixedString* arMessage) const {
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (sCachedValue == BSFixedString_QEmptyString_empty) {
        const char* s = *Functor;
        {
            BSStringT b;
            BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&b, "%sCustom Events:", s);
            const char* c = b.CStr();
            BSFixedString_operator_shl(const_cast<BSFixedString*>(&sCachedValue), c);
        }
    }
    BSFixedString_operator_assign(arMessage, sCachedValue);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_56f6ce5b_GetErrorMsg

// @f4 0x14131a2c0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_68ae5d28_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptCustomEventHandler_lambda_68ae5d28_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_68ae5d28_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptCustomEventHandler_lambda_68ae5d28_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_68ae5d28_GetErrorMsg

// @f4 0x14131a340  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a57a479d_GetErrorMsg {
// BSScript interned text: one pointer to the shared characters.  src: RTTI / matched twin
struct BSFixedString {
    void* pData;

    bool operator==(const BSFixedString& other) const { return pData == other.pData; }
};

// The error whose parts are formatted into the message.  src: RTTI (class key)
struct ErrorSource;

// Stand-in for ?$CachedErrorMessageImpl@V<lambda_a57a479d66a0a79461bdfe3100fb0f41>@@@Internal@BSScript.
// src: RTTI, virtual function slot 1 (GetErrorMessage).
class CachedErrorMessageImpl_a57a479d {
public:
    BSFixedString& GetErrorMessage(BSFixedString& out);

    void* vtable;           // +0x00
    void*** source;         // +0x08
    BSFixedString message;  // +0x10
};

extern BSFixedString BSFixedString_QEmptyString_empty;   // shared empty name
extern uint32_t BSFixedString_QEmptyString_local_static_guard;        // set once the shared empty name exists
void atexit_BSFixedString_QEmptyString_empty_address();                 // release of the shared name at exit

void BSFixedString_ctor_char(BSFixedString* text, const char* chars);
int atexit_atonexit(void (*release)());
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* buffer, const char* input, void* value);
void BSFixedString_operator_shl(BSFixedString* text, const char* chars);
BSFixedString& BSFixedString_operator_assign(BSFixedString& dst, BSFixedString& src);

// Scratch used while formatting, with the produced text tagged on the end.
struct FormatScratch {
    char buffer[0x400];
    const char* text;
    int length;

    FormatScratch() : text(nullptr), length(0) {}
};

BSFixedString& CachedErrorMessageImpl_a57a479d::GetErrorMessage(BSFixedString& arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }

    if (message == BSFixedString_QEmptyString_empty) {
        FormatScratch scratch;
        BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&scratch, "Object save handle 0x%016I64X doesn't exist, custom event relay target will be dropped", **source);
        BSFixedString_operator_shl(&message, scratch.text ? scratch.text : "");
    }

    return BSFixedString_operator_assign(arMessage, message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a57a479d_GetErrorMsg

// @f4 0x14131a410  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ba104fb8_GetErrorMsg {
// Engine string handle, stored as one pointer-sized field.
struct BSFixedString {
    const char* pData;
};

struct CachedErrorMessageStandIn {
    void* field_00;
    void*** Functor;
    BSFixedString sCachedValue;
};

struct FormattedMessageBuffer {
    char text[0x400];
    const char* formatted;
    int length;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;

void BSFixedString_ctor_char(BSFixedString* message, const char* text);
void BSFixedString_operator_shl(BSFixedString* message, const char* text);
void atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
void* BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormattedMessageBuffer* buffer, const char* format, void* argument);
void* BSFixedString_operator_assign(void* name, BSFixedString* message);

// Virtual slot 1: formats the message once and binds it when the name is still the default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_ba104fb8_GetErrorMsg(CachedErrorMessageStandIn* self, void* arMessage) {
    const char* text = "";
    uint32_t guard = BSFixedString_QEmptyString_local_static_guard;
    if ((guard & 1) == 0) {
        guard |= 1;
        BSFixedString_QEmptyString_local_static_guard = guard;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, text);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (self->sCachedValue.pData == BSFixedString_QEmptyString_empty.pData) {
        FormattedMessageBuffer buffer;
        buffer.formatted = 0;
        buffer.length = 0;
        BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, "Object with save ID 0x%016I64X is missing, discarding custom event relay", **self->Functor);
        if (buffer.formatted != 0) {
            text = buffer.formatted;
        }
        BSFixedString_operator_shl(&self->sCachedValue, text);
    }
    return BSFixedString_operator_assign(arMessage, &self->sCachedValue);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ba104fb8_GetErrorMsg

// @f4 0x14131a4e0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptCustomEventHandler_lambda_d238acb2_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptCustomEventHandler_lambda_d238acb2_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_GetErrorMsg

// @f4 0x14131a560  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptCustomEventHandler_lambda_e2db3016_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptCustomEventHandler_lambda_e2db3016_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_GetErrorMsg

// @f4 0x14131a5e0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_CustomEventRelay {
// BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSTScatterTableEntry {
    void* Key;
    void* Value;
    BSTScatterTableEntry* pNext;
};

// BSTScatterTableKernel for keys BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> and values BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry* GetNewEntry(BSTScatterTableEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry* apTable)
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CustomEventRelay

// @f4 0x14131a640  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_CustomEventTargets {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<`anonymous_namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntry {
    void* Key;
    void* Value;
    BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntry* pNext;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<`anonymous_namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntry* presult = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CustomEventTargets

// @f4 0x14131a7c0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_CustomEventRelay()
{
}

// @f4 0x14131a7d0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_CustomEventTargets {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_CustomEventTargets()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_CustomEventTargets

// @f4 0x14131a7e0  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:56
// An object with two signed 32-bit values at +0x14 and +0x18.
struct Counter
{
	void* unk00;   // 00
	void* unk08;   // 08
	int unk10;     // 10
	int EventsMap_uiSize;   // 14
	int EventsMap_uiFree;  // 18

	bool GameScript_Internal_CustomEventRelay_QHasRelays() const;
};

// True when the two values differ (their difference is not zero).
bool Counter::GameScript_Internal_CustomEventRelay_QHasRelays() const
{
	return EventsMap_uiSize - EventsMap_uiFree != 0;
}

// @f4 0x14131a7f0  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_CustomEventHandler {
extern char BSTSingletonSDMBase_pinstanceS_CustomEventHandler;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_CustomEventHandler() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_CustomEventHandler() const
{
    return &BSTSingletonSDMBase_pinstanceS_CustomEventHandler;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_CustomEventHandler

// @f4 0x14131a800  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_QKey_CustomEventRelay(void* value)
{
    return value;
}

// @f4 0x14131a810  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_QKey_CustomEventTargets(void* value)
{
    return value;
}

// @f4 0x14131a820  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_CustomEventRelay(void* value)
{
    return value;
}

// @f4 0x14131a830  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_CustomEventTargets(void* value)
{
    return value;
}

// @f4 0x14131a840  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_CustomEventRelay {
struct BSTHashMapBase {
    char m_pad_0x0[0xc];
    int uiSize;
    int uiFree;
};
int BSTHashMapBase_QSize_CustomEventRelay(BSTHashMapBase* self) { return self->uiSize - self->uiFree; }
}   // namespace ns_BSTHashMapBase_QSize_CustomEventRelay

// @f4 0x14131a850  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_CustomEventTargets {
struct Obj {
    char m_pad_0x0[0xc];
    int uiSize;
    int uiFree;
};
int BSTHashMapBase_QSize_CustomEventTargets(Obj* self) { return self->uiSize - self->uiFree; }
}   // namespace ns_BSTHashMapBase_QSize_CustomEventTargets

// @f4 0x14131a860  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_CustomEventRelay {
struct BSTScatterTableBase
{
    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
};
unsigned int BSTScatterTableBase_QSizeImpl_CustomEventRelay(const BSTScatterTableBase* record)
{
    return record->uiSize - record->uiFree;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_CustomEventRelay

// @f4 0x14131a870  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_CustomEventTargets {
struct Record
{
    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
};
unsigned int BSTScatterTableBase_QSizeImpl_CustomEventTargets(const Record* record)
{
    return record->uiSize - record->uiFree;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_CustomEventTargets

// @f4 0x14131a880  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_CustomEventRelay {
extern char BSTScatterTableKernel_deadbeef_CustomEventRelay;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_CustomEventRelay() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_CustomEventRelay() const
{
    return &BSTScatterTableKernel_deadbeef_CustomEventRelay;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_CustomEventRelay

// @f4 0x14131a890  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_CustomEventTargets {
extern char BSTScatterTableKernel_deadbeef_CustomEventTargets;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_CustomEventTargets() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_CustomEventTargets() const
{
    return &BSTScatterTableKernel_deadbeef_CustomEventTargets;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_CustomEventTargets

// @f4 0x14131a8a0  bsscript/bsscriptarraywrapper.h:63
namespace ns_BSScript_ArrayWrapper_BSScript_Variable_QTypeInfo {
namespace BSScript {
class IVirtualMachine;
class Variable;

class TypeInfo {
public:
    enum RawType : unsigned int {
        kNone, kObject, kString, kInt, kFloat, kBool, kVar, kStruct,
        kObjectArray = 11, kStructArray = 17, kArrayEnd
    };

    explicit TypeInfo(RawType type) : bits(0) { rawType = type; }

    bool IsArray() const
    {
        return (rawType >= kObjectArray && rawType <= kStructArray) ||
               (rawType >= kArrayEnd && (bits & 1) != 0);
    }

    void SetArray()
    {
        if (!IsArray()) {
            if (rawType >= kArrayEnd)
                bits |= 1;
            else
                rawType = ArrayRawType(rawType);
        }
    }

private:
    static RawType ArrayRawType(RawType type)
    {
        return type >= kObjectArray && type <= kStructArray ? type : static_cast<RawType>(type + 10);
    }

    union {
        RawType rawType;
        uintptr_t bits;
    };
};

template <class T>
class ArrayWrapper {
public:
    static TypeInfo QTypeInfo(IVirtualMachine& vm);
};

// src: PC_PDB_2019 0x14131a8a0
template <>
TypeInfo ArrayWrapper<Variable>::QTypeInfo(IVirtualMachine&)
{
    const TypeInfo elementType(TypeInfo::kVar);
    TypeInfo arrayType(elementType);
    arrayType.SetArray();
    return arrayType;
}
}
}   // namespace ns_BSScript_ArrayWrapper_BSScript_Variable_QTypeInfo

// @f4 0x14131a8f0  bsscript/bsscripttypetraits.h:149
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSScript_TypeTraits_BSScript_Variable_QTypeInfo(char* p0)
{
    *reinterpret_cast<char**>(p0) = 0;
    *reinterpret_cast<uint32_t*>(p0) = 0x6;
    return p0;
}

// @f4 0x14131a910  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_CustomEventRelay {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_QValue_CustomEventRelay(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_CustomEventRelay

// @f4 0x14131a920  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_CustomEventTargets {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_QValue_CustomEventTargets(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_CustomEventTargets

// @f4 0x14131a930  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_CustomEventRelay {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableEntry_QValue_CustomEventRelay(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_CustomEventRelay

// @f4 0x14131a940  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_CustomEventTargets {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableEntry_QValue_CustomEventTargets(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_CustomEventTargets

// @f4 0x14131a950  bsscript/bsscriptarraywrapper.h:67
namespace ns_BSScript_ArrayWrapper_BSScript_Variable_QVariable {
void BSScript_Variable_Assign(void* a, void* b);

struct BSScript_Variable
{
    uint64_t VarType;
    uint64_t uiValue;
};

BSScript_Variable* BSScript_ArrayWrapper_BSScript_Variable_QVariable(void* self, BSScript_Variable* entry)
{
    entry->VarType = 0;
    *(uint32_t*)&entry->VarType = 0;
    entry->uiValue = 0;
    BSScript_Variable_Assign(entry, self);
    return entry;
}
}   // namespace ns_BSScript_ArrayWrapper_BSScript_Variable_QVariable

// @f4 0x14131a980  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_CustomEventRelay {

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
void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCustomEventHandler_2(BSTScatterTableBase* table, BSTScatterTableEntry* entries, uint32_t hash, BSTScatterTableEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_CustomEventRelay(BSTScatterTableBase* table)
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
			BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCustomEventHandler_2(table, table->pTable, hash, pentry);
		}
		++pentry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_CustomEventRelay

// @f4 0x14131aa90  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_CustomEventTargets {

struct ScatterEntry
{
	void* Key;
	void* Value;
	ScatterEntry* pNext;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t uiSize;
	uint32_t uiFree;
	uint32_t uiLastFree;
	ScatterEntry* pTerminator;
	void* unk18;
	ScatterEntry* pTable;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_CustomEventTargets(ScatterTable* table)
{
	uint32_t oldCapacity = table->uiSize;
	ScatterEntry* poldTable = table->pTable;
	uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, uinewsize * sizeof(ScatterEntry), 0, false));
	table->uiSize = uinewsize;
	table->uiFree = uinewsize;
	table->pTable = entries;
	table->uiLastFree = uinewsize;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = uinewsize; n != 0; --n)
		{
			slot->pNext = NULL;
			++slot;
		}
	}
	if (!poldTable)
		return;
	ScatterEntry* pentry = poldTable;
	uint32_t uioldsize = oldCapacity;
	while (uioldsize)
	{
		--uioldsize;
		if (pentry->pNext)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, pentry->Key, 0);
			BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler_2(table, table->pTable, hash, pentry);
		}
		++pentry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_CustomEventTargets

// @f4 0x14131aba0  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_BSScript_Array_Release {
class MemoryManager;

struct Array {
    volatile long uiRefCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSScript_Array_dtor(Array* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(Array* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0) {
        BSScript_Array_dtor(apPtr);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BSScript_Array_Release

// @f4 0x14131abf0  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_CustomEventRelay {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void BSTScatterTableBase_KillTable_CustomEventTargets(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void BSTScatterTableKernel_NoOpFunctor_CustomEventTargets_address(void* item);

// A BSIntrusiveRefCounted container.
struct CustomEventRelay {
    long uiRefCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void BSTSmartPointerIntrusiveRefCount_Release_CustomEventRelay(CustomEventRelay* apPtr)
{
    if (apPtr != NULL && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
    {
        BSTScatterTableBase_KillTable_CustomEventTargets(apPtr->contents, BSTScatterTableKernel_NoOpFunctor_CustomEventTargets_address, true);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_CustomEventRelay

// @f4 0x14131ac50  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_CustomEventTargets_Release {
struct MemoryManager;
struct ReleaseEntries;
struct ReleaseEntry;
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy(ReleaseEntry* entry);
void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(ReleaseEntries* entries, void (*release)(ReleaseEntry*), bool releaseStorage);

struct CustomEventTargets
{
    long uiRefCount;
    uint32_t flags;
    void* owner;
    ReleaseEntries* entries;
};

void BSTSmartPointerIntrusiveRefCount_CustomEventTargets_Release(CustomEventTargets* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
    {
        BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(reinterpret_cast<ReleaseEntries*>(&apPtr->entries), BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_CustomEventTargets_Release

// @f4 0x14131acb0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_CustomEventRelay {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_CustomEventRelay(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_CustomEventRelay(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_CustomEventRelay(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_CustomEventRelay

// @f4 0x14131ad00  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_CustomEventTargets {
struct Entry;
struct RemovalPolicy {};

struct Table
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    bool Remove(const uint64_t& key);
};

struct ScriptRegistry
{
    void* owner;
    Table table;

    bool BSTHashMapBase_Remove_CustomEventTargets(const uint64_t& key);
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_CustomEventTargets(Table* table, Entry* entries, uint32_t hash,
                   const uint64_t& key, const RemovalPolicy& policy);

inline bool Table::Remove(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    const RemovalPolicy policy;
    return BSTScatterTableKernel_ConditionalRemoveAt_CustomEventTargets(this, entries, hash, key, policy);
}

bool ScriptRegistry::BSTHashMapBase_Remove_CustomEventTargets(const uint64_t& aKey)
{
    return table.Remove(aKey);
}
}   // namespace ns_BSTHashMapBase_Remove_CustomEventTargets

// @f4 0x14131ad50  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_CustomEventRelay {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_CustomEventRelay(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_CustomEventRelay(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_CustomEventRelay(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_CustomEventRelay

// @f4 0x14131ad70  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_CustomEventTargets {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_CustomEventTargets(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_CustomEventTargets(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_CustomEventTargets(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_CustomEventTargets

// @f4 0x14131ad90  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_CustomEventRelay {
extern "C" {
    void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, int seed);
    void BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(void* dst, const void* src);
    void BSTSmartPointer_operator_assign_CustomEventRelay(void* dst, const void* src);
    void BSTScatterTableDefaultKVStorage_dtor_CustomEventRelay(void* slot);
}

struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;
};


struct BSTScatterTableBase {
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t pad0c;
    Entry* pTerminator;
    uint64_t pad18;
    Entry* pTable;

    // src: reasoned name
    Iter ScatterTable_Erase(Iter pos);
};


// Erases an occupied entry from a 24-byte scatter-table and returns the next valid iterator.
Iter BSTScatterTableBase::ScatterTable_Erase(Iter aWhere)
{
    Entry* cur = aWhere.cur;
    if (cur) {
        Entry* next = cur->next;
        if (next) {
            Entry* toFree;
            if (next == pTerminator) {
                uint32_t h;
                BSCRC32_GenerateCRC_uint64(&h, cur->key, 0);
                Entry* pprev = &pTable[h & (uiSize - 1)];
                if (pprev != cur) {
                    if (pprev->next != cur) {
                        do {
                            pprev = pprev->next;
                        } while (pprev->next != cur);
                    }
                    pprev->next = pTerminator;
                }
                toFree = cur;
                ++cur;
            } else {
                BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(cur, next);
                BSTSmartPointer_operator_assign_CustomEventRelay(&cur->val, &next->val);
                cur->next = next->next;
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->next = NULL;
            BSTScatterTableDefaultKVStorage_dtor_CustomEventRelay(toFree);
            ++uiFree;
        }
        bool go = true;
        Entry* end = aWhere.end;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Iter ret;
    ret.cur = cur;
    ret.end = aWhere.end;
    return ret;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_CustomEventRelay

// @f4 0x14131ae90  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_CustomEventTargets {
extern "C" {
    void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, int seed);
    void BSFixedString_operator_assign(void* dst, const void* src);
    void BSTSmartPointer_operator_assign_CustomEventTargets(void* dst, const void* src);
    void BSTScatterTableDefaultKVStorage_dtor_CustomEventTargets(void* slot);
}

struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;
};


struct Table {
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t pad0c;
    Entry* pTerminator;
    uint64_t pad18;
    Entry* pTable;

    // src: reasoned name
    Iter ScatterTable_Erase(Iter pos);
};


// Erases an occupied entry from a 24-byte scatter-table and returns the next valid iterator.
Iter Table::ScatterTable_Erase(Iter aWhere)
{
    Entry* cur = aWhere.cur;
    if (cur) {
        Entry* next = cur->next;
        if (next) {
            Entry* toFree;
            if (next == pTerminator) {
                uint32_t h;
                BSCRC32_GenerateCRC_uint64(&h, cur->key, 0);
                Entry* pprev = &pTable[h & (uiSize - 1)];
                if (pprev != cur) {
                    if (pprev->next != cur) {
                        do {
                            pprev = pprev->next;
                        } while (pprev->next != cur);
                    }
                    pprev->next = pTerminator;
                }
                toFree = cur;
                ++cur;
            } else {
                BSFixedString_operator_assign(cur, next);
                BSTSmartPointer_operator_assign_CustomEventTargets(&cur->val, &next->val);
                cur->next = next->next;
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->next = NULL;
            BSTScatterTableDefaultKVStorage_dtor_CustomEventTargets(toFree);
            ++uiFree;
        }
        bool go = true;
        Entry* end = aWhere.end;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Iter ret;
    ret.cur = cur;
    ret.end = aWhere.end;
    return ret;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_CustomEventTargets

// @f4 0x14131af90  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_CustomEventRelay {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_CustomEventRelay(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_CustomEventRelay(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_CustomEventRelay(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_CustomEventRelay

// @f4 0x14131afe0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_CustomEventTargets {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_CustomEventTargets(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_CustomEventTargets(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_CustomEventTargets(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_CustomEventTargets

// @f4 0x14131b040  bscore/BSTScatterTable.h:1030
namespace ns_BSTScatterTableBase_ReserveImpl_CustomEventRelay {
struct Slot {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t link;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint64_t pTerminator;
    uint64_t field_18;
    Slot* pTable;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Allocates the slot array of an empty table, sized to a power of two of at least the requested count.
void BSTScatterTableBase_ReserveImpl_CustomEventRelay(BSTScatterTableBase* table, uint32_t auiSize)
{
    if (auiSize == 0)
        return;
    if (table->pTable != 0 || table->uiSize != 0)
        return;
    uint32_t size = 1;
    uint32_t steps = 31;
    while (size < auiSize) {
        if (steps-- == 0)
            break;
        size += size;
    }
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Slot* slots = static_cast<Slot*>(MemoryManager_Instance_cbuffer.Allocate(size * sizeof(Slot), 0, false));
    table->pTable = slots;
    if (!slots)
        return;
    table->uiSize = size;
    table->uiFree = size;
    table->uiLastFree = size;
    for (; size != 0; --size) {
        slots->link = 0;
        ++slots;
    }
}
}   // namespace ns_BSTScatterTableBase_ReserveImpl_CustomEventRelay

// @f4 0x14131b190  bscore/BSTScatterTable.h:1621
extern "C" {
    void BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(void* param);
    void BSTSmartPointer_operator_assign_CustomEventRelay(void* param1, void* param2);
}

void BSTScatterTableDefaultKVStorage_Set_BSTSmartPointer_BSScript_Object_BGSGameScriptCustomEventHandler(void* param, void* aRhs) {
    BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(param);
    BSTSmartPointer_operator_assign_CustomEventRelay((uint8_t*)param + 8, (uint8_t*)aRhs + 8);
}

// @f4 0x14131b1c0  bscore/BSTScatterTable.h:1619
extern "C" {
    void BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(void* param);
    void BSTSmartPointer_operator_assign_CustomEventRelay(void* param1, void* param2);
}

void BSTScatterTableDefaultKVStorage_Set_BSTSmartPointer_BSScript_Object_BGSGameScriptCustomEventHandler_2(void* self, void* aKey, void* aValue) {
    void* rbx = self;
    void* rdi = aValue;

    BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(rbx);

    void* arg_rcx = (uint8_t*)rbx + 0x8;
    void* arg_rdx = rdi;

    BSTSmartPointer_operator_assign_CustomEventRelay(arg_rcx, arg_rdx);
}

// @f4 0x14131b1f0  bscore/BSTScatterTable.h:1621
extern "C" {
    void BSFixedString_operator_assign(void* param);
    void BSTSmartPointer_operator_assign_CustomEventTargets(void* param1, void* param2);
}

void BSTScatterTableDefaultKVStorage_Set_BSFixedString_BSTSmartPointer_CustomEventTargets_BGSGameScriptCustomEventH(void* param, void* aRhs) {
    BSFixedString_operator_assign(param);
    BSTSmartPointer_operator_assign_CustomEventTargets((uint8_t*)param + 8, (uint8_t*)aRhs + 8);
}

// @f4 0x14131b220  bscore/BSTScatterTable.h:1619
extern "C" {
    void BSFixedString_operator_assign(void* param);
    void BSTSmartPointer_operator_assign_CustomEventTargets(void* param1, void* param2);
}

void BSTScatterTableDefaultKVStorage_Set_BSFixedString_BSTSmartPointer_CustomEventTargets_BGSGameScriptCustomEventH_2(void* self, void* aKey, void* aValue) {
    void* rbx = self;
    void* rdi = aValue;

    BSFixedString_operator_assign(rbx);

    void* arg_rcx = (uint8_t*)rbx + 0x8;
    void* arg_rdx = rdi;

    BSTSmartPointer_operator_assign_CustomEventTargets(arg_rcx, arg_rdx);
}

// @f4 0x14131b270  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCustomEventHandler_2 {
struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_CustomEventRelay(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCustomEventHandler_2(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_CustomEventRelay(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCustomEventHandler_2

// @f4 0x14131b3c0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler_2 {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_CustomEventTargets(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_CustomEventTargets(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler_2

// @f4 0x14131b510  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCustomEventHandler_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCustomEventHandler(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_CustomEventRelay(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCustomEventHandler_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCustomEventHandler(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_CustomEventRelay(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCustomEventHandler_2

// @f4 0x14131b5a0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptCustomEventHandler_2 {
struct Entry
{
    const void* Key;
    void* Value;
    Entry* pNext;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const void* key, uint32_t seed);

struct FunctionTable
{
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    bool BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler(Entry* storage, uint32_t hash, const void* const& key,
                       void* const& value, bool* inserted);
    void BSTScatterTableBase_Rehash_CustomEventTargets();
    void BSTScatterTableBase_SetAtImpl_BGSGameScriptCustomEventHandler_2(const void* const& key, void* const& value);
};

void FunctionTable::BSTScatterTableBase_SetAtImpl_BGSGameScriptCustomEventHandler_2(const void* const& aKey, void* const& aValue)
{
    uint32_t hashValue;
    BSCRC32_GenerateCRC_uint64(&hashValue, aKey, 0);
    const uint32_t hash = hashValue;
    bool functor;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler(entries, hash, aKey, aValue, &functor))
        BSTScatterTableBase_Rehash_CustomEventTargets();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptCustomEventHandler_2

// @f4 0x14131b870  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_b71d28fc {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_b71d28fc;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* _Callee__Object_pcastedEventSource;
    void* _Callee__Object_prootType;
    void* _Callee__Object_aArgsA;
    void* _Callee__Object_arVM;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_b71d28fc0f58e163d52c746c9185a6bc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_b71d28fc_Copy(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_b71d28fc;
        copy->_Callee__Object_pcastedEventSource = impl->_Callee__Object_pcastedEventSource;
        copy->_Callee__Object_prootType = impl->_Callee__Object_prootType;
        copy->_Callee__Object_aArgsA = impl->_Callee__Object_aArgsA;
        copy->_Callee__Object_arVM = impl->_Callee__Object_arVM;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_b71d28fc

// @f4 0x14131b900  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_b71d28fc {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_b71d28fc...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdab71d28fcFuncImpl
{
    virtual Lambdab71d28fcFuncImpl* _Copy(void* where) = 0;
    virtual Lambdab71d28fcFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdab71d28fcFuncImpl() {}

    void* _Callee__Object_pcastedEventSource;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdab71d28fcFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_b71d28fc

// @f4 0x14131b960  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_b71d28fc {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptCustomEventHandler_lambda_b71d28fc_operator_call(void*);

void std_Func_impl_Do_call_lambda_b71d28fc(Object* apArg1)
{
    BGSGameScriptCustomEventHandler_lambda_b71d28fc_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_b71d28fc

// @f4 0x14131b970  VC/xrefwrap:326
void* std_Callable_base_lambda_b71d28fc_0_Get_BGSGameScriptCustomEventHandler(void* value)
{
    return value;
}

// @f4 0x14131b980  VC/xrefwrap:321
void* std_Callable_base_lambda_b71d28fc_0_Get_BGSGameScriptCustomEventHandler_2(void* value)
{
    return value;
}

// @f4 0x14131b990  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_b71d28fc {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_b71d28fc(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_b71d28fc

// @f4 0x14131b9a0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_b71d28fc {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_b71d28fc;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* _Callee__Object_pcastedEventSource;
    void* _Callee__Object_prootType;
    void* _Callee__Object_aArgsA;
    void* _Callee__Object_arVM;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_b71d28fc0f58e163d52c746c9185a6bc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_b71d28fc_Move(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_b71d28fc;
        copy->_Callee__Object_pcastedEventSource = impl->_Callee__Object_pcastedEventSource;
        copy->_Callee__Object_prootType = impl->_Callee__Object_prootType;
        copy->_Callee__Object_aArgsA = impl->_Callee__Object_aArgsA;
        copy->_Callee__Object_arVM = impl->_Callee__Object_arVM;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_b71d28fc

// @f4 0x14131ba30  VC/functional:239
// src: reasoned name

extern unsigned char lambda_b71d28fc_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_b71d28fc()
{
    return lambda_b71d28fc_RTTI_Type_Descriptor;
}

// @f4 0x14131ba40  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_b71d28fc {
struct MemoryManager;
struct ScrapHeap;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, size_t alignment);

struct ScratchEntryAllocator
{
    void* BSTThreadScrapSTLAllocator_allocate_lambda_b71d28fc(size_t count);
};

void* ScratchEntryAllocator::BSTThreadScrapSTLAllocator_allocate_lambda_b71d28fc(size_t aiCount)
{
    const size_t entrySize = 48;
    const size_t entryAlignment = 8;
    const size_t uiallocSizeC = aiCount * entrySize;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, uiallocSizeC, entryAlignment);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_b71d28fc

// @f4 0x14131ba90  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_b71d28fc {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_b71d28fc(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_b71d28fc

// @f4 0x142ad3260  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptCustomEventHandler {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSGameScriptCustomEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptCustomEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptCustomEventHandler()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptCustomEventHandler, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptCustomEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptCustomEventHandler

// @f4 0x142ad3290  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptCustomEventHandler {
extern unsigned char sEmptyStateNameC_BGSGameScriptCustomEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptCustomEventHandler();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptCustomEventHandler()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptCustomEventHandler, "");
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptCustomEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptCustomEventHandler

// @f4 0x142ad32c0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptCustomEventHandler {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSGameScriptCustomEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptCustomEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptCustomEventHandler()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptCustomEventHandler, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptCustomEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptCustomEventHandler

// @f4 0x142ad32f0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptCustomEventHandler {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSGameScriptCustomEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptCustomEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptCustomEventHandler()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptCustomEventHandler, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptCustomEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptCustomEventHandler

// @f4 0x142ad3320  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptCustomEventHandler {
struct FixedString;
extern FixedString sUngroupedPropertyGroupNameC_BGSGameScriptCustomEventHandler;

void BSFixedString_ctor_char(FixedString* string, const char* text);
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptCustomEventHandler();
int atexit_atonexit(void (*cleanup)());

int init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptCustomEventHandler()
{
    BSFixedString_ctor_char(&sUngroupedPropertyGroupNameC_BGSGameScriptCustomEventHandler, "");
    return atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptCustomEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptCustomEventHandler

// @f4 0x142ad3350  game/script/BGSGameScriptUtils.h:49
namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptCustomEventHandler {
class BSFixedString;

extern BSFixedString sUserFlagConditional_BGSGameScriptCustomEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptCustomEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSGameScriptCustomEventHandler()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSGameScriptCustomEventHandler, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSGameScriptCustomEventHandler);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptCustomEventHandler

// @f4 0x142bf73d0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptCustomEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSGameScriptCustomEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptCustomEventHandler() { BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptCustomEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptCustomEventHandler

// @f4 0x142bf73e0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptCustomEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSGameScriptCustomEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptCustomEventHandler() { BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptCustomEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptCustomEventHandler

// @f4 0x142bf73f0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptCustomEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSGameScriptCustomEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptCustomEventHandler() { BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptCustomEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptCustomEventHandler

// @f4 0x142bf7400
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptCustomEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSGameScriptCustomEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptCustomEventHandler() { BSFixedString_dtor(&sStateVarNameC_BGSGameScriptCustomEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptCustomEventHandler

// @f4 0x142bf7410
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptCustomEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSGameScriptCustomEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptCustomEventHandler() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptCustomEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptCustomEventHandler

// @f4 0x142bf7420
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptCustomEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSGameScriptCustomEventHandler;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptCustomEventHandler() { BSFixedString_dtor(&sUserFlagConditional_BGSGameScriptCustomEventHandler); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptCustomEventHandler
