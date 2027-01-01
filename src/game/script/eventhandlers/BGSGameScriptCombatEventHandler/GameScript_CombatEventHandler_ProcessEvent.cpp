#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>
#include <memory>
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "BSTSingletonSDM.h"
#include "BSScript_IVirtualMachine.h"
#include "MemoryManager.h"
#include "shared/AlwaysMatchFunctor.h"
#include "shared/ObjectPtr.h"
#include "types/ScrapHeap.h"
#include "types/BGSRefAlias.h"

extern __declspec(thread) unsigned etMemContextS;

class IAliasFunctor;
extern TESForm *TESForm_GetFormByNumericID(unsigned int aiSearchID);
extern bool TESObjectREFR_HasAlias(const TESObjectREFR *self);
// The direct ForEachAlias call passes the alias visitor as the second argument.
extern void TESObjectREFR_ForEachAlias(TESObjectREFR *self, IAliasFunctor *apFunctor);

extern char std_Func_impl_vftable_HitRegistrationList[];

namespace BSScript {
struct IObjectHandlePolicy {
public:
  virtual ~IObjectHandlePolicy();
  virtual void HandleIsType();
  virtual void GetHandleType();
  virtual void IsHandleLoaded();
  virtual void IsHandleObjectAvailable();
  virtual void ShouldAttemptToCleanHandle();
  virtual uint64_t EmptyHandle() const;
  virtual uint64_t GetHandleForObject(uint32_t auiTypeID, const void *apObject) const;
};
} // namespace BSScript
using BSScript::IObjectHandlePolicy;
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}
class IAliasFunctor {
public:
  virtual BSContainer::ForEachResult operator()(const BGSRefAlias &arRefAlias) = 0;
};
enum BSEventNotifyControl { kContinue = 0, kStop = 1 };

class TESHitEvent {
public:
  struct HitDataFields {
    char details[0xc4];
    unsigned uiFlags;
    char equipAndDamageData[0x18];
  } HitData;
  char hitEventReferences[0x20];
  bool bUsesHitData;
  TESObjectREFR *GetTarget() const;
  TESObjectREFR *GetCause() const;
  unsigned GetSourceFormID() const;
  unsigned GetProjectileFormID() const;
};
struct BGSRadiationDamageEvent;
struct TESMagicEffectApplyEvent;
namespace GameScript {
namespace Internal {
class HitRegistrationList;
}
}

struct HitEntry {
  uint64_t key;
  GameScript::Internal::HitRegistrationList *value;
  HitEntry *next;
};
extern void BSCRC32_GenerateCRC_uint64(unsigned &aiCRC, uint64_t auiData, unsigned aInitialValue);
struct HitTable;
extern bool BSTScatterTableKernel_ConditionalRemoveAt_HitRegistrationList(HitTable *self, HitEntry *apTable, unsigned auiHashValue,
                          const uint64_t &arKey, AlwaysMatchFunctor &arFunctor);
struct HitTable {
  unsigned policy, capacity, freeCount, lastFree;
  HitEntry *sentinel;
  void *allocator;
  HitEntry *entries;
  __forceinline HitEntry *Find(const uint64_t &key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, key, 0);
    HitEntry *found = 0;
    if (entries) {
      HitEntry *entry = entries + (hash & (capacity - 1));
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
    return found;
  }
  void Remove(const uint64_t &key) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, key, 0);
    AlwaysMatchFunctor always;
    BSTScatterTableKernel_ConditionalRemoveAt_HitRegistrationList(this, entries, hash, key, always);
  }
};
struct RegistrationMap {
  void *hashPolicy;
  HitTable table;
};

template <class T> class BSTThreadScrapSTLAllocator;
template <> class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  ~BSTThreadScrapSTLAllocator() {}
};

