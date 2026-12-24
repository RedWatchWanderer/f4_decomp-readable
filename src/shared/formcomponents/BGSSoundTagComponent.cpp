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

// @f4 0x140055000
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

// @f4 0x140055020
namespace ns_BGSSoundTagComponent_dtor {
class BaseFormComponent
{
public:
    BaseFormComponent() {}
    virtual void unknown000();
};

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

// @f4 0x140055050
namespace ns_BGSSoundTagComponent_LookupTag {
struct BGSSoundTagComponent_LookupTag_Source;
struct BGSSoundTagComponent_LookupTag_Handle;
struct BGSSoundTagComponent_LookupTag_Argument;

BGSSoundTagComponent_LookupTag_Handle* BGSSoundTagComponent_GetTagSet(BGSSoundTagComponent_LookupTag_Source* source);
void* BGSSoundTagSet_LookupTag(BGSSoundTagComponent_LookupTag_Handle* handle, BGSSoundTagComponent_LookupTag_Argument* argument);

// Resolves the source to its handle and forwards the argument to it; null when there is no handle.
void* BGSSoundTagComponent_LookupTag(BGSSoundTagComponent_LookupTag_Source* source, BGSSoundTagComponent_LookupTag_Argument* argument)
{
    BGSSoundTagComponent_LookupTag_Handle* handle = BGSSoundTagComponent_GetTagSet(source);
    if (handle) {
        return BGSSoundTagSet_LookupTag(handle, argument);
    }
    return 0;
}
}   // namespace ns_BGSSoundTagComponent_LookupTag

// @f4 0x140055080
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

// @f4 0x140055160
namespace ns_BGSSoundTagComponent_SetTagSet {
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

struct Entry
{
    void* key;
    void* value;
    Entry* next;
};

struct Table
{
    uint32_t pad0;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
    uint64_t pad18;
    Entry* entries;
};

extern BSSpinLock ComponentMapLock;
extern Table ComponentMap_at_8;
extern uint32_t ComponentMap_uiSize;
extern uint32_t ComponentMap_uiFree;
extern Entry* ComponentMap_pTerminator;
extern Entry* ComponentMap_pTable;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed) throw();
bool BSTScatterTableKernel_SetAt_BGSSoundTagComponent_BGSSoundTagSet_NoOpPreviousValueFunctor(Table* table, Entry* entries, uint32_t hash, void* const* key, void* const* value, uint8_t* inserted) throw();
void BSTScatterTableBase_Rehash_BGSSoundTagComponent(Table* table) throw();

void BGSSoundTagComponent_SetTagSet(void* key, void* value)
{
    void* newValue = value;
    BSAutoLock guard(&ComponentMapLock);
    if (newValue)
    {
        void* k = key;
        uint32_t hashValue;
        BSCRC32_GenerateCRC_uint64(&hashValue, key, 0);
        uint32_t hash = hashValue;
        uint8_t inserted;
        while (!BSTScatterTableKernel_SetAt_BGSSoundTagComponent_BGSSoundTagSet_NoOpPreviousValueFunctor(&ComponentMap_at_8, ComponentMap_pTable, hash, &k, &value, &inserted))
            BSTScatterTableBase_Rehash_BGSSoundTagComponent(&ComponentMap_at_8);
    }
    else
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        Entry* entries = ComponentMap_pTable;
        if (entries)
        {
            Entry* e = &entries[hash & (ComponentMap_uiSize - 1)];
            if (e->next)
            {
                Entry* sentinel = ComponentMap_pTerminator;
                Entry* prev = 0;
                do
                {
                    if (e->key == key)
                    {
                        Entry* next = e->next;
                        if (next == sentinel)
                        {
                            if (prev)
                                prev->next = sentinel;
                            e->next = 0;
                        }
                        else
                        {
                            e->next = 0;
                            memcpy_s(e, sizeof(*e), next, sizeof(*next));
                            next->next = 0;
                        }
                        ++ComponentMap_uiFree;
                        return;
                    }
                    prev = e;
                    e = e->next;
                } while (e != sentinel);
            }
        }
    }
}
}   // namespace ns_BGSSoundTagComponent_SetTagSet

