// Functions of game/script/eventhandlers/BGSGameScriptCustomEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include <atomic>
#include <stdint.h>
#include <string.h>

// @f4 0x1413129c0
namespace ns_GameScript_CustomEventHandler_ctor {
// The vftable installed into the handler at +0x00.  src: RTTI
extern "C" char GameScript_CustomEventHandler_vftable[];
// The vftable of the embedded handler object at +0x38.  src: RTTI
extern "C" char BSTScatterTableKernel_deadbeef_285[];

// Singleton slot recorded when a handler is constructed.
extern void* BSTSingletonSDMBase_pinstanceS_313;
// Global game object; the pointer it exposes at +0xb0 is adopted by the handler.
extern void* volatile BSTSingletonSDMBase_pinstanceS_45;

// Refcounted game object: hidden vfptr at +0x00, refcount at +0x08.  src: RTTI
struct RefCounted {
    volatile long refCount; // +0x08
    virtual void release(unsigned int flags);
};

namespace GameScript {

class CustomEventHandler {
public:
    void* volatile vfptr;         // +0x00
    uint64_t unk08;               // +0x08
    RefCounted* volatile handler; // +0x10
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
    uint32_t unk2c;               // +0x2c
    uint32_t unk30;               // +0x30
    uint32_t unk34;               // +0x34
    void* volatile handlerVft;    // +0x38
    uint32_t unk40;               // +0x40
    uint32_t unk44;               // +0x44
    uint32_t unk48;               // +0x48
    uint32_t unk4c;               // +0x4c

    CustomEventHandler();
};

// src: RTTI (??_7CustomEventHandler@GameScript@@6B@)
CustomEventHandler::CustomEventHandler() {
    void* selfPtr = &unk08;
    BSTSingletonSDMBase_pinstanceS_313 = selfPtr ? (char*)selfPtr - 8 : nullptr;

    vfptr = &GameScript_CustomEventHandler_vftable;
    handler = nullptr;
    unk18 = 0;
    unk1c = 0;
    uint64_t observed = unk18Pair;
    (void)observed;
    unk2c = 0;
    unk30 = 0;
    unk34 = 0;
    unk48 = 0;
    unk4c = 0;
    handlerVft = &BSTScatterTableKernel_deadbeef_285;

    void* owner = BSTSingletonSDMBase_pinstanceS_45;
    RefCounted* prev = handler;
    RefCounted* next = *(RefCounted**)((char*)owner + 0xb0);
    if (next != prev) {
        if (next)
            _InterlockedIncrement(&next->refCount);
        handler = next;
        if (prev) {
            if (_InterlockedDecrement(&prev->refCount) == 0)
                prev->release(1);
        }
    }
}

} // namespace GameScript
}   // namespace ns_GameScript_CustomEventHandler_ctor

// @f4 0x141312a60
namespace ns_GameScript_CustomEventHandler_dtor {
void BSTScatterTableBase_dtor_BGSGameScriptCustomEventHandler(char*);
extern char GameScript_CustomEventHandler_vftable[];
extern char* BSTSingletonSDMBase_pinstanceS_313;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_CustomEventHandler_dtor(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0x28) - 0x28)) = GameScript_CustomEventHandler_vftable;
    BSTScatterTableBase_dtor_BGSGameScriptCustomEventHandler((arg0 + 0x28));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x10));
    if (value2 != 0) {
        long value3 = _InterlockedDecrement(reinterpret_cast<long*>((value2 + 0x8)));
        if (value3 == 0) {
            char* value4 = *reinterpret_cast<char**>(value2);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value2))[0](value2, 1);
        }
    }
    BSTSingletonSDMBase_pinstanceS_313 = 0;
}
}   // namespace ns_GameScript_CustomEventHandler_dtor

// @f4 0x141312ab0
namespace ns_GameScript_CustomEventHandler_DropAllRunningData {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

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

void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCustomEventHandler(Entry* entry, void** value) throw();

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
        uint32_t size;              // 0x2c
        uint32_t freeCount;         // 0x30
        uint32_t lastFree;          // 0x34
        char pad38[0x10];
        Entry* entries;   // 0x48
    };

    // src: PC_PDB_2019 0x141312ab0
    void CustomEventHandler::DropAllRunningData()
    {
        ScopedMemoryContext memoryContext(0x12);
        BSAutoLock lock(&CustomEventLock);
        Entry* entry = entries;
        if (entry)
        {
            uint32_t remaining = size;
            if (remaining)
            {
                do
                {
                    --remaining;
                    if (entry->next)
                    {
                        BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCustomEventHandler(entry, &entry->value);
                        entry->next = 0;
                        ((RelayStorage*)entry)->~RelayStorage();
                    }
                    ++entry;
                } while (remaining);
            }
        }
        else
        {
            size = 0;
        }
        freeCount = size;
        lastFree = size;
    }
}
}   // namespace ns_GameScript_CustomEventHandler_DropAllRunningData

// @f4 0x141313320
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
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned &, unsigned __int64, unsigned) throw();
extern char BSTScatterTableKernel_deadbeef_286;
extern void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCustomEventHandler_2(const BSFixedString &, const void *) throw();
extern void BSTScatterTableBase_KillTable_BGSGameScriptCustomEventHandler_2(void *, decltype(BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCustomEventHandler_2) &, bool) throw();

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
        : capacity(0), freeCount(0), freeOffset(0), sentinel(&BSTScatterTableKernel_deadbeef_286),
          entries(0) {}
    ~Table() { BSTScatterTableBase_KillTable_BGSGameScriptCustomEventHandler_2(this, BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCustomEventHandler_2, true); }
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
struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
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
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, reinterpret_cast<uint64_t>(key.pPtr), 0);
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

// @f4 0x1413136f0
namespace ns_GameScript_CustomEventHandler_UnregisterForAllCustomEvents {
void BSTScatterTableBase_ConditionalRemoveImpl_lambda_0fad5b1f(void* list, void** item);

struct Holder {
    uint8_t unk00[0x18];
    BSSpinLock lock;
    uint8_t unk20[8];
    uint8_t list28;
};

void GameScript_CustomEventHandler_UnregisterForAllCustomEvents(Holder* holder, void** item)
{
    if (*item == 0)
        return;

    BSSpinLock* lock = &holder->lock;
    lock->Lock(0);

    void* local = item;
    BSTScatterTableBase_ConditionalRemoveImpl_lambda_0fad5b1f(&holder->list28, &local);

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

// @f4 0x141313770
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
struct RelayEntry
{
    BSScript::Object* pKey;                                         // 0x00
    BSTSmartPointer<GameScript::Internal::CustomEventRelay> Value;   // 0x08
    RelayEntry* pNext;                                              // 0x10
};

// The relay map of a custom event handler: a scatter table keyed by the script object.  // src: PC_PDB_2019
struct CustomEventRelayMap
{
    char pad00[0x0c];
    uint32_t uiSize;            // 0x0c
    char pad10[0x08];
    RelayEntry* pTerminator;    // 0x18
    char pad20[0x08];
    RelayEntry* pTable;         // 0x28

    bool Find(uint32_t auiHash, const BSTSmartPointer<BSScript::Object>& apKey, RelayEntry*& apEntry) const
    {
        apEntry = 0;
        RelayEntry* entries = pTable;
        if (entries)
        {
            RelayEntry* entry = &entries[auiHash & (uiSize - 1)];
            if (entry && entry->pNext)
            {
                do
                {
                    if (entry->pKey == apKey.pPtr)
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
        CustomEventRelayMap CustomEventRelays;             // 0x20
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
extern const char string_2[];       // the empty string of the pool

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
extern void BSTScatterTableBase_KillTable_BGSGameScriptCustomEventHandler_2(void* apTable, void (*apFunctor)(), bool abDeallocate);
extern void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCustomEventHandler_2();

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
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }

    if (asEventName.pData == BSFixedString_QEmptyString_empty.pData)
        return;

    BSSpinLock* pLock = &this->CustomEventLock;
    pLock->Lock();

    uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(apEventSource.pPtr), 0);

    RelayEntry* pEntry;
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
                BSTScatterTableBase_KillTable_BGSGameScriptCustomEventHandler_2(&pRelay->EventsMap, BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCustomEventHandler_2, true);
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

// @f4 0x141313910
namespace ns_GameScript_CustomEventHandler_DumpPersistenceInformationToLog {
struct Object
{
    const char* text;
};

extern "C" Object BSFixedString_QEmptyString_empty;
extern "C" uint32_t BSFixedString_QEmptyString_local_static_guard;
extern "C" const char string_2;
extern "C" uint8_t atexit_BSFixedString_QEmptyString_empty_address;

void BSFixedString_ctor_char(void* object, const char* text);
void atexit_atonexit(void* target);
bool GameScript_CustomEventHandler_DumpInformationToLogImpl(void* object, bool flag, void* arg2, void* arg3, Object* name, void* arg4);

bool GameScript_CustomEventHandler_DumpPersistenceInformationToLog(void* object, void* arg2, void* arg3, void* arg4)
{
    uint32_t flags = BSFixedString_QEmptyString_local_static_guard;
    Object* name = &BSFixedString_QEmptyString_empty;

    if ((flags & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = flags | 1;
        BSFixedString_ctor_char(name, &string_2);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty_address);
    }

    return GameScript_CustomEventHandler_DumpInformationToLogImpl(object, true, arg2, arg3, name, arg4);
}
}   // namespace ns_GameScript_CustomEventHandler_DumpPersistenceInformationToLog

// @f4 0x1413139b0
namespace ns_GameScript_CustomEventHandler_DumpEventInformationToLog {
void GameScript_CustomEventHandler_DumpInformationToLogImpl(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void GameScript_CustomEventHandler_DumpEventInformationToLog(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	GameScript_CustomEventHandler_DumpInformationToLogImpl(auiArg0, 0, auiArg1, auiArg2, auiArg3, auiArg4);
}
}   // namespace ns_GameScript_CustomEventHandler_DumpEventInformationToLog

// @f4 0x1413139e0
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
class FixedLengthMemoryManagementPol;

// src: PC_PDB_2019 (BSStringT<char,64,FixedLengthMemoryManagementPol>; only the parts used here)
template <class T, unsigned int N, class Policy>
class BSStringT
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    int SPrintF(const char* apFormat, ...) throw();

    T cBuffer[N];        // 00
    T* pString;          // 40
    uint16_t sLen;       // 48
    uint16_t sMaxLen;    // 4a
};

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
        BSScript::Object* pObject;                  // 00 key
        Internal::CustomEventRelay* pRelay;         // 08 value
        CustomEventRelayEntry* pNext;               // 10 chain link, null when the slot is free
    };

    // src: PC_PDB_2019 (BSTHashMap<..., BSTDefaultScatterTable>; only the parts used here)
    struct CustomEventRelayMap
    {
        uint32_t pad00[3];
        uint32_t uiCapacity;                        // 0c
        char pad10[0x28 - 0x10];
        CustomEventRelayEntry* pEntries;            // 28

        CustomEventRelayEntry* End() const { return pEntries ? pEntries + uiCapacity : 0; }
    };

    // Reasoned: the header line's message lambda (captures the line prefix).
    struct HeaderMessage
    {
        const char* pLinePrefix;
    };

    // Reasoned: the per-relay lambda's captures.
    struct RelayDumper
    {
        bool bIncludePersistenceInfo;               // 00
        unsigned __int64 uiObject;                  // 08
        const BSFixedString& rScriptName;           // 10
        BSScript::ErrorLogger& rLogger;             // 18
        BSStringT<char, 64, FixedLengthMemoryManagementPol>& rPrefix;   // 20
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
BSContainer::ForEachResult lambda_f2366b67_operator_call(const GameScript::RelayDumper* apDumper, BSScript::Object* const& arpObject,
                                         GameScript::Internal::CustomEventRelay* const& arpRelay) throw();

// "%s\t": the indented line prefix.
extern const char string_1048[];

// src: PC_PDB_2019 0x1413139e0 (Game/Script/EventHandlers/BGSGameScriptCustomEventHandler.cpp)
// Logs a header line, then every custom event relay of the given object.
void GameScript::CustomEventHandler::DumpInformationToLogImpl(bool aIncludePersistenceInfo, const char* apLinePrefix,
                                                              unsigned __int64 aObject, const BSFixedString& aScriptName,
                                                              BSScript::ErrorLogger& arLogger) const
{
    BSStringT<char, 64, FixedLengthMemoryManagementPol> kPrefix;
    kPrefix.SPrintF(string_1048, apLinePrefix);
    HeaderMessage kHeader = { apLinePrefix };
    arLogger.PostError(kHeader, BSScript::ErrorLogger::kInfo);

    BSAutoLock<BSSpinLock> kLock(const_cast<BSSpinLock&>(CustomEventLock));
    RelayDumper kDumper = { aIncludePersistenceInfo, aObject, aScriptName, arLogger, kPrefix };
    CustomEventRelayEntry* pEntries = CustomEventRelays.pEntries;
    CustomEventRelayEntry* pEntry = 0;
    CustomEventRelayEntry* pScanEnd = 0;
    if (pEntries)
    {
        pEntry = pEntries;
        pScanEnd = pEntries + CustomEventRelays.uiCapacity;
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
        eResult = lambda_f2366b67_operator_call(&kDumper, pEntry->pObject, pEntry->pRelay);
        do
            ++pEntry;
        while (pEntry < pScanEnd && !pEntry->pNext);
    }
}
}   // namespace ns_GameScript_CustomEventHandler_DumpInformationToLogImpl

// @f4 0x141313b80
namespace ns_GameScript_Internal_CustomEventRelay_CustomEventToFunctionName {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string) throw();

    const char* data;
};

extern const char string_2[];

struct FormatBuffer
{
    char buffer[0x400];     // 0x000
    char* pString;          // 0x400
    uint32_t length;        // 0x408
};

const char* BSFixedString_QString(void* name);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormatBuffer* out, const char* format, const char* arg);

void GameScript_Internal_CustomEventRelay_CustomEventToFunctionName(void* source, BSFixedString* result)
{
    FormatBuffer text;
    text.pString = 0;
    text.length = 0;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&text, "::remote_%s", BSFixedString_QString(source));
    *result = text.pString ? text.pString : string_2;
}
}   // namespace ns_GameScript_Internal_CustomEventRelay_CustomEventToFunctionName

// @f4 0x141313f10
namespace ns_GameScript_Internal_CustomEventRelay_RemoveAllRelays {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Member member;

    void GameScript_Internal_CustomEventRelay_RemoveAllRelays(Arg* arg);
};

void BSTScatterTableBase_ConditionalRemoveImpl_lambda_285bdf1b(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void Owner::GameScript_Internal_CustomEventRelay_RemoveAllRelays(Arg* arg)
{
    Arg* copy = arg;
    BSTScatterTableBase_ConditionalRemoveImpl_lambda_285bdf1b(&member, &copy);
}
}   // namespace ns_GameScript_Internal_CustomEventRelay_RemoveAllRelays

