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
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent {

struct BSTScatterTableKernel
{
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterTableEntry* pTerminator;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(BSTScatterTableKernel* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey, uint64_t** arFunctor)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* pentry = &apTable[auiHashValue & (table->uiSize - 1)];
        if (pentry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (pentry->key == *arKey) {
                    removed = true;
                    **arFunctor = pentry->value;
                    ScatterTableEntry* pfree = pentry->next;
                    if (pfree == table->pTerminator) {
                        if (previous)
                            previous->next = table->pTerminator;
                        pentry->next = 0;
                    } else {
                        pentry->next = 0;
                        memcpy_s(pentry, sizeof(*pentry), pfree, sizeof(*pentry));
                        pfree->next = 0;
                    }
                    ++table->uiFree;
                } else {
                    previous = pentry;
                    pentry = pentry->next;
                }
            } while (!removed && pentry != table->pTerminator);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent

// @f4 0x140055b10  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent_BGSSoundTagSet_AlwaysMatchFunctor {
// Bucket of a scatter table keyed by an 8-byte value.
struct BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr {
    uint64_t Key;
    uint64_t Value;
    BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* pNext;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* pentry = &apTable[auiHashValue & (table->capacity - 1)];
        if (pentry->pNext) {
            BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* pprev = 0;
            do {
                if (pentry->Key == *arKey) {
                    BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* pfree = pentry->pNext;
                    removed = true;
                    if (pfree == table->sentinel) {
                        if (pprev) {
                            pprev->pNext = table->sentinel;
                        }
                        pentry->pNext = 0;
                    } else {
                        pentry->pNext = 0;
                        memcpy_s(pentry, sizeof(BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr), pfree, sizeof(BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr));
                        pfree->pNext = 0;
                    }
                    ++table->freeCount;
                } else {
                    pprev = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent_BGSSoundTagSet_AlwaysMatchFunctor

// @f4 0x140055be0  bscore/BSTScatterTable.h:342
bool BSTScatterTableKernel_GetAt_BGSSoundTagComponent(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}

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

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_BGSSoundTagComponent(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t uisize = counts.capacity; uisize--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140055f20  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSSoundTagComponent_BGSSoundTagSet_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSSoundTagComponent(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BGSSoundTagComponent_BGSSoundTagSet_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BGSSoundTagComponent_BGSSoundTagSet_NoOpPreviousValueFunctor(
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
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSSoundTagComponent(this, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSoundTagComponent_BGSSoundTagSet_NoOpPreviousValueFunctor

// @f4 0x140056090  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundTagComponent {

struct HashMap
{
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    HashEntry* endOfChain;
    void* allocator;
    HashEntry* entries;

    bool BSTScatterTableKernel_SetAt_BGSSoundTagComponent(HashEntry* table, uint32_t hash, const uint64_t& key,
                       const uint64_t& value, uint64_t* previousValue);
    void BSTScatterTableBase_Rehash_BGSSoundTagComponent();
    void BSTScatterTableBase_SetAtImpl_BGSSoundTagComponent(const uint64_t& key, const uint64_t& value, uint64_t* previousValue);
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

void HashMap::BSTScatterTableBase_SetAtImpl_BGSSoundTagComponent(const uint64_t& aKey, const uint64_t& aValue, uint64_t* arPreviousValue)
{
    uint32_t hashOutput;
    BSCRC32_GenerateCRC_uint64(&hashOutput, aKey, 0);
    const uint32_t hash = hashOutput;
    while (!BSTScatterTableKernel_SetAt_BGSSoundTagComponent(entries, hash, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BGSSoundTagComponent();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundTagComponent

// @f4 0x140056120  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundTagComponent_BGSSoundTagSet_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BGSSoundTagComponent(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSSoundTagComponent_BGSSoundTagSet_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSSoundTagComponent_BGSSoundTagSet_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSSoundTagComponent_BGSSoundTagSet_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSSoundTagComponent(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundTagComponent_BGSSoundTagSet_BSTScatterTableKernel

// @f4 0x140056320  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSSoundTagComponent {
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

void BSTScatterTableKernel_NoOpFunctor_BGSSoundTagComponent(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSSoundTagComponent(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        for (uint32_t count = object->size; count-- != 0;) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSSoundTagComponent(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_BGSSoundTagComponent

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
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSoundTagComponent {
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

// BSTScatterTableEntry<BGSSoundTagComponent*, BGSSoundTagSet*>: one slot of the hash table.
struct BGSSoundTagComponentBGSSoundTagSetEntry {
    void* key;
    void* value;
    BGSSoundTagComponentBGSSoundTagSetEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSoundTagComponent*, BGSSoundTagSet*>>
struct BGSSoundTagComponentBGSSoundTagSetEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BGSSoundTagComponent(uint32_t count);
};

// Allocates the entry block for count entries.
void* BGSSoundTagComponentBGSSoundTagSetEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BGSSoundTagComponent(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(BGSSoundTagComponentBGSSoundTagSetEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSoundTagComponent

// @f4 0x1400565b0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSoundTagComponent {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

// src: uses the global memory manager's deallocator with the aligned flag clear.
void FreeAllocatorEntry(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSoundTagComponent

// @f4 0x140056610  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSSoundTagComponent_2 {
struct BSTScatterTableKernel
{
    uint8_t unknown000[4];
    uint32_t uiSize;
    uint8_t unknown008[8];
    HashNode* pTerminator;
};

HashNode* BSTScatterTableKernel_GetAt_BGSSoundTagComponent_2(BSTScatterTableKernel* table, HashNode* apTable, uint32_t aHashValue, KeyReference* aKey)
{
    HashNode* presult = NULL;
    if (apTable != NULL)
    {
        uint32_t bucket = (table->uiSize - 1) & aHashValue;
        HashNode* pentry = &apTable[bucket];
        if (pentry != NULL && pentry->next != NULL)
        {
            void* target = aKey->pointer;
            do
            {
                if (pentry->key == target)
                {
                    presult = pentry;
                    break;
                }
                pentry = pentry->next;
            } while (pentry != NULL && pentry != table->pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSoundTagComponent_2

// @f4 0x140056670  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSSoundTagComponent {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr {
    const void *Key;    // +0x00
    uint64_t Value;     // +0x08
    BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr *pNext;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct BSTScatterTableBase {
    uint32_t unk000;      // +0x00
    uint32_t uiSize;        // +0x04
    uint32_t uiFree;      // +0x08
    uint32_t uiLastFree;      // +0x0c
    BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr *pTerminator;       // +0x10
    uint64_t unk018;      // +0x18
    BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr *pTable;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_BGSSoundTagComponent(BSTScatterTableBase *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr *found = 0;
    BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr *buckets = table->pTable;
    if (buckets) {
        uint64_t index = (table->uiSize - 1) & (uint64_t)hash;
        BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr *entry = &buckets[index];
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
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSSoundTagComponent

// @f4 0x140056720  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSoundTagComponent {
// BSTScatterTableEntry<BGSSoundTagComponent*, BGSSoundTagSet*>: one slot of the hash table.
struct BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr {
    void* Key;
    void* Value;
    BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* pNext;
};

// BSTScatterTableKernel for keys BGSSoundTagComponent* and values BGSSoundTagSet*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* BSTScatterTableKernel_GetNewEntry_BGSSoundTagComponent(BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* BSTScatterTableKernel::BSTScatterTableKernel_GetNewEntry_BGSSoundTagComponent(BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* apTable)
{
    BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* presult = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSoundTagComponent

// @f4 0x140056780  bscore/BSTScatterTable.h:1634
extern "C" void BSCRC32_GenerateCRC_uint64(int* out, uint64_t value, int zero);
int BSTScatterTableDefaultHashPolicy_BGSSoundTagComponent_Hash(void* a, uint64_t* aKey) {
    int n;
    BSCRC32_GenerateCRC_uint64(&n, *aKey, 0);
    return n;
}

// @f4 0x140056810  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSSoundTagComponent {
void BSTScatterTableKernel_NoOpFunctor_BGSSoundTagComponent()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSSoundTagComponent

// @f4 0x140056820  bscore/BSTScatterTable.h:1615
// Returns the given object unchanged.
void* BSTScatterTableDefaultKVStorage_BGSSoundTagComponent_BGSSoundTagSet_QKey(void* object)
{
    return object;
}

// @f4 0x140056830  bscore/BSTScatterTable.h:77
namespace ns_BSTScatterTableEntry_QKey_BGSSoundTagComponent {
// Returns the given object unchanged.
void* BSTScatterTableEntry_QKey_BGSSoundTagComponent(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BGSSoundTagComponent

// @f4 0x140056840  bscore/BSTScatterTable.h:163
extern uint8_t BSTScatterTableKernel_deadbeef_BGSSoundTagComponent[];

// Returns the address of a static object.
void* BSTScatterTableKernel_QTerminatorAddr_BGSSoundTagComponent()
{
    return BSTScatterTableKernel_deadbeef_BGSSoundTagComponent;
}

// @f4 0x140056850  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSSoundTagComponent {
struct BSTScatterTableDefaultKVStorage
{
    void* Key;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSSoundTagComponent(BSTScatterTableDefaultKVStorage* self)
{
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSSoundTagComponent

// @f4 0x140056860  bscore/BSTScatterTable.h:78
struct ValueCell {
    void* Key;   // 0x00
    void* Value;   // 0x08
};

void* BSTScatterTableEntry_QValue_BGSSoundTagComponent(ValueCell* self)
{
    return &self->Value;
}

// @f4 0x140056870  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSSoundTagComponent {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

inline void EnsureMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
}

// One slot of the hash map; a slot is free while its chain link is null.
struct BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr
{
    uint64_t Key;
    uint64_t Value;
    BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* pNext;
};

struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* pTerminator;
    void* unk18;
    BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* pTable;

    void BSTScatterTableKernel_SetAt_BGSSoundTagComponent_2(BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* table, uint32_t hash, BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* source);
    void BSTScatterTableBase_Rehash_BGSSoundTagComponent();
};

// Doubles the slot table (eight slots when empty) and re-inserts every used slot of the old table.
void BSTScatterTableBase::BSTScatterTableBase_Rehash_BGSSoundTagComponent()
{
    uint32_t uioldsize = uiSize;
    BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* poldTable = pTable;
    uint32_t uinewsize = uioldsize ? uioldsize * 2 : 8;

    EnsureMemoryManager();
    BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* newEntries = static_cast<BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, uinewsize * sizeof(BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr), 0, false));
    uiSize = uinewsize;
    uiFree = uinewsize;
    pTable = newEntries;
    uiLastFree = uinewsize;
    if (newEntries)
    {
        BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* slot = newEntries;
        for (uint32_t remaining = uinewsize; remaining; --remaining)
        {
            slot->pNext = 0;
            ++slot;
        }
    }

    if (poldTable)
    {
        BSTScatterTableEntry_BGSSoundTagComponent_ptr_BGSSoundTagSet_ptr* pentry = poldTable;
        while (uioldsize--)
        {
            if (pentry->pNext)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BGSSoundTagComponent_2(pTable, hash, pentry);
            }
            ++pentry;
        }
        EnsureMemoryManager();
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSSoundTagComponent

// @f4 0x140056980  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BGSSoundTagComponent {
struct ScatterHolder {
    uint64_t field_0;
    ScatterTable table;
};

struct Key {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Key* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent_BGSSoundTagSet_AlwaysMatchFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, void* result);

bool BSTHashMapBase_Remove_BGSSoundTagComponent(ScatterHolder* holder, const uint64_t* aKey)
{
    ScatterTable* table = &holder->table;
    Key hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    uint32_t hashValue = hash.value;
    void* entries = table->entries;
    uint8_t result;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent_BGSSoundTagSet_AlwaysMatchFunctor(table, entries, hashValue, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSSoundTagComponent

// @f4 0x1400569d0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BGSSoundTagComponent {
// BSTScatterTableKernel_Remove_BGSSoundTagComponent: 24 bytes.
// Read it with `python3 f4check.py --disasm 0x1400569d0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

void BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent_BGSSoundTagSet_AlwaysMatchFunctor(void* object, void* value, void* extra, void* extra2, void* buffer);

struct TempBuffer
{
    void* first;
    void* second;
};

void BSTScatterTableKernel_Remove_BGSSoundTagComponent(void* object, void* apTable, void* auiHashValue, void* aKey)
{
    TempBuffer functor;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent_BGSSoundTagSet_AlwaysMatchFunctor(object, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSSoundTagComponent

// @f4 0x1400569f0  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_BGSSoundTagComponent {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

bool BSTHashMapBase_RemoveAt_BGSSoundTagComponent(TableOwner* owner, void* const& aKey, void* value)
{
    HashTable* table = &owner->table;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(hash, aKey, 0);
    void* foundValue = value;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent(table, table->entries, hash, aKey, foundValue);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BGSSoundTagComponent

// @f4 0x140056a50  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_BGSSoundTagComponent {
void BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent(void* object, void* source, void* count, void* context, void*& value);

void BSTScatterTableKernel_RemoveAt_BGSSoundTagComponent(void* object, void* apTable, void* auiHashValue, void* aKey, void* aValue)
{
    void* functor = aValue;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent(object, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BGSSoundTagComponent

// @f4 0x140056a80  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSSoundTagComponent {
extern "C" void BSCRC32_GenerateCRC_uint64(int* out, uint64_t value, int zero);
extern "C" void BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent(void* self, void* p, uint32_t n, void* q, void* extra);
struct BSTScatterTableBase { char pad[0x20]; void* pTable; };
void BSTScatterTableBase_RemoveAtImpl_BGSSoundTagComponent(BSTScatterTableBase* self, uint64_t* aKey, uint64_t v) {
    int tmp;
    BSCRC32_GenerateCRC_uint64(&tmp, *aKey, 0);
    int n = tmp;
    uint64_t local = v;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent(self, self->pTable, n, aKey, &local);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSSoundTagComponent

// @f4 0x140056ae0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BGSSoundTagComponent {
struct Key {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Key* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent_BGSSoundTagSet_AlwaysMatchFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, void* result);

bool BSTScatterTableBase_RemoveImpl_BGSSoundTagComponent(ScatterTable* table, const uint64_t* aKey)
{
    Key hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    uint32_t hashValue = hash.value;
    void* entries = table->entries;
    uint8_t result;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent_BGSSoundTagSet_AlwaysMatchFunctor(table, entries, hashValue, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSSoundTagComponent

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

// @f4 0x140056ca0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundTagComponent_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSSoundTagComponent_BGSSoundTagSet_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSSoundTagComponent(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSSoundTagComponent_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSSoundTagComponent_BGSSoundTagSet_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSSoundTagComponent(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundTagComponent_2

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