// @f4 0x1400552f0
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
    const BGSSoundTagComponent* key;    // 00
    BGSSoundTagSet* value;              // 08
    SoundTagSetEntry* next;             // 10
};

// src: PC_PDB_2019 (BSTScatterTableKernel::NoOpPreviousValueFunctor)
struct NoOpPreviousValueFunctor
{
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
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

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

// @f4 0x140055420
namespace ns_BGSSoundTagComponent_GetFormComponentType {
class BGSSoundTagComponent;

unsigned int BGSSoundTagComponent_GetFormComponentType(const BGSSoundTagComponent*)
{
    return 0x43544143u;
}
}   // namespace ns_BGSSoundTagComponent_GetFormComponentType

// @f4 0x140055430
namespace ns_BGSSoundTagComponent_InitializeDataComponent {
// Does nothing (an empty override or callback).
void BGSSoundTagComponent_InitializeDataComponent()
{
}
}   // namespace ns_BGSSoundTagComponent_InitializeDataComponent

// @f4 0x140055440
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
        search:
            if (slot->key == self)
                goto found;
            previous = slot;
            slot = slot->next;
            if (slot != end)
                goto search;
            goto released;
        found:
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
        }
    }

released:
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

// @f4 0x140055530
namespace ns_BGSSoundTagComponent_InitComponent {
class BGSSoundTagSet : public TESForm {};
class BGSSoundTagComponent { public: virtual void InitComponent(TESForm* owner); };
struct TESFile;
extern "C" void* RTDynamicCast(void*, long, const void*, const void*, int);
struct Entry {
    const BGSSoundTagComponent* key;
    BGSSoundTagSet* tags;
    Entry* next;
};
struct NoOpPreviousValue {};
struct SoundTagTable;
extern SoundTagTable ComponentMap_at_8;
extern uint32_t ComponentMap_uiSize, ComponentMap_uiFree;
extern Entry* ComponentMap_pTerminator;
extern Entry* ComponentMap_pTable;
extern BSSpinLock ComponentMapLock;

extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t&, uintptr_t, uint32_t);
extern "C" TESFile* TESForm_GetFile(TESForm*, int);
extern "C" void TESForm_AddCompileIndex(uint32_t&, TESFile*);
extern "C" TESForm* TESForm_GetFormByNumericID(uint32_t);
extern "C" bool BSTScatterTableKernel_SetAt_BGSSoundTagComponent_BGSSoundTagSet_NoOpPreviousValueFunctor(SoundTagTable*, Entry*, uint32_t, const BGSSoundTagComponent* const&, BGSSoundTagSet* const&, NoOpPreviousValue&);
extern "C" void BSTScatterTableBase_Rehash_BGSSoundTagComponent(SoundTagTable*);

static inline uint32_t Hash(const BGSSoundTagComponent* key) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<uintptr_t>(key), 0);
    return hash;
}
static inline Entry* Bucket(uint32_t hash) {
    return ComponentMap_pTable ? &ComponentMap_pTable[hash & (ComponentMap_uiSize - 1)] : 0;
}
static inline bool Find(const BGSSoundTagComponent* key, BGSSoundTagSet*& tags) {
    uint32_t hash = Hash(key);
    Entry* found = 0;
    Entry* entry = Bucket(hash);
    if (entry && entry->next) {
        do {
            if (entry->key == key) { found = entry; break; }
            entry = entry->next;
        } while (entry && entry != ComponentMap_pTerminator);
    }
    bool success = found != 0;
    if (success) tags = found->tags;
    return success;
}
static inline void Set(const BGSSoundTagComponent* key, BGSSoundTagSet* const& tags) {
    NoOpPreviousValue previous;
    uint32_t hash = Hash(key);
    while (!BSTScatterTableKernel_SetAt_BGSSoundTagComponent_BGSSoundTagSet_NoOpPreviousValueFunctor(&ComponentMap_at_8, ComponentMap_pTable, hash, key, tags, previous))
        BSTScatterTableBase_Rehash_BGSSoundTagComponent(&ComponentMap_at_8);
}
// src: PC_PDB_2019 0x140055530
void BGSSoundTagComponent::InitComponent(TESForm* owner) {
    BSAutoLock<BSSpinLock> lock(ComponentMapLock);
    BGSSoundTagSet* tags;
    if (owner && Find(this, tags)) {
        uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(tags));
        if (formID) {
            TESForm_AddCompileIndex(formID, TESForm_GetFile(owner, -1));
            tags = static_cast<BGSSoundTagSet*>(RTDynamicCast(TESForm_GetFormByNumericID(formID), 0, &typeid(TESForm), &typeid(BGSSoundTagSet), 0));
            if (!tags) {
                uint32_t hash = Hash(this);
                if (!ComponentMap_pTable) return;
                Entry* entry = &ComponentMap_pTable[hash & (ComponentMap_uiSize - 1)];
                if (!entry->next) return;
                Entry* previous = 0;
                do {
                    if (entry->key == this) {
                        Entry* next = entry->next;
                        if (next == ComponentMap_pTerminator) {
                            if (previous) previous->next = ComponentMap_pTerminator;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                            next->next = 0;
                        }
                        ++ComponentMap_uiFree;
                        return;
                    }
                    previous = entry;
                    entry = entry->next;
                } while (entry != ComponentMap_pTerminator);
                return;
            }
        }
        Set(this, tags);
    }
}
}   // namespace ns_BGSSoundTagComponent_InitComponent