// @f4 0x141314120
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

struct Table {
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
};

struct SaveLoadInterface;

struct SaveLoadInterfaceVtbl {
    uint64_t pad[0xa0 / 8];
    void* (*getScriptObject)(SaveLoadInterface* self);
};

struct SaveLoadInterface {
    SaveLoadInterfaceVtbl* vtbl;
};

struct Relay {
    Table events;
};

void GameScript_Internal_CustomEventRelay_PreSave(const Relay* relay, SaveLoadInterface* arSaveLoadInterface)
{
    TableIterator it = relay->events.begin();
    TableIterator last = relay->events.end();
    while (it != last) {
        SaveLoadInterfaceVtbl* vtbl = arSaveLoadInterface->vtbl;
        void* scriptObject = vtbl->getScriptObject(arSaveLoadInterface);
        BSScript_Internal_WritableStringTable_AddToStringTable(scriptObject, it.cur);
        ++it;
    }
}
}   // namespace ns_GameScript_Internal_CustomEventRelay_PreSave

// @f4 0x1413141d0
namespace ns_GameScript_Internal_CustomEventRelay_Save {
namespace BSStorageDefs {
enum ErrorCode { kSuccess = 0 };
struct StreamBuffer {
  void *pStart;
  void *pEnd;
  char *pCurrent;
};
} // namespace BSStorageDefs
class BSIntrusiveRefCounted {
public:
  unsigned int uiRefCount;
};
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
        *reinterpret_cast<unsigned int *>(pBuffer->pCurrent) = *static_cast<const unsigned int *>(apData);
        pBuffer->pCurrent += auiSize;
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
  T *pObject;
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
struct BSTScatterTableDefaultKVStorage {};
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
    BSContainer::ForEachResult lambda_1605deb1_operator_call(const BSFixedString &arEventName,
                                             const BSTSmartPointer<CustomEventTargets> &arspTargets) const;
    BSContainer::ForEachResult operator()(const BSFixedString &arEventName, const BSTSmartPointer<CustomEventTargets> &arspTargets) const {
      return lambda_1605deb1_operator_call(arEventName, arspTargets);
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
  bool bResult = arStorage.WriteData(4, &uiCount) == BSStorageDefs::kSuccess;
  if (bResult) {
    SaveEventFunctor kFunctor = {&bResult, &aSaveLoadInterface, &arStorage};
    EventsMap.ForEach(kFunctor);
  }
  return bResult;
}
} // namespace Internal
} // namespace GameScript
}   // namespace ns_GameScript_Internal_CustomEventRelay_Save

// @f4 0x141314310
namespace ns_GameScript_Internal_CustomEventRelay_SaveEmpty {
struct WriteBuffer
{
    uint8_t unknown000[0x10];
    int* writePointer;
};

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int unknown028(int count, int* value);

    uint8_t unknown008Bytes[0x8];
    WriteBuffer* buffer;
    uint8_t flag;
};

int BSStorage_PrepareStreamBuffer(Object* object, int count);

bool GameScript_Internal_CustomEventRelay_SaveEmpty(Object* object)
{
    int value = 0;
    if (object->flag == 0 || object->buffer == 0)
        return object->unknown028(4, &value) == 0;

    int result = BSStorage_PrepareStreamBuffer(object, 4);
    if (result == 0)
    {
        WriteBuffer* buffer = object->buffer;
        *buffer->writePointer = value;
        ++buffer->writePointer;
    }
    return result == 0;
}
}   // namespace ns_GameScript_Internal_CustomEventRelay_SaveEmpty

// @f4 0x141314b10
namespace ns_GameScript_Internal_CustomEventRelay_DumpReceiversToLog {
void BSTScatterTableBase_ForEachImpl_lambda_d3568c71(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_Internal_CustomEventRelay_DumpReceiversToLog(char* arg0, char* arg1, char* arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f0 = arg1;
    out1.f8 = arg2;
    BSTScatterTableBase_ForEachImpl_lambda_d3568c71((arg0 + 0x10), &out1);
}
}   // namespace ns_GameScript_Internal_CustomEventRelay_DumpReceiversToLog

// @f4 0x141314b40
namespace ns_GameScript_Internal_CustomEventRelay_DumpEventInformationToLog {
struct Params {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint64_t e;
};

int lambda_c1605bc3_operator_call(Params* p, uint64_t* key, uint64_t* value);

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

struct Table {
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
};

int GameScript_Internal_CustomEventRelay_DumpEventInformationToLog(Table* table, uint64_t a, uint64_t b, uint64_t c, uint64_t d, uint64_t e)
{
    Params p;
    p.a = a;
    p.b = b;
    p.c = c;
    p.d = d;
    p.e = e;

    TableIterator it = table->begin();
    TableIterator last = table->end();
    int result = 1;
    while (it != last && result == 1) {
        result = lambda_c1605bc3_operator_call(&p, &it.cur->key, &it.cur->value);
        ++it;
    }
    return result;
}
}   // namespace ns_GameScript_Internal_CustomEventRelay_DumpEventInformationToLog

// @f4 0x141314c20
namespace ns_lambda_285bdf1b_operator_call {
// src: reasoned name. Visitor step adding a pointer key to a hash set (BSTScatterTable-style: hash = CRC-32 of the
// pointer): done at once when there is no set; otherwise inserts the key and reports done when the table's size
// (capacity - free count) is zero. Always continues.

struct KeyObject;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, const KeyObject* key, uint32_t seed);   // BSCRC32 of a pointer

struct PointerSetTable
{
    uint32_t unk00;
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08

    uint32_t size() const { return capacity - freeCount; }
    char unk0c[0x20 - 0x0c];
    void* entries;        // 20
};

bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler(PointerSetTable* table, void* entries, uint32_t hash, KeyObject* const* key, char* inserted);

struct PointerSet
{
    char unk00[0x10];
    PointerSetTable table;   // 10
};

struct AddKeyToSetFunctor
{
    KeyObject* const* key;

    int operator()(void* unused, PointerSet*& set, bool& done) const;
};

int AddKeyToSetFunctor::operator()(void* unused, PointerSet*& set, bool& done) const
{
    done = set == 0;
    if (!done) {
        KeyObject* const* k = key;
        PointerSet* s = set;
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *k, 0);
        char inserted;
        BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler(&s->table, s->table.entries, hash, k, &inserted);
        done = set->table.size() == 0;
    }
    return 1;
}
}   // namespace ns_lambda_285bdf1b_operator_call

// @f4 0x1413150e0
namespace ns_lambda_b71d28fc_operator_call {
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
    BSScript::SmartPtr<BSScript::Object>* sourceObj;
    BSScript::SmartPtr<BSScript::ObjectTypeInfo>* typeInfo;
    ScrapVarArray* array;
    BSScript::IVirtualMachine* vm;
};

bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(ScrapVarArray* array, unsigned int newSize);
void BSScript_Variable_FromObject_BSScriptVariable_2(BSScript::Variable* var, const BSScript::SmartPtr<BSScript::Object>* obj,
                   const BSScript::SmartPtr<BSScript::ObjectTypeInfo>* ti);
void BSScript_ArrayWrapper_ReplaceArray(BSScript::Variable* var, const ScrapVarArray* array, BSScript::IVirtualMachine* vm);
void BSScript_Variable_Assign(BSScript::Variable* var, const BSScript::Variable* src);
void BSScript_Variable_Cleanup(BSScript::Variable* var);

// src: PC_PDB_2019 0x1413150e0
bool lambda_b71d28fc_operator_call(LambdaCtx* ctx, ScrapVarArray* arArgs)
{
    bool b = ctx->sourceObj->ptr != nullptr;
    if (b) {
        BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arArgs, 2);

        BSScript::Variable v1;
        BSScript_Variable_FromObject_BSScriptVariable_2(&v1, ctx->sourceObj, ctx->typeInfo);
        BSScript_Variable_Assign(&arArgs->data[0], &v1);

        BSScript::Variable v2;
        BSScript_ArrayWrapper_ReplaceArray(&v2, ctx->array, ctx->vm);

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
        BSScript_Variable_Cleanup(&v1);
    }
    return b;
}
}   // namespace ns_lambda_b71d28fc_operator_call

// @f4 0x141315200
namespace ns_lambda_529dcc57_operator_call {
void BSScript_Internal_WritableStringTable_AddToStringTable(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_529dcc57_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(value1);
    char* result3 = (*reinterpret_cast<char* (***)(char*)>(value1))[20](value1);
    BSScript_Internal_WritableStringTable_AddToStringTable(result3, arg1);
    return 1;
}
}   // namespace ns_lambda_529dcc57_operator_call

// @f4 0x141315260
namespace ns_lambda_1605deb1_operator_call {
class BSFixedString;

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
    void* pBuffer;               // 0x08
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
    bool* pbResult;                                   // 0x00
    BSStorage* pStorage;                              // 0x08
    IVMSaveLoadInterface* pSaveLoadInterface;         // 0x10

    BSContainer::ForEachResult operator()(TargetEntry* apEntry) const;
};

BSContainer::ForEachResult lambda_28cbda7f_operator_call(const SaveTargetFunctor* apFunctor, TargetEntry* apEntry);

inline BSContainer::ForEachResult SaveTargetFunctor::operator()(TargetEntry* apEntry) const
{
    return lambda_28cbda7f_operator_call(this, apEntry);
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

    bool* pbResult;                            // 0x00
    IVMSaveLoadInterface* pSaveLoadInterface;  // 0x08
    BSStorage* pStorage;                       // 0x10
};

BSContainer::ForEachResult SaveEventFunctor::operator()(const BSFixedString& asEventName, const EventTargetsPtr& apTargetList) const
{
    *pbResult = *pbResult &&
        pSaveLoadInterface->GetWritableStringTable()->WriteString(*pStorage, asEventName);

    if (apTargetList.pPtr)
    {
        *pbResult = *pbResult &&
            pStorage->Write<unsigned int>(apTargetList.pPtr->uiSize - apTargetList.pPtr->uiFree) == BSStorageDefs::kSuccess;

        SaveTargetFunctor saveTargetFunctor;
        saveTargetFunctor.pbResult = pbResult;
        saveTargetFunctor.pStorage = pStorage;
        saveTargetFunctor.pSaveLoadInterface = pSaveLoadInterface;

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
        *pbResult = *pbResult && (pStorage->Write(0) == BSStorageDefs::kSuccess);
    }

    return *pbResult ? BSContainer::kForEachContinue : BSContainer::kForEachStop;
}
}   // namespace ns_lambda_1605deb1_operator_call

// @f4 0x141315440
namespace ns_lambda_28cbda7f_operator_call {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual __int64 s8(__int64);
};

int BSStorage_PrepareStreamBuffer(__int64, int);

int lambda_28cbda7f_operator_call(__int64 a0, __int64 a1)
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
    unsigned int v1030;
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
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1005 = (unsigned int)((unsigned int)0);
    v1006 = (__int64)((__int64)(a0));
    if ((unsigned char)*(unsigned char*)((char*)(v1004)) != (unsigned char)(v1005)) {
        v1007 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 16));
        v1008 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
        v1009 = (__int64)(*(__int64*)((char*)(v1007)));
        v1014 = (__int64)((vc0*)(v1007))->s8((__int64)(v1008));
        v1023 = (__int64)(*(__int64*)((char*)(v1006) + 8));
        v_lh0 = (__int64)(v1014);
        if ((unsigned char)*(unsigned char*)((char*)(v1023) + 24) != (unsigned char)(v1005)) {
            if ((__int64)*(__int64*)((char*)(v1023) + 16) != v1005) {
                v1024 = (unsigned int)((unsigned int)(v1005) + (unsigned int)8);
                v1025 = (__int64)(v1023);
                v1030 = (int)BSStorage_PrepareStreamBuffer((__int64)(v1025), (int)((int)(v1024)));
                if (v1030 != (unsigned int)0) goto L1413154c5;
                v1039 = (__int64)(*(__int64*)((char*)(v1023) + 16));
                v1040 = (__int64)(v_lh0);
                v1041 = (__int64)(*(__int64*)((char*)(v1039) + 16));
                *(__int64*)((char*)(v1041)) = (__int64)(v1040);
                *(__int64*)((char*)(v1039) + 16) += (__int64)8;
                v1042 = (unsigned int)((unsigned int)(v1005) + (unsigned int)1);
                goto L1413154c7;
            }
        }
        v1043 = (__int64)(*(__int64*)((char*)(v1023)));
        v1044 = (__int64)((__int64)&v_lh0);
        v1045 = (unsigned int)((int)8);
        v1046 = (__int64)(v1023);
        v1051 = (int)((int (*)(__int64, int, __int64))(*(__int64*)((char*)(v1043) + 40)))((__int64)(v1046), (int)((int)(v1045)), (__int64)(v1044));
        if (v1051 == (unsigned int)0) {
            std::atomic_signal_fence(std::memory_order_seq_cst); v1042 = (unsigned int)((int)1);
            goto L1413154c7;
        }
    }
    L1413154c5:;
    v1042 = (unsigned int)((unsigned int)(v1005));
    L1413154c7:;
    v1060 = (__int64)(*(__int64*)((char*)(v1006)));
    *(unsigned char*)((char*)(v1060)) = (unsigned char)((unsigned char)(v1042));
    v1062 = (__int64)(*(__int64*)((char*)(v1006)));
    v1063 = (unsigned int)((unsigned char)*(unsigned char*)((char*)(v1062)) != (unsigned char)(v1005));
    v1064 = (unsigned int)(v1063);
    return (int)((int)(v1064));
}
}   // namespace ns_lambda_28cbda7f_operator_call

// @f4 0x141315500
namespace ns_lambda_a57a479d_operator_call {
extern "C" {
    extern const char string_1063[];
    extern const char string_2[];
    void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* buf, const char* fmt, void* arg);
    void BSFixedString_operator_shl(void* dst, const char* s);
}

struct _FmtBuf_141315500 {
    char buf[0x400];
    const char* ptr;
    uint32_t f408;
    _FmtBuf_141315500() : ptr(0), f408(0) {}
    const char* CStr() const { return ptr ? ptr : string_2; }
};

// Formats the object tag string into a stack buffer and assigns the destination string.
// src: reasoned name
void FormatLabel(void*** a, void* dst) {
    _FmtBuf_141315500 b;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&b, string_1063, **a);
    BSFixedString_operator_shl(dst, b.CStr());
}
}   // namespace ns_lambda_a57a479d_operator_call