namespace GameScript {
class CombatEventHandler;
// The callback keeps the handler and target by value and borrows the hit details.
struct DispatchFunctor {
  CombatEventHandler *__this;
  TESObjectREFR *rtarget;
  TESObjectREFR *&pcause;
  TESForm *&psource;
  TESForm *&pprojectile;
  bool &bpowerHit, &bsneakHit, &bbashHit, &bhitBlocked;
  const TESHitEvent &arEvt;
};
class FuncBase {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void Delete_this(bool abDealloc);
};
struct FuncImplBase {
  char *vtable;
  FuncImplBase() { vtable = std_Func_impl_vftable_HitRegistrationList; }
};
struct FuncImpl : FuncImplBase {
  DispatchFunctor functor;
  BSTThreadScrapSTLAllocator<void> allocator;
  __forceinline FuncImpl(const DispatchFunctor &capture, const BSTThreadScrapSTLAllocator<void> &a)
      : functor(capture), allocator(a) {}
};
struct Function {
  char Functor__Space[0x18];
  FuncBase *Functor__Impl;
  __forceinline Function(const DispatchFunctor &capture) {
    void *mem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(FuncImpl), 8);
    Functor__Impl = reinterpret_cast<FuncBase *>(
        mem ? new (mem) FuncImpl(capture, BSTThreadScrapSTLAllocator<void>()) : 0);
  }
  ~Function() {
    if (Functor__Impl)
      Functor__Impl->Delete_this(Functor__Impl != reinterpret_cast<FuncBase *>(Functor__Space));
  }
};
template <class T> class DispatchAndClean : public IAliasFunctor {
public:
  __forceinline DispatchAndClean(IObjectHandlePolicy &arPolicy, RegistrationMap &arMap,
                                 const DispatchFunctor &capture)
      : HandlePolicy(&arPolicy), rMap(&arMap), Functor(capture) {}
  ~DispatchAndClean() {}
  virtual BSContainer::ForEachResult operator()(const BGSRefAlias &arRefAlias);
  IObjectHandlePolicy *HandlePolicy;
  RegistrationMap *rMap;
  Function Functor;
};
} // namespace GameScript

struct FilterTable {
  unsigned policy, capacity, freeCount, lastFree;
  unsigned size() const { return capacity - freeCount; }
  bool empty() const { return size() == 0; }
};
struct FilterSetPtr;
extern void BSTScatterTableKernel_NoOpFunctor_HitFilterSet(const ObjectPtr &, const FilterSetPtr &);
extern void BSTScatterTableBase_KillTable_HitFilterSet(FilterTable *self,
                          void (&aFunctor)(const ObjectPtr &, const FilterSetPtr &),
                          bool abFreeMemory);
namespace GameScript {
namespace Internal {
class HitRegistrationList {
public:
  long references;
  unsigned refCountPadding;
  void *hashPolicy;
  FilterTable registrations;
};
}
}

struct RegistrationPtr {
  GameScript::Internal::HitRegistrationList *ptr;
  RegistrationPtr() : ptr(0) {}
  ~RegistrationPtr() {
    if (ptr && !_InterlockedDecrement(&ptr->references)) {
      GameScript::Internal::HitRegistrationList *list = ptr;
      BSTScatterTableBase_KillTable_HitFilterSet(&list->registrations, BSTScatterTableKernel_NoOpFunctor_HitFilterSet, true);
      MemoryManager::Instance().Deallocate(list, false);
    }
  }
};

struct MemoryContextScope {
  unsigned previous;
  MemoryContextScope(unsigned category) : previous(etMemContextS) { etMemContextS = category; }
  ~MemoryContextScope() { etMemContextS = previous; }
};

namespace GameScript {
class CombatEventHandler
    : public BSTEventSink<TESHitEvent>,
      public BSTEventSink<TESMagicEffectApplyEvent>,
      public BSTEventSink<BGSRadiationDamageEvent>,
      public BSTSingletonSDM<CombatEventHandler, BSTSingletonSDMOpStaticBuffer> {
public:
  BSScript::IVirtualMachine *pVM;
  BSSpinLock HitLock;
  RegistrationMap HitEvents;
  // Event dispatch has no unwind path around the callback.
  virtual BSEventNotifyControl ProcessEvent(const TESHitEvent &arEvt,
                                            BSTEventSource<TESHitEvent> *__formal) throw();
};

}
extern const BSFixedString &TESHitEvent_GetMaterial(const TESHitEvent *);
struct DispatchHit {
  TESObjectREFR *&cause;
  TESForm *&source;
  TESForm *&projectile;
  bool &powerHit, &sneakHit, &bashHit, &hitBlocked;
  BSScript::IVirtualMachine *vm;
  TESObjectREFR *target;
  const BSFixedString &material;
  DispatchHit(TESObjectREFR *&aCause, TESForm *&aSource, TESForm *&aProjectile, bool &aPowerHit,
              bool &aSneakHit, bool &aBashHit, bool &aHitBlocked, BSScript::IVirtualMachine *aVM,
              TESObjectREFR *aTarget, const BSFixedString &aMaterial)
      : cause(aCause), source(aSource), projectile(aProjectile), powerHit(aPowerHit),
        sneakHit(aSneakHit), bashHit(aBashHit), hitBlocked(aHitBlocked), vm(aVM), target(aTarget),
        material(aMaterial) {}
};
extern void BSTScatterTableBase_ConditionalRemoveImpl_lambda_a355b9b4(FilterTable *, const DispatchHit &);
static inline void DispatchHits(FilterTable &table, BSScript::IVirtualMachine *vm,
                                TESObjectREFR *target, TESObjectREFR *cause, TESForm *source,
                                TESForm *projectile, bool powerHit, bool sneakHit, bool bashHit,
                                bool hitBlocked, const BSFixedString &material) {
  MemoryContextScope scope(0x12);
  BSTScatterTableBase_ConditionalRemoveImpl_lambda_a355b9b4(&table, DispatchHit(cause, source, projectile, powerHit, sneakHit, bashHit,
                                    hitBlocked, vm, target, material));
}

