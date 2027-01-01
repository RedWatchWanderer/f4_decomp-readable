// Functions of shared/formcomponents/BGSSoundTagComponent in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <string.h>
#include <emmintrin.h>
#include "TESForm.h"
#include <stdint.h>
#include <typeinfo>
#include "BSTArray.h"
#include "TESObjectREFR.h"
#include <xmmintrin.h>
#include "shared/BucketNode.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashMapCtl.h"
#include "shared/HashNode.h"
#include "shared/HashTable.h"
#include "shared/KeyReference.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "shared/ScatterTableEntry.h"
#include "BaseFormComponent.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "MemoryManager.h"
#include "types/BGSSoundTagSet.h"
#include "BSTScatterTable.h"
#include "BSTHashMap.h"

// @f4 0x140055000  shared/formcomponents/BGSSoundTagComponent.cpp:25
namespace ns_BGSSoundTagComponent_ctor {
class BGSSoundTagComponent {
public:
    BGSSoundTagComponent();
    virtual ~BGSSoundTagComponent();
};

// src: RTTI for BGSSoundTagComponent; initializes its component interface.
BGSSoundTagComponent::BGSSoundTagComponent()
{}
}   // namespace ns_BGSSoundTagComponent_ctor

// @f4 0x140055020  shared/formcomponents/BGSSoundTagComponent.cpp:31
namespace ns_BGSSoundTagComponent_dtor {

class BGSSoundTagComponent
{
public:
    BGSSoundTagComponent() {}
    virtual void unknown000();
};

void BGSSoundTagComponent_ClearDataComponent(void* object);

void BGSSoundTagComponent_dtor(BGSSoundTagComponent* object)
{
    object->BGSSoundTagComponent::BGSSoundTagComponent();
    BGSSoundTagComponent_ClearDataComponent(object);
    ((BaseFormComponent*)object)->BaseFormComponent::BaseFormComponent();
}
}   // namespace ns_BGSSoundTagComponent_dtor

// @f4 0x140055050  shared/formcomponents/BGSSoundTagComponent.cpp:133
namespace ns_BGSSoundTagComponent_LookupTag {
struct BGSSoundTagComponent_LookupTag_Source;
struct BGSSoundTagComponent_LookupTag_Handle;
struct BGSSoundTagComponent_LookupTag_Argument;

BGSSoundTagComponent_LookupTag_Handle* BGSSoundTagComponent_GetTagSet(BGSSoundTagComponent_LookupTag_Source* source);
void* BGSSoundTagSet_LookupTag(BGSSoundTagComponent_LookupTag_Handle* handle, BGSSoundTagComponent_LookupTag_Argument* argument);

// Resolves the source to its handle and forwards the argument to it; null when there is no handle.
void* BGSSoundTagComponent_LookupTag(BGSSoundTagComponent_LookupTag_Source* source, BGSSoundTagComponent_LookupTag_Argument* arTag)
{
    BGSSoundTagComponent_LookupTag_Handle* ptags = BGSSoundTagComponent_GetTagSet(source);
    if (ptags) {
        return BGSSoundTagSet_LookupTag(ptags, arTag);
    }
    return 0;
}
}   // namespace ns_BGSSoundTagComponent_LookupTag