// @f4 0x1400557b0
namespace ns_BGSSoundTagComponent_CopyComponent {
// Does nothing (an empty override or callback).
void BGSSoundTagComponent_CopyComponent()
{
}
}   // namespace ns_BGSSoundTagComponent_CopyComponent

// @f4 0x1400557c0
namespace ns_BGSSoundTagComponent_CopyComponent_TESForm {
class TESForm;
class BaseFormComponent {
public:
  virtual ~BaseFormComponent();
  virtual unsigned GetFormComponentType() const;
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent(TESForm *);
  virtual void CopyComponent(BaseFormComponent *);
  virtual void CopyComponent(BaseFormComponent *, TESForm *);
};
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
    const BGSSoundTagComponent *key;
    BGSSoundTagSet *value;
    Entry *next;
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
      if (e && e->next) {
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool exists = found != 0;
    if (exists)
      value = found->value;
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
      if (cursor->next) {
        SoundTagMap::Entry *previous = 0;
        do {
          if (cursor->key == this) {
            SoundTagMap::Entry *next = cursor->next;
            if (next == ComponentMap_at_8.sentinel) {
              if (previous)
                previous->next = ComponentMap_at_8.sentinel;
              cursor->next = 0;
            } else {
              cursor->next = 0;
              memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
              next->next = 0;
            }
            ++ComponentMap_at_8.freeCount;
            break;
          }
          previous = cursor;
          cursor = cursor->next;
        } while (cursor != ComponentMap_at_8.sentinel);
      }
    }
  }
  ComponentMapLock.Unlock();
}
}   // namespace ns_BGSSoundTagComponent_CopyComponent_TESForm

