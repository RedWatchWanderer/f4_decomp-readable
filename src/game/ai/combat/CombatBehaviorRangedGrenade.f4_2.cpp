// Functions of game/ai/combat/CombatBehaviorRangedGrenade in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "NiPoint3.h"

// @f4 0x1408881d0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorGrenadeThrowAtGroup_Enter {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  NiPoint3A(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; }
};

class BGSEquipIndex {
public:
  unsigned uiIndex;
};

class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};

class TESForm {
public:
  virtual ~TESForm();
  char pad08[0x18];
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  operator T *() const { return ptr; }
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
};
class Actor : public TESObjectREFR {
public:
  bool IsStartingAttack(BGSEquipIndex aEquipIndex) const;
  bool CanThrow(BGSEquipIndex aEquipIndex) const;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle, NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
extern const NiPoint3 NiPoint3_UNIT_Z;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

class CombatState {
public:
  char state[0x22];
  bool bCanAttack;
};
class CombatGroup {
public:
  char state[0x18];
  unsigned uiTargetCount;
};
struct CombatController {
  char state[0x40];
  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  char state50[0x68 - 0x50];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() { return ActorSource(spCachedAttacker, ActorHandle(hAttacker)); }
  ActorSource Target() { return ActorSource(spCachedTarget, ActorHandle(hTarget)); }
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorStack {
  unsigned char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiSize;
};
struct BehaviorFrame {
  const void *node;
  unsigned stackOffset;
  unsigned state;
};
struct BehaviorFrames {
  CombatBehaviorStack stack;
  unsigned capacity;
  union {
    BehaviorFrame *heap;
    BehaviorFrame local[1];
  };
};
struct BehaviorCursor {
  BehaviorFrames *frames;
  unsigned index;
  unsigned depth;
};
class CombatBehaviorThread {
public:
  char stack[0x128];
  BehaviorCursor current;
  char pad[0x158 - 0x128 - sizeof(BehaviorCursor)];
  CombatBehaviorController *pController;
  void SetFailed(bool abFailed);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
static inline CombatController *CurrentController() { return CombatBehaviorController_pCurrentThread->pController->pCombatController; }
template <class T> class CombatBehaviorContext {
public:
  static T *GetContext() {
    BehaviorCursor current = CombatBehaviorController_pCurrentThread->current;
    BehaviorFrames *frames = current.frames;
    BehaviorFrame *entries = (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    return reinterpret_cast<T *>(frames->stack.pBuffer + entries[current.index].stackOffset);
  }
};

class CombatProjectileAimController {
public:
  virtual ~CombatProjectileAimController();
  virtual void Slot01();
  virtual void Slot02();
  virtual void Slot03();
  virtual void Slot04();
  virtual void Slot05();
  virtual void Slot06();
  virtual void Slot07();
  virtual void Slot08();
  virtual void Slot09();
  virtual bool CheckAim(float afArc);
  bool CheckRange();
  char state[0x78];
  NiPoint3 kTargetPoint;
  char aimState[0x18];
  float fAttackTime;
};

class CombatBehaviorContextGrenade : public CombatBehaviorContext<CombatBehaviorContextGrenade> {
public:
  void *pad00;
  CombatProjectileAimController *pAimController;
  char pad10[0x10];
  BGSEquipIndex EquipIndex;
  float fThrowChance;
  bool CheckShouldThrow() const;
  bool StartThrow();
  bool CheckThrowAim(float afArc) {
    CombatProjectileAimController *paim = pAimController;
    return !paim || paim->CheckAim(afArc);
  }
};

struct TargetLocation {
  NiPointer<TESObjectREFR> spTarget;
  NiPoint3 kLocation;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  __forceinline explicit BSTArray(unsigned auiReserveSize) {
    InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiReserveSize, sizeof(T));
  }
  __forceinline ~BSTArray() { clear(); }
  __forceinline void clear() {
    if (this->QBuffer()) {
      T *element = static_cast<T *>(this->QBuffer());
      if (size) {
        size_t remaining = size;
        do {
          element->~T();
          ++element;
        } while (--remaining);
      }
      this->Deallocate();
      size = 0;
    }
  }
  T *begin() {
    T *p = static_cast<T *>(this->QBuffer());
    if (!size)
      p = 0;
    return p;
  }
  T *end() {
    if (!size)
      return 0;
    return static_cast<T *>(this->QBuffer()) + size;
  }
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
template <class Array, class Functor> __forceinline void ForEach(Array &arArray, Functor aFunctor) {
  for (auto it = arArray.begin(), last = arArray.end(); it != last; ++it) {
    if (aFunctor(*it) == kStop)
      break;
  }
}
}

class Explosion {
public:
  static bool RunLOSPick(const Explosion *apExplosion, const NiPoint3A &arStart, TESObjectREFR *apTarget,
                         const NiPoint3A &arEnd, const NiPoint3A &arOffset, ObjectHandle ahIgnore);
};
class CombatUtilities {
public:
  static float CalculateDesiredAttackRange(Actor *apTarget, TESObjectREFR *apAttacker);
};

static inline bool IsBeyondRange(Actor *apTarget, Actor *apAttacker, float afRange) {
  return CombatUtilities::CalculateDesiredAttackRange(apTarget, apAttacker) > afRange;
}

struct CollectTargets {
  float &fattackTime;
  const NiPoint3 &kTargetPoint;
  CombatBehaviorContextGrenade *&pcontext;
  BSTArray<TargetLocation, BSScrapArrayAllocator> &targetLocationArray;
};
extern BSContainer::ForEachResult CombatGroup_ForEachTargetT_lambda_e926cdb3(const CombatGroup *apGroup, const CollectTargets &arFunctor,
                                                Actor *apIgnoreTarget);

struct CountVisibleTargets {
  const NiPoint3 &kTargetPoint;
  unsigned &uivalidTargetCount;
  const unsigned &uirequiredTargetCount;
  __forceinline BSContainer::ForEachResult operator()(TargetLocation &arLocation) const {
    if (Explosion::RunLOSPick(0, kTargetPoint, arLocation.spTarget, arLocation.kLocation,
                              NiPoint3_UNIT_Z, ObjectHandle(BSUntypedPointerHandle_21_5_hNull.value)))
      ++uivalidTargetCount;
    return uivalidTargetCount >= uirequiredTargetCount ? BSContainer::kStop : BSContainer::kContinue;
  }
};

extern unsigned iCombatRangedGrenadeThrowAtGroupTargetCountMin_uValue_str, iCombatRangedGrenadeThrowAtGroupTargetCountMax_uValue_str;
extern float fCombatRangedGrenadeThrowMinimumRange_uValue_str, fCombatRangedGrenadeThrowAtGroupMinExplosionRadius_uValue_str, fCombatRangedGrenadeProjectileFiringArc_uValue_str;
extern Actor *TESObjectREFR_pPlayerRefr;
extern BGSEquipIndex BGSEquipIndex_INVALID;

class CombatBehaviorGrenadeThrowAtGroup {
public:
  void Enter();
};

// src: PC_PDB_2019 0x1408881d0
void CombatBehaviorGrenadeThrowAtGroup::Enter() {
  bool bstarted = false;
  CombatGroup *pgroup = CurrentController()->pCombatGroup;
  CombatBehaviorContextGrenade *pcontext = CombatBehaviorContextGrenade::GetContext();
  if (pgroup->uiTargetCount >= iCombatRangedGrenadeThrowAtGroupTargetCountMin_uValue_str && !(fCombatRangedGrenadeThrowAtGroupMinExplosionRadius_uValue_str >= pcontext->fThrowChance)) {
    ActorRef spattacker(CurrentController()->Attacker());
    ActorRef sptarget(CurrentController()->Target());
    unsigned uirequiredTargetCount =
        sptarget.actor == TESObjectREFR_pPlayerRefr || IsBeyondRange(sptarget.actor, spattacker.actor, fCombatRangedGrenadeThrowMinimumRange_uValue_str) ? iCombatRangedGrenadeThrowAtGroupTargetCountMax_uValue_str : iCombatRangedGrenadeThrowAtGroupTargetCountMin_uValue_str;
    if (pgroup->uiTargetCount >= uirequiredTargetCount && !spattacker.actor->IsStartingAttack(BGSEquipIndex_INVALID) &&
        spattacker.actor->CanThrow(pcontext->EquipIndex) && pcontext->pAimController && pcontext->CheckShouldThrow() &&
        CurrentController()->pCombatState->bCanAttack &&
        (!pcontext->pAimController || pcontext->pAimController->CheckRange())) {
      const NiPoint3 &ktargetPoint = pcontext->pAimController->kTargetPoint;
      float fattackTime = pcontext->pAimController->fAttackTime;
      BSTArray<TargetLocation, BSScrapArrayAllocator> targetLocationArray(pgroup->uiTargetCount);
      CollectTargets collect = {fattackTime, ktargetPoint, pcontext, targetLocationArray};
      CombatGroup_ForEachTargetT_lambda_e926cdb3(pgroup, collect, sptarget.actor);
      const unsigned uiothersRequired = uirequiredTargetCount - 1;
      if (targetLocationArray.size >= uiothersRequired) {
        unsigned uivalidTargetCount = 0;
        CountVisibleTargets count = {ktargetPoint, uivalidTargetCount, uiothersRequired};
        BSContainer::ForEach(targetLocationArray, count);
        if (uivalidTargetCount >= uiothersRequired &&
            pcontext->CheckThrowAim(fCombatRangedGrenadeProjectileFiringArc_uValue_str))
          bstarted = pcontext->StartThrow();
      }
    }
  }
  if (!bstarted) {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    thread->SetFailed(true);
    thread->Ascend();
  }
}
}   // namespace ns_CombatBehaviorGrenadeThrowAtGroup_Enter
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