// @f4 0x140055080  shared/formcomponents/BGSSoundTagComponent.cpp:159
namespace ns_BGSSoundTagComponent_GetTagSet {
// Hash map at 0x1436ce460: capacity +0x04, end sentinel +0x10, entry array +0x20.
extern unsigned char ComponentMap_uiSize_global[]; // unsigned int capacity (power of two)
extern unsigned char ComponentMap_pTerminator_global[]; // Entry* end-of-chain sentinel
extern unsigned char ComponentMap_pTable_global[]; // Entry* bucket array
// Spin lock at 0x1458cf0c8: owner +0x00, recursion count +0x04.
extern unsigned char ComponentMapLock_global[]; // int owner
extern unsigned char ComponentMapLock_uiLockCount_global[]; // int lock count
void BSSpinLock_Lock(void* lock, int spinCount);
void BSCRC32_GenerateCRC_uint64(int* outHash, __int64 key, int seed);

struct Entry {
    __int64 key;   // +0x00
    __int64 value; // +0x08
    Entry* next;   // +0x10
};
struct It { Entry* e; Entry* end; };

inline It Find(__int64 key, unsigned int hash)
{
    It r; r.e = 0; r.end = 0;
    Entry* entries = *(Entry**)ComponentMap_pTable_global;
    if (!entries) return r;
    Entry* e = &entries[(*(unsigned int*)ComponentMap_uiSize_global - 1) & hash];
    if (!e || !e->next) return r;
    Entry* sentinel = *(Entry**)ComponentMap_pTerminator_global;
    do {
        if (e->key == key) { r.e = e; return r; }
        e = e->next;
    } while (e && e != sentinel);
    return r;
}

__int64 BGSSoundTagComponent_GetTagSet(__int64 form)
{
    __int64 key = form; // Q14: copying the parameter frees its home slot for the hash local
    int hash;
    __int64 result = 0;

    BSSpinLock_Lock(ComponentMapLock_global, 0);
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    It it = Find(key, hash);
    if (it.e) result = it.e->value;

    // Release the lock.
    int count = *(int*)ComponentMapLock_uiLockCount_global;
    if (count - 1 == 0) {
        *(int*)ComponentMapLock_global = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)ComponentMapLock_uiLockCount_global, 0, count);
    } else {
        _InterlockedDecrement((long*)ComponentMapLock_uiLockCount_global);
    }
    return result;
}
}   // namespace ns_BGSSoundTagComponent_GetTagSet

// @f4 0x140055160  shared/formcomponents/BGSSoundTagComponent.cpp:144
namespace ns_BGSSoundTagComponent_SetTagSet {
class BGSSoundTagComponent;
class BGSSoundTagSet;
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr
{
    void* Key;
    void* Value;
    BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* pNext;
};

struct Table
{
    uint32_t pad0;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* sentinel;
    uint64_t pad18;
    BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* entries;
};

extern BSSpinLock ComponentMapLock;
extern Table ComponentMap_at_8;
extern uint32_t ComponentMap_uiSize;
extern uint32_t ComponentMap_uiFree;
extern BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* ComponentMap_pTerminator;
extern BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* ComponentMap_pTable;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed) throw();
bool BSTScatterTableKernel_SetAt_BGSSoundTagComponent_BGSSoundTagSet_NoOpPreviousValueFunctor(Table* table, BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* entries, uint32_t hash, void* const* key, void* const* value, uint8_t* inserted) throw();
void BSTScatterTableBase_Rehash_BGSSoundTagComponent(Table* table) throw();

void BGSSoundTagComponent_SetTagSet(BGSSoundTagComponent* key, void* apNewSet)
{
    void* newValue = apNewSet;
    BSAutoLock guard(&ComponentMapLock);
    if (newValue)
    {
        void* k = key;
        uint32_t hashValue;
        BSCRC32_GenerateCRC_uint64(&hashValue, key, 0);
        uint32_t hash = hashValue;
        uint8_t inserted;
        while (!BSTScatterTableKernel_SetAt_BGSSoundTagComponent_BGSSoundTagSet_NoOpPreviousValueFunctor(&ComponentMap_at_8, ComponentMap_pTable, hash, &k, &apNewSet, &inserted))
            BSTScatterTableBase_Rehash_BGSSoundTagComponent(&ComponentMap_at_8);
    }
    else
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* entries = ComponentMap_pTable;
        if (entries)
        {
            BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* e = &entries[hash & (ComponentMap_uiSize - 1)];
            if (e->pNext)
            {
                BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* sentinel = ComponentMap_pTerminator;
                BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* prev = 0;
                do
                {
                    if (e->Key == key)
                    {
                        BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* next = e->pNext;
                        if (next == sentinel)
                        {
                            if (prev)
                                prev->pNext = sentinel;
                            e->pNext = 0;
                        }
                        else
                        {
                            e->pNext = 0;
                            memcpy_s(e, sizeof(*e), next, sizeof(*next));
                            next->pNext = 0;
                        }
                        ++ComponentMap_uiFree;
                        return;
                    }
                    prev = e;
                    e = e->pNext;
                } while (e != sentinel);
            }
        }
    }
}
}   // namespace ns_BGSSoundTagComponent_SetTagSet