// @f4 0x141315580
namespace ns_lambda_d3568c71_operator_call {
uint64_t BSTScatterTableBase_ForEachImpl_BGSGameScriptCustomEventHandler_3(uint64_t, uint64_t, uint64_t, uint64_t);

uint32_t lambda_d3568c71_operator_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    localState1.value3 = arg2;
    localState1.value1 = value2;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    localState1.value2 = value5;
    localState2 = reinterpret_cast<uintptr_t>(&localState1);
    BSTScatterTableBase_ForEachImpl_BGSGameScriptCustomEventHandler_3((value1 + 16), reinterpret_cast<uintptr_t>(&localState2), arg3, arg1);
    return 1;
}
}   // namespace ns_lambda_d3568c71_operator_call

// @f4 0x1413155f0
namespace ns_lambda_6a5e608e_operator_call {
// src: RTTI / symbols in the executable
extern "C" void BSScript_ICachedErrorMessage_ctor(void* self);
extern "C" void BSFixedString_ctor_void(void* self);
extern "C" void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(void* logger, const void* error, uint32_t severity);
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

int lambda_6a5e608e_operator_call(const void* src, const void* info)
{
    if (!*(const void**)info)
        return 1;
    void* logger = *(void**)((const char*)src + 8);
    Copy payload;
    payload.a = *(const uint64_t*)src;
    payload.b = *(const uint64_t*)((const char*)src + 0x10);
    payload.c = (uint64_t)info;
    CachedError err;
    BSScript_ICachedErrorMessage_ctor(&err);
    err.vptr = (void*)BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_vftable;
    err.data = &payload;
    BSFixedString_ctor_void(&err.str);
    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(logger, &err, 0);
    BSFixedString_dtor(&err.str);
    BSScript_ICachedErrorMessage_dtor(&err);
    return 1;
}
}   // namespace ns_lambda_6a5e608e_operator_call

// @f4 0x1413156a0
namespace ns_lambda_d238acb2_operator_call {
class FixedLengthMemoryManagementPol {};

template <typename T, int N, typename P>
class BSStringT {
public:
    BSStringT() : pBuffer(nullptr), uiLength(0) {}
    int SPrintF(const char* fmt, ...);
    const char* c_str() const { return pBuffer ? pBuffer : ""; }

    T data[N];
    T* pBuffer;
    uint32_t uiLength;
};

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
    const char* handlerName;
    BSFixedString* eventName;
    BSScript::Object** target;
};

// src: PC_PDB_2019 0x1413156a0
void lambda_d238acb2_operator_call(EventLambda* self, BSFixedString* arMessage)
{
    char buffer[0x400];
    (*self->target)->CastToString(buffer, 0x400, false);
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> targetName;
    targetName.SPrintF("%s%s listening for event %s", self->handlerName, buffer, self->eventName->QString());
    *arMessage = targetName.c_str();
}
}   // namespace ns_lambda_d238acb2_operator_call

// @f4 0x141315770
namespace ns_lambda_c1605bc3_operator_call {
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
    uint32_t capacity;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    ScatterEntry* entries;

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
        if (entries) {
            it.Start(entries, entries + capacity);
        }
        return it;
    }

    iterator end() {
        iterator it;
        if (entries) {
            it.cur = entries + capacity;
            it.end = it.cur;
        }
        return it;
    }
};

struct InnerEventFunctor {
    void* capture00;
    void* capture08;
    void* capture10;
    void* capture18;
    void* capture20;
    void* eventName;

    InnerEventFunctor(void* ap00, void* ap08, void* ap10, void* ap18, void* ap20, void* apEventName)
        : capture00(ap00), capture08(ap08), capture10(ap10), capture18(ap18), capture20(ap20), eventName(apEventName) {}

    ForEachResult operator()(ScatterEntry& arEntry) const;
};

extern "C" ForEachResult lambda_2e810bba_operator_call(const InnerEventFunctor* apFunctor, ScatterEntry* apEntry);

inline ForEachResult InnerEventFunctor::operator()(ScatterEntry& arEntry) const {
    return lambda_2e810bba_operator_call(this, &arEntry);
}

struct lambda_c1605bc3cec6599c0d8359859eef75f5 {
    void* capture00;
    void* capture08;
    void* capture10;
    void* capture18;
    void* capture20;

    ForEachResult operator()(void* aEventName, TargetScatterTable** aspTargets) const;
};

// src: PC_PDB_2019 0x141315770
ForEachResult lambda_c1605bc3cec6599c0d8359859eef75f5::operator()(void* aEventName, TargetScatterTable** aspTargets) const {
    TargetScatterTable* pTargets = *aspTargets;
    if (pTargets) {
        InnerEventFunctor functor(capture00, capture08, capture10, capture18, capture20, aEventName);
        TargetScatterTable::iterator it = pTargets->begin();
        TargetScatterTable::iterator last = pTargets->end();
        ForEachResult eResult = kContinue;
        for (; it != last && eResult == kContinue; ++it) {
            eResult = functor(*it);
        }
    }
    return kContinue;
}
}   // namespace ns_lambda_c1605bc3_operator_call

// @f4 0x1413158a0
namespace ns_lambda_2e810bba_operator_call {
extern "C" const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_vftable[];

extern "C" void* BSScript_Object_GetHandle(void* value);
extern "C" int BSFixedString_QLength(void* target);
extern "C" bool BSScript_IsTypeOrParentType(void* target, void* value);
extern "C" void BSScript_ICachedErrorMessage_ctor(void* report);
extern "C" void BSFixedString_ctor_void(void* string);
extern "C" void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(void* target, void* report, void* reserved);
extern "C" void BSFixedString_dtor(void* string);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* report);

struct Argument {
    void* unk00;
};

struct Context {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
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

int lambda_2e810bba_operator_call(Context* context, Argument* argument)
{
    void* value = argument->unk00;
    if (value == 0)
        return 1;

    if (BSScript_Object_GetHandle(value) != context->unk10)
        return 1;

    if (BSFixedString_QLength(context->unk18) != 0) {
        if (!BSScript_IsTypeOrParentType(context->unk18, argument->unk00))
            return 1;
    }

    ErrorReport report;
    report.fourth = argument;
    report.first = context->unk00;
    report.second = context->unk28;
    report.third = context->unk08;
    void* target = context->unk20;

    BSScript_ICachedErrorMessage_ctor(&report);
    report.vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_vftable;
    report.captured = &report.first;
    BSFixedString_ctor_void(&report.stringData);

    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(target, &report, 0);

    BSFixedString_dtor(&report.stringData);
    BSScript_ICachedErrorMessage_dtor(&report);

    return 1;
}
}   // namespace ns_lambda_2e810bba_operator_call

// @f4 0x1413159a0
namespace ns_lambda_e2db3016_operator_call {
// Builds the description "%s%s listening for event %s from %s" of an event registration in stack buffers and stores
// the resulting string in a_result.  src: string in the executable

class BSFixedString  // src: RTTI
{
public:
	BSFixedString& operator=(const char* a_string);

	const char* data;  // 00
};

struct FormattedString
{
	void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(const char* a_format, ...);

	char inlineBuffer[0x400];  // 000
	const char* heap;          // 400
	uint32_t length;           // 408
};

void BSScript_Object_CastToString(void* a_source, char* a_buffer, uint32_t a_size, uint32_t a_flags);
const char* BSFixedString_QString(void* a_source);

extern const char string_2[];

struct Registration
{
	void lambda_e2db3016_operator_call(BSFixedString* a_result);

	const char* unk00;  // 00
	void* source;       // 08
	void** object;      // 10
	void** owner;       // 18
};

void Registration::lambda_e2db3016_operator_call(BSFixedString* a_result)
{
	char ownerName[0x400];
	char objectName[0x400];
	BSScript_Object_CastToString(*owner, ownerName, 0x400, 0);
	if (*object)
		BSScript_Object_CastToString(*object, objectName, 0x400, 0);
	else
		strcpy_s(objectName, 0x400, "<unknown>");
	FormattedString text;
	text.heap = 0;
	text.length = 0;
	text.BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF("%s%s listening for event %s from %s", unk00, ownerName, BSFixedString_QString(source), objectName);
	*a_result = text.heap ? text.heap : string_2;
}
}   // namespace ns_lambda_e2db3016_operator_call

// @f4 0x141315aa0
namespace ns_lambda_72a093e9_operator_call {
void GameScript_Internal_CustomEventRelay_PreSave(void *first, void *second);

int lambda_72a093e9_operator_call(void *object, void *, void *const *source) {
  void *first = *reinterpret_cast<void **>(object);
  void *second = *source;
  GameScript_Internal_CustomEventRelay_PreSave(second, first);
  return 1;
}
}   // namespace ns_lambda_72a093e9_operator_call

// @f4 0x141315ae0
namespace ns_lambda_a4d89a26_operator_call {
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
        char* pStart;      // 00
        char* pEnd;        // 08
        char* pCurrent;    // 10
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
        if (bUseStreamBuffer && pStreamBuffer)
        {
            if (PrepareStreamBuffer(sizeof(T)) != BSStorageDefs::kSuccess)
                return false;
            StreamBuffer* pBuffer = pStreamBuffer;
            *(T*)pBuffer->pCurrent = aData;
            pBuffer->pCurrent += sizeof(T);
            return true;
        }
        return Write(sizeof(T), (const char*)&aData) == BSStorageDefs::kSuccess;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t auiBytes);

public:
    uint32_t uiRefCount;            // 08
    StreamBuffer* pStreamBuffer;    // 10
    bool bUseStreamBuffer;          // 18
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
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

// The lambda's closure: everything captured by reference.
struct RelaySaveCaptures
{
    bool* pbSuccess;                                 // 00
    BSStorage* pStorage;                               // 08
    const BSScript::IVMSaveLoadInterface* pSaveLoad;   // 10
};

// src: PC_PDB_2019 0x141315ae0
BSContainer::ForEachResult lambda_a4d89a26_operator_call(const RelaySaveCaptures* apCaptures, BSScript::Object* const& apObject,
                                         const BSTSmartPointer<GameScript::Internal::CustomEventRelay>& apRelay)
{
    *apCaptures->pbSuccess = *apCaptures->pbSuccess && apCaptures->pStorage->SaveData(apCaptures->pSaveLoad->GetSaveHandleForObject(apObject));
    if (apRelay)
        *apCaptures->pbSuccess = *apCaptures->pbSuccess && apRelay->Save(*apCaptures->pStorage, *apCaptures->pSaveLoad);
    else
        *apCaptures->pbSuccess = *apCaptures->pbSuccess && GameScript::Internal::CustomEventRelay::SaveEmpty(*apCaptures->pStorage);
    return *apCaptures->pbSuccess ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace ns_lambda_a4d89a26_operator_call

// @f4 0x141315bf0
namespace ns_lambda_ba104fb8_operator_call {
extern "C" {
    extern const char string_1064[];
    extern const char string_2[];
    void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* buf, const char* fmt, void* arg);
    void BSFixedString_operator_shl(void* dst, const char* s);
}

struct _FmtBuf_141315bf0 {
    char buf[0x400];
    const char* ptr;
    uint32_t f408;
    _FmtBuf_141315bf0() : ptr(0), f408(0) {}
    const char* CStr() const { return ptr ? ptr : string_2; }
};

// Formats the object tag string into a stack buffer and assigns the destination string.
// src: reasoned name
void FormatLabel(void*** a, void* dst) {
    _FmtBuf_141315bf0 b;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&b, string_1064, **a);
    BSFixedString_operator_shl(dst, b.CStr());
}
}   // namespace ns_lambda_ba104fb8_operator_call

// @f4 0x141315c60
namespace ns_lambda_0fad5b1f_operator_call {
struct RemoveTargetFunctor
{
    void* hTarget;
};

struct TargetTable
{
    uint32_t QSize() const { return uiCapacity - uiFree; }
    bool empty() const { return QSize() == 0; }

    uint32_t uiPad00;
    uint32_t uiCapacity;    // 0x04
    uint32_t uiFree;        // 0x08
};

void BSTScatterTableBase_ConditionalRemoveImpl_lambda_285bdf1b(TargetTable* table, RemoveTargetFunctor* functor);

struct CustomEventTargets
{
    char pad00[0x10];
    TargetTable Targets;  // 0x10
};

struct Lambda
{
    void* hTarget;
};

// src: PC_PDB_2019 0x141315c60 (lambda operator() in BGSGameScriptCustomEventHandler.cpp)
int lambda_0fad5b1f_operator_call(Lambda* self, const void* __formal, CustomEventTargets* const& apRelay, bool& arbRemove)
{
    arbRemove = apRelay == 0;
    if (!arbRemove)
    {
        RemoveTargetFunctor functor = { self->hTarget };
        BSTScatterTableBase_ConditionalRemoveImpl_lambda_285bdf1b(&apRelay->Targets, &functor);
        arbRemove = apRelay->Targets.empty();
    }
    return 1;
}
}   // namespace ns_lambda_0fad5b1f_operator_call

// @f4 0x141315cd0
namespace ns_lambda_56f6ce5b_operator_call {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* a_string);
};

// Fixed 1 KB text buffer filled by a printf-style formatter.
struct FormatBuffer
{
    char        text[0x400];
    const char* result;
    int         length;

    FormatBuffer() : result(0), length(0) {}
};

void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormatBuffer* a_buffer, const char* a_format, ...);

// Builds the "Animation Events:" header line, prefixed by the owner's indent string.
void lambda_56f6ce5b_operator_call(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, "%sCustom Events:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace ns_lambda_56f6ce5b_operator_call

// @f4 0x141315d60
namespace ns_lambda_f2366b67_operator_call {
class BSFixedString {
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    static const BSFixedString& QEmptyString() throw();

    const char* pData;
};

class FixedLengthMemoryManagementPol {};

template <class T, uint32_t N, class AllocPolicy>
class BSStringT {
public:
    BSStringT() throw() : pData(0), uiLenAndMax(0) {}

    int SPrintF(const char* apFormat, ...) throw();
    const char* Get() const throw() { return pData; }

    char buffer[N];
    char* pData;
    uint32_t uiLenAndMax;
};

struct Table;
struct Visitor {
    const char* pIndent;
    void* pLogger;
};
void Traverse(Table* apTable, Visitor* apVisitor) throw();

extern "C" {
    extern const char string_2[];
    extern const char string_1048[];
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
    const char* pName;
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
    bool bCheckSender;                                          // 0x00
    uint64_t uiSenderHandle;                                    // 0x08
    const BSFixedString* pEventName;                            // 0x10
    BSScript::ErrorLogger* pLogger;                             // 0x18
    const GameScript::Internal::CustomEventInfo* pEventInfo;    // 0x20

    int operator()(
        const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& aspSender,
        const BSTSmartPointer<GameScript::Internal::CustomEventRelay, BSTSmartPointerIntrusiveRefCount>& aspReceivers) const throw();
};

// src: PC_PDB_2019 0x141315d60
int CustomEventLogFunctor::operator()(
    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& aspSender,
    const BSTSmartPointer<GameScript::Internal::CustomEventRelay, BSTSmartPointerIntrusiveRefCount>& aspReceivers) const throw() {
    if (bCheckSender && aspSender.pObject && aspSender.pObject->GetHandle() == uiSenderHandle) {
        {
            SenderErrorCapture errCapture = { &aspSender, pEventInfo };
            pLogger->PostError(errCapture, BSScript::ErrorLogger::kSeverity_Info);
        }

        if (aspReceivers.pObject) {
            BSStringT<char, 64, FixedLengthMemoryManagementPol> receiverIndent;
            receiverIndent.SPrintF(string_1048, pEventInfo->pName ? pEventInfo->pName : string_2);
            Visitor visitor = {
                receiverIndent.Get() ? receiverIndent.Get() : string_2,
                pLogger
            };
            Traverse(reinterpret_cast<Table*>(aspReceivers.pObject->targets), &visitor);
        }
    }

    if (aspReceivers.pObject) {
        aspReceivers.pObject->DumpEventInformationToLog(
            pEventInfo->pName ? pEventInfo->pName : string_2,
            aspSender,
            uiSenderHandle,
            bCheckSender ? BSFixedString::QEmptyString() : *pEventName,
            *pLogger);
    }

    return 1;
}
}   // namespace ns_lambda_f2366b67_operator_call

// @f4 0x141315f20
namespace ns_lambda_68ae5d28_operator_call {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* text);
    const char* data;
};

