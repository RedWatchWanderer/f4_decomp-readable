// Functions of shared/formcomponents/BGSSoundTagComponent in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <string.h>
#include <emmintrin.h>
#include "TESForm.h"
#include <stdint.h>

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
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(int* outHash, __int64 key, int seed);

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
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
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

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed) throw();
bool BSTScatterTableKernel_SetAt_BGSSoundTagComponent_2(Table* table, Entry* entries, uint32_t hash, void* const* key, void* const* value, uint8_t* inserted) throw();
void BSTScatterTableBase_Rehash_BGSSoundTagComponent(Table* table) throw();

void BGSSoundTagComponent_SetTagSet(void* key, void* value)
{
    void* newValue = value;
    BSAutoLock guard(&ComponentMapLock);
    if (newValue)
    {
        void* k = key;
        uint32_t hashValue;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hashValue, key, 0);
        uint32_t hash = hashValue;
        uint8_t inserted;
        while (!BSTScatterTableKernel_SetAt_BGSSoundTagComponent_2(&ComponentMap_at_8, ComponentMap_pTable, hash, &k, &value, &inserted))
            BSTScatterTableBase_Rehash_BGSSoundTagComponent(&ComponentMap_at_8);
    }
    else
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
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
    bool BSTScatterTableKernel_SetAt_BGSSoundTagComponent_2(SoundTagSetEntry* apEntries, uint32_t auiHash, const BGSSoundTagComponent* const& arKey,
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
        while (!BSTScatterTableKernel_SetAt_BGSSoundTagComponent_2(m_entries, hash, arKey, arValue, functor))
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
    void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, void* object, uint32_t flags);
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
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, self, 0);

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

extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t&, uintptr_t, uint32_t);
extern "C" TESFile* TESForm_GetFile(TESForm*, int);
extern "C" void TESForm_AddCompileIndex(uint32_t&, TESFile*);
extern "C" TESForm* TESForm_GetFormByNumericID(uint32_t);
extern "C" bool BSTScatterTableKernel_SetAt_BGSSoundTagComponent_2(SoundTagTable*, Entry*, uint32_t, const BGSSoundTagComponent* const&, BGSSoundTagSet* const&, NoOpPreviousValue&);
extern "C" void BSTScatterTableBase_Rehash_BGSSoundTagComponent(SoundTagTable*);

static inline uint32_t Hash(const BGSSoundTagComponent* key) {
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, reinterpret_cast<uintptr_t>(key), 0);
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
    while (!BSTScatterTableKernel_SetAt_BGSSoundTagComponent_2(&ComponentMap_at_8, ComponentMap_pTable, hash, key, tags, previous))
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
namespace ns_BGSSoundTagComponent_CopyComponent_BaseFormComponent {
// Does nothing (an empty override or callback).
void BGSSoundTagComponent_CopyComponent()
{
}
}   // namespace ns_BGSSoundTagComponent_CopyComponent_BaseFormComponent

// @f4 0x1400557c0
namespace ns_BGSSoundTagComponent_CopyComponent_BaseFormComponent_TESForm {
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
}   // namespace ns_BGSSoundTagComponent_CopyComponent_BaseFormComponent_TESForm

// @f4 0x1400559f0
namespace ns_BSCRC32_CRC_BGSSoundTagComponent_BGSSoundTagComponent_u_int {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSSoundTagComponent_BGSSoundTagComponent_u_int: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSSoundTagComponent_BGSSoundTagComponent_u_int(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_BGSSoundTagComponent_BGSSoundTagComponent_u_int

// @f4 0x140055a10
namespace ns_BSCRC32_CRC_BGSSoundTagComponent_BGSSoundTagComponent_u_int_BSIntToType_8 {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t*,const void*,uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_BGSSoundTagComponent_BGSSoundTagComponent_u_int_BSIntToType_8(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&value, (const void*)(*source), scale);
    return value;
}
}   // namespace ns_BSCRC32_CRC_BGSSoundTagComponent_BGSSoundTagComponent_u_int_BSIntToType_8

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
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent_2 {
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundTagComponent_2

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
namespace ns_TESForm_InitItemTT_BGSSoundTagSet_u_int_TESForm {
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

bool TESForm_InitItemTT_BGSSoundTagSet_u_int_TESForm(FormReference<BGSSoundTagSet>& reference, uint32_t& id, TESForm* owner)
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
}   // namespace ns_TESForm_InitItemTT_BGSSoundTagSet_u_int_TESForm
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSSoundTagSet_DEFINED")

// @f4 0x140055ce0
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_void_BGSSoundTagComponent_BGSSoundTagSet_bool {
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

void BSTScatterTableBase_KillTable_void_BGSSoundTagComponent_BGSSoundTagSet_bool(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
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
}   // namespace ns_BSTScatterTableBase_KillTable_void_BGSSoundTagComponent_BGSSoundTagSet_bool
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140055f20
namespace ns_BSTScatterTableKernel_SetAt_BGSSoundTagComponent_2 {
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
extern "C" void               BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BGSSoundTagComponent_2(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BGSSoundTagComponent_2(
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
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSoundTagComponent_2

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