// @f4 0x1400552f0  shared/formcomponents/BGSSoundTagComponent.cpp:57
namespace ns_BGSSoundTagComponent_Load {
// src: PC_PDB_2019
class TESFile
{
public:
    bool GetChunkData(void* apData, uint32_t auiSize);
};

namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

class BGSSoundTagSet;
class BGSSoundTagComponent;

// src: PC_PDB_2019 (BSTScatterTableEntry<const BGSSoundTagComponent*, BGSSoundTagSet*, BSTScatterTableDefaultKVStorage>)
struct SoundTagSetEntry
{
    const BGSSoundTagComponent* Key;    // 00
    BGSSoundTagSet* Value;              // 08
    SoundTagSetEntry* pNext;             // 10
};


// src: PC_PDB_2019 (the BSTScatterTableKernel of the component's tag-set map; layout from the code)
struct SoundTagSetTable
{
    // SetAt<NoOpPreviousValueFunctor>: false when the table has to grow first
    bool BSTScatterTableKernel_SetAt_BGSSoundTagComponent_BGSSoundTagSet_NoOpPreviousValueFunctor(SoundTagSetEntry* apEntries, uint32_t auiHash, const BGSSoundTagComponent* const& arKey,
                       BGSSoundTagSet* const& arValue, NoOpPreviousValueFunctor& arFunctor);
    void BSTScatterTableBase_Rehash_BGSSoundTagComponent();                                     // Rehash

    static uint32_t CalcHash(const BGSSoundTagComponent* apKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)apKey, 0);
        return hash;
    }

    // BSTHashMap::SetAt, inlined.  src: reasoned name
    void SetAt(const BGSSoundTagComponent* const& arKey, BGSSoundTagSet* const& arValue)
    {
        const uint32_t hash = CalcHash(arKey);
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAt_BGSSoundTagComponent_BGSSoundTagSet_NoOpPreviousValueFunctor(m_entries, hash, arKey, arValue, functor))
            BSTScatterTableBase_Rehash_BGSSoundTagComponent();
    }

    uint8_t pad00[0x20];
    SoundTagSetEntry* m_entries;        // 20
};

extern SoundTagSetTable ComponentMap_at_8;  // the component -> tag set map
extern BSSpinLock ComponentMapLock;        // its lock


// src: PC_PDB_2019
class BGSSoundTagComponent : public BaseFormComponent
{
public:
    void Load(TESFile* apFile);
};

// src: PC_PDB_2019 0x1400552f0
void BGSSoundTagComponent::Load(TESFile* apFile)
{
    if (apFile) {
        uint32_t uitempint = 0;
        apFile->GetChunkData(&uitempint, sizeof(uitempint));
        BGSSoundTagSet* psoundTags = (BGSSoundTagSet*)(uintptr_t)uitempint;
        if (psoundTags) {
            ComponentMapLock.Lock();
            ComponentMap_at_8.SetAt(this, psoundTags);
            ComponentMapLock.Unlock();
        }
    }
}
}   // namespace ns_BGSSoundTagComponent_Load

// @f4 0x140055420  shared/formcomponents/BGSSoundTagComponent.cpp:38
class BGSSoundTagComponent;

unsigned int BGSSoundTagComponent_GetFormComponentType(const BGSSoundTagComponent*)
{
    return 0x43544143u;
}

// @f4 0x140055430  shared/formcomponents/BGSSoundTagComponent.cpp:44
namespace ns_BGSSoundTagComponent_InitializeDataComponent {
// Does nothing (an empty override or callback).
void BGSSoundTagComponent_InitializeDataComponent()
{
}
}   // namespace ns_BGSSoundTagComponent_InitializeDataComponent