struct NamedThing
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    const char* name;
};

struct EventSource
{
    void** target;
    NamedThing* owner;
};

// Text built by the engine's formatter: inline characters, then the heap pointer and length.
struct FormatText
{
    char inlineChars[0x400];
    char* data;
    uint32_t size;
};

extern "C" const char string_2[];
extern "C" const char string_1066[];
void BSScript_Object_CastToString(void* object, char* buffer, uint32_t size, uint32_t flags);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormatText* text, const char* format, ...);

void lambda_68ae5d28_operator_call(EventSource* source, BSFixedString* result)
{
    char scratch[0x400];
    BSScript_Object_CastToString(*source->target, scratch, 0x400, 0);
    FormatText text;
    text.data = 0;
    text.size = 0;
    const char* name = source->owner->name;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&text, string_1066, name ? name : string_2, scratch);
    *result = text.data ? text.data : string_2;
}
}   // namespace ns_lambda_68ae5d28_operator_call

// @f4 0x141316230
namespace ns_BSScript_ArrayWrapper_BSScript_Variable_ctor_BGSGameScriptCustomEventHandler {
void BSScript_ArrayWrapper_ReplaceArray(void*);

void* BSScript_ArrayWrapper_BSScript_Variable_ctor_BGSGameScriptCustomEventHandler(void* apArg1)
{
    *(uintptr_t*)apArg1 = 0;
    *(int*)apArg1 = 0;
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    BSScript_ArrayWrapper_ReplaceArray(apArg1);
    return apArg1;
}
}   // namespace ns_BSScript_ArrayWrapper_BSScript_Variable_ctor_BGSGameScriptCustomEventHandler

// @f4 0x1413162b0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCustomEventHandler {
// Pooled key handle: equality compares the pointers; destroyed out of line.  src: reasoned (layout from use)
struct ScatterTableKey {
    bool operator==(const ScatterTableKey& other) const { return data == other.data; }
    const void* data;
};
extern void BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptCustomEventHandler(ScatterTableKey* key);

