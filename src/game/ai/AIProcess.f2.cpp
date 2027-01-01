// Functions of game/ai/AIProcess in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <limits.h>
#include <stddef.h>
#include "enums/BSContainer.h"

// @f4 0x140e290b0  game/ai/AIProcess.cpp:2700
// Elapsed time since the stored start hour (+0x48), wrapping past midnight (real_41c00000 hours), scaled by
// real_45610000 over the value of global 0x3a (TESForm_GetFormByNumericID; value at +0x30). The current hour comes from the
// calendar in BSTSingletonSDMBase_pinstanceS_Calendar (Calendar_GetHour). Real names unknown.


struct Global
{
    char unk00[0x30];
    float value;   // 30
};

Global* TESForm_GetFormByNumericID(uint32_t index);

struct Calendar;
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
float Calendar_GetHour(Calendar* calendar);

struct Timer
{
    float GetElapsed() const;

    char unk00[0x48];
    float fHourLastProcessed;   // 48
};

float Timer::GetElapsed() const
{
    Global* ptimescale = TESForm_GetFormByNumericID(0x3a);
    float fhour = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar);
    if (fhour < fHourLastProcessed)
        fhour += 24.0f;
    return (3600.0f / ptimescale->value) * (fhour - fHourLastProcessed);
}

// @f4 0x140e33a70  game/ai/AIProcess.cpp:3214
struct Heap;
extern Heap MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(Heap *, unsigned *);
void *MemoryManager_Allocate(Heap *, size_t, unsigned, bool);

static inline void *allocate(size_t size) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

class TESFileArray;
struct TESForm {
  void **methods;
  TESFileArray* SourceFiles;
  unsigned iFormFlags;
  unsigned iFormID;
  unsigned short sInGameFormFlags;
  enum FormKind { ArmorForm = 29, WeaponForm = 43, AmmoForm = 44 };
  unsigned char cFormType;
  int type() const { return cFormType; }
};
struct TESObjectARMO : TESForm {
  char armorData[0x2a4 - sizeof(TESForm)];
  unsigned short rating;
};
struct TESObjectWEAP : TESForm {
  char weaponData[0x2cf - sizeof(TESForm)];
  enum Kind : signed char {
    None = -1,
    HandToHand,
    OneHandSword,
    OneHandDagger,
    OneHandAxe,
    OneHandMace,
    TwoHandSword,
    TwoHandAxe,
    Bow,
    Staff,
    Gun
  };
  Kind weaponType;
};

struct TESAmmo : TESForm {};
struct BGSInventoryItem {
  TESForm *pObject;
  void *spStackData;
  unsigned SumStackCounts();
};
enum PackageObjectType {
  Armor = 2,
  AnyWeapon = 11,
  Clothing = 16,
  Wearable = 17,
  MeleeWeapons = 19,
  RangedWeapons = 20
};
struct ObjectHandle {
  unsigned iBits;
  ObjectHandle &operator=(const ObjectHandle &other) {
    iBits = other.iBits;
    return *this;
  }
};
struct FoundItem {
  ObjectHandle hRef;
  TESForm *pObject;
  unsigned iamount, iWantValue;
  void *spExtra;
  int type;
  unsigned short flags;
  FoundItem() {
    spExtra = 0;
    hRef.iBits = 0;
    pObject = 0;
    flags = 0;
    type = -1;
    iamount = 0;
    iWantValue = INT_MAX;
  }
  static void *operator new(size_t n) { return allocate(n); }
};
struct FoundItemList {
  FoundItem *item;
  FoundItemList *next;
  FoundItemList(FoundItem *value) : item(value), next(0) {}
  static void *operator new(size_t n) { return allocate(n); }
};
struct InventoryQuery {
  FoundItemList *results;
  PackageObjectType category;
  ObjectHandle owner;
};
unsigned BuildMultiTargetObjectListFunctor_operator_call(InventoryQuery &query, BGSInventoryItem &arItem) {
  TESForm *object = arItem.pObject;
  if (object) {
    int eformType = arItem.pObject->type();
    TESObjectARMO *parmo =
        eformType == TESForm::ArmorForm ? static_cast<TESObjectARMO *>(object) : 0;
    TESObjectWEAP *pweap =
        eformType == TESForm::WeaponForm ? static_cast<TESObjectWEAP *>(object) : 0;
    TESAmmo *ammo =
        eformType == TESForm::AmmoForm ? static_cast<TESAmmo *>(object) : 0;
    bool bpasses = false;
    switch (query.category) {
    case AnyWeapon:
      bpasses = pweap != 0;
      break;
    case RangedWeapons:
      if (pweap) {
        switch (pweap->weaponType) {
        case TESObjectWEAP::Bow:
        case TESObjectWEAP::Staff:
        case TESObjectWEAP::Gun:
          bpasses = true;
          break;
        }
      }
      break;
    case MeleeWeapons:
      if (pweap && static_cast<unsigned>(pweap->weaponType + 1) <= 7u)
        bpasses = true;
      break;
    case Wearable:
      bpasses = ammo || parmo || pweap;
      break;
    case Armor:
      bpasses = parmo && static_cast<float>(parmo->rating) > 0.f;
      break;
    case Clothing:
      bpasses = parmo && static_cast<float>(parmo->rating) == 0.f;
      break;
    }
    if (bpasses) {
      FoundItem *pacquire = new FoundItem();
      pacquire->pObject = arItem.pObject;
      pacquire->iamount = arItem.SumStackCounts();
      pacquire->hRef = query.owner;
      pacquire->type = 2;
      FoundItemList &head = *query.results;
      if (head.item) {
        FoundItemList *node = new FoundItemList(head.item);
        node->next = head.next;
        head.next = node;
      }
      head.item = pacquire;
    }
  }
  return BSContainer::Continue;
}