// @f4 0x140055440  shared/formcomponents/BGSSoundTagComponent.cpp:49
namespace ns_BGSSoundTagComponent_ClearDataComponent {
// A chained hash-table node: the object that is registered is stored as the
// key of a 24-byte slot in the bucket array.  src: reasoned name
struct SoundTagSlot
{
    void*          key;   // +0x00
    void*          value; // +0x08
    SoundTagSlot*  next;  // +0x10
};

extern "C" {
    void BSSpinLock_Lock(void* lock, uint32_t flags);
    void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* object, uint32_t flags);
}

extern SoundTagSlot* ComponentMap_pTable;
extern uint32_t      ComponentMap_uiSize;
extern uint32_t      ComponentMap_uiFree;
extern SoundTagSlot* ComponentMap_pTerminator;
extern long ComponentMapLock;
extern long ComponentMapLock_uiLockCount;

// The component this virtual method belongs to.  src: RTTI
struct BGSSoundTagComponent
{
    void BGSSoundTagComponent_ClearDataComponent();
};

// Slot 3: unregister the tag object from the global hash table, then release
// the lock that guards it.
void BGSSoundTagComponent::BGSSoundTagComponent_ClearDataComponent()
{
    void* self = this;
    BSSpinLock_Lock(&ComponentMapLock, 0);

    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, self, 0);

    SoundTagSlot* table = ComponentMap_pTable;
    if (table)
    {
        uint32_t index = (ComponentMap_uiSize - 1) & hash;
        SoundTagSlot* slot = &table[index];
        if (slot->next)
        {
            SoundTagSlot* previous = NULL;
            SoundTagSlot* const end = ComponentMap_pTerminator;
            do
            {
                if (slot->key == self)
                {
                    SoundTagSlot* following = slot->next;
                    if (following == end)
                    {
                        if (previous)
                            previous->next = end;
                        slot->next = NULL;
                    }
                    else
                    {
                        slot->next = NULL;
                        memcpy_s(slot, sizeof(SoundTagSlot), following, sizeof(SoundTagSlot));
                        following->next = NULL;
                    }
                    ++ComponentMap_uiFree;
                    break;
                }
                previous = slot;
                slot = slot->next;
            } while (slot != end);
        }
    }

    uint32_t count = (uint32_t)ComponentMapLock_uiLockCount;
    if (count - 1 == 0)
    {
        ComponentMapLock = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&ComponentMapLock_uiLockCount, 0, (long)count);
    }
    else
    {
        _InterlockedDecrement(&ComponentMapLock_uiLockCount);
    }
}
}   // namespace ns_BGSSoundTagComponent_ClearDataComponent

// @f4 0x140055530  shared/formcomponents/BGSSoundTagComponent.cpp:74
namespace ns_BGSSoundTagComponent_InitComponent {
class BGSSoundTagComponent { public: virtual void InitComponent(TESForm* owner); };
struct TESFile;
extern "C" void* RTDynamicCast(void*, long, const void*, const void*, int);
struct BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr {
    const BGSSoundTagComponent* Key;
    BGSSoundTagSet* Value;
    BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* pNext;
};
struct NoOpPreviousValue {};
struct SoundTagTable;
extern SoundTagTable ComponentMap_at_8;
extern uint32_t ComponentMap_uiSize, ComponentMap_uiFree;
extern BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* ComponentMap_pTerminator;
extern BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* ComponentMap_pTable;
extern BSSpinLock ComponentMapLock;

extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t&, uintptr_t, uint32_t);
extern "C" TESFile* TESForm_GetFile(TESForm*, int);
extern "C" void TESForm_AddCompileIndex(uint32_t&, TESFile*);
extern "C" TESForm* TESForm_GetFormByNumericID(uint32_t);
extern "C" bool BSTScatterTableKernel_SetAt_BGSSoundTagComponent_BGSSoundTagSet_NoOpPreviousValueFunctor(SoundTagTable*, BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr*, uint32_t, const BGSSoundTagComponent* const&, BGSSoundTagSet* const&, NoOpPreviousValue&);
extern "C" void BSTScatterTableBase_Rehash_BGSSoundTagComponent(SoundTagTable*);

