// Functions of game/interface/PipboyInventoryData in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "ENUM_FORM_ID.h"
#include "MemoryManager.h"
#include <string.h>

// @f4 0x140c105b0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_PipboyInventoryData_RepopulateItemCardOnSection {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
struct PipboyValue {
  void *methods;
  char valueState[16];
};
struct PipboyUInt : PipboyValue {
  unsigned value;
};
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
struct MemberMapStorage {
  struct Entry {
    BSFixedString key;
    PipboyValue *value;
    Entry *next;
  };
  void *tableState;
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline Entry *Find(const BSFixedString &key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, (unsigned __int64)key.pData, 0);
    Entry *match = 0;
    if (entries) {
      Entry *e = entries + ((capacity - 1) & hash);
      if (e && e->next) {
        do {
          if (e->key.pData == key.pData) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline bool GetAt(const BSFixedString &key, PipboyValue *&output) const {
    Entry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      output = e->value;
    return hit;
  }
};
struct PipboyObject : PipboyValue {
  MemberMapStorage MemberMap;
  template <class T> __forceinline T *Get(const BSFixedString &key) const {
    PipboyValue *value = 0;
    MemberMap.GetAt(key, value);
    return static_cast<T *>(value);
  }
};
struct PipboyArray : PipboyValue {
  PipboyValue **data;
  PipboyObject *GetObject(unsigned index) const { return static_cast<PipboyObject *>(data[index]); }
};

struct StackEntry {
  PipboyObject *object;
};
struct StackNode {
  StackNode *next, *prev;
  StackEntry *entry;
};
struct ItemEntry {
  struct Iterator {
    StackNode *node;
    Iterator(StackNode *n) : node(n) {}
    StackEntry *operator*() const { return node->entry; }
    bool operator!=(const Iterator &other) const { return node != other.node; }
    Iterator &operator++() {
      node = node->next;
      return *this;
    }
  };
  StackNode *head;
  Iterator begin() const { return head ? head->next : 0; }
  Iterator end() const { return head; }
};
struct ItemSlot {
  int key;
  ItemEntry *value;
  ItemSlot *next;
};

extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned &, unsigned, unsigned);
class ItemKernel {
public:
  unsigned flags, capacity, freeCount, lastFree;
  ItemSlot *sentinel;
  void *allocator;
  ItemSlot *entries;
  __forceinline ItemSlot *Find(int key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(hash, key, 0);
    ItemSlot *match = 0;
    if (entries) {
      ItemSlot *slot = entries + (hash & (capacity - 1));
      if (slot && slot->next) {
        do {
          if (slot->key == key) {
            match = slot;
            break;
          }
          slot = slot->next;
        } while (slot && slot != sentinel);
      }
    }
    return match;
  }
  __forceinline bool GetAt(int id, ItemEntry *&entry) const {
    ItemSlot *slot = Find(id);
    if (slot)
      entry = slot->value;
    return slot != 0;
  }
};
class BGSInventoryItem {
public:
  class Stack;
  void *object;
  Stack *stackData;
};
typedef const BGSInventoryItem::Stack *StackPtr;
struct UpdatedCardSlot {
  StackPtr key;
  UpdatedCardSlot *next;
};
extern UpdatedCardSlot BSTScatterTableKernel_deadbeef_190;
struct UpdatedCards;

extern void BSTScatterTableBase_dtor_PipboyInventoryData(UpdatedCards *);
extern void BSTScatterTableBase_Rehash_PipboyInventoryData_3(UpdatedCards *);
struct UpdatedCards {

  unsigned flags, capacity, freeCount, lastFree;
  UpdatedCardSlot *sentinel;
  void *allocator;
  UpdatedCardSlot *entries;
  UpdatedCards() : capacity(0), freeCount(0), lastFree(0), sentinel(&BSTScatterTableKernel_deadbeef_190), entries(0) {}
  ~UpdatedCards() { BSTScatterTableBase_dtor_PipboyInventoryData(this); }
  static __forceinline unsigned Hash(StackPtr stack) {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, (unsigned __int64)stack, 0);
    return hash;
  }
  __forceinline bool Contains(StackPtr stack) const {
    unsigned h = Hash(stack);
    if (entries) {
      UpdatedCardSlot *slot = entries + (h & (capacity - 1));
      if (slot && slot->next) {
        do {
          if (slot->key == stack)
            return true;
          slot = slot->next;
        } while (slot && slot != sentinel);
      }
    }
    return false;
  }
  __forceinline void Add(StackPtr stack) {
    size_t h = Hash(stack);
    for (;;) {
      if (entries) {
        unsigned mask = capacity - 1;
        UpdatedCardSlot *slot = entries + (h & mask);
        if (!slot->next) {
          --freeCount;
          slot->key = stack;
          slot->next = sentinel;
          return;
        }
        UpdatedCardSlot *probe = slot;
        do {
          if (probe->key == stack)
            return;
          probe = probe->next;
        } while (probe != sentinel);
        UpdatedCardSlot *spare = 0;
        if (freeCount) {
          unsigned cursor = lastFree;
          while (!spare) {
            cursor = (cursor - 1) & mask;
            UpdatedCardSlot *candidate = entries + cursor;
            if (!candidate->next)
              spare = candidate;
          }
          lastFree = cursor;
          --freeCount;
          UpdatedCardSlot *home = entries + (Hash(slot->key) & (capacity - 1));
          if (slot == home) {
            UpdatedCardSlot *next = slot->next;
            spare->key = stack;
            spare->next = next;
            slot->next = spare;
          } else {
            while (home->next != slot)
              home = home->next;
            memcpy_s(spare, sizeof(*spare), slot, sizeof(*slot));
            home->next = spare;
            slot->key = stack;
            slot->next = sentinel;
          }
          return;
        }
      }
      BSTScatterTableBase_Rehash_PipboyInventoryData_3(this);
    }
  }
};

// The table pointer, hash and occupied entry follow the receiver.
// @f4-second-body 0x140c1c6c0
bool BSTScatterTableKernel_SetAt_PipboyInventoryData_6(UpdatedCards *set, UpdatedCardSlot *entries, unsigned hash,
                   UpdatedCardSlot *entry) {
  bool inserted = false;
  if (entries) {
    unsigned index = hash & (set->capacity - 1);
    UpdatedCardSlot *slot = entries + index;
    if (!slot->next) {
      memcpy_s(slot, sizeof(*slot), entry, sizeof(*entry));
      slot->next = set->sentinel;
      --set->freeCount;
      inserted = true;
    } else {
      UpdatedCardSlot *spare = 0;
      // Growth doubles the capacity, so a displaced entry always has room.
      if (set->freeCount) {
        while (!spare) {
          set->lastFree = (set->lastFree - 1) & (set->capacity - 1);
          UpdatedCardSlot *candidate = entries + set->lastFree;
          if (!candidate->next)
            spare = candidate;
        }
        --set->freeCount;
      }
      UpdatedCardSlot *home = entries + (UpdatedCards::Hash(slot->key) & (set->capacity - 1));
      if (slot == home) {
        memcpy_s(spare, sizeof(*spare), entry, sizeof(*entry));
        spare->next = slot->next;
        slot->next = spare;
      } else {
        while (home->next != slot)
          home = home->next;
        memcpy_s(spare, sizeof(*spare), slot, sizeof(*slot));
        home->next = spare;
        memcpy_s(slot, sizeof(*slot), entry, sizeof(*entry));
        slot->next = set->sentinel;
      }
      inserted = true;
    }
  }
  return inserted;
}

// The receiver supplies the old table and its capacity.
// @f4-second-body 0x140c1ba90
void BSTScatterTableBase_Rehash_PipboyInventoryData_3(UpdatedCards *set) {
  unsigned count = set->capacity;
  UpdatedCardSlot *old = set->entries;
  unsigned capacity = count ? count * 2 : 8;
  UpdatedCardSlot *entries = static_cast<UpdatedCardSlot *>(
      MemoryManager::Instance().Allocate(sizeof(UpdatedCardSlot) * capacity, 0, false));
  set->entries = entries;
  set->capacity = capacity;
  set->freeCount = capacity;
  set->lastFree = capacity;
  if (entries) {
    for (unsigned n = capacity; n; --n, ++entries)
      entries->next = 0;
  }
  if (old) {
    UpdatedCardSlot *slot = old;
    while (count--) {
      if (slot->next) {
        unsigned hash = UpdatedCards::Hash(slot->key);
        BSTScatterTableKernel_SetAt_PipboyInventoryData_6(set, set->entries, hash, slot);
      }
      ++slot;
    }
    MemoryManager::Instance().Deallocate(old, false);
  }
}

// The entry cleanup receives the same slot for the key and value.
extern void BSTScatterTableKernel_NoOpFunctor_BGSInventoryItem_Stack_BGSInventoryItem_Stack(UpdatedCardSlot *, UpdatedCardSlot *);

// Occupied slots release their entries before the table storage is freed.
// @f4-second-body 0x140c188d0
void BSTScatterTableBase_dtor_PipboyInventoryData(UpdatedCards *set) {
  UpdatedCardSlot *slot = set->entries;
  if (slot) {
    unsigned count = set->capacity;
    while (count--) {
      if (slot->next) {
        BSTScatterTableKernel_NoOpFunctor_BGSInventoryItem_Stack_BGSInventoryItem_Stack(slot, slot);
        slot->next = 0;
      }
      ++slot;
    }
    UpdatedCardSlot *storage = set->entries;
    MemoryManager::Instance().Deallocate(storage, false);
    set->capacity = 0;
    set->freeCount = 0;
    set->entries = 0;
    set->lastFree = 0;
  } else {
    set->capacity = 0;
    set->freeCount = 0;
    set->lastFree = 0;
  }
}

struct CardSet {
  void *tableState;
  UpdatedCards kernel;
};
class BGSInventoryInterface;
extern const BGSInventoryItem *BGSInventoryInterface_RequestInventoryItem(const BGSInventoryInterface *, const unsigned &);
extern StackPtr BGSInventoryItem_GetStackAt(const BGSInventoryItem *, unsigned);
extern BGSInventoryInterface *BSTSingletonSDMBase_pinstanceS_49;
extern BSFixedString PipboyInventoryData_FormIDKeySC, PipboyInventoryData_HandleIDKeySC, PipboyInventoryData_StackIDKeySC, PipboyInventoryData_ItemCardInfoKeySC, PipboyInventoryData_ComponentsKeySC;
extern const char string_15[];
extern int BSsprintf_char_u_int64_char(char *, size_t, const char *, ...);
extern unsigned PipboyArray_GetSize(const PipboyArray *);
extern void PipboyObject_RemoveMember(PipboyObject *, const BSFixedString &);
class PipboyInventoryData;

extern void PipboyInventoryData_PopulateItemCardInfo(PipboyInventoryData *, const BGSInventoryItem *, StackPtr,
                          PipboyObject *);
extern void PipboyInventoryData_PopulateComparisonInfoForSection(PipboyInventoryData *, ENUM_FORM_ID);
class PipboyInventoryData {
  char dataGroupAndSinks[0xe8];
  PipboyObject &rInventoryObject;
  void *itemMapState;
  ItemKernel ItemEntries;
  void RepopulateItemCardOnSection(ENUM_FORM_ID aiItemtypeID);
};
// src: PC_PDB_2019 0x140c105b0
void PipboyInventoryData::RepopulateItemCardOnSection(ENUM_FORM_ID aiItemtypeID) {
  CardSet updatedItemCards;
  char arrayKeyChar[10];
  BSsprintf_char_u_int64_char(arrayKeyChar, sizeof(arrayKeyChar), string_15, aiItemtypeID);
  BSFixedString arrayKey(arrayKeyChar);
  PipboyArray *items = rInventoryObject.Get<PipboyArray>(arrayKey);
  if (items) {
    for (unsigned i = 0; i < PipboyArray_GetSize(items); ++i) {
      int id = items->GetObject(i)->Get<PipboyUInt>(PipboyInventoryData_FormIDKeySC)->value;
      if (!ItemEntries.Find(id))
        continue;
      // The first lookup established the key. No map mutation occurs between lookups.
      ItemEntry *pitemEntry;
      ItemEntries.GetAt(id, pitemEntry);
      for (ItemEntry::Iterator n = pitemEntry->begin(); n != pitemEntry->end(); ++n) {
        PipboyObject *object = (*n)->object;
        PipboyUInt *handleValue = object->Get<PipboyUInt>(PipboyInventoryData_HandleIDKeySC);
        PipboyArray *indices = object->Get<PipboyArray>(PipboyInventoryData_StackIDKeySC);
        unsigned stackID = static_cast<PipboyUInt *>(indices->data[0])->value;
        unsigned handle = handleValue->value;
        const BGSInventoryItem *inventoryItem = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_49, handle);
        if (inventoryItem && inventoryItem->stackData) {
          StackPtr stack = BGSInventoryItem_GetStackAt(inventoryItem, stackID);
          if (stack && !updatedItemCards.kernel.Contains(stack)) {
            PipboyObject_RemoveMember(object, PipboyInventoryData_ItemCardInfoKeySC);
            PipboyObject_RemoveMember(object, PipboyInventoryData_ComponentsKeySC);
            PipboyInventoryData_PopulateItemCardInfo(this, inventoryItem, stack, object);
            updatedItemCards.kernel.Add(stack);
          }
        }
      }
    }
  }
  PipboyInventoryData_PopulateComparisonInfoForSection(this, aiItemtypeID);
}
}   // namespace ns_PipboyInventoryData_RepopulateItemCardOnSection
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