// @f4 0x1400559f0
namespace ns_BSCRC32_CRC_BGSSoundTagComponent {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSSoundTagComponent: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSSoundTagComponent(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_BGSSoundTagComponent

// @f4 0x140055a10
namespace ns_BSCRC32_CRC_BGSSoundTagComponent_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*,const void*,uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_BGSSoundTagComponent_BSIntToType(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_uint64(&value, (const void*)(*source), scale);
    return value;
}
}   // namespace ns_BSCRC32_CRC_BGSSoundTagComponent_BSIntToType

// @f4 0x140055a30
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent {
struct ScatterTableEntry
{
    uint64_t key;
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

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint64_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent

// @f4 0x140055b10
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent_BGSSoundTagSet_AlwaysMatchFunctor {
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

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent_BGSSoundTagSet_AlwaysMatchFunctor

// @f4 0x140055be0
namespace ns_BSTScatterTableKernel_GetAt_BGSSoundTagComponent {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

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
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSoundTagComponent

// @f4 0x140055c60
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
class BGSSoundTagSet : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSSoundTagSet(FormReference<BGSSoundTagSet>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSSoundTagSet*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_BGSSoundTagSet
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSSoundTagSet_DEFINED")

// @f4 0x140055ce0
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_BGSSoundTagComponent {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_BGSSoundTagComponent(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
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
}   // namespace ns_BSTScatterTableBase_KillTable_BGSSoundTagComponent
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140055f20
namespace ns_BSTScatterTableKernel_SetAt_BGSSoundTagComponent_BGSSoundTagSet_NoOpPreviousValueFunctor {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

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
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSSoundTagComponent(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSoundTagComponent_BGSSoundTagSet_NoOpPreviousValueFunctor

// @f4 0x140056090
namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundTagComponent {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* chain;
};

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

void HashMap::BSTScatterTableBase_SetAtImpl_BGSSoundTagComponent(const uint64_t& key, const uint64_t& value, uint64_t* previousValue)
{
    uint32_t hashOutput;
    BSCRC32_GenerateCRC_uint64(&hashOutput, key, 0);
    const uint32_t hash = hashOutput;
    while (!BSTScatterTableKernel_SetAt_BGSSoundTagComponent(entries, hash, key, value, previousValue))
        BSTScatterTableBase_Rehash_BGSSoundTagComponent();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundTagComponent

// @f4 0x140056120
namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundTagComponent_BGSSoundTagSet_BSTScatterTableKernel {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BGSSoundTagComponent(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSSoundTagComponent_BGSSoundTagSet_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSSoundTagComponent_BGSSoundTagSet_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSSoundTagComponent_BGSSoundTagSet_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BGSSoundTagComponent(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundTagComponent_BGSSoundTagSet_BSTScatterTableKernel

// @f4 0x140056320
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
        uint32_t count = object->size;
        while (count-- != 0) {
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

// @f4 0x140056430
namespace ns_TESForm_DefaultFormIDResolver_BGSSoundTagSet_operator_call {
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);
extern "C" char TESForm_RTTI_Type_Descriptor[];
extern "C" char BGSSoundTagSet_RTTI_Type_Descriptor[];
void* TESForm_DefaultFormIDResolver_BGSSoundTagSet_operator_call(void* a, uint32_t* b) {
    void* p = TESForm_GetFormByNumericID(*b);
    return __RTDynamicCast(p, 0, TESForm_RTTI_Type_Descriptor, BGSSoundTagSet_RTTI_Type_Descriptor, 0);
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSSoundTagSet_operator_call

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
struct BGSSoundTagComponentBGSSoundTagSetEntry {
    void* key;
    void* value;
    BGSSoundTagComponentBGSSoundTagSetEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BGSSoundTagComponentBGSSoundTagSetEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundTagComponent(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BGSSoundTagComponentBGSSoundTagSetEntry* BGSSoundTagComponentBGSSoundTagSetEntry::BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundTagComponent(uint32_t flags)
{
    next = nullptr;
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

// @f4 0x140056540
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
void* BGSSoundTagComponentBGSSoundTagSetEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BGSSoundTagComponent(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BGSSoundTagComponentBGSSoundTagSetEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSoundTagComponent

// @f4 0x1400565b0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSoundTagComponent {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

// src: uses the global memory manager's deallocator with the aligned flag clear.
void FreeAllocatorEntry(void*, void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSoundTagComponent

// @f4 0x140056610
namespace ns_BSTScatterTableKernel_GetAt_BGSSoundTagComponent_2 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_BGSSoundTagComponent_2(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSoundTagComponent_2

// @f4 0x140056670
namespace ns_BSTScatterTableBase_GetAtImpl_BGSSoundTagComponent {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_BGSSoundTagComponent(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSSoundTagComponent

// @f4 0x140056720
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSoundTagComponent {
// BSTScatterTableEntry<BGSSoundTagComponent*, BGSSoundTagSet*>: one slot of the hash table.
struct BGSSoundTagComponentBGSSoundTagSetEntry {
    void* key;
    void* value;
    BGSSoundTagComponentBGSSoundTagSetEntry* next;
};

// BSTScatterTableKernel for keys BGSSoundTagComponent* and values BGSSoundTagSet*: the counts of a hash table.
struct BGSSoundTagComponentBGSSoundTagSetEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSSoundTagComponentBGSSoundTagSetEntry* BSTScatterTableKernel_GetNewEntry_BGSSoundTagComponent(BGSSoundTagComponentBGSSoundTagSetEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSSoundTagComponentBGSSoundTagSetEntry* BGSSoundTagComponentBGSSoundTagSetEntryKernel::BSTScatterTableKernel_GetNewEntry_BGSSoundTagComponent(BGSSoundTagComponentBGSSoundTagSetEntry* entries)
{
    BGSSoundTagComponentBGSSoundTagSetEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSoundTagComponent

// @f4 0x140056780
namespace ns_BSTScatterTableDefaultHashPolicy_BGSSoundTagComponent_Hash {
extern "C" void BSCRC32_GenerateCRC_uint64(int* out, uint64_t value, int zero);
int BSTScatterTableDefaultHashPolicy_BGSSoundTagComponent_Hash(void* a, uint64_t* b) {
    int n;
    BSCRC32_GenerateCRC_uint64(&n, *b, 0);
    return n;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BGSSoundTagComponent_Hash

// @f4 0x140056810
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSSoundTagComponent {
void BSTScatterTableKernel_NoOpFunctor_BGSSoundTagComponent()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSSoundTagComponent

// @f4 0x140056820
namespace ns_BSTScatterTableDefaultKVStorage_BGSSoundTagComponent_BGSSoundTagSet_QKey {
// Returns the given object unchanged.
void* BSTScatterTableDefaultKVStorage_BGSSoundTagComponent_BGSSoundTagSet_QKey(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BGSSoundTagComponent_BGSSoundTagSet_QKey

// @f4 0x140056830
namespace ns_BSTScatterTableEntry_QKey_BGSSoundTagComponent {
// Returns the given object unchanged.
void* BSTScatterTableEntry_QKey_BGSSoundTagComponent(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BGSSoundTagComponent

// @f4 0x140056840
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSSoundTagComponent {
extern uint8_t BSTScatterTableKernel_deadbeef_BGSSoundTagComponent[];

// Returns the address of a static object.
void* BSTScatterTableKernel_QTerminatorAddr_BGSSoundTagComponent()
{
    return BSTScatterTableKernel_deadbeef_BGSSoundTagComponent;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSSoundTagComponent

// @f4 0x140056850
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSSoundTagComponent {
struct NodeLinks
{
    void* unk00;
    void* unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSSoundTagComponent(NodeLinks* self)
{
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSSoundTagComponent

// @f4 0x140056860
namespace ns_BSTScatterTableEntry_QValue_BGSSoundTagComponent {
struct ValueCell {
    void* unk00;   // 0x00
    void* unk08;   // 0x08
};

void* BSTScatterTableEntry_QValue_BGSSoundTagComponent(ValueCell* self)
{
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSSoundTagComponent

// @f4 0x140056870
namespace ns_BSTScatterTableBase_Rehash_BGSSoundTagComponent {
struct MemoryManager;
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
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* chain;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    HashEntry* endOfChain;
    void* unk18;
    HashEntry* entries;

    void BSTScatterTableKernel_SetAt_BGSSoundTagComponent_2(HashEntry* table, uint32_t hash, HashEntry* source);
    void BSTScatterTableBase_Rehash_BGSSoundTagComponent();
};

// Doubles the slot table (eight slots when empty) and re-inserts every used slot of the old table.
void HashMap::BSTScatterTableBase_Rehash_BGSSoundTagComponent()
{
    uint32_t oldCapacity = capacity;
    HashEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    EnsureMemoryManager();
    HashEntry* newEntries = static_cast<HashEntry*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(HashEntry), 0, false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries)
    {
        HashEntry* slot = newEntries;
        for (uint32_t remaining = newCapacity; remaining; --remaining)
        {
            slot->chain = 0;
            ++slot;
        }
    }

    if (oldEntries)
    {
        HashEntry* entry = oldEntries;
        while (oldCapacity--)
        {
            if (entry->chain)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BGSSoundTagComponent_2(entries, hash, entry);
            }
            ++entry;
        }
        EnsureMemoryManager();
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSSoundTagComponent

// @f4 0x140056980
namespace ns_BSTHashMapBase_Remove_BGSSoundTagComponent {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

struct ScatterHolder {
    uint64_t field_0;
    ScatterTable table;
};

struct Key {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Key* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent_BGSSoundTagSet_AlwaysMatchFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, void* result);

bool BSTHashMapBase_Remove_BGSSoundTagComponent(ScatterHolder* holder, const uint64_t* key)
{
    ScatterTable* table = &holder->table;
    Key hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    uint32_t hashValue = hash.value;
    void* entries = table->entries;
    uint8_t result;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent_BGSSoundTagSet_AlwaysMatchFunctor(table, entries, hashValue, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSSoundTagComponent

// @f4 0x1400569d0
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

void BSTScatterTableKernel_Remove_BGSSoundTagComponent(void* object, void* value, void* extra, void* extra2)
{
    TempBuffer buffer;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent_BGSSoundTagSet_AlwaysMatchFunctor(object, value, extra, extra2, &buffer);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSSoundTagComponent

// @f4 0x1400569f0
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

bool BSTHashMapBase_RemoveAt_BGSSoundTagComponent(TableOwner* owner, void* const& key, void* value)
{
    HashTable* table = &owner->table;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(hash, key, 0);
    void* foundValue = value;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent(table, table->entries, hash, key, foundValue);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BGSSoundTagComponent

// @f4 0x140056a50
namespace ns_BSTScatterTableKernel_RemoveAt_BGSSoundTagComponent {
void BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent(void* object, void* source, void* count, void* context, void*& value);

void BSTScatterTableKernel_RemoveAt_BGSSoundTagComponent(void* object, void* source, void* count, void* context, void* value)
{
    void* copy = value;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent(object, source, count, context, copy);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BGSSoundTagComponent

// @f4 0x140056a80
namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSSoundTagComponent {
extern "C" void BSCRC32_GenerateCRC_uint64(int* out, uint64_t value, int zero);
extern "C" void BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent(void* self, void* p, uint32_t n, void* q, void* extra);
struct S { char pad[0x20]; void* f20; };
void BSTScatterTableBase_RemoveAtImpl_BGSSoundTagComponent(S* self, uint64_t* b, uint64_t v) {
    int tmp;
    BSCRC32_GenerateCRC_uint64(&tmp, *b, 0);
    int n = tmp;
    uint64_t local = v;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent(self, self->f20, n, b, &local);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSSoundTagComponent

// @f4 0x140056ae0
namespace ns_BSTScatterTableBase_RemoveImpl_BGSSoundTagComponent {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

struct Key {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Key* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent_BGSSoundTagSet_AlwaysMatchFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, void* result);

bool BSTScatterTableBase_RemoveImpl_BGSSoundTagComponent(ScatterTable* table, const uint64_t* key)
{
    Key hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    uint32_t hashValue = hash.value;
    void* entries = table->entries;
    uint8_t result;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent_BGSSoundTagSet_AlwaysMatchFunctor(table, entries, hashValue, key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSSoundTagComponent

// @f4 0x140056b50
namespace ns_BSTScatterTableKernel_SetAt_BGSSoundTagComponent_2 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSSoundTagComponent(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BGSSoundTagComponent_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSSoundTagComponent(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSoundTagComponent_2

// @f4 0x140056ca0
namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundTagComponent_2 {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSSoundTagComponent_BGSSoundTagSet_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSSoundTagComponent(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSSoundTagComponent_2(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSSoundTagComponent_BGSSoundTagSet_NoOpPreviousValueFunctor(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BGSSoundTagComponent(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundTagComponent_2

// @f4 0x1429a2a50
namespace ns_init_ComponentMap {
void atexit_ComponentMap();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_ComponentMap()
{
    return atexit_atonexit(atexit_ComponentMap);
}
}   // namespace ns_init_ComponentMap

// @f4 0x1429a2a60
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
namespace ns_atexit_ComponentMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ComponentMap_at_8;
void BSTScatterTableBase_dtor_BGSSoundTagComponent(void *object);

void atexit_ComponentMap() { BSTScatterTableBase_dtor_BGSSoundTagComponent(&ComponentMap_at_8); }
}   // namespace ns_atexit_ComponentMap