static inline uint32_t Hash(const BGSSoundTagComponent* key) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<uintptr_t>(key), 0);
    return hash;
}
static inline BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* Bucket(uint32_t hash) {
    return ComponentMap_pTable ? &ComponentMap_pTable[hash & (ComponentMap_uiSize - 1)] : 0;
}
static inline bool Find(const BGSSoundTagComponent* key, BGSSoundTagSet*& tags) {
    uint32_t hash = Hash(key);
    BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* found = 0;
    BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* entry = Bucket(hash);
    if (entry && entry->pNext) {
        do {
            if (entry->Key == key) { found = entry; break; }
            entry = entry->pNext;
        } while (entry && entry != ComponentMap_pTerminator);
    }
    bool success = found != 0;
    if (success) tags = found->Value;
    return success;
}
static inline void Set(const BGSSoundTagComponent* key, BGSSoundTagSet* const& tags) {
    NoOpPreviousValue previous;
    uint32_t hash = Hash(key);
    while (!BSTScatterTableKernel_SetAt_BGSSoundTagComponent_BGSSoundTagSet_NoOpPreviousValueFunctor(&ComponentMap_at_8, ComponentMap_pTable, hash, key, tags, previous))
        BSTScatterTableBase_Rehash_BGSSoundTagComponent(&ComponentMap_at_8);
}
// src: PC_PDB_2019 0x140055530
void BGSSoundTagComponent::InitComponent(TESForm* apOwner) {
    BSAutoLock<BSSpinLock> lock(ComponentMapLock);
    BGSSoundTagSet* psoundTags;
    if (apOwner && Find(this, psoundTags)) {
        uint32_t uitempint = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(psoundTags));
        if (uitempint) {
            TESForm_AddCompileIndex(uitempint, TESForm_GetFile(apOwner, -1));
            psoundTags = static_cast<BGSSoundTagSet*>(RTDynamicCast(TESForm_GetFormByNumericID(uitempint), 0, &typeid(TESForm), &typeid(BGSSoundTagSet), 0));
            if (!psoundTags) {
                uint32_t hash = Hash(this);
                if (!ComponentMap_pTable) return;
                BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* entry = &ComponentMap_pTable[hash & (ComponentMap_uiSize - 1)];
                if (!entry->pNext) return;
                BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* previous = 0;
                do {
                    if (entry->Key == this) {
                        BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* next = entry->pNext;
                        if (next == ComponentMap_pTerminator) {
                            if (previous) previous->pNext = ComponentMap_pTerminator;
                            entry->pNext = 0;
                        } else {
                            entry->pNext = 0;
                            memcpy_s(entry, sizeof(BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr), next, sizeof(BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr));
                            next->pNext = 0;
                        }
                        ++ComponentMap_uiFree;
                        return;
                    }
                    previous = entry;
                    entry = entry->pNext;
                } while (entry != ComponentMap_pTerminator);
                return;
            }
        }
        Set(this, psoundTags);
    }
}
}   // namespace ns_BGSSoundTagComponent_InitComponent

// @f4 0x1400557b0  shared/formcomponents/BGSSoundTagComponent.cpp:93
// Does nothing (an empty override or callback).
void BGSSoundTagComponent_CopyComponent()
{
}

// @f4 0x1400557c0  shared/formcomponents/BGSSoundTagComponent.cpp:100
namespace ns_BGSSoundTagComponent_CopyComponent_TESForm {
class BGSSoundTagComponent : public BaseFormComponent {
public:
  virtual void CopyComponent(BaseFormComponent *apCopyFC, TESForm *apOwner);
};
class BGSSoundTagSet;
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}
struct SoundTagMap {
  struct Entry {
    const BGSSoundTagComponent *Key;
    BGSSoundTagSet *Value;
    Entry *pNext;
  };
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  static unsigned Hash(const BGSSoundTagComponent *key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
    return hash;
  }
  bool Get(const BGSSoundTagComponent *key, BGSSoundTagSet *&value) const {
    unsigned hash = Hash(key);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (hash & (capacity - 1));
      if (e && e->pNext) {
        do {
          if (e->Key == key) {
            found = e;
            break;
          }
          e = e->pNext;
        } while (e && e != sentinel);
      }
    }
    bool exists = found != 0;
    if (exists)
      value = found->Value;
    return exists;
  }
};
extern BSSpinLock ComponentMapLock;
extern SoundTagMap ComponentMap_at_8;
extern bool BSTScatterTableKernel_SetAt_BGSSoundTagComponent(SoundTagMap *, SoundTagMap::Entry *, unsigned,
                          const BGSSoundTagComponent *const &,
                          BGSSoundTagSet *const &, BGSSoundTagSet *&);
