#include "Actor.h"
#include "BSScrapArray.h"
class Actor;
class BGSInventoryItem;
class BSReadWriteLock;
class TESContainer;
class TESForm;
class TESObjectREFR;
extern bool Actor_CanChildUseObject(Actor const *self, class TESObjectREFR *apObjectRef);
extern bool TESPackage_FormMatchesPackageObjectType(class TESForm *apForm, int aeType);
extern void TESObjectREFR_SetTargeted(TESObjectREFR *self, bool abVal);
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *self);
extern bool BGSInventoryItem_IsEquipped_uint(BGSInventoryItem const *self, unsigned int auiStackID);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *self);
extern class TESContainer *TESObjectREFR_HasContainer(TESObjectREFR const *self);
extern class BGSInventoryItem &BGSInventoryItem_GetScratchItem();

struct ReferenceQueries {
  void *beforeChild[126];
  bool (*IsChild)(const TESObjectREFR *);
  void *beforeDead[65];
  bool (*IsDead)(const TESObjectREFR *, bool);
  static const ReferenceQueries &of(const TESObjectREFR *ref) {
    return **reinterpret_cast<const ReferenceQueries *const *>(ref);
  }
};
class TESBoundObject : public TESForm {};
class BGSInventoryItem {
public:
  TESBoundObject *pObject;
  void *spStackData;
};
struct InventoryItems : BSTArrayHeapAllocator, BSTArrayBase {
  struct Iterator {
    BGSInventoryItem *current;
    Iterator(BGSInventoryItem *p) : current(p) {}
    BGSInventoryItem &operator*() const { return *current; }
    bool operator!=(const Iterator &other) const { return current != other.current; }
    void operator++() { ++current; }
  };
  bool empty() const { return size == 0; }
  Iterator begin() { return Iterator(empty() ? 0 : static_cast<BGSInventoryItem *>(data)); }
  Iterator end() { return Iterator(empty() ? 0 : static_cast<BGSInventoryItem *>(data) + size); }
};
class BGSInventoryList {
public:
  char eventSources[0x58];
  InventoryItems items;
  void *owner;
  BSReadWriteLock lock;
};
struct ReadGuard {
  BSReadWriteLock *lock;
  ReadGuard(BSReadWriteLock &l) : lock(&l) { BSReadWriteLock_LockForRead(lock); }
  ~ReadGuard() {
    if (lock)
      BSReadWriteLock_UnlockRead(lock);
  }
};
template <>
class BSTArray<TESObjectREFR *, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  unsigned Add(TESObjectREFR *const &item);
};
unsigned BSTArray<TESObjectREFR *, BSScrapArrayAllocator>::Add(TESObjectREFR *const &item) {
  BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
  unsigned index = AddUninitialized(allocator, capacity, sizeof(item));
  if (index != ~0u) {
    TESObjectREFR **slot = static_cast<TESObjectREFR **>(data) + index;
    if (slot)
      *slot = item;
  }
  return index;
}
struct LocationFilter {
  Actor *pActor;
  unsigned ePackageObjectType;
  BSTArray<TESObjectREFR *, BSScrapArrayAllocator> resultsA;
  TESBoundObject *pObjectForLocation;
};
struct InventoryFilter {
  LocationFilter *rResults;
  bool bShouldAdd;
  bool visit(BGSInventoryItem &item) {
    if (!BGSInventoryItem_IsEquipped_uint(&item, 0) && rResults->ePackageObjectType)
      TESPackage_FormMatchesPackageObjectType(item.pObject, rResults->ePackageObjectType);
    return bShouldAdd;
  }
};
struct ContainerVisitor {
  BGSInventoryItem &ritem;
  InventoryFilter &arFunctor;
};
extern void TESContainer_ForEachContainerObject_lambda_207bcdb4(TESContainer *, const ContainerVisitor &);
extern Actor *TESObjectREFR_pPlayerRefr;
inline bool refFlag(const TESForm *form, unsigned bit) { return ((form->iFormFlags >> bit) & 1) != 0; }
// src: PC_PDB_2019 0x140e31a80
bool EvaluateGenericLocation(TESObjectREFR *apRef, int64_t aiFilterData) throw() {

  if (aiFilterData) {
    LocationFilter *filter = reinterpret_cast<LocationFilter *>(aiFilterData);
    Actor *pActor = filter->pActor;
    if (!apRef || refFlag(apRef, 5) || refFlag(apRef, 14) || refFlag(apRef, 11))
      return false;
    if (ReferenceQueries::of(pActor).IsChild(pActor) && !Actor_CanChildUseObject(pActor, apRef))
      return false;
    if (!pActor->pCurrentProcess)
      return true;
    TESBoundObject *base = apRef->data.pObjectReference;
    unsigned erefid = base->cFormType;
    if (filter->ePackageObjectType && TESPackage_FormMatchesPackageObjectType(base, filter->ePackageObjectType)) {
      if (!ReferenceQueries::of(apRef).IsDead(apRef, false)) {
        TESObjectREFR_SetTargeted(apRef, true);
        filter->resultsA.Add(apRef);
      }
    } else if (filter->pObjectForLocation && filter->pObjectForLocation == apRef->data.pObjectReference) {
      if (!ReferenceQueries::of(apRef).IsDead(apRef, false)) {
        TESObjectREFR_SetTargeted(apRef, true);
        filter->resultsA.Add(apRef);
      }
    } else if (!filter->ePackageObjectType && !filter->pObjectForLocation) {
      TESObjectREFR_SetTargeted(apRef, true);
      filter->resultsA.Add(apRef);
    }
    Actor *refActor = apRef->cFormType == 65 ? static_cast<Actor *>(apRef) : 0;
    if ((refActor && apRef != TESObjectREFR_pPlayerRefr) || erefid == 31) {
      InventoryFilter evaluateInv = {filter, false};
      if (BGSInventoryList *list = apRef->pInventoryList) {
        ReadGuard guard(list->lock);
        for (BGSInventoryItem &item : list->items)
          if (evaluateInv.visit(item))
            break;
      } else if (TESContainer *container = TESObjectREFR_HasContainer(apRef)) {
        ContainerVisitor visitor = {BGSInventoryItem_GetScratchItem(), evaluateInv};
        TESContainer_ForEachContainerObject_lambda_207bcdb4(container, visitor);
      }
      if (evaluateInv.bShouldAdd) {
        TESObjectREFR_SetTargeted(apRef, true);
        filter->resultsA.Add(apRef);
      }
    }
    return false;
  }
  return true;
}