// The callback receives its capture first and the list handle second.
// @f4-second-body 0x1412f0af0
void BGSGameScriptCombatEventHandler_lambda_7afa60fa_operator_call(const GameScript::DispatchFunctor *self, const RegistrationPtr &apHitList) {
  GameScript::Internal::HitRegistrationList *list = apHitList.ptr;
  BSScript::IVirtualMachine *vm = self->__this->pVM;
  DispatchHits(list->registrations, vm, self->rtarget, self->pcause, self->psource, self->pprojectile,
               self->bpowerHit, self->bsneakHit, self->bbashHit, self->bhitBlocked,
               TESHitEvent_GetMaterial(&self->arEvt));
}

// The registration lookup takes the hit map, key and callback by reference.
// @f4-second-body 0x1412f8a00
void GameScript_GetFromMapCallAndClear_lambda_7afa60fa(RegistrationMap &arMap, const uint64_t &arKeyToFind,
                   const GameScript::DispatchFunctor &aFunctor) {
  RegistrationPtr pvalue;
  HitTable &table = arMap.table;
  HitEntry *found = table.Find(arKeyToFind);
  bool valid = found != 0;
  if (valid) {
    GameScript::Internal::HitRegistrationList *const &list = found->value;
    if (list) {
      auto *next = list;
      _InterlockedIncrement(&list->references);
      pvalue.ptr = next;
    }
  }
  if (valid) {
    bool remove = pvalue.ptr == 0;
    if (!remove) {
      BGSGameScriptCombatEventHandler_lambda_7afa60fa_operator_call(&aFunctor, pvalue);
      remove = pvalue.ptr->registrations.empty();
    }
    if (remove)
      table.Remove(arKeyToFind);
  }
}

namespace GameScript {
// src: PC_PDB_2019 0x1412eb7a0
BSEventNotifyControl
CombatEventHandler::ProcessEvent(const TESHitEvent &arEvt,
                                 BSTEventSource<TESHitEvent> *__formal) throw() {
  MemoryContextScope scope(0x12);
  TESObjectREFR *rtarget = arEvt.GetTarget();
  TESObjectREFR *pcause = arEvt.GetCause();
  TESForm *psource = 0;
  unsigned uisourceFormID = arEvt.GetSourceFormID();
  if (uisourceFormID) {
    psource = TESForm_GetFormByNumericID(uisourceFormID);
    if (psource) {
      unsigned etype = psource->cFormType;
      if (!(etype == 24 || etype == 25 || etype == 33 || etype == 43 || etype == 48 || etype == 90))
        psource = 0;
    }
  }
  TESForm *pprojectile = 0;
  unsigned uiprojectileFormID = arEvt.GetProjectileFormID();
  if (uiprojectileFormID) {
    TESForm *form = TESForm_GetFormByNumericID(uiprojectileFormID);
    if (form && form->cFormType == 51)
      pprojectile = form;
  }
  bool bpowerHit =
      arEvt.bUsesHitData && (static_cast<unsigned char>(arEvt.HitData.uiFlags >> 17) & 1);
  bool bsneakHit =
      arEvt.bUsesHitData && (static_cast<unsigned char>(arEvt.HitData.uiFlags >> 11) & 1);
  bool bbashHit = arEvt.bUsesHitData && (arEvt.HitData.uiFlags & 0x18000);
  bool bhitBlocked = arEvt.bUsesHitData && (arEvt.HitData.uiFlags & 3);
  IObjectHandlePolicy &policy = pVM->GetObjectHandlePolicy();
  uint64_t htargetHandle = policy.GetHandleForObject(rtarget->cFormType, rtarget);
  DispatchFunctor dispatchFunctor = {this,      rtarget,    pcause,   psource,     pprojectile,
                                     bpowerHit, bsneakHit, bbashHit, bhitBlocked, arEvt};
  BSAutoLock<BSSpinLock> lock(HitLock);
  GameScript_GetFromMapCallAndClear_lambda_7afa60fa(HitEvents, htargetHandle, dispatchFunctor);
  if (TESObjectREFR_HasAlias(rtarget)) {
    DispatchAndClean<Internal::HitRegistrationList> aliasFunctor(policy, HitEvents,
                                                                 dispatchFunctor);
    TESObjectREFR_ForEachAlias(rtarget, &aliasFunctor);
  }
  return kContinue;
}
} // namespace GameScript