extern void BSTScatterTableBase_Rehash_BGSSoundTagComponent(SoundTagMap *);

// src: PC_PDB_2019 0x1400557c0
void BGSSoundTagComponent::CopyComponent(BaseFormComponent *apCopyFC,
                                         TESForm *apOwner) {
  if (!apCopyFC || apCopyFC->GetFormComponentType() != 'CTAC')
    return;
  ComponentMapLock.Lock();
  BGSSoundTagSet *pcopyTags;
  if (ComponentMap_at_8.Get(static_cast<BGSSoundTagComponent *>(apCopyFC),
                        pcopyTags)) {
    BGSSoundTagSet *pmyOldTags;
    const BGSSoundTagComponent *key = this;
    unsigned hash = SoundTagMap::Hash(key);
    while (!BSTScatterTableKernel_SetAt_BGSSoundTagComponent(&ComponentMap_at_8, ComponentMap_at_8.entries, hash, key,
                          pcopyTags, pmyOldTags))
      BSTScatterTableBase_Rehash_BGSSoundTagComponent(&ComponentMap_at_8);
  } else {
    unsigned hash = SoundTagMap::Hash(this);
    if (ComponentMap_at_8.entries) {
      SoundTagMap::Entry *cursor =
          ComponentMap_at_8.entries + (hash & (ComponentMap_at_8.capacity - 1));
      if (cursor->pNext) {
        SoundTagMap::Entry *previous = 0;
        do {
          if (cursor->Key == this) {
            SoundTagMap::Entry *next = cursor->pNext;
            if (next == ComponentMap_at_8.sentinel) {
              if (previous)
                previous->pNext = ComponentMap_at_8.sentinel;
              cursor->pNext = 0;
            } else {
              cursor->pNext = 0;
              memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
              next->pNext = 0;
            }
            ++ComponentMap_at_8.freeCount;
            break;
          }
          previous = cursor;
          cursor = cursor->pNext;
        } while (cursor != ComponentMap_at_8.sentinel);
      }
    }
  }
  ComponentMapLock.Unlock();
}
}   // namespace ns_BGSSoundTagComponent_CopyComponent_TESForm

// @f4 0x1400559f0  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_BGSSoundTagComponent {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSSoundTagComponent: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSSoundTagComponent(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_BGSSoundTagComponent

// @f4 0x140055a10  bscore/BSCRC32.h:96
void BSCRC32_GenerateCRC_uint64(uint32_t*,const void*,uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_BGSSoundTagComponent_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_uint64(&value, (const void*)(*aData), aInitialValue);
    return value;
}

// @f4 0x140055a30  bscore/BSTScatterTable.h:606
template bool BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableEntry*, unsigned int, const BGSSoundTagComponent* const&, BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableKernel::AlwaysMatchExtractValueFunctor&);

// @f4 0x140055b10  bscore/BSTScatterTable.h:606
template bool BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableEntry*, unsigned int, const BGSSoundTagComponent* const&, BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableKernel::AlwaysMatchFunctor&);

// @f4 0x140055be0  bscore/BSTScatterTable.h:342
template bool BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableKernel::GetAt(const BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableEntry*, unsigned int, const BGSSoundTagComponent* const&, BGSSoundTagSet*&) const;

