// Functions of game/misc/BGSCreatedObjectManager in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <new>
#include <string.h>

// @f4 0x140d150b0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSCreatedObjectManager_LoadEnchantment {
#define BSTARRAY_SPECIAL_MEMBERS

class BGSLoadGameBuffer;
class BGSSaveLoadGame;
extern bool BGSLoadGameBuffer_LoadFormID(BGSLoadGameBuffer *, unsigned &);
extern void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer *, void *, unsigned, unsigned);
extern unsigned BGSLoadGameBuffer_LoadVariableSizedValue(BGSLoadGameBuffer *);

class EffectItem {
public:
  char data[16];
  class EffectSetting *pEffectSetting;
  float fRawCost;
  void *Conditions;
};
extern bool BSTArray_EffectItem_BSTArrayHeapAllocator_SetSize(void *, unsigned);
extern void EffectItem_LoadGame(EffectItem *, BGSLoadGameBuffer *);
extern void EffectItem_dtor(EffectItem *);
extern bool EffectItem_Compare(EffectItem const *, EffectItem const *);

struct EffectArray : BSTArrayHeapAllocator, BSTArrayBase {
  EffectArray() throw() {}
  EffectItem *items() const { return static_cast<EffectItem *>(data); }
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
  ~EffectArray() throw() {
    EffectItem *item = items();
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
  }
};

class EnchantmentItem : public TESForm {
public:
  EnchantmentItem() throw();
  static void *operator new(size_t n) throw() {
    return MemoryManager::Instance().Allocate(n, 0, false);
  }
  char magicData[0x98 - 0x20];
  EffectItem **effects;
  unsigned __int64 allocation;
  unsigned effectCount;
  char enchantmentData[0x100 - 0xac];
  EffectItem *effect(unsigned index) const {
    return index < effectCount ? effects[index] : 0;
  }
};
extern TESForm *TESForm_GetFormByNumericID(unsigned);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned &, unsigned __int64, unsigned);
extern void BGSSaveLoadGame_ClearForm(BGSSaveLoadGame *, TESForm *);
extern void BGSSaveLoadGame_ClearChanges(BGSSaveLoadGame *, unsigned);
extern void BGSCreatedObjectManager_InitEnchantment(EnchantmentItem &, const EffectArray &, bool) throw();
class TESDataHandler;
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_17;
extern bool TESDataHandler_AddFormToDataHandler(TESDataHandler *, TESForm *) throw();
extern BGSSaveLoadGame *pSaveLoadGame_2;

struct SetEntry {
  TESForm *item;
  SetEntry *next;
};
struct DeleteSet {
  void *policy;
  unsigned flags, capacity, freeCount, freeIndex;
  SetEntry *sentinel;
  void *allocator;
  SetEntry *entries;
  __forceinline void remove(TESForm *form) {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, reinterpret_cast<unsigned __int64>(form), 0);
    if (!entries)
      return;
    SetEntry *entry = entries + (hash & (capacity - 1));
    if (!entry->next)
      return;
    SetEntry *previous = 0;
    do {
      if (entry->item == form) {
        SetEntry *next = entry->next;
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
class BGSCreatedObjectManager {
public:
  struct CreatedMagicItemData {
    EnchantmentItem *item;
    unsigned useCount;
    CreatedMagicItemData(EnchantmentItem *e, unsigned count)
        : item(e), useCount(count) {}
  };
  struct CreatedArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Append(EnchantmentItem *item, unsigned count) {
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
      unsigned i =
          AddUninitialized(allocator, capacity, sizeof(CreatedMagicItemData));
      if (i != -1)
        new (static_cast<CreatedMagicItemData *>(data) + i)
            CreatedMagicItemData(item, count);
    }
  };
  void *singleton;
  CreatedArray WeaponEnchantmentsA, ArmorEnchantmentsA;
  char potionAndPoisonMaps[96];
  DeleteSet QueuedDeleteMagicItems;

protected:
  void LoadEnchantment(BGSLoadGameBuffer *, bool) throw();
};
extern unsigned BSTArray_Add_EnchantmentItem_u_int(BGSCreatedObjectManager::CreatedArray *,
                              EnchantmentItem *, unsigned) throw();

// src: PC_PDB_2019 0x140d150b0
void BGSCreatedObjectManager::LoadEnchantment(
    BGSLoadGameBuffer *apLoadGameBuffer, bool abWeapon) throw() {
  unsigned iid = 0, uiusecount = 0;
  EffectArray effectdataA;
  BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, iid);
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uiusecount, sizeof(uiusecount),
                sizeof(uiusecount));
  unsigned count = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
  BSTArray_EffectItem_BSTArrayHeapAllocator_SetSize(&effectdataA, count);
  for (unsigned i = 0; i < count; ++i) {
    EffectItem_LoadGame(effectdataA.items() + i, apLoadGameBuffer);
    if (!effectdataA.items()[i].pEffectSetting) {
      effectdataA.erase(i);
      --i;
      --count;
    }
  }
  TESForm *form = TESForm_GetFormByNumericID(iid);
  if (form) {
    if (form->cFormType == 0x18) {
      EnchantmentItem *enchantment = static_cast<EnchantmentItem *>(form);
      if (effectdataA.size == enchantment->effectCount) {
        bool equal = true;
        for (unsigned i = 0; i < effectdataA.size && equal; ++i)
          equal =
              !EffectItem_Compare(effectdataA.items() + i, enchantment->effect(i));
        if (equal) {
          QueuedDeleteMagicItems.remove(enchantment);
          if (abWeapon)
            BSTArray_Add_EnchantmentItem_u_int(&WeaponEnchantmentsA, enchantment, uiusecount);
          else
            BSTArray_Add_EnchantmentItem_u_int(&ArmorEnchantmentsA, enchantment, uiusecount);
          return;
        }
      }
    }
    BGSSaveLoadGame_ClearForm(pSaveLoadGame_2, form);
  }
  BGSSaveLoadGame_ClearChanges(pSaveLoadGame_2, iid);
  EnchantmentItem *enchantment = new EnchantmentItem;
  BGSCreatedObjectManager_InitEnchantment(*enchantment, effectdataA, abWeapon);
  TESDataHandler_AddFormToDataHandler(BSTSingletonSDMBase_pinstanceS_17, enchantment);
  enchantment->SetFormID(iid, true);
  if (abWeapon)
    WeaponEnchantmentsA.Append(enchantment, uiusecount);
  else
    ArmorEnchantmentsA.Append(enchantment, uiusecount);
}
}   // namespace ns_BGSCreatedObjectManager_LoadEnchantment
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
