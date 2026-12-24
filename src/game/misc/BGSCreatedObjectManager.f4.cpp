// Functions of game/misc/BGSCreatedObjectManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"

// @f4 0x140d14a80
namespace ns_BGSCreatedObjectManager_IncrementRef {
// src: PC_PDB_2019 0x140d14a80

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint32_t val, uint32_t seed);
}

namespace BGSCreatedObjectManager {
struct CreatedMagicItemData {
    uint64_t m_unk00;
    uint32_t m_count;
    uint32_t m_pad0C;
};
}

struct BSTScatterTableDefaultKVStorage {};
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class T> struct BSTScatterTableHeapAllocator {};

template <class K, class V, class S>
struct BSTScatterTableEntry {
    K key;
    uint32_t pad04;
    V val;
    BSTScatterTableEntry* next;
};

template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits {};

typedef BSTScatterTableTraits<
    unsigned int,
    BGSCreatedObjectManager::CreatedMagicItemData,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<
        BSTScatterTableEntry<unsigned int, BGSCreatedObjectManager::CreatedMagicItemData, BSTScatterTableDefaultKVStorage>
    >,
    8
> CreatedMagicItemTraits;

typedef BSTScatterTableEntry<unsigned int, BGSCreatedObjectManager::CreatedMagicItemData, BSTScatterTableDefaultKVStorage> CreatedMagicItemEntry;

template <class Traits>
class BSTScatterTableBase {
private:
    void Rehash();
public:
    uint8_t m_unk00[0x28];
    void DoRehash() { Rehash(); }
};

template <class Traits>
class BSTScatterTableKernel {
public:
    struct NoOpPreviousValueFunctor {};

    template <class F>
    bool SetAt(CreatedMagicItemEntry* entries, unsigned int hash, const unsigned int& key, const BGSCreatedObjectManager::CreatedMagicItemData& val, F& functor);

    uint32_t m_unk00;
    uint32_t m_capacity;
    uint32_t m_freeCount;
    uint32_t m_pad0C;
    CreatedMagicItemEntry* m_sentinel;
    uint64_t m_unk18;
    CreatedMagicItemEntry* m_entries;

    bool FindEntry(uint32_t key, CreatedMagicItemEntry*& out) const {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        CreatedMagicItemEntry* found = 0;
        if (m_entries) {
            CreatedMagicItemEntry* cur = &m_entries[crc & (m_capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key) {
                        found = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != m_sentinel);
            }
        }
        bool ok = (found != 0);
        if (ok) {
            out = found;
        }
        return ok;
    }

    void InsertOrUpdate(uint32_t key, const BGSCreatedObjectManager::CreatedMagicItemData& val) {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        uint32_t hash = crc;
        NoOpPreviousValueFunctor functor;
        if (!SetAt(m_entries, hash, key, val, functor)) {
            do {
                reinterpret_cast<BSTScatterTableBase<Traits>*>(this)->DoRehash();
            } while (!SetAt(m_entries, hash, key, val, functor));
        }
    }
};

struct TableWrapper {
    uint64_t m_unk00;
    BSTScatterTableKernel<CreatedMagicItemTraits> m_base;
};

class TESForm {
public:
    virtual ~TESForm();
    virtual void vf01(); virtual void vf02(); virtual void vf03(); virtual void vf04();
    virtual void vf05(); virtual void vf06(); virtual void vf07(); virtual void vf08();
    virtual void vf09(); virtual void vf10(); virtual void vf11(); virtual void vf12();
    virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual void vf16();
    virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20();
    virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24();
    virtual void vf25(); virtual void vf26(); virtual void vf27(); virtual void vf28();
    virtual void vf29(); virtual void vf30(); virtual void vf31(); virtual void vf32();
    virtual void vf33(); virtual void vf34(); virtual void vf35(); virtual void vf36();
    virtual void vf37(); virtual void vf38(); virtual void vf39(); virtual void vf40();
    virtual void vf41(); virtual void vf42(); virtual void vf43(); virtual void vf44();
    virtual void vf45(); virtual void vf46(); virtual void vf47(); virtual void vf48();
    virtual void vf49(); virtual void vf50(); virtual void vf51(); virtual void vf52();
    virtual void vf53(); virtual void vf54(); virtual void vf55(); virtual void vf56();
    virtual void vf57(); virtual void vf58(); virtual void vf59(); virtual void vf60();
    virtual void vf61(); virtual void vf62(); virtual void vf63(); virtual void vf64();
    virtual void vf65(); virtual void vf66(); virtual void vf67(); virtual void vf68();
    virtual void vf69(); virtual void vf70(); virtual void vf71(); virtual void vf72();
    virtual void vf73(); virtual void vf74(); virtual void vf75(); virtual void vf76();
    virtual void vf77(); virtual void vf78(); virtual void vf79(); virtual void vf80();
    virtual void vf81(); virtual void vf82(); virtual void vf83(); virtual void vf84();
    virtual void vf85(); virtual void vf86(); virtual void vf87(); virtual void vf88();
    virtual void vf89(); virtual void vf90(); virtual void vf91(); virtual void vf92();
    virtual void vf93(); virtual void vf94(); virtual void vf95(); virtual void vf96();
    virtual void vf97(); virtual void vf98(); virtual void vf99(); virtual void vf100();
    virtual void vf101(); virtual void vf102(); virtual void vf103(); virtual void vf104();
    virtual void vf105(); virtual void vf106(); virtual void vf107(); virtual void vf108();
    virtual void vf109(); virtual void vf110(); virtual void vf111(); virtual void vf112();
    virtual void vf113(); virtual void vf114(); virtual void vf115(); virtual void vf116();
    virtual bool IsEnchantment();
    uint8_t m_unk08[0x14 - 0x08];
    uint32_t m_formID;
};