// @f4 0x140055c60  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSSoundTagSet_DEFINED")
namespace ns_TESForm_InitItemTT_BGSSoundTagSet {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSSoundTagSet_DEFINED
#define F4_FORM_REFERENCE_BGSSoundTagSet_DEFINED
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSSoundTagSet(FormReference<BGSSoundTagSet>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool bresult = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<BGSSoundTagSet*>(form);
        bresult = apData.form != 0;
    }
    return bresult;
}
}   // namespace ns_TESForm_InitItemTT_BGSSoundTagSet
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSSoundTagSet_DEFINED")

// @f4 0x140055ce0  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")
template void BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableBase::KillTable(void (&)(const BGSSoundTagComponent* const&, BGSSoundTagSet* const&), bool);

// @f4 0x140055f20  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableKernel::SetAt(BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableEntry*, unsigned int, const BGSSoundTagComponent* const&, BGSSoundTagSet* const&, BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140056090  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableBase::SetAtImpl(const BGSSoundTagComponent* const&, BGSSoundTagSet* const&, BGSSoundTagSet*&);

// @f4 0x140056120  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableBase::SetAtImpl(const BGSSoundTagComponent* const&, BGSSoundTagSet* const&, BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140056320  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableBase::~BSTScatterTableBase();

// @f4 0x140056430  shared/formcomponents/TESForm.h:1147
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);
extern "C" char TESForm_RTTI_Type_Descriptor[];
extern "C" char BGSSoundTagSet_RTTI_Type_Descriptor[];
void* TESForm_DefaultFormIDResolver_BGSSoundTagSet_operator_call(void* a, uint32_t* auiID) {
    void* p = TESForm_GetFormByNumericID(*auiID);
    return __RTDynamicCast(p, 0, TESForm_RTTI_Type_Descriptor, BGSSoundTagSet_RTTI_Type_Descriptor, 0);
}