struct ScatterTableEntry
{
    ScatterTableKey key;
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

// src: reasoned name (BSTScatterTable remove keyed by a pooled handle: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const ScatterTableKey* key)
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
                        BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptCustomEventHandler(&entry->key);
                    } else {
                        entry->next = 0;
                        BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptCustomEventHandler(&entry->key);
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCustomEventHandler

// @f4 0x1413163b0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCustomEventHandler_2 {
// Pooled key handle: equality compares the pointers; destroyed out of line.  src: reasoned (layout from use)
struct ScatterTableKey {
    bool operator==(const ScatterTableKey& other) const { return data == other.data; }
    const void* data;
};
extern void BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptCustomEventHandler_2(ScatterTableKey* key);

struct ScatterTableEntry
{
    ScatterTableKey key;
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

// src: reasoned name (BSTScatterTable remove keyed by a pooled handle: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const ScatterTableKey* key)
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
                        BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptCustomEventHandler_2(&entry->key);
                    } else {
                        entry->next = 0;
                        BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptCustomEventHandler_2(&entry->key);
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCustomEventHandler_2

// @f4 0x1413168e0
namespace ns_BSTSetBase_ForEach_lambda_28cbda7f {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int lambda_28cbda7f_operator_call(void* context, Slot* slot);
int BSTSetBase_ForEach_lambda_28cbda7f(Table* table, void* context) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = lambda_28cbda7f_operator_call(context, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace ns_BSTSetBase_ForEach_lambda_28cbda7f

// @f4 0x141316990
namespace ns_BSTSetBase_ForEach_lambda_2e810bba {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int lambda_2e810bba_operator_call(void* context, Slot* slot);
int BSTSetBase_ForEach_lambda_2e810bba(Table* table, void* context) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = lambda_2e810bba_operator_call(context, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace ns_BSTSetBase_ForEach_lambda_2e810bba

// @f4 0x141316a40
namespace ns_BSTSetBase_ForEach_lambda_b16fa452 {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int lambda_b16fa452_operator_call(void* context, Slot* slot);
int BSTSetBase_ForEach_lambda_b16fa452(Table* table, void* context) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = lambda_b16fa452_operator_call(context, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace ns_BSTSetBase_ForEach_lambda_b16fa452

// @f4 0x141316b10
namespace ns_BSTSetBase_ForEach_lambda_6a5e608e {
void BSTScatterTableBase_ForEachImpl_BGSGameScriptCustomEventHandler_3(void* self, void** value);

void BSTSetBase_ForEach_lambda_6a5e608e(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_BGSGameScriptCustomEventHandler_3((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_6a5e608e

// @f4 0x141316b30
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_1605deb1 {
int lambda_1605deb1_operator_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_lambda_1605deb1(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = lambda_1605deb1_operator_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_1605deb1

// @f4 0x141316bd0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_529dcc57 {
// One entry of the array: a value plus the object it publishes.  src: reasoned name
struct Entry {
    unsigned char unknown00[0x10];
    void* object;  // +0x10
};

// The array the entries live in.  src: reasoned name
class EntryArray {
public:
    unsigned char unknown00[4];
    uint32_t count;    // +0x04
    unsigned char unknown08[0x18];
    Entry* entries;    // +0x20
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
    EntrySink* sink;  // +0x00
};

extern "C" void BSScript_Internal_WritableStringTable_AddToStringTable(void* apTarget, Entry* apEntry);

// True while there is more of the array to scan and the entry is unset.
// src: reasoned name
inline bool EntryArray_MoreToSkip(Entry* apEntry, Entry* apEnd)
{
    return apEntry < apEnd && !apEntry->object;
}

// Hands every published entry to the visitor's current target.  src: reasoned name
void EntryArray_Publish(EntryArray* self, EntryVisitor* apVisitor)
{
    Entry* end = 0;
    Entry* it = 0;
    Entry* skipEnd = 0;
    if (self->entries)
    {
        it = self->entries;
        skipEnd = self->entries + self->count;
        while (EntryArray_MoreToSkip(it, skipEnd))
            ++it;
    }
    if (self->entries)
        end = self->entries + self->count;
    while (it != end)
    {
        BSScript_Internal_WritableStringTable_AddToStringTable(apVisitor->sink->vtbl->GetTarget(apVisitor->sink), it);
        ++it;
        while (EntryArray_MoreToSkip(it, skipEnd))
            ++it;
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_529dcc57

// @f4 0x141316c80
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
class RelayTable {
public:
    struct Entry {
        BSTSmartPointer<BSScript::Object> key;
        BSTSmartPointer<GameScript::Internal::CustomEventRelay> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_72a093e9e23d85592e027e0a0107e4e1_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_72a093e9(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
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
void RelayTable::BSTScatterTableBase_ForEachImpl_lambda_72a093e9<PreSave72a093e9>(PreSave72a093e9& functor)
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
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_72a093e9

// @f4 0x141316d20
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a4d89a26 {
int lambda_a4d89a26_operator_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_lambda_a4d89a26(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = lambda_a4d89a26_operator_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a4d89a26

// @f4 0x141316dc0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_c1605bc3 {
int lambda_c1605bc3_operator_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_lambda_c1605bc3(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = lambda_c1605bc3_operator_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_c1605bc3

// @f4 0x141316e60
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_d3568c71 {
struct Entry {
    uint64_t key;
    uint8_t* val;
    Entry* next;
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
                if (cur >= end || cur->next) {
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
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

struct Visitor {
    void* a;
    void* b;
};
struct SubCtx {
    void* a;
    void* b;
    Entry* entry;
};
extern "C" void __fastcall BSTScatterTableBase_ForEachImpl_BGSGameScriptCustomEventHandler_3(void* target, SubCtx** ppCtx);

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x141316e60
void Traverse(Table* table, Visitor* vis) {
    Iter it = table->Begin();
    Entry* end = table->End();
    while (it.cur != end) {
        uint8_t* v = it.cur->val;
        if (v) {
            SubCtx ctx;
            ctx.a = vis->a;
            ctx.b = vis->b;
            ctx.entry = it.cur;
            SubCtx* pCtx = &ctx;
            BSTScatterTableBase_ForEachImpl_BGSGameScriptCustomEventHandler_3(v + 0x10, &pCtx);
        }
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_d3568c71

// @f4 0x141316f30
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_f2366b67 {
int lambda_f2366b67_operator_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_lambda_f2366b67(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = lambda_f2366b67_operator_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_f2366b67

// @f4 0x141316fd0
namespace ns_BSTScatterTableBase_ForEachImpl_BGSGameScriptCustomEventHandler {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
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

extern int lambda_2e810bba_operator_call(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void BSTScatterTableBase_ForEachImpl_BGSGameScriptCustomEventHandler(SlotTable* table, void** context)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = lambda_2e810bba_operator_call(*context, iterator.current);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSGameScriptCustomEventHandler

// @f4 0x141317070
namespace ns_BSTScatterTableBase_ForEachImpl_BGSGameScriptCustomEventHandler_2 {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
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

extern int lambda_b16fa452_operator_call(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void BSTScatterTableBase_ForEachImpl_BGSGameScriptCustomEventHandler_2(SlotTable* table, void** context)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = lambda_b16fa452_operator_call(*context, iterator.current);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSGameScriptCustomEventHandler_2

// @f4 0x141317110
namespace ns_BSTScatterTableBase_ForEachImpl_BGSGameScriptCustomEventHandler_3 {
// src: PC_PDB_2019 0x141317110

extern "C" char BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_vftable[];

struct Entry { void* value; void* key; };
struct Table { char pad0[4]; unsigned int count; char pad1[0x18]; Entry* pTable; };
static_assert(sizeof(Table) == 40, "layout");
struct Lam { void* first; void* logger; void* second; };
struct Functor { Lam* p; };
struct Capture { void* first; void* second; Entry* entry; };
struct Msg { void* vtable; Capture* capture; void* text; };

void BSScript_ICachedErrorMessage_ctor(void* msg);
void BSScript_ICachedErrorMessage_dtor(void* msg);
void BSFixedString_ctor_void(void* text);
void BSFixedString_dtor(void* text);
void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(void* logger, void* msg, bool sev);

void BSTScatterTableBase_ForEachImpl_BGSGameScriptCustomEventHandler_3(Table* table, Functor const& aFunctor)
{
    Entry* entries = table->pTable;
    Entry* end = 0;
    Entry* it = end;
    Entry* fence = end;
    if (entries)
    {
        it = entries;
        fence = entries + table->count;
        bool stop = false;
        while (!stop) {
            if (it >= fence) stop = true;
            else if (it->key) stop = true;
            else ++it;
        }
    }
    if (table->pTable)
        end = table->pTable + table->count;
    if (it == end)
        return;

    void* vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_vftable;
    for (;;)
    {
        Lam* lam = aFunctor.p;
        if (it->value)
        {
            Capture cap;
            cap.entry = it;
            cap.first = lam->first;
            cap.second = lam->second;
            void* logger = lam->logger;

            Msg msg;
            BSScript_ICachedErrorMessage_ctor(&msg);
            msg.capture = &cap;
            msg.vtable = vtable;

            BSFixedString_ctor_void(&msg.text);
            BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(logger, &msg, false);
            BSFixedString_dtor(&msg.text);
            BSScript_ICachedErrorMessage_dtor(&msg);
        }
        do { ++it; if (it >= fence) break; if (it->key) break; } while (it < fence);
        if (it == end)
            return;
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSGameScriptCustomEventHandler_3

// @f4 0x141317230
namespace ns_BSTScatterTableBase_ForEachImpl_BGSGameScriptCustomEventHandler_4 {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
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

extern int lambda_28cbda7f_operator_call(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void BSTScatterTableBase_ForEachImpl_BGSGameScriptCustomEventHandler_4(SlotTable* table, void** context)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = lambda_28cbda7f_operator_call(*context, iterator.current);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSGameScriptCustomEventHandler_4

// @f4 0x1413172d0
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptCustomEventHandler {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_BGSGameScriptCustomEventHandler(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler(context, &found->value);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptCustomEventHandler

// @f4 0x141317340
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptCustomEventHandler_2 {
struct RegistryRecord;
struct RegistryKey;

struct RecordPtr
{
    RegistryRecord* value;
};

void BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler_2(RecordPtr* destination, const RecordPtr* source);

struct RegistryEntry
{
    const RegistryKey* key;
    RecordPtr record;
    RegistryEntry* next;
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
            if (entry && entry->next)
            {
                const RegistryKey* match = key;
                do
                {
                    if (entry->key == match)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        return found;
    }

    bool BSTScatterTableKernel_GetAt_BGSGameScriptCustomEventHandler_2(RegistryEntry* entries, uint32_t hash, const RegistryKey* const& key, RecordPtr* result) const;
};

bool RegistryTable::BSTScatterTableKernel_GetAt_BGSGameScriptCustomEventHandler_2(RegistryEntry* entries, uint32_t hash, const RegistryKey* const& key, RecordPtr* result) const
{
    RegistryEntry* entry = Find(entries, hash, key);
    bool found = entry != 0;
    if (found)
        BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler_2(result, &entry->record);
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptCustomEventHandler_2

// @f4 0x1413173b0
namespace ns_BSTScatterTableBase_KillTable_BGSGameScriptCustomEventHandler {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptCustomEventHandler(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_BGSGameScriptCustomEventHandler(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptCustomEventHandler(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSGameScriptCustomEventHandler

// @f4 0x141317470
namespace ns_BSTScatterTableBase_KillTable_BGSGameScriptCustomEventHandler_2 {
// Generic shapes for a table of named, reference-counted entries.
struct BSFixedString {
    uint64_t handle;
    ~BSFixedString();
};

struct RefTarget {
    uint32_t refCount;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
};

struct TableEntry {
    BSFixedString name;
    RefTarget* value;
    uint64_t flag;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    TableEntry* entries;
};

typedef void (*EntryCallback)(TableEntry* entry, RefTarget** value);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* guard);
extern void BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(void* object, void (*handler)(), bool flag);
extern void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler();

inline void ReleaseStorage(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}

void BSTScatterTableBase_KillTable_BGSGameScriptCustomEventHandler_2(EntryTable* table, EntryCallback callback, bool freeStorage)
{
    TableEntry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entries->flag != 0) {
                    callback(entries, &entries->value);
                    RefTarget* value = entries->value;
                    entries->flag = 0;
                    if (value) {
                        if (_InterlockedDecrement(reinterpret_cast<long*>(&value->refCount)) == 0) {
                            BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(&value->field_10, BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler, true);
                            ReleaseStorage(value);
                        }
                    }
                    entries->name.~BSFixedString();
                }
                ++entries;
            } while (remaining != 0);
        }
        if (freeStorage) {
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
}   // namespace ns_BSTScatterTableBase_KillTable_BGSGameScriptCustomEventHandler_2

// @f4 0x1413175a0
namespace ns_BSScript_ErrorLogger_PostError_lambda_56f6ce5b {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_56f6ce5b_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_void(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_56f6ce5b(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_56f6ce5b_vftable;
    message.lambda = lambda;
    BSFixedString_ctor_void(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_56f6ce5b

// @f4 0x141317620
namespace ns_BSScript_ErrorLogger_PostError_lambda_68ae5d28 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_68ae5d28_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_void(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_68ae5d28(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_68ae5d28_vftable;
    message.lambda = lambda;
    BSFixedString_ctor_void(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_68ae5d28

// @f4 0x1413176a0
namespace ns_BSScript_ErrorLogger_PostError_lambda_d238acb2 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_void(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_d238acb2(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_vftable;
    message.lambda = lambda;
    BSFixedString_ctor_void(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_d238acb2

// @f4 0x141317720
namespace ns_BSScript_ErrorLogger_PostError_lambda_e2db3016 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_void(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_e2db3016(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_vftable;
    message.lambda = lambda;
    BSFixedString_ctor_void(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_e2db3016

// @f4 0x1413177a0
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_49_char_49_BSScript_ErrorLogger_Severity {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor_void(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_char_49_char_49_BSScript_ErrorLogger_Severity(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.text = text;
    BSFixedString_ctor_void(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_49_char_49_BSScript_ErrorLogger_Severity

// @f4 0x141317820
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_a57a479d {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_a57a479d_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor_void(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_lambda_a57a479d(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_a57a479d_vftable;
    message.text = text;
    BSFixedString_ctor_void(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_a57a479d

// @f4 0x1413178a0
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_ba104fb8 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_ba104fb8_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor_void(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_lambda_ba104fb8(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_ba104fb8_vftable;
    message.text = text;
    BSFixedString_ctor_void(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_ba104fb8

// @f4 0x141317ad0
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler {
struct KeyObj { uint64_t unk00; };
extern "C" void BSScript_Object_IncRef(KeyObj* obj);

struct KeyPtr {
    KeyObj* ptr;
    __forceinline KeyPtr(const KeyPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            BSScript_Object_IncRef(other.ptr);
        }
    }
};

struct RefObj { volatile long refCount; };

struct SmartPtr {
    RefObj* ptr;
    __forceinline SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

extern "C" void BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler(SmartPtr* dst, const SmartPtr* src);

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BGSGameScriptCustomEventHandler(ScatterEntry* dst, ScatterEntry* next, const KeyPtr* key, const SmartPtr* value);

struct ScatterEntry {
    KeyPtr key;
    SmartPtr value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const KeyPtr& newKey, const SmartPtr& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptCustomEventHandler(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, KeyObj* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const KeyPtr* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x141317ad0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const KeyPtr* key, const SmartPtr* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.ptr == key->ptr) {
                    BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSGameScriptCustomEventHandler(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key.ptr, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BGSGameScriptCustomEventHandler(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BGSGameScriptCustomEventHandler(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler

// @f4 0x141317c50
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler_2 {
struct FixedStr {
    void* pData;
};

struct RefObj {
    volatile long refCount;
};

struct SmartPtr {
    RefObj* ptr;
    __forceinline SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

extern "C" {
void BSFixedString_ctor_BSFixedString(FixedStr* dst, const FixedStr* src);
void BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler_2(SmartPtr* dst, const SmartPtr* src);
}

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BGSGameScriptCustomEventHandler_2(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const SmartPtr* value);

struct ScatterEntry {
    FixedStr key;
    SmartPtr value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const SmartPtr& newValue)
        : value(newValue) {
        BSFixedString_ctor_BSFixedString(&key, &newKey);
        next = nextEntry;
    }
};

struct FixedStrWrap {
    void* pData;
    __forceinline FixedStrWrap(const FixedStrWrap& o) {
        BSFixedString_ctor_BSFixedString((FixedStr*)this, (const FixedStr*)&o);
    }
};

struct ScatterEntryB {
    FixedStrWrap key;
    SmartPtr value;
    ScatterEntryB* next;

    __forceinline ScatterEntryB(ScatterEntryB* nextEntry, const FixedStrWrap& newKey, const SmartPtr& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntryB* BSTScatterTableKernel_GetNewEntry_BGSGameScriptCustomEventHandler_2(ScatterTable* table, ScatterEntryB* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntryB* sentinel;
    bool SetAt(ScatterEntryB* entries, uint32_t hash, const FixedStrWrap* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x141317c50
bool ScatterTable::SetAt(ScatterEntryB* entries, uint32_t hash, const FixedStrWrap* key, const SmartPtr* value) {
    bool result = false;
    if (entries) {
        ScatterEntryB* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntryB(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntryB* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler_2(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntryB* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSGameScriptCustomEventHandler_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key.pData, 0);
                    ScatterEntryB* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BGSGameScriptCustomEventHandler_2((ScatterEntry*)freeEntry, (ScatterEntry*)entry->next, (const FixedStr*)key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntryB), entry, sizeof(ScatterEntryB));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BGSGameScriptCustomEventHandler_2((ScatterEntry*)entry, (ScatterEntry*)sentinel, (const FixedStr*)key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler_2

// @f4 0x141317dd0
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptCustomEventHandler {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BGSGameScriptCustomEventHandler(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSGameScriptCustomEventHandler(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BGSGameScriptCustomEventHandler(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptCustomEventHandler

// @f4 0x141317e60
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptCustomEventHandler_2 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BGSGameScriptCustomEventHandler_2(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSGameScriptCustomEventHandler_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BGSGameScriptCustomEventHandler_2(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptCustomEventHandler_2

// @f4 0x1413180f0
namespace ns_BSTDefaultScatterTable_ctor_BGSGameScriptCustomEventHandler {
void BSTScatterTableBase_ctor_BGSGameScriptCustomEventHandler_2(void* apThis);

void* BSTDefaultScatterTable_ctor_BGSGameScriptCustomEventHandler(void* apThis)
{
	BSTScatterTableBase_ctor_BGSGameScriptCustomEventHandler_2(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScatterTable_ctor_BGSGameScriptCustomEventHandler

// @f4 0x141318150
namespace ns_BSTHashMap_ctor_BGSGameScriptCustomEventHandler {
void BSTScatterTableBase_ctor_BGSGameScriptCustomEventHandler_2(void*);

void* BSTHashMap_ctor_BGSGameScriptCustomEventHandler(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BGSGameScriptCustomEventHandler_2(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMap_ctor_BGSGameScriptCustomEventHandler

// @f4 0x1413181b0
namespace ns_BSTHashMapBase_ctor_BGSGameScriptCustomEventHandler {
void BSTScatterTableBase_ctor_BGSGameScriptCustomEventHandler_2(void*);

void* BSTHashMapBase_ctor_BGSGameScriptCustomEventHandler(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BGSGameScriptCustomEventHandler_2(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BGSGameScriptCustomEventHandler

// @f4 0x1413181f0
namespace ns_BSTScatterTable_ctor_BGSGameScriptCustomEventHandler {
void BSTScatterTableBase_ctor_BGSGameScriptCustomEventHandler(void* apThis);

void* BSTScatterTable_ctor_BGSGameScriptCustomEventHandler(void* apThis)
{
	BSTScatterTableBase_ctor_BGSGameScriptCustomEventHandler(apThis);
	return apThis;
}
}   // namespace ns_BSTScatterTable_ctor_BGSGameScriptCustomEventHandler

// @f4 0x141318230
namespace ns_BSTScatterTable_ctor_BGSGameScriptCustomEventHandler_2 {
void BSTScatterTableBase_ctor_BGSGameScriptCustomEventHandler_2(void* apThis);

void* BSTScatterTable_ctor_BGSGameScriptCustomEventHandler_2(void* apThis)
{
	BSTScatterTableBase_ctor_BGSGameScriptCustomEventHandler_2(apThis);
	return apThis;
}
}   // namespace ns_BSTScatterTable_ctor_BGSGameScriptCustomEventHandler_2

// @f4 0x141318270
namespace ns_BSTScatterTableBase_ctor_BGSGameScriptCustomEventHandler {
extern "C" {
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_279[];
void MemoryManager_UpdateInitState(void* allocator, void* state);
void* MemoryManager_Allocate(void* allocator, size_t bytes, uint32_t a3, uint32_t a4);
}

// A two-word slot in the backing store; its link field is cleared on construction.
struct ArraySlot {
    void* value;
    void* link;
};

struct ArrayContainer {
    uint32_t reserved0;   // 0x00
    uint32_t capacity;    // 0x04
    uint32_t count;       // 0x08
    uint32_t limit;       // 0x0c
    void* emptyData;      // 0x10
    uint8_t pad[0x08];    // 0x18
    void* storage;        // 0x20
};

static_assert(offsetof(ArrayContainer, storage) == 0x20, "layout");

// Clears the link field of every slot in a freshly allocated block.
static void clearSlots(ArraySlot* slot, uint32_t n)
{
    while (n--) {
        slot->link = nullptr;
        ++slot;
    }
}

ArrayContainer* BSTScatterTableBase_ctor_BGSGameScriptCustomEventHandler(ArrayContainer* self, uint32_t count)
{
    uint32_t cap;
    if (count != 0) {
        cap = 1;
        uint32_t bit = 31;
        while (cap < count && bit--)
            cap <<= 1;
    } else {
        cap = 0;
    }

    self->capacity = cap;
    self->count = cap;
    self->limit = cap;
    self->emptyData = BSTScatterTableKernel_deadbeef_279;

    void* storage;
    if (count != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, static_cast<size_t>(cap) * 16, 0, 0);
    } else {
        storage = nullptr;
    }
    self->storage = storage;

    if (count != 0 && storage != nullptr) {
        uint32_t n = self->capacity;
        if (n != 0)
            clearSlots(static_cast<ArraySlot*>(storage), n);
    }
    return self;
}
}   // namespace ns_BSTScatterTableBase_ctor_BGSGameScriptCustomEventHandler

// @f4 0x141318370
namespace ns_BSTScatterTableBase_ctor_BGSGameScriptCustomEventHandler_2 {
extern char BSTScatterTableKernel_deadbeef_286;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* manager, void* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* BSTScatterTableBase_ctor_BGSGameScriptCustomEventHandler_2(Table* table, uint32_t requested)
{
    uint32_t capacity;
    if (requested != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requested) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &BSTScatterTableKernel_deadbeef_286;
    Entry* entries;
    if (requested != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = static_cast<Entry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (requested != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace ns_BSTScatterTableBase_ctor_BGSGameScriptCustomEventHandler_2

// @f4 0x141318470
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BGSGameScriptCustomEventHandler {
extern "C" void BSScript_Object_IncRef(void* ptr);

struct RefCounted {
    volatile long refCount;
};

struct Result {
    void* ptr0;
    RefCounted* ptr8;
};

extern "C" Result* BSTScatterTableDefaultKVStorage_ctor_BGSGameScriptCustomEventHandler(Result* self, void** src, RefCounted** src2)
{
    void* v = *src;
    self->ptr0 = v;
    void* v2 = *src;
    if (v2 != nullptr) {
        BSScript_Object_IncRef(v2);
    }
    RefCounted* r = *src2;
    self->ptr8 = r;
    RefCounted* r2 = *src2;
    if (r2 != nullptr) {
        _InterlockedIncrement(&r2->refCount);
    }
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BGSGameScriptCustomEventHandler

// @f4 0x1413184c0
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BGSGameScriptCustomEventHandler_2 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void BSFixedString_ctor_BSFixedString(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* BSTScatterTableDefaultKVStorage_ctor_BGSGameScriptCustomEventHandler_2(TargetObject* object, void* context, void** source)
{
    BSFixedString_ctor_BSFixedString(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BGSGameScriptCustomEventHandler_2

// @f4 0x141318500
namespace ns_BSTScatterTableEntry_ctor_BGSGameScriptCustomEventHandler {
// Atomic increment of a 32-bit reference count.
extern "C" long _InterlockedIncrement(long* value);

// The object whose lifetime is tracked by a reference-counted handle.
struct RefCounter {
    uint32_t count;
};

// A handle: an object pointer, a reference-count block, and an owner value.
struct Handle {
    void* object;       // +0x00
    RefCounter* refs;   // +0x08
    void* owner;        // +0x10
};

void BSScript_Object_IncRef(void* object);

// Copies a handle, acquiring a reference on the counted block.
Handle* BSTScatterTableEntry_ctor_BGSGameScriptCustomEventHandler(Handle* self, void* owner, void** objectSource, RefCounter** refSource)
{
    self->object = *objectSource;
    if (*objectSource)
        BSScript_Object_IncRef(*objectSource);

    self->refs = *refSource;
    if (*refSource)
        _InterlockedIncrement(reinterpret_cast<long*>(&(*refSource)->count));

    self->owner = owner;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BGSGameScriptCustomEventHandler

// @f4 0x141318560
namespace ns_BSTScatterTableEntry_ctor_BGSGameScriptCustomEventHandler_2 {
extern "C" void BSFixedString_ctor_BSFixedString(void* self, const void* other);

struct BSFixedString {
    void* data;
};

struct RefCounted {
    volatile long refCount;
};

struct Result {
    BSFixedString str;
    RefCounted* ref;
    void* unk10;
};

extern "C" Result* BSTScatterTableEntry_ctor_BGSGameScriptCustomEventHandler_2(Result* self, void* param_rdx, const void* param_r8, RefCounted** param_r9)
{
    BSFixedString_ctor_BSFixedString(&self->str, param_r8);
    self->ref = *param_r9;
    RefCounted* ref = *param_r9;
    if (ref != nullptr) {
        _InterlockedIncrement(&ref->refCount);
    }
    self->unk10 = param_rdx;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BGSGameScriptCustomEventHandler_2

// @f4 0x1413186b0
namespace ns_BSTSet_ctor_u_int {
void BSTScatterTableBase_ctor_BGSGameScriptCustomEventHandler(void*);

void* BSTSet_ctor_u_int(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BGSGameScriptCustomEventHandler(ptr);
    return apArg1;
}
}   // namespace ns_BSTSet_ctor_u_int

// @f4 0x1413186d0
namespace ns_BSTSetBase_ctor_BGSGameScriptCustomEventHandler {
void BSTScatterTableBase_ctor_BGSGameScriptCustomEventHandler(void*);

void* BSTSetBase_ctor_BGSGameScriptCustomEventHandler(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BGSGameScriptCustomEventHandler(ptr);
    return apArg1;
}
}   // namespace ns_BSTSetBase_ctor_BGSGameScriptCustomEventHandler

// @f4 0x141318810
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_56f6ce5b_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_56f6ce5b_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_void(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_56f6ce5b_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_56f6ce5b_vftable;
    BSFixedString_ctor_void(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_56f6ce5b_ctor

// @f4 0x141318850
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_68ae5d28_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_68ae5d28_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_void(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_68ae5d28_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_68ae5d28_vftable;
    BSFixedString_ctor_void(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_68ae5d28_ctor

// @f4 0x141318890
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a57a479d_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_a57a479d_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_void(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_a57a479d_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_a57a479d_vftable;
    BSFixedString_ctor_void(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a57a479d_ctor

// @f4 0x1413188d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ba104fb8_ctor {
struct ScriptErrorContext;
struct CachedErrorMessage;

struct FixedString
{
    const char* text;
};

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_ba104fb8_vftable[];
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* error);
void BSFixedString_ctor_void(FixedString* text);

struct CachedErrorMessage
{
    const void* dispatch;
    const ScriptErrorContext* context;
    FixedString cachedText;

    CachedErrorMessage* BSScript_Internal_CachedErrorMessageImpl_lambda_ba104fb8_ctor(const ScriptErrorContext* source);
};

CachedErrorMessage* CachedErrorMessage::BSScript_Internal_CachedErrorMessageImpl_lambda_ba104fb8_ctor(const ScriptErrorContext* source)
{
    BSScript_ICachedErrorMessage_ctor(this);
    context = source;
    dispatch = BSScript_Internal_CachedErrorMessageImpl_lambda_ba104fb8_vftable;
    BSFixedString_ctor_void(&cachedText);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ba104fb8_ctor

// @f4 0x141318910
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_void(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_vftable;
    BSFixedString_ctor_void(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_ctor

// @f4 0x141318950
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_void(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_vftable;
    BSFixedString_ctor_void(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_ctor

// @f4 0x141318c10
namespace ns_BSTScatterTableBase_dtor_BGSGameScriptCustomEventHandler {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCustomEventHandler(TableEntry* entry, void** value);
void BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptCustomEventHandler(TableEntry* entry);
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
void BSTScatterTableBase_dtor_BGSGameScriptCustomEventHandler(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCustomEventHandler(entry, &entry->value);
                entry->next = NULL;
                BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptCustomEventHandler(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSGameScriptCustomEventHandler

// @f4 0x141318cf0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptCustomEventHandler {
extern "C" void BSTScatterTableBase_KillTable_BGSGameScriptCustomEventHandler_2(void* self, void* fn, uint8_t flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int BSScript_Object_DecRef(void* self);
extern "C" void BSScript_Object_dtor(void* self);
extern "C" void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCustomEventHandler_2();
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" int MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
};

struct Cls {
    void* unk00;
    void* unk08;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptCustomEventHandler(Cls* self)
{
    void* rbx = self->unk08;
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(rbx)->refCount) == 0) {
            BSTScatterTableBase_KillTable_BGSGameScriptCustomEventHandler_2(reinterpret_cast<uint8_t*>(rbx) + 0x10, reinterpret_cast<void*>(BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCustomEventHandler_2), 1);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
        }
    }
    rbx = self->unk00;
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
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptCustomEventHandler

// @f4 0x141318db0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptCustomEventHandler_2 {
extern "C" void BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(void* self, void* fn, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler();
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
};

struct Cls {
    uint64_t unk00;
    RefCounted* ref;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptCustomEventHandler_2(Cls* self)
{
    RefCounted* rbx = self->ref;
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(reinterpret_cast<uint8_t*>(rbx) + 0x10, reinterpret_cast<void*>(&BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler), true);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
        }
    }
    BSFixedString_dtor(self);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptCustomEventHandler_2

// @f4 0x141318eb0
namespace ns_BSTSmartPointer_BSScript_Array_BSTSmartPointerIntrusiveRefCount_dtor {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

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

// @f4 0x141318f10
namespace ns_BSTSmartPointer_dtor_BGSGameScriptCustomEventHandler {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCustomEventHandler_2_address[];
extern MemoryManager MemoryManager_Instance_cbuffer;

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable_BGSGameScriptCustomEventHandler_2(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTSmartPointer_dtor_BGSGameScriptCustomEventHandler(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    BSTScatterTableBase_KillTable_BGSGameScriptCustomEventHandler_2(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCustomEventHandler_2_address, true);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
}
}   // namespace ns_BSTSmartPointer_dtor_BGSGameScriptCustomEventHandler

// @f4 0x141318f70
namespace ns_BSTSmartPointer_CustomEventTargets_BSTSmartPointerIntrusiveRefCount_dtor {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler_address[];
extern MemoryManager MemoryManager_Instance_cbuffer;

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTSmartPointer_CustomEventTargets_BSTSmartPointerIntrusiveRefCount_dtor(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler_address, true);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
}
}   // namespace ns_BSTSmartPointer_CustomEventTargets_BSTSmartPointerIntrusiveRefCount_dtor

// @f4 0x141318fe0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_dtor

// @f4 0x141319000
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_56f6ce5b_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_56f6ce5b_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_56f6ce5b_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_56f6ce5b_dtor

// @f4 0x141319020
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_68ae5d28_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_68ae5d28_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_68ae5d28_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_68ae5d28_dtor

// @f4 0x141319040
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a57a479d_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_a57a479d_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_a57a479d_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a57a479d_dtor

// @f4 0x141319060
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_dtor

// @f4 0x141319080
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ba104fb8_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_ba104fb8_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_ba104fb8_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ba104fb8_dtor

// @f4 0x141319130
namespace ns_BSTScatterTableEntry_operator_assign_BGSGameScriptCustomEventHandler {
struct HeadPart
{
    uint64_t data;
};

struct BodyPart
{
    uint64_t data;
};

struct Composite;

void BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_4(Composite* target, const Composite* source);
void BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler(BodyPart* target, const BodyPart* source);

// Three-part value copied part by part.
struct Composite
{
    HeadPart head;    // 0x00
    BodyPart body;    // 0x08
    uint64_t extra;   // 0x10

    Composite& BSTScatterTableEntry_operator_assign_BGSGameScriptCustomEventHandler(const Composite& other);
};

// Copy assignment: copies the head and body through their own copy routines, then the trailing word.
Composite& Composite::BSTScatterTableEntry_operator_assign_BGSGameScriptCustomEventHandler(const Composite& other)
{
    BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_4(this, &other);
    BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler(&body, &other.body);
    extra = other.extra;
    return *this;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_BGSGameScriptCustomEventHandler

// @f4 0x141319170
namespace ns_BSTScatterTableEntry_operator_assign_BGSGameScriptCustomEventHandler_2 {
extern "C" void BSFixedString_operator_assign_BSFixedString(void* self);
extern "C" void BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler_2(void* self, void* other);

extern "C" void* BSTScatterTableEntry_operator_assign_BGSGameScriptCustomEventHandler_2(void* self, void* other)
{
    uint8_t* dst = reinterpret_cast<uint8_t*>(self);
    uint8_t* src = reinterpret_cast<uint8_t*>(other);
    BSFixedString_operator_assign_BSFixedString(self);
    BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler_2(dst + 8, src + 8);
    *reinterpret_cast<uint64_t*>(dst + 0x10) = *reinterpret_cast<uint64_t*>(src + 0x10);
    return self;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_BGSGameScriptCustomEventHandler_2

// @f4 0x1413191d0
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler {
// BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler: assignment of a shared map handle. Takes a reference to the new block and
// drops the old one; the last reference clears the old block's map and returns the block to
// the pool.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct SharedMapData
{
    unsigned char pad00[0x28];
};

typedef void (*EntryVisitor)(void* a_entry, void* a_key);

void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCustomEventHandler_2(void* a_entry, void* a_key);
void BSTScatterTableBase_KillTable_BGSGameScriptCustomEventHandler_2(SharedMapData* a_map, EntryVisitor a_visitor, bool a_release);

struct SharedMapBlock
{
    volatile long refCount;
    unsigned int pad04;
    void* unk08;
    SharedMapData map;
};

struct SharedMapHandle
{
    SharedMapHandle& BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler(const SharedMapHandle& a_rhs);

    SharedMapBlock* block;
};

SharedMapHandle& SharedMapHandle::BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler(const SharedMapHandle& a_rhs)
{
    SharedMapBlock* newBlock = a_rhs.block;
    SharedMapBlock* oldBlock = block;
    if (newBlock != oldBlock) {
        if (newBlock) {
            _InterlockedIncrement(&newBlock->refCount);
        }
        block = newBlock;
        if (oldBlock && _InterlockedDecrement(&oldBlock->refCount) == 0) {
            BSTScatterTableBase_KillTable_BGSGameScriptCustomEventHandler_2(&oldBlock->map, BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCustomEventHandler_2, true);
            if (MemoryManager_Instance_uiinitFence.state != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldBlock, 0);
        }
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler

// @f4 0x141319270
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler_2 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(void* payload, void* info, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler_2(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(previous->payload, &BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler, true);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, 0);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler_2

// @f4 0x141319510
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptCustomEventHandler {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptCustomEventHandler(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptCustomEventHandler(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptCustomEventHandler(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptCustomEventHandler

// @f4 0x141319570
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptCustomEventHandler_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptCustomEventHandler_2(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptCustomEventHandler_2(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptCustomEventHandler_2(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptCustomEventHandler_2

// @f4 0x1413195d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptCustomEventHandler {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1413195d0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1413195d0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl1413195d0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1413195d0* CachedErrorMessageImpl1413195d0::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptCustomEventHandler

// @f4 0x141319640
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptCustomEventHandler_2 {
struct MemoryManager;
struct CachedErrorMessage;

struct InternedString
{
    const char* text;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSFixedString_dtor(InternedString* text);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);

struct CachedErrorMessage
{
    const void* vtable;
    const void* formatterContext;
    InternedString cachedText;

    CachedErrorMessage* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptCustomEventHandler(uint32_t flags);
};

CachedErrorMessage* CachedErrorMessage::BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptCustomEventHandler(uint32_t flags)
{
    BSFixedString_dtor(&cachedText);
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptCustomEventHandler_2

// @f4 0x1413196b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptCustomEventHandler_3 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1413196b0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1413196b0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl1413196b0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1413196b0* CachedErrorMessageImpl1413196b0::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptCustomEventHandler_3

// @f4 0x141319720
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptCustomEventHandler_4 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141319720 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141319720* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl141319720* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141319720* CachedErrorMessageImpl141319720::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptCustomEventHandler_4

// @f4 0x141319790
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptCustomEventHandler_5 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141319790 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141319790* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl141319790* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141319790* CachedErrorMessageImpl141319790::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptCustomEventHandler_5

// @f4 0x141319800
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptCustomEventHandler_6 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141319800 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141319800* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl141319800* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141319800* CachedErrorMessageImpl141319800::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptCustomEventHandler_6

// @f4 0x141319870
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptCustomEventHandler {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_9[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptCustomEventHandler(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_9;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptCustomEventHandler

// @f4 0x1413198c0
namespace ns_BSScript_Array_scalar_deleting_dtor {
struct MemoryManager;
struct ScriptType;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);
void BSScript_Array_dtor(ScriptType* function);

struct ScriptType
{
    ScriptType* BSScript_Array_scalar_deleting_dtor(uint32_t deleteFlags);
};

ScriptType* ScriptType::BSScript_Array_scalar_deleting_dtor(uint32_t deleteFlags)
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
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
    uint8_t pad18[0x10];
    unsigned char m28; // +0x28
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char GameScript_CustomEventHandler_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_313;
void* BSTScatterTableBase_dtor_BGSGameScriptCustomEventHandler(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* GameScript_CustomEventHandler_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = GameScript_CustomEventHandler_vftable;
    BSTScatterTableBase_dtor_BGSGameScriptCustomEventHandler(&apArg1->m28, apArg2);
    if (apArg1->m10 != 0)
    {
        Object2* value2 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value2->vf0(1);
        }
    }
    BSTSingletonSDMBase_pinstanceS_313 = 0;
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
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCustomEventHandler_2(void* member);
void BSTScatterTableBase_KillTable_BGSGameScriptCustomEventHandler_2(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* GameScript_Internal_CustomEventRelay_scalar_deleting_dtor(ManagedObject* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable_BGSGameScriptCustomEventHandler_2(object->members, BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCustomEventHandler_2, true);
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
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler(void* member);
void BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* CustomEventTargets_scalar_deleting_dtor(ManagedObject* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(object->members, BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler, true);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_CustomEventTargets_scalar_deleting_dtor

// @f4 0x141319ab0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSGameScriptCustomEventHandler {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSGameScriptCustomEventHandler(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSGameScriptCustomEventHandler

// @f4 0x141319b00
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSGameScriptCustomEventHandler_2 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSGameScriptCustomEventHandler_2(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSGameScriptCustomEventHandler_2

// @f4 0x141319c80
namespace ns_BSTScatterTableKernel_ConstructEntry_BGSGameScriptCustomEventHandler {
// Initializes a handle object that keeps two reference-counted resources alive.
struct ResourceHandle {
    void* first;   // offset 0
    void* second;  // offset 8
    void* third;   // offset 0x10
};

extern "C" void BSScript_Object_IncRef(void* resource);

void BSTScatterTableKernel_ConstructEntry_BGSGameScriptCustomEventHandler(ResourceHandle* handle, void* value, void** first, void** second)
{
    if (!handle)
        return;
    handle->first = *first;
    if (*first)
        BSScript_Object_IncRef(*first);
    handle->second = *second;
    if (*second)
        _InterlockedIncrement((long*)*second);
    handle->third = value;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BGSGameScriptCustomEventHandler

// @f4 0x141319ce0
namespace ns_BSTScatterTableKernel_ConstructEntry_BGSGameScriptCustomEventHandler_2 {
struct BSTSmartPointer_CustomEventTargets {
    void *pPtr;
};

struct BSTScatterTableEntry_CustomEventTargets {
    BSFixedString Key;
    BSTSmartPointer_CustomEventTargets Value;
    BSTScatterTableEntry_CustomEventTargets *pNext;
};

void __fastcall BSFixedString_ctor_BSFixedString(BSFixedString *dst, const BSFixedString *src);

void __fastcall BSTScatterTableKernel_ConstructEntry_BGSGameScriptCustomEventHandler_2(
    BSTScatterTableEntry_CustomEventTargets *apEntry,
    BSTScatterTableEntry_CustomEventTargets *apNext,
    const BSFixedString *aKey,
    const BSTSmartPointer_CustomEventTargets *aValue)
{
    if (apEntry != nullptr) {
        BSFixedString_ctor_BSFixedString(&apEntry->Key, aKey);
        apEntry->Value.pPtr = aValue->pPtr;
        if (aValue->pPtr != nullptr) {
            _InterlockedIncrement((long *)aValue->pPtr);
        }
        apEntry->pNext = apNext;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BGSGameScriptCustomEventHandler_2

// @f4 0x141319d30
namespace ns_BSScript_TypeTraits_CreateVarFromValue_BGSGameScriptCustomEventHandler {
uint64_t BSScript_Variable_Assign();
uint64_t BSScript_Variable_Cleanup(uint64_t);

uint64_t BSScript_TypeTraits_CreateVarFromValue_BGSGameScriptCustomEventHandler(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    BSScript_Variable_Assign();
    BSScript_Variable_Cleanup(arg2);
    return arg1;
}
}   // namespace ns_BSScript_TypeTraits_CreateVarFromValue_BGSGameScriptCustomEventHandler

// @f4 0x141319e40
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptCustomEventHandler {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptCustomEventHandler(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptCustomEventHandler

// @f4 0x141319e80
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptCustomEventHandler_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptCustomEventHandler_2(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptCustomEventHandler_2

// @f4 0x141319fd0
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptCustomEventHandler_3 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSGameScriptCustomEventHandler_3(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSGameScriptCustomEventHandler_3(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptCustomEventHandler_3

// @f4 0x14131a030
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptCustomEventHandler_4 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSGameScriptCustomEventHandler_4(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSGameScriptCustomEventHandler_4(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptCustomEventHandler_4

// @f4 0x14131a090
namespace ns_BSTScatterTableBase_GetAtImpl_BGSGameScriptCustomEventHandler {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_BGSGameScriptCustomEventHandler(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler(destination, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSGameScriptCustomEventHandler

// @f4 0x14131a130
namespace ns_BSTScatterTableBase_GetAtImpl_BGSGameScriptCustomEventHandler_2 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler_2(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_BGSGameScriptCustomEventHandler_2(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler_2(destination, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSGameScriptCustomEventHandler_2

// @f4 0x14131a1f0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_56f6ce5b_GetErrorMsg {
struct BSFixedString {
    const char* data;
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t BSFixedString_QEmptyString_local_static_guard;
    extern BSFixedString BSFixedString_QEmptyString_empty;
    extern const char string_2[];
    extern const char string_1065[];
    void atexit_BSFixedString_QEmptyString_empty();
    int atexit(void (*fn)());
    BSFixedString* BSFixedString_ctor_char(BSFixedString* self, const char* s);
    void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* buf, const char* fmt, const char* arg);
    BSFixedString* BSFixedString_operator_shl(BSFixedString* self, const char* s);
    BSFixedString* BSFixedString_operator_assign_BSFixedString(BSFixedString* self, const BSFixedString& rhs);
}

struct BSStringT {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : string_2; }
};

struct CachedErrorMessageImpl {
    void* vtbl;
    const char** pStr;
    BSFixedString cachedMsg;

    // Formats and caches the error message string on first query.
    // src: PC_PDB_2019 0x14131a1f0
    void GetErrorMsg(BSFixedString* arMessage) const;
};

void CachedErrorMessageImpl::GetErrorMsg(BSFixedString* arMessage) const {
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cachedMsg == BSFixedString_QEmptyString_empty) {
        const char* s = *pStr;
        {
            BSStringT b;
            BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&b, string_1065, s);
            const char* c = b.CStr();
            BSFixedString_operator_shl(const_cast<BSFixedString*>(&cachedMsg), c);
        }
    }
    BSFixedString_operator_assign_BSFixedString(arMessage, cachedMsg);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_56f6ce5b_GetErrorMsg

// @f4 0x14131a2c0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_68ae5d28_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_68ae5d28_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_68ae5d28_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_68ae5d28_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_68ae5d28_GetErrorMsg

// @f4 0x14131a340
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a57a479d_GetErrorMsg {
// BSScript interned text: one pointer to the shared characters.  src: RTTI / matched twin
struct BSFixedString {
    void* entry;

    bool operator==(const BSFixedString& other) const { return entry == other.entry; }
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
extern const char string_2;      // the empty name text
void atexit_BSFixedString_QEmptyString_empty_address();                 // release of the shared name at exit
extern char string_1063;            // formatting input

void BSFixedString_ctor_char(BSFixedString* text, const char* chars);
int atexit_atonexit(void (*release)());
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* buffer, const char* input, void* value);
void BSFixedString_operator_shl(BSFixedString* text, const char* chars);
BSFixedString& BSFixedString_operator_assign_BSFixedString(BSFixedString& dst, BSFixedString& src);

// Scratch used while formatting, with the produced text tagged on the end.
struct FormatScratch {
    char buffer[0x400];
    const char* text;
    int length;

    FormatScratch() : text(nullptr), length(0) {}
};

BSFixedString& CachedErrorMessageImpl_a57a479d::GetErrorMessage(BSFixedString& out)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }

    if (message == BSFixedString_QEmptyString_empty) {
        FormatScratch scratch;
        BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&scratch, &string_1063, **source);
        BSFixedString_operator_shl(&message, scratch.text ? scratch.text : &string_2);
    }

    return BSFixedString_operator_assign_BSFixedString(out, message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a57a479d_GetErrorMsg

// @f4 0x14131a410
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ba104fb8_GetErrorMsg {
// Engine string handle, stored as one pointer-sized field.
struct BSFixedString {
    const char* handle;
};

struct CachedErrorMessageStandIn {
    void* field_00;
    void*** field_08;
    BSFixedString name;
};

struct FormattedMessageBuffer {
    char text[0x400];
    const char* formatted;
    int length;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern char string_2[];
extern char string_1064[];

void BSFixedString_ctor_char(BSFixedString* message, const char* text);
void BSFixedString_operator_shl(BSFixedString* message, const char* text);
void atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
void* BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormattedMessageBuffer* buffer, const char* format, void* argument);
void* BSFixedString_operator_assign_BSFixedString(void* name, BSFixedString* message);

// Virtual slot 1: formats the message once and binds it when the name is still the default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_ba104fb8_GetErrorMsg(CachedErrorMessageStandIn* self, void* name) {
    const char* text = string_2;
    uint32_t guard = BSFixedString_QEmptyString_local_static_guard;
    if ((guard & 1) == 0) {
        guard |= 1;
        BSFixedString_QEmptyString_local_static_guard = guard;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, text);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (self->name.handle == BSFixedString_QEmptyString_empty.handle) {
        FormattedMessageBuffer buffer;
        buffer.formatted = 0;
        buffer.length = 0;
        BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, string_1064, **self->field_08);
        if (buffer.formatted != 0) {
            text = buffer.formatted;
        }
        BSFixedString_operator_shl(&self->name, text);
    }
    return BSFixedString_operator_assign_BSFixedString(name, &self->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ba104fb8_GetErrorMsg

// @f4 0x14131a4e0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_d238acb2_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_d238acb2_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d238acb2_GetErrorMsg

// @f4 0x14131a560
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_e2db3016_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_e2db3016_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e2db3016_GetErrorMsg

// @f4 0x14131a5e0
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSGameScriptCustomEventHandler {
// BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_CustomEventRelayBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_CustomEventRelayBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> and values BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_CustomEventRelayBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_CustomEventRelayBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_CustomEventRelayBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_CustomEventRelayBSTSmartPointerIntrusiveRefCountEntry* BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_CustomEventRelayBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_CustomEventRelayBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_CustomEventRelayBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSGameScriptCustomEventHandler

// @f4 0x14131a640
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSGameScriptCustomEventHandler_2 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<`anonymous_namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<`anonymous_namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSGameScriptCustomEventHandler_2

// @f4 0x14131a7c0
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCustomEventHandler {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCustomEventHandler()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCustomEventHandler

// @f4 0x14131a7d0
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCustomEventHandler_2 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCustomEventHandler_2()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCustomEventHandler_2

// @f4 0x14131a7e0
namespace ns_GameScript_Internal_CustomEventRelay_QHasRelays {
// An object with two signed 32-bit values at +0x14 and +0x18.
struct Counter
{
	void* unk00;   // 00
	void* unk08;   // 08
	int unk10;     // 10
	int m_first;   // 14
	int m_second;  // 18

	bool GameScript_Internal_CustomEventRelay_QHasRelays() const;
};

// True when the two values differ (their difference is not zero).
bool Counter::GameScript_Internal_CustomEventRelay_QHasRelays() const
{
	return m_first - m_second != 0;
}
}   // namespace ns_GameScript_Internal_CustomEventRelay_QHasRelays

// @f4 0x14131a7f0
namespace ns_BSTSingletonSDMBase_QInstancePtr_BGSGameScriptCustomEventHandler {
extern char BSTSingletonSDMBase_pinstanceS_313;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_BGSGameScriptCustomEventHandler() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_BGSGameScriptCustomEventHandler() const
{
    return &BSTSingletonSDMBase_pinstanceS_313;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_BGSGameScriptCustomEventHandler

// @f4 0x14131a800
namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSGameScriptCustomEventHandler {
void* BSTScatterTableDefaultKVStorage_QKey_BGSGameScriptCustomEventHandler(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSGameScriptCustomEventHandler

// @f4 0x14131a810
namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSGameScriptCustomEventHandler_2 {
void* BSTScatterTableDefaultKVStorage_QKey_BGSGameScriptCustomEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSGameScriptCustomEventHandler_2

// @f4 0x14131a820
namespace ns_BSTScatterTableEntry_QKey_BGSGameScriptCustomEventHandler {
void* BSTScatterTableEntry_QKey_BGSGameScriptCustomEventHandler(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BGSGameScriptCustomEventHandler

// @f4 0x14131a830
namespace ns_BSTScatterTableEntry_QKey_BGSGameScriptCustomEventHandler_2 {
void* BSTScatterTableEntry_QKey_BGSGameScriptCustomEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BGSGameScriptCustomEventHandler_2

// @f4 0x14131a840
namespace ns_BSTHashMapBase_QSize_BGSGameScriptCustomEventHandler {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_BGSGameScriptCustomEventHandler(Obj* self) { return self->m_a - self->m_b; }
}   // namespace ns_BSTHashMapBase_QSize_BGSGameScriptCustomEventHandler

// @f4 0x14131a850
namespace ns_BSTHashMapBase_QSize_BGSGameScriptCustomEventHandler_2 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_BGSGameScriptCustomEventHandler_2(Obj* self) { return self->m_a - self->m_b; }
}   // namespace ns_BSTHashMapBase_QSize_BGSGameScriptCustomEventHandler_2

// @f4 0x14131a860
namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptCustomEventHandler {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_BGSGameScriptCustomEventHandler(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptCustomEventHandler

// @f4 0x14131a870
namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptCustomEventHandler_2 {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_BGSGameScriptCustomEventHandler_2(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptCustomEventHandler_2

// @f4 0x14131a880
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCustomEventHandler {
extern char BSTScatterTableKernel_deadbeef_285;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCustomEventHandler() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCustomEventHandler() const
{
    return &BSTScatterTableKernel_deadbeef_285;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCustomEventHandler

// @f4 0x14131a890
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCustomEventHandler_2 {
extern char BSTScatterTableKernel_deadbeef_286;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCustomEventHandler_2() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCustomEventHandler_2() const
{
    return &BSTScatterTableKernel_deadbeef_286;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptCustomEventHandler_2

// @f4 0x14131a8a0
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

// @f4 0x14131a8f0
namespace ns_BSScript_TypeTraits_BSScript_Variable_QTypeInfo {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSScript_TypeTraits_BSScript_Variable_QTypeInfo(char* p0)
{
    *reinterpret_cast<char**>(p0) = 0;
    *reinterpret_cast<uint32_t*>(p0) = 0x6;
    return p0;
}
}   // namespace ns_BSScript_TypeTraits_BSScript_Variable_QTypeInfo

// @f4 0x14131a910
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSGameScriptCustomEventHandler {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSGameScriptCustomEventHandler(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSGameScriptCustomEventHandler

// @f4 0x14131a920
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSGameScriptCustomEventHandler_2 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSGameScriptCustomEventHandler_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSGameScriptCustomEventHandler_2

// @f4 0x14131a930
namespace ns_BSTScatterTableEntry_QValue_BGSGameScriptCustomEventHandler {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSGameScriptCustomEventHandler(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSGameScriptCustomEventHandler

// @f4 0x14131a940
namespace ns_BSTScatterTableEntry_QValue_BGSGameScriptCustomEventHandler_2 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSGameScriptCustomEventHandler_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSGameScriptCustomEventHandler_2

// @f4 0x14131a950
namespace ns_BSScript_ArrayWrapper_BSScript_Variable_QVariable {
void BSScript_Variable_Assign(void* a, void* b);

struct Entry
{
    uint64_t unk00;
    uint64_t unk08;
};

Entry* BSScript_ArrayWrapper_BSScript_Variable_QVariable(void* self, Entry* entry)
{
    entry->unk00 = 0;
    *(uint32_t*)&entry->unk00 = 0;
    entry->unk08 = 0;
    BSScript_Variable_Assign(entry, self);
    return entry;
}
}   // namespace ns_BSScript_ArrayWrapper_BSScript_Variable_QVariable

// @f4 0x14131a980
namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptCustomEventHandler {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BGSGameScriptCustomEventHandler(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler_3(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptCustomEventHandler

// @f4 0x14131aa90
namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptCustomEventHandler_2 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BGSGameScriptCustomEventHandler_2(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler_4(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptCustomEventHandler_2

// @f4 0x14131aba0
namespace ns_BSTSmartPointerIntrusiveRefCount_BSScript_Array_Release {
class MemoryManager;

struct ReferencedResourceStorag {
    volatile long referenceCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSScript_Array_dtor(ReferencedResourceStorag* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(ReferencedResourceStorag* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        BSScript_Array_dtor(resource);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BSScript_Array_Release

// @f4 0x14131abf0
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_GameScript_Internal_CustomEventRelay {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void BSTScatterTableBase_KillTable_BGSGameScriptCustomEventHandler_2(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCustomEventHandler_2_address(void* item);

// A BSIntrusiveRefCounted container.
struct Shared {
    long refCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void BSTSmartPointerIntrusiveRefCount_Release_GameScript_Internal_CustomEventRelay(Shared* shared)
{
    if (shared != NULL && _InterlockedDecrement(&shared->refCount) == 0)
    {
        BSTScatterTableBase_KillTable_BGSGameScriptCustomEventHandler_2(shared->contents, BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCustomEventHandler_2_address, true);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, shared, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_GameScript_Internal_CustomEventRelay

// @f4 0x14131ac50
namespace ns_BSTSmartPointerIntrusiveRefCount_CustomEventTargets_Release {
struct MemoryManager;
struct ReleaseEntries;
struct ReleaseEntry;
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler(ReleaseEntry* entry);
void BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(ReleaseEntries* entries, void (*release)(ReleaseEntry*), bool releaseStorage);

struct ReferenceBlock
{
    long references;
    uint32_t flags;
    void* owner;
    ReleaseEntries* entries;
};

void BSTSmartPointerIntrusiveRefCount_CustomEventTargets_Release(ReferenceBlock* block)
{
    if (block && _InterlockedDecrement(&block->references) == 0)
    {
        BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(reinterpret_cast<ReleaseEntries*>(&block->entries), BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler, true);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_CustomEventTargets_Release

// @f4 0x14131acb0
namespace ns_BSTHashMapBase_Remove_BGSGameScriptCustomEventHandler {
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

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCustomEventHandler(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BGSGameScriptCustomEventHandler(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCustomEventHandler(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSGameScriptCustomEventHandler

// @f4 0x14131ad00
namespace ns_BSTHashMapBase_Remove_BSFixedString_BGSGameScriptCustomEventHandler {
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

    bool BSTHashMapBase_Remove_BSFixedString_BGSGameScriptCustomEventHandler(const uint64_t& key);
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCustomEventHandler_2(Table* table, Entry* entries, uint32_t hash,
                   const uint64_t& key, const RemovalPolicy& policy);

inline bool Table::Remove(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
    const RemovalPolicy policy;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCustomEventHandler_2(this, entries, hash, key, policy);
}

bool ScriptRegistry::BSTHashMapBase_Remove_BSFixedString_BGSGameScriptCustomEventHandler(const uint64_t& key)
{
    return table.Remove(key);
}
}   // namespace ns_BSTHashMapBase_Remove_BSFixedString_BGSGameScriptCustomEventHandler

// @f4 0x14131ad50
namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptCustomEventHandler {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCustomEventHandler(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSGameScriptCustomEventHandler(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCustomEventHandler(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptCustomEventHandler

// @f4 0x14131ad70
namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptCustomEventHandler_2 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCustomEventHandler_2(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSGameScriptCustomEventHandler_2(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCustomEventHandler_2(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptCustomEventHandler_2

// @f4 0x14131ad90
namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSGameScriptCustomEventHandler {
extern "C" {
    void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, int seed);
    void BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_4(void* dst, const void* src);
    void BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler(void* dst, const void* src);
    void BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptCustomEventHandler(void* slot);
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
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry* sentinel;
    uint64_t pad18;
    Entry* entries;

    // src: reasoned name
    Iter ScatterTable_Erase(Iter pos);
};


// Erases an occupied entry from a 24-byte scatter-table and returns the next valid iterator.
Iter Table::ScatterTable_Erase(Iter pos)
{
    Entry* cur = pos.cur;
    if (cur) {
        Entry* next = cur->next;
        if (next) {
            Entry* toFree;
            if (next == sentinel) {
                uint32_t h;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&h, cur->key, 0);
                Entry* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    if (bucket->next != cur) {
                        do {
                            bucket = bucket->next;
                        } while (bucket->next != cur);
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_4(cur, next);
                BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler(&cur->val, &next->val);
                cur->next = next->next;
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->next = NULL;
            BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptCustomEventHandler(toFree);
            ++freeCount;
        }
        bool go = true;
        Entry* end = pos.end;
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
    ret.end = pos.end;
    return ret;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSGameScriptCustomEventHandler

// @f4 0x14131ae90
namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSGameScriptCustomEventHandler_2 {
extern "C" {
    void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, int seed);
    void BSFixedString_operator_assign_BSFixedString(void* dst, const void* src);
    void BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler_2(void* dst, const void* src);
    void BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptCustomEventHandler_2(void* slot);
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
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry* sentinel;
    uint64_t pad18;
    Entry* entries;

    // src: reasoned name
    Iter ScatterTable_Erase(Iter pos);
};


// Erases an occupied entry from a 24-byte scatter-table and returns the next valid iterator.
Iter Table::ScatterTable_Erase(Iter pos)
{
    Entry* cur = pos.cur;
    if (cur) {
        Entry* next = cur->next;
        if (next) {
            Entry* toFree;
            if (next == sentinel) {
                uint32_t h;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&h, cur->key, 0);
                Entry* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    if (bucket->next != cur) {
                        do {
                            bucket = bucket->next;
                        } while (bucket->next != cur);
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                BSFixedString_operator_assign_BSFixedString(cur, next);
                BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler_2(&cur->val, &next->val);
                cur->next = next->next;
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->next = NULL;
            BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptCustomEventHandler_2(toFree);
            ++freeCount;
        }
        bool go = true;
        Entry* end = pos.end;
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
    ret.end = pos.end;
    return ret;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSGameScriptCustomEventHandler_2

// @f4 0x14131af90
namespace ns_BSTScatterTableBase_RemoveImpl_BGSGameScriptCustomEventHandler {
struct HashMap
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCustomEventHandler(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BGSGameScriptCustomEventHandler(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCustomEventHandler(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSGameScriptCustomEventHandler

// @f4 0x14131afe0
namespace ns_BSTScatterTableBase_RemoveImpl_BSFixedString_BGSGameScriptCustomEventHandler {
struct HashMap
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCustomEventHandler_2(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BSFixedString_BGSGameScriptCustomEventHandler(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCustomEventHandler_2(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSFixedString_BGSGameScriptCustomEventHandler

// @f4 0x14131b040
namespace ns_BSTScatterTableBase_ReserveImpl_BGSGameScriptCustomEventHandler {
struct Slot {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t link;
};

struct SlotTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Slot* slots;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Allocates the slot array of an empty table, sized to a power of two of at least the requested count.
void BSTScatterTableBase_ReserveImpl_BGSGameScriptCustomEventHandler(SlotTable* table, uint32_t count)
{
    if (count == 0)
        return;
    if (table->slots != 0 || table->capacity != 0)
        return;
    uint32_t size = 1;
    uint32_t steps = 31;
    while (size < count) {
        if (steps-- == 0)
            break;
        size += size;
    }
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Slot* slots = static_cast<Slot*>(MemoryManager_Instance_cbuffer.Allocate(size * sizeof(Slot), 0, false));
    table->slots = slots;
    if (!slots)
        return;
    table->capacity = size;
    table->field_08 = size;
    table->field_0c = size;
    for (; size != 0; --size) {
        slots->link = 0;
        ++slots;
    }
}
}   // namespace ns_BSTScatterTableBase_ReserveImpl_BGSGameScriptCustomEventHandler

// @f4 0x14131b190
namespace ns_BSTScatterTableDefaultKVStorage_Set_BGSGameScriptCustomEventHandler {
extern "C" {
    void BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_4(void* param);
    void BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler(void* param1, void* param2);
}

void BSTScatterTableDefaultKVStorage_Set_BGSGameScriptCustomEventHandler(void* param, void* param2) {
    BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_4(param);
    BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler((uint8_t*)param + 8, (uint8_t*)param2 + 8);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_BGSGameScriptCustomEventHandler

// @f4 0x14131b1c0
namespace ns_BSTScatterTableDefaultKVStorage_Set_BGSGameScriptCustomEventHandler_2 {
extern "C" {
    void BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_4(void* param);
    void BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler(void* param1, void* param2);
}

void BSTScatterTableDefaultKVStorage_Set_BGSGameScriptCustomEventHandler_2(void* param_rcx, void* param_rdx, void* param_r8) {
    void* rbx = param_rcx;
    void* rdi = param_r8;

    BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_4(rbx);

    void* arg_rcx = (uint8_t*)rbx + 0x8;
    void* arg_rdx = rdi;

    BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler(arg_rcx, arg_rdx);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_BGSGameScriptCustomEventHandler_2

// @f4 0x14131b1f0
namespace ns_BSTScatterTableDefaultKVStorage_Set_BGSGameScriptCustomEventHandler_3 {
extern "C" {
    void BSFixedString_operator_assign_BSFixedString(void* param);
    void BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler_2(void* param1, void* param2);
}

void BSTScatterTableDefaultKVStorage_Set_BGSGameScriptCustomEventHandler_3(void* param, void* param2) {
    BSFixedString_operator_assign_BSFixedString(param);
    BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler_2((uint8_t*)param + 8, (uint8_t*)param2 + 8);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_BGSGameScriptCustomEventHandler_3

// @f4 0x14131b220
namespace ns_BSTScatterTableDefaultKVStorage_Set_BGSGameScriptCustomEventHandler_4 {
extern "C" {
    void BSFixedString_operator_assign_BSFixedString(void* param);
    void BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler_2(void* param1, void* param2);
}

void BSTScatterTableDefaultKVStorage_Set_BGSGameScriptCustomEventHandler_4(void* param_rcx, void* param_rdx, void* param_r8) {
    void* rbx = param_rcx;
    void* rdi = param_r8;

    BSFixedString_operator_assign_BSFixedString(rbx);

    void* arg_rcx = (uint8_t*)rbx + 0x8;
    void* arg_rdx = rdi;

    BSTSmartPointer_operator_assign_BGSGameScriptCustomEventHandler_2(arg_rcx, arg_rdx);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_BGSGameScriptCustomEventHandler_4

// @f4 0x14131b270
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler_3 {
struct ScatterEntry
{
    uint64_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptCustomEventHandler(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSGameScriptCustomEventHandler(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler_3

// @f4 0x14131b3c0
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler_4 {
struct ScatterEntry
{
    uint64_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptCustomEventHandler_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSGameScriptCustomEventHandler_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler_4

// @f4 0x14131b510
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptCustomEventHandler_3 {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSGameScriptCustomEventHandler(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSGameScriptCustomEventHandler_3(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BGSGameScriptCustomEventHandler(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptCustomEventHandler_3

// @f4 0x14131b5a0
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptCustomEventHandler_4 {
struct Entry
{
    const void* key;
    void* value;
    Entry* next;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, const void* key, uint32_t seed);

struct FunctionTable
{
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    bool BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler_2(Entry* storage, uint32_t hash, const void* const& key,
                       void* const& value, bool* inserted);
    void BSTScatterTableBase_Rehash_BGSGameScriptCustomEventHandler_2();
    void BSTScatterTableBase_SetAtImpl_BGSGameScriptCustomEventHandler_4(const void* const& key, void* const& value);
};

void FunctionTable::BSTScatterTableBase_SetAtImpl_BGSGameScriptCustomEventHandler_4(const void* const& key, void* const& value)
{
    uint32_t hashValue;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hashValue, key, 0);
    const uint32_t hash = hashValue;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler_2(entries, hash, key, value, &inserted))
        BSTScatterTableBase_Rehash_BGSGameScriptCustomEventHandler_2();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptCustomEventHandler_4

// @f4 0x14131b870
namespace ns_std_Func_impl_Copy_BGSGameScriptCustomEventHandler {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_82;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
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
        copy->vtable = &std_Func_impl_vftable_82;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptCustomEventHandler

// @f4 0x14131b900
namespace ns_std_Func_impl_Delete_this_BGSGameScriptCustomEventHandler {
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

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdab71d28fcFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptCustomEventHandler

// @f4 0x14131b960
namespace ns_std_Func_impl_Do_call_BGSGameScriptCustomEventHandler {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_b71d28fc_operator_call(void*);

void std_Func_impl_Do_call_BGSGameScriptCustomEventHandler(Object* apArg1)
{
    lambda_b71d28fc_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptCustomEventHandler

// @f4 0x14131b970
namespace ns_std_Callable_base_lambda_b71d28fc_0_Get_BGSGameScriptCustomEventHandler {
void* std_Callable_base_lambda_b71d28fc_0_Get_BGSGameScriptCustomEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_b71d28fc_0_Get_BGSGameScriptCustomEventHandler

// @f4 0x14131b980
namespace ns_std_Callable_base_lambda_b71d28fc_0_Get_BGSGameScriptCustomEventHandler_2 {
void* std_Callable_base_lambda_b71d28fc_0_Get_BGSGameScriptCustomEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_b71d28fc_0_Get_BGSGameScriptCustomEventHandler_2

// @f4 0x14131b990
namespace ns_std_Func_impl_Get_BGSGameScriptCustomEventHandler {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptCustomEventHandler(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptCustomEventHandler

// @f4 0x14131b9a0
namespace ns_std_Func_impl_Move_BGSGameScriptCustomEventHandler {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_82;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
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
        copy->vtable = &std_Func_impl_vftable_82;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptCustomEventHandler

// @f4 0x14131ba30
namespace ns_std_Func_impl_Target_type_BGSGameScriptCustomEventHandler {
// src: reasoned name

extern unsigned char lambda_b71d28fc_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptCustomEventHandler()
{
    return lambda_b71d28fc_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptCustomEventHandler

// @f4 0x14131ba40
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptCustomEventHandler {
struct MemoryManager;
struct ScrapHeap;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, size_t alignment);

struct ScratchEntryAllocator
{
    void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptCustomEventHandler(size_t count);
};

void* ScratchEntryAllocator::BSTThreadScrapSTLAllocator_allocate_BGSGameScriptCustomEventHandler(size_t count)
{
    const size_t entrySize = 48;
    const size_t entryAlignment = 8;
    const size_t bytes = count * entrySize;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, entryAlignment);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptCustomEventHandler

// @f4 0x14131ba90
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptCustomEventHandler {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptCustomEventHandler(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptCustomEventHandler

// @f4 0x142ad3260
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

// @f4 0x142ad3290
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptCustomEventHandler {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_BGSGameScriptCustomEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptCustomEventHandler();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptCustomEventHandler()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptCustomEventHandler, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptCustomEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptCustomEventHandler

// @f4 0x142ad32c0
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

// @f4 0x142ad32f0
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

// @f4 0x142ad3320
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

// @f4 0x142ad3350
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