class CreatedObjectManager {
public:
    void IncrementRef(TESForm* form);

    uint8_t m_unk00[0x38];
    TableWrapper m_tableA;
    TableWrapper m_tableB;
    uint8_t m_unk98[0xc8 - 0x98];
    BSSpinLock m_lock;
};

void CreatedObjectManager::IncrementRef(TESForm* form) {
    if (!form) {
        return;
    }
    BSAutoLock<BSSpinLock> guard(m_lock);
    TableWrapper* wrapper = form->IsEnchantment() ? &m_tableB : &m_tableA;
    BSTScatterTableKernel<CreatedMagicItemTraits>* table = &wrapper->m_base;
    CreatedMagicItemEntry* found;
    if (table->FindEntry(form->m_formID, found)) {
        BGSCreatedObjectManager::CreatedMagicItemData val = found->val;
        ++val.m_count;
        table->InsertOrUpdate(form->m_formID, val);
    }
}
}   // namespace ns_BGSCreatedObjectManager_IncrementRef

// @f4 0x140d14c30
namespace ns_BGSCreatedObjectManager_DecrementRef {
class MagicItem;
class TESBoundObject;

extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue);
extern void DeferredDeleter_Add_TESBoundObject(TESBoundObject *apObject);

struct CreatedMagicItemData {
  MagicItem *createdItem;
  union {
    unsigned int count;
    unsigned long long tail;
  };
};
struct MapEntry {
  unsigned int key;
  CreatedMagicItemData value;
  MapEntry *next;
};
struct NoOpPreviousValueFunctor {};
struct MapKernel {
  unsigned int flags, capacity, freeCount, freeIndex;
  MapEntry *sentinel;
  void *allocator;
  MapEntry *entries;
};
extern bool BSTScatterTableKernel_SetAt_BGSCreatedObjectManager(MapKernel *self, MapEntry *apTable, unsigned int auiHashValue, unsigned int const &aKey, CreatedMagicItemData const &aValue, NoOpPreviousValueFunctor &arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_BGSCreatedObjectManager(MapKernel *self);

struct MapTable {
  void *pad;
  MapKernel kernel;
};

struct AlchemyItem {
  void **vtbl;
  char pad[0xc];
  unsigned int formID;
  bool IsPoison() { return ((bool (*)(AlchemyItem *))vtbl[0x3a8 / 8])(this); }
};

class BGSCreatedObjectManager {
public:
  void *singleton;
  char arrays[0x30];
  MapTable Potions;
  MapTable Poisons;
  char QueuedDeleteMagicItems[0x30];
  BSSpinLock DataLock;

  void DecrementRef(AlchemyItem *apAlchItem);
};

static __forceinline bool Find(MapKernel *k, unsigned int key, CreatedMagicItemData &out) {
  unsigned int hash;
  BSCRC32_GenerateCRC_u_int_u_int_u_int(hash, key, 0);
  MapEntry *found = 0;
  if (k->entries) {
    MapEntry *e = k->entries + (hash & (k->capacity - 1));
    if (e && e->next) {
      do {
        if (e->key == key) {
          found = e;
          break;
        }
        e = e->next;
      } while (e && e != k->sentinel);
    }
  }
  bool valid = found != 0;
  if (valid)
    { unsigned long long t = found->value.tail; MagicItem *i = found->value.createdItem; out.tail = t; out.createdItem = i; }
  return valid;
}

static __forceinline void Remove(MapKernel *k, unsigned int key, CreatedMagicItemData &out, MagicItem *&item) {
  unsigned int hash;
  BSCRC32_GenerateCRC_u_int_u_int_u_int(hash, key, 0);
  if (!k->entries)
    return;
  MapEntry *e = k->entries + (hash & (k->capacity - 1));
  if (!e->next)
    return;
  MapEntry *prev = 0;
  do {
    if (e->key == key) {
      MapEntry *next = e->next;
      unsigned long long t = e->value.tail;
      MagicItem *i = e->value.createdItem;
      out.tail = t;
      out.createdItem = i;
      item = i;
      if (next == k->sentinel) {
        if (prev)
          prev->next = k->sentinel;
        e->next = 0;
        ++k->freeCount;
      } else {
        e->next = 0;
        memcpy_s(e, sizeof(MapEntry), next, sizeof(MapEntry));
        next->next = 0;
        ++k->freeCount;
      }
      return;
    }
    prev = e;
    e = e->next;
  } while (e != k->sentinel);
}

// src: PC_PDB_2019 0x140d14c30
void BGSCreatedObjectManager::DecrementRef(AlchemyItem *apAlchItem) {
  if (!apAlchItem)
    return;
  BSAutoLock<BSSpinLock> lock(DataLock);
  MapTable *table = apAlchItem->IsPoison() ? &Poisons : &Potions;
  MapKernel *kernel = &table->kernel;
  CreatedMagicItemData createdData;
  if (Find(kernel, apAlchItem->formID, createdData)) {
    MagicItem *item = createdData.createdItem;
    if (--createdData.count == 0) {
      Remove(kernel, apAlchItem->formID, createdData, item);
      DeferredDeleter_Add_TESBoundObject((TESBoundObject *)item);
    } else {
      unsigned int key = apAlchItem->formID;
      unsigned int hash;
      BSCRC32_GenerateCRC_u_int_u_int_u_int(hash, key, 0);
      unsigned int hashValue = hash;
      NoOpPreviousValueFunctor handler;
      while (!BSTScatterTableKernel_SetAt_BGSCreatedObjectManager(kernel, kernel->entries, hashValue, key, createdData, handler))
        BSTScatterTableBase_Rehash_BGSCreatedObjectManager(kernel);
    }
  }
}
}   // namespace ns_BGSCreatedObjectManager_DecrementRef