// @f4 0x140056480
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundTagComponent {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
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

// BSTScatterTableEntry<BGSSoundTagComponent*, BGSSoundTagSet*>: one slot of the hash table.
struct BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr {
    void* Key;
    void* Value;
    BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* pNext;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundTagComponent(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr::BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundTagComponent(uint32_t flags)
{
    pNext = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundTagComponent

// @f4 0x1400564d0
namespace ns_BGSSoundTagComponent_scalar_deleting_dtor {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char BGSSoundTagComponent_vftable[];
    extern char BaseFormComponent_vftable[];
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
    void BGSSoundTagComponent_ClearDataComponent(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct BGSSoundTagComponent_scalar_deleting_dtor {
    void* vptr;

    BGSSoundTagComponent_scalar_deleting_dtor(int flag);
};

BGSSoundTagComponent_scalar_deleting_dtor::BGSSoundTagComponent_scalar_deleting_dtor(int flag)
{
    vptr = BGSSoundTagComponent_vftable;
    BGSSoundTagComponent_ClearDataComponent(this);
    vptr = BaseFormComponent_vftable;
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}
}   // namespace ns_BGSSoundTagComponent_scalar_deleting_dtor

// @f4 0x140056540  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<BGSSoundTagComponent const*, BGSSoundTagSet*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSoundTagComponent const*, BGSSoundTagSet*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x1400565b0  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSoundTagComponent const*, BGSSoundTagSet*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSSoundTagComponent const*, BGSSoundTagSet*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x140056610  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableEntry* BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableKernel::GetAt(const BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableEntry*, unsigned int, const BGSSoundTagComponent* const&) const;

// @f4 0x140056670  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableBase::GetAtImpl(const BGSSoundTagComponent* const&, BGSSoundTagSet*&) const;

// @f4 0x140056720  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableEntry* BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableEntry*);

// @f4 0x140056780  bscore/BSTScatterTable.h:1634
extern "C" void BSCRC32_GenerateCRC_uint64(int* out, uint64_t value, int zero);
template unsigned int BSTScatterTableDefaultHashPolicy<BGSSoundTagComponent const*>::Hash(const BGSSoundTagComponent* const&) const;

// @f4 0x140056810  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableKernel::NoOpFunctor(const BGSSoundTagComponent* const&, BGSSoundTagSet* const&);

// @f4 0x140056820  bscore/BSTScatterTable.h:1615
template const BGSSoundTagComponent* const& BSTScatterTableDefaultKVStorage<BGSSoundTagComponent const*, BGSSoundTagSet*>::QKey() const;

// @f4 0x140056830  bscore/BSTScatterTable.h:77
template const BGSSoundTagComponent* const& BSTScatterTableEntry<BGSSoundTagComponent const*, BGSSoundTagSet*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x140056840  bscore/BSTScatterTable.h:163
template BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableEntry* BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableKernel::QTerminatorAddr();

// @f4 0x140056850  bscore/BSTScatterTable.h:1616
template BGSSoundTagSet* const& BSTScatterTableDefaultKVStorage<BGSSoundTagComponent const*, BGSSoundTagSet*>::QValue() const;

// @f4 0x140056860  bscore/BSTScatterTable.h:78
template BGSSoundTagSet* const& BSTScatterTableEntry<BGSSoundTagComponent const*, BGSSoundTagSet*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x140056870  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableBase::Rehash();

// @f4 0x140056980  bscore/bsthashmap.h:238
template bool BSTHashMap<BGSSoundTagComponent const*, BGSSoundTagSet*>::MapBase::Remove(const BGSSoundTagComponent* const&);

// @f4 0x1400569d0  bscore/BSTScatterTable.h:691
template bool BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableKernel::Remove(BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableEntry*, unsigned int, const BGSSoundTagComponent* const&);

// @f4 0x1400569f0  bscore/bsthashmap.h:228
template bool BSTHashMap<BGSSoundTagComponent const*, BGSSoundTagSet*>::MapBase::RemoveAt(const BGSSoundTagComponent* const&, BGSSoundTagSet*&);

// @f4 0x140056a50  bscore/BSTScatterTable.h:681
template bool BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableKernel::RemoveAt(BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableEntry*, unsigned int, const BGSSoundTagComponent* const&, BGSSoundTagSet*&);

// @f4 0x140056a80  bscore/BSTScatterTable.h:1150
template bool BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableBase::RemoveAtImpl(const BGSSoundTagComponent* const&, BGSSoundTagSet*&);

// @f4 0x140056ae0  bscore/BSTScatterTable.h:1159
template bool BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableBase::RemoveImpl(const BGSSoundTagComponent* const&);

// @f4 0x140056b50  bscore/BSTScatterTable.h:370
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSSoundTagComponent(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSSoundTagComponent_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* phead = &entries[size_t(hash) & (table->capacity - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), entry, sizeof(*entry));
            phead->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSSoundTagComponent(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            HashEntry* pcoll = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = phead->next;
                phead->next = freeEntry;
            } else {
                while (pcoll->next != phead)
                    pcoll = pcoll->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
                pcoll->next = freeEntry;
                memcpy_s(phead, sizeof(*phead), entry, sizeof(*entry));
                phead->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
template bool BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableKernel::SetAt(BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableEntry*, unsigned int, BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableEntry*);

// @f4 0x140056ca0  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<BGSSoundTagComponent const*, BGSSoundTagSet*>::TableBase::SetAtImpl(const BGSSoundTagComponent* const&, BGSSoundTagSet* const&);

// @f4 0x1429a2a50  shared/formcomponents/BGSSoundTagComponent.cpp:18
void atexit_ComponentMap();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
void init_ComponentMap()
{
    atexit_atonexit(atexit_ComponentMap);
}

// @f4 0x1429a2a60  shared/formcomponents/BGSSoundTagComponent.cpp:19
namespace ns_init_ComponentMapLock {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern int ComponentMapLock_uiLockCount;

void init_ComponentMapLock()
{
    ComponentMapLock_uiLockCount = 0;
}
}   // namespace ns_init_ComponentMapLock

// @f4 0x142b52980
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::ComponentMap'

extern char ComponentMap_at_8;
void BSTScatterTableBase_dtor_BGSSoundTagComponent(void *object);

void atexit_ComponentMap() { BSTScatterTableBase_dtor_BGSSoundTagComponent(&ComponentMap_at_8); }