// @f4 0x140d15450
namespace ns_BGSCreatedObjectManager_LoadPotion {
class BGSLoadGameBuffer;
class BGSSaveLoadGame;
class TESForm;
extern bool BGSLoadGameBuffer_LoadFormID(BGSLoadGameBuffer*, unsigned&);
extern void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer*, void*, unsigned, unsigned);
extern unsigned BGSLoadGameBuffer_LoadVariableSizedValue(BGSLoadGameBuffer*);

struct EffectItem {
    char effectData[16];
    void* baseEffect;
    char conditions[16];
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
extern bool BSTArray_EffectItem_BSTArrayHeapAllocator_SetSize(void*, unsigned);
extern void EffectItem_LoadGame(EffectItem*, BGSLoadGameBuffer*);
extern void EffectItem_dtor(EffectItem*);
extern bool EffectItem_Compare(EffectItem const*, EffectItem const*);

struct EffectArray : BSTArrayHeapAllocator, BSTArrayBase {
    EffectArray() { BSTArrayHeapAllocator_ctor(this); BSTArrayBase_ctor(this); }
    EffectItem* items() const { return static_cast<EffectItem*>(data); }
    void erase(unsigned i) {
        if (size == 1) {
            if (data) {
                EffectItem_dtor(items());
                size = 0;
            }
        } else {
            EffectItem_dtor(items() + i);
            MoveItems(data, i, i + 1, size - i - 1, sizeof(EffectItem));
            --size;
        }
    }
    ~EffectArray() {
        EffectItem* item = items();
        if (item) {
            unsigned n = size;
            if (n) {
                size_t remaining = n;
                do {
                    EffectItem_dtor(item++);
                } while (--remaining);
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct FormDispatch {
    void (*other[65])();
    void (*setFormID)(TESForm*, unsigned, bool);
};
class TESForm {
public:
    FormDispatch* methods;
    char record[12];
    unsigned formID;
    unsigned short flags;
    unsigned char formType;
};
class AlchemyItem : public TESForm {
public:
    char magicData[0x98 - 0x20];
    EffectItem** effects;
    unsigned __int64 allocation;
    unsigned effectCount;
    EffectItem* effect(unsigned index) const { return index < effectCount ? effects[index] : 0; }
};
extern TESForm* TESForm_GetFormByNumericID(unsigned);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned&, unsigned __int64, unsigned);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned&, unsigned, unsigned);
extern void BGSSaveLoadGame_ClearForm(BGSSaveLoadGame*, TESForm*);
extern void BGSSaveLoadGame_ClearChanges(BGSSaveLoadGame*, unsigned);
extern AlchemyItem* MagicItemCreationHelpers_CreateNewPotion(const EffectArray&, bool);
extern BGSSaveLoadGame* pSaveLoadGame_2;

struct CreatedMagicItemData {
    AlchemyItem* item;
    unsigned useCount;
};
struct MapEntry;
struct NoOpPreviousValueFunctor {};
struct MapKernel;
extern bool BSTScatterTableKernel_SetAt_BGSCreatedObjectManager(MapKernel*, MapEntry*, unsigned, unsigned const&, CreatedMagicItemData const&, NoOpPreviousValueFunctor&);
extern void BSTScatterTableBase_Rehash_BGSCreatedObjectManager(MapKernel*);
struct MapKernel {
    unsigned flags, capacity, freeCount, freeIndex;
    MapEntry* sentinel;
    void* allocator;
    MapEntry* entries;
    __forceinline void set(const unsigned& key, const CreatedMagicItemData& value) {
        unsigned crc;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(crc, key, 0);
        unsigned hash = crc;
        NoOpPreviousValueFunctor handler;
        while (!BSTScatterTableKernel_SetAt_BGSCreatedObjectManager(this, entries, hash, key, value, handler))
            BSTScatterTableBase_Rehash_BGSCreatedObjectManager(this);
    }
};
struct SetEntry {
    TESForm* item;
    SetEntry* next;
};
struct DeleteSet {
    void* policy;
    unsigned flags, capacity, freeCount, freeIndex;
    SetEntry* sentinel;
    void* allocator;
    SetEntry* entries;
    __forceinline void remove(TESForm* form) {
        unsigned hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, reinterpret_cast<unsigned __int64>(form), 0);
        if (!entries)
            return;
        SetEntry* entry = entries + (hash & (capacity - 1));
        if (!entry->next)
            return;
        SetEntry* previous = 0;
        do {
            if (entry->item == form) {
                SetEntry* next = entry->next;
                if (next == sentinel) {
                    if (previous)
                        previous->next = sentinel;
                    entry->next = 0;
                } else {
                    entry->next = 0;
                    memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                    next->next = 0;
                }
                ++freeCount;
                return;
            }
            previous = entry;
            entry = entry->next;
        } while (entry != sentinel);
    }
};
struct PotionTable {
    void* policy;
    MapKernel kernel;
};
class BGSCreatedObjectManager {
    char enchantmentArrays[0x38];
    PotionTable Potions, Poisons;
    DeleteSet QueuedDeleteMagicItems;
    __forceinline void remember(AlchemyItem* item, unsigned count, bool poison) {
        if (poison) {
            unsigned key = item->formID;
            CreatedMagicItemData value = {item, count};
            Poisons.kernel.set(key, value);
        } else {
            unsigned key = item->formID;
            CreatedMagicItemData value = {item, count};
            Potions.kernel.set(key, value);
        }
    }
protected:
    void LoadPotion(BGSLoadGameBuffer* apLoadGameBuffer, bool abPoison);
};

// src: PC_PDB_2019 0x140d15450
void BGSCreatedObjectManager::LoadPotion(BGSLoadGameBuffer* apLoadGameBuffer, bool abPoison) {
    unsigned iid = 0, uiusecount = 0;
    EffectArray effectdataA;
    BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, iid);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uiusecount, sizeof(uiusecount), sizeof(uiusecount));
    unsigned count = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    BSTArray_EffectItem_BSTArrayHeapAllocator_SetSize(&effectdataA, count);
    for (unsigned i = 0; i < count; ++i) {
        EffectItem_LoadGame(effectdataA.items() + i, apLoadGameBuffer);
        if (!effectdataA.items()[i].baseEffect) {
            effectdataA.erase(i);
            --i;
            --count;
        }
    }
    TESForm* form = TESForm_GetFormByNumericID(iid);
    if (form) {
        if (form->formType == 0x30) {
            AlchemyItem* potion = static_cast<AlchemyItem*>(form);
            if (effectdataA.size == potion->effectCount) {
                bool equal = true;
                for (unsigned i = 0; i < effectdataA.size && equal; ++i)
                    equal = !EffectItem_Compare(effectdataA.items() + i, potion->effect(i));
                if (equal) {
                    QueuedDeleteMagicItems.remove(potion);
                    remember(potion, uiusecount, abPoison);
                    return;
                }
            }
        }
        BGSSaveLoadGame_ClearForm(pSaveLoadGame_2, form);
    }
    BGSSaveLoadGame_ClearChanges(pSaveLoadGame_2, iid);
    AlchemyItem* potion = MagicItemCreationHelpers_CreateNewPotion(effectdataA, abPoison);
    potion->methods->setFormID(potion, iid, true);
    remember(potion, uiusecount, abPoison);
}
}   // namespace ns_BGSCreatedObjectManager_LoadPotion
