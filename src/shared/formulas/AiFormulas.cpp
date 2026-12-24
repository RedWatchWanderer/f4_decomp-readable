// Functions of shared/formulas/AiFormulas in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "Setting.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"

// @f4 0x14065cbf0
namespace ns_AiFormulas_GetSpeechChallengeChance {
class PlayerCharacter : public Actor {};

enum CHARISMA_CHALLENGE_DIFFICULTY
{
    kEasy = 1,
    kMedium,
    kHard,
    kAlwaysSucceed,
    kEasyAlternate,
    kMediumAlternate,
    kHardAlternate
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    long DecRef() { return _InterlockedDecrement(&refCount); }

private:
    long refCount;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* object, TBO_InstanceData* data);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = instanceData;
        if (data && data->DecRef() == 0)
            delete data;
    }

private:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT { kModSpeechChallengeChance = 0x5f };
    static bool HandleEntryPoint(ENTRY_POINT entryPoint, Actor* actor, ...);
};

extern PlayerCharacter* pPlayer_2;
extern SettingT<GameSettingCollection> fAVDCharismaMultEasy; // fAVDCharismaMultEasy
extern SettingT<GameSettingCollection> fAVDCharismaBaseEasy; // fAVDCharismaBaseEasy
extern SettingT<GameSettingCollection> fAVDCharismaMultMedium; // fAVDCharismaMultMedium
extern SettingT<GameSettingCollection> fAVDCharismaBaseMedium; // fAVDCharismaBaseMedium
extern SettingT<GameSettingCollection> fAVDCharismaMultHard; // fAVDCharismaMultHard
extern SettingT<GameSettingCollection> fAVDCharismaBaseHard; // fAVDCharismaBaseHard
extern SettingT<GameSettingCollection> fAVDCharismaMin; // fAVDCharismaMin
extern SettingT<GameSettingCollection> fAVDCharismaMax; // fAVDCharismaMax

class AiFormulas
{
public:
    static float GetSpeechChallengeChance(float charisma, CHARISMA_CHALLENGE_DIFFICULTY challengeLevel,
                                          TESObjectREFR* target);
};

// src: PC_PDB_2019 0x14065cbf0
float AiFormulas::GetSpeechChallengeChance(float charisma, CHARISMA_CHALLENGE_DIFFICULTY challengeLevel,
                                            TESObjectREFR* target)
{
    float chance;
    switch (challengeLevel) {
    case kAlwaysSucceed:
        chance = 100.0f;
        break;
    case kEasy:
    case kEasyAlternate:
        chance = fAVDCharismaMultEasy.uValue.f * charisma + fAVDCharismaBaseEasy.uValue.f;
        break;
    case kMedium:
    case kMediumAlternate:
        chance = fAVDCharismaMultMedium.uValue.f * charisma + fAVDCharismaBaseMedium.uValue.f;
        break;
    case kHard:
    case kHardAlternate:
        chance = fAVDCharismaMultHard.uValue.f * charisma + fAVDCharismaBaseHard.uValue.f;
        break;
    default:
        goto useMinimum;
    }
    if (!(chance > fAVDCharismaMin.uValue.f)) {
    useMinimum:
        chance = fAVDCharismaMin.uValue.f;
    }
    if (chance >= fAVDCharismaMax.uValue.f)
        chance = fAVDCharismaMax.uValue.f;
    BGSObjectInstance instance(target, nullptr);
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModSpeechChallengeChance, pPlayer_2, &instance, &chance);
    return chance;
}
}   // namespace ns_AiFormulas_GetSpeechChallengeChance

// @f4 0x14065cdc0
namespace ns_AiFormulas_GetBarterValue {
extern const float real_3f800000;         // src: PDB 1.10.155  one
extern const float real_3dcccccd;         // src: PDB 1.10.155  tenth
extern float fBarterMax_uValue_str;               // src: PDB 1.10.155  fBarterMax
extern float fBarterMin_uValue_str;               // src: PDB 1.10.155  fBarterMin
extern float fBarterBuyMax_uValue_str;               // src: PDB 1.10.155  fBarterBuyMax
extern float fBarterSellMax_uValue_str;               // src: PDB 1.10.155  fBarterSellMax
extern unsigned __int64 pPlayer_2;    // src: PDB 1.10.155  pPlayer.m_pObject

class TESObjectREFR : public TESForm {};  // src: PDB 1.10.155
class Actor;

class TBO_InstanceData                    // src: PDB 1.10.155
{
public:
    void** vfptr;
    volatile long refCount;
};

class BSTSmartPointer                     // src: PDB 1.10.155
{
public:
    TBO_InstanceData* pPtr;

    ~BSTSmartPointer()
    {
        TBO_InstanceData* p = pPtr;
        if (p != nullptr && _InterlockedDecrement(&p->refCount) == 0)
            reinterpret_cast<void(__fastcall*)(TBO_InstanceData*, __int64)>(p->vfptr[0])(p, 1);
    }
};

class BGSObjectInstance                   // src: PDB 1.10.155
{
public:
    BGSObjectInstance(TESForm* pObject, TBO_InstanceData* pInstanceData); // src: PC_PDB_2019 0x1402f7b50

    TESForm* pObject;
    BSTSmartPointer spInstanceData;
};

class BGSEntryPoint                       // src: PDB 1.10.155
{
public:
    enum ENTRY_POINT
    {
        eBarterBuy = 8,                   // src: reasoned
        eBarterSell = 60,                 // src: reasoned
    };
    static bool HandleEntryPoint(ENTRY_POINT eEntryPoint, Actor* pActor, ...); // src: PC_PDB_2019 0x140560d00
};

class AiFormulas                          // src: PDB 1.10.155
{
public:
    static float GetBarterValue(float afBaseValue, float afCharisma, bool abSelling, TESObjectREFR* apRefTarget); // src: PC_PDB_2019 0x14065cdc0
};

float AiFormulas::GetBarterValue(float afBaseValue, float afCharisma, bool abSelling, TESObjectREFR* apRefTarget)
{
    float fPriceFactor;
    if (abSelling)
    {
        fPriceFactor = real_3f800000 / (fBarterMax_uValue_str - (fBarterMax_uValue_str - fBarterMin_uValue_str) * afCharisma * real_3dcccccd);
        fPriceFactor = (fPriceFactor >= 0.0f)
            ? ((fPriceFactor > real_3f800000) ? real_3f800000 : fPriceFactor)
            : real_3f800000;
    }
    else
    {
        fPriceFactor = fBarterMax_uValue_str - (fBarterMax_uValue_str - fBarterMin_uValue_str) * afCharisma * real_3dcccccd;
        fPriceFactor = (fPriceFactor >= real_3f800000) ? fPriceFactor : real_3f800000;
    }

    float fNewPrice = fPriceFactor * afBaseValue;
    BGSObjectInstance instance(apRefTarget, nullptr);
    BGSEntryPoint::HandleEntryPoint(
        abSelling ? BGSEntryPoint::eBarterSell : BGSEntryPoint::eBarterBuy,
        reinterpret_cast<Actor*>(pPlayer_2), &instance, &fNewPrice);

    float fResult = fNewPrice;
    float fRatio = fNewPrice / afBaseValue;
    float fLimit;
    if (abSelling)
    {
        fLimit = fBarterSellMax_uValue_str;
        if (!(fRatio > fLimit))
            goto done;
    }
    else
    {
        fLimit = fBarterBuyMax_uValue_str;
        if (fRatio >= fLimit)
            goto done;
    }
    fResult = fLimit * afBaseValue;
    fNewPrice = fResult;
done:
    return fResult;
}
}   // namespace ns_AiFormulas_GetBarterValue

// @f4 0x14065d050
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_AiFormulas_GetFollowRadiusFudgeForMultipleFollowers {
class Actor;
class BSHandleRefObject : public NiRefObject {
public:
  virtual void DeleteThis() throw();
  void Release() throw() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class ExtraDataList;
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  float w;
  __m128 Packed() const { return _mm_load_ps(&x); }
  NiPoint3A operator-(const NiPoint3A &other) const {
    NiPoint3A result;
    _mm_store_ps(&result.x, _mm_sub_ps(Packed(), other.Packed()));
    return result;
  }
  float SqrLength() const {
    __m128 sq = _mm_mul_ps(Packed(), Packed());
    __m128 yz = _mm_shuffle_ps(sq, sq, 0x99);
    sq = _mm_add_ss(sq, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    return _mm_cvtss_f32(_mm_add_ss(sq, yz));
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceComponents[0x90];
  NiPoint3A Angle, Location;
  TESBoundObject *pObjectReference;
  char referenceAlignment[8];
  void *pLoadedData, *pInventoryList;
  ExtraDataList *spExtraList;
};
class Actor : public TESObjectREFR {
public:
  float GetRadius() const;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &rhs) throw() { value = rhs.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
class HandleManager;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {

        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
  unsigned writer, count;
};
template <class T> struct ReadLockPolicy {
  static void Lock(T &lock) { lock.LockForRead(); }
  static void Unlock(T &lock) { lock.UnlockRead(); }
};
class ExtraFollower {
public:
  struct FollowerInfo {
    ActorHandle hActor;
    float fIntendedFollowDistance;
  };
  char extraData[0x18];
  struct Followers : BSTArrayHeapAllocator, BSTArrayBase {
    FollowerInfo &operator[](unsigned i) const {
      return static_cast<FollowerInfo *>(data)[i];
    }
  } ActorFollowerArray;
};
class ExtraDataList {
public:
  char extraData[0x20];
  BSReadWriteLock ExtraRWLock;
};
struct FollowerDist {
  Actor *pActor;
  float fActualDistSqr, fPackDesiredDist, fActorRadius;
};
struct FollowerDistArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
  FollowerDistArrayScrap(unsigned count) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    size = 0;
    if (InitialReserve(functor, count, sizeof(FollowerDist)) && count)
      size = count;
  }
  ~FollowerDistArrayScrap() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  FollowerDist &operator[](unsigned i) {
    return static_cast<FollowerDist *>(data)[i];
  }
  bool SetSize(unsigned);
};
extern ExtraFollower *ExtraDataList_GetFollowerExtra(ExtraDataList *);
struct ArrayQuickSortFunctor {};
extern unsigned ArrayPartitionRecursive_FollowerDist(FollowerDistArrayScrap &,
                              const ArrayQuickSortFunctor &, unsigned,
                              unsigned);
extern void ArrayQuickSortRecursive_FollowerDist(FollowerDistArrayScrap &,
                          const ArrayQuickSortFunctor &, unsigned, unsigned);
extern float fFollowSpaceBetweenFollowers_uValue_str;
class AiFormulas {
public:
  static float GetFollowRadiusFudgeForMultipleFollowers(Actor *, Actor *);
};
// src: PC_PDB_2019 0x14065d050
float AiFormulas::GetFollowRadiusFudgeForMultipleFollowers(
    Actor *apActor, Actor *apFollowTarget) {
  float fudge = 0.0f;
  if (apFollowTarget) {
    BSAutoLock<BSReadWriteLock, ReadLockPolicy> lock(
        apFollowTarget->spExtraList->ExtraRWLock);
    ExtraFollower *extra = ExtraDataList_GetFollowerExtra(apFollowTarget->spExtraList);
    if (extra) {
      unsigned count = extra->ActorFollowerArray.size;
      if (count > 1) {
        FollowerDistArrayScrap followerDists(count);
        unsigned read = 0;
        for (unsigned used = 0; used < count;) {
          const ExtraFollower::FollowerInfo &info =
              extra->ActorFollowerArray[read];
          NiPointer<Actor> spfollower;
          BSPointerHandleManagerInterface<
              Actor, HandleManager>::GetSmartPointer(info.hActor, spfollower);
          if (spfollower.ptr) {
            FollowerDist &dist = followerDists[used];
            dist.pActor = spfollower.ptr;
            dist.fActualDistSqr =
                (apFollowTarget->Location - spfollower.ptr->Location)
                    .SqrLength();
            dist.fPackDesiredDist = info.fIntendedFollowDistance;
            dist.fActorRadius = spfollower.ptr->GetRadius();
            ++used;
          } else
            --count;
          ++read;
        }
        followerDists.SetSize(count);
        const ArrayQuickSortFunctor compare = {};
        if (followerDists.size > 1) {
          unsigned high = followerDists.size - 1;
          if (high) {
            unsigned pivot = ArrayPartitionRecursive_FollowerDist(followerDists, compare, 0, high);
            if (pivot)
              ArrayQuickSortRecursive_FollowerDist(followerDists, compare, 0, pivot - 1);
            if (pivot < followerDists.size - 1)
              ArrayQuickSortRecursive_FollowerDist(followerDists, compare, pivot + 1, high);
          }
        }
        float distance = 0;
        unsigned i = 0;
        if (count) {
          FollowerDist *current =
              static_cast<FollowerDist *>(followerDists.data);
          do {
            FollowerDist &entry = *current;
            if (i)
              distance += followerDists[i - 1].fActorRadius +
                          entry.fActorRadius + fFollowSpaceBetweenFollowers_uValue_str;
            distance = distance > entry.fPackDesiredDist
                           ? distance
                           : entry.fPackDesiredDist;
            if (entry.pActor == apActor) {
              fudge = distance - entry.fPackDesiredDist;
              break;
            }
            ++current;
          } while (++i < count);
        }
      }
    }
  }
  return fudge;
}
}   // namespace ns_AiFormulas_GetFollowRadiusFudgeForMultipleFollowers
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1429dc2c0
namespace ns_init_fAIAcquireObjectDistance {
// src: PC_PDB_2019 0x1429dc2c0: fAIAcquireObjectDistance. One definition, two functions: its dynamic initializer 0x1429dc2c0 and its atexit
// destructor 0x142b71bd0.
SettingT<GameSettingCollection> fAIAcquireObjectDistance("fAIAcquireObjectDistance", 4000.0f);
}   // namespace ns_init_fAIAcquireObjectDistance

// @f4 0x1429dc330
namespace ns_init_fAIActivateHeight {
// src: PC_PDB_2019 0x1429dc330: fAIActivateHeight. One definition, two functions: its dynamic initializer 0x1429dc330 and its atexit
// destructor 0x142b71c10.
SettingT<GameSettingCollection> fAIActivateHeight("fAIActivateHeight", 200.0f);
}   // namespace ns_init_fAIActivateHeight

// @f4 0x1429dc3a0
namespace ns_init_fAIActivateReach {
// src: PC_PDB_2019 0x1429dc3a0: fAIActivateReach. One definition, two functions: its dynamic initializer 0x1429dc3a0 and its atexit
// destructor 0x142b71c50.
SettingT<GameSettingCollection> fAIActivateReach("fAIActivateReach", 300.0f);
}   // namespace ns_init_fAIActivateReach

// @f4 0x1429dc410
namespace ns_init_fAIActorPackTargetHeadTrackMod {
// src: PC_PDB_2019 0x1429dc410: fAIActorPackTargetHeadTrackMod. One definition, two functions: its dynamic initializer 0x1429dc410 and its atexit
// destructor 0x142b71c90.
SettingT<GameSettingCollection> fAIActorPackTargetHeadTrackMod("fAIActorPackTargetHeadTrackMod", 2.0f);
}   // namespace ns_init_fAIActorPackTargetHeadTrackMod

// @f4 0x1429dc480
namespace ns_init_fAIAimBlockedHalfCircleRadius {
// src: PC_PDB_2019 0x1429dc480: fAIAimBlockedHalfCircleRadius. One definition, two functions: its dynamic initializer 0x1429dc480 and its atexit
// destructor 0x142b71cd0.
SettingT<GameSettingCollection> fAIAimBlockedHalfCircleRadius("fAIAimBlockedHalfCircleRadius", 250.0f);
}   // namespace ns_init_fAIAimBlockedHalfCircleRadius

// @f4 0x1429dc4f0
namespace ns_init_fAIAimBlockedToleranceDegrees {
// src: PC_PDB_2019 0x1429dc4f0: fAIAimBlockedToleranceDegrees. One definition, two functions: its dynamic initializer 0x1429dc4f0 and its atexit
// destructor 0x142b71d10.
SettingT<GameSettingCollection> fAIAimBlockedToleranceDegrees("fAIAimBlockedToleranceDegrees", 10.0f);
}   // namespace ns_init_fAIAimBlockedToleranceDegrees

// @f4 0x1429dc640
namespace ns_init_fAIButtonDelayOnInterrupt {
// src: PC_PDB_2019 0x1429dc640: fAIButtonDelayOnInterrupt. One definition, two functions: its dynamic initializer 0x1429dc640 and its atexit
// destructor 0x142b71dd0.
SettingT<GameSettingCollection> fAIButtonDelayOnInterrupt("fAIButtonDelayOnInterrupt", 0.08f);
}   // namespace ns_init_fAIButtonDelayOnInterrupt

// @f4 0x1429dc6b0
namespace ns_init_fAICallCommandDistance {
// src: PC_PDB_2019 0x1429dc6b0: fAICallCommandDistance. One definition, two functions: its dynamic initializer 0x1429dc6b0 and its atexit
// destructor 0x142b71e10.
SettingT<GameSettingCollection> fAICallCommandDistance("fAICallCommandDistance", 1500.0f);
}   // namespace ns_init_fAICallCommandDistance

// @f4 0x1429dc720
namespace ns_init_fAICanInterruptGreetingTimer {
// src: PC_PDB_2019 0x1429dc720: fAICanInterruptGreetingTimer. One definition, two functions: its dynamic initializer 0x1429dc720 and its atexit
// destructor 0x142b71e50.
SettingT<GameSettingCollection> fAICanInterruptGreetingTimer("fAICanInterruptGreetingTimer", 2.0f);
}   // namespace ns_init_fAICanInterruptGreetingTimer

// @f4 0x1429dc790
namespace ns_init_fAICommentTimeWindow {
// src: PC_PDB_2019 0x1429dc790: fAICommentTimeWindow. One definition, two functions: its dynamic initializer 0x1429dc790 and its atexit
// destructor 0x142b71e90.
SettingT<GameSettingCollection> fAICommentTimeWindow("fAICommentTimeWindow", 1.0f);
}   // namespace ns_init_fAICommentTimeWindow

// @f4 0x1429dc800
namespace ns_init_fAICommentWaitingForPlayerInput {
// src: PC_PDB_2019 0x1429dc800: fAICommentWaitingForPlayerInput. One definition, two functions: its dynamic initializer 0x1429dc800 and its atexit
// destructor 0x142b71ed0.
SettingT<GameSettingCollection> fAICommentWaitingForPlayerInput("fAICommentWaitingForPlayerInput", 10.0f);
}   // namespace ns_init_fAICommentWaitingForPlayerInput

// @f4 0x1429dc870
namespace ns_init_fAIConversationExploreTime {
// src: PC_PDB_2019 0x1429dc870: fAIConversationExploreTime. One definition, two functions: its dynamic initializer 0x1429dc870 and its atexit
// destructor 0x142b71f10.
SettingT<GameSettingCollection> fAIConversationExploreTime("fAIConversationExploreTime", 0.25f);
}   // namespace ns_init_fAIConversationExploreTime

// @f4 0x1429dc950
namespace ns_init_fAIDelayShowDialogueMenuonFocus {
// src: PC_PDB_2019 0x1429dc950: fAIDelayShowDialogueMenuonFocus. One definition, two functions: its dynamic initializer 0x1429dc950 and its atexit
// destructor 0x142b71f90.
SettingT<GameSettingCollection> fAIDelayShowDialogueMenuonFocus("fAIDelayShowDialogueMenuonFocus", 1.0f);
}   // namespace ns_init_fAIDelayShowDialogueMenuonFocus

// @f4 0x1429dc9c0
namespace ns_init_fAIDialogueDistance {
// src: PC_PDB_2019 0x1429dc9c0: fAIDialogueDistance. One definition, two functions: its dynamic initializer 0x1429dc9c0 and its atexit
// destructor 0x142b71fd0.
SettingT<GameSettingCollection> fAIDialogueDistance("fAIDialogueDistance", 170.0f);
}   // namespace ns_init_fAIDialogueDistance

// @f4 0x1429dca30
namespace ns_init_fAIDialogueGunDownTimer {
// src: PC_PDB_2019 0x1429dca30: fAIDialogueGunDownTimer. One definition, two functions: its dynamic initializer 0x1429dca30 and its atexit
// destructor 0x142b72010.
SettingT<GameSettingCollection> fAIDialogueGunDownTimer("fAIDialogueGunDownTimer", 0.5f);
}   // namespace ns_init_fAIDialogueGunDownTimer

// @f4 0x1429dcaa0
namespace ns_init_fAIDistanceRadiusForceToMinLocation {
// src: PC_PDB_2019 0x1429dcaa0: fAIDistanceRadiusForceToMinLocation. One definition, two functions: its dynamic initializer 0x1429dcaa0 and its atexit
// destructor 0x142b72050.
SettingT<GameSettingCollection> fAIDistanceRadiusForceToMinLocation("fAIDistanceRadiusForceToMinLocation", 25.0f);
}   // namespace ns_init_fAIDistanceRadiusForceToMinLocation

// @f4 0x1429dcb10
namespace ns_init_fAIDistanceRadiusMinLocation {
// src: PC_PDB_2019 0x1429dcb10: fAIDistanceRadiusMinLocation. One definition, two functions: its dynamic initializer 0x1429dcb10 and its atexit
// destructor 0x142b72090.
SettingT<GameSettingCollection> fAIDistanceRadiusMinLocation("fAIDistanceRadiusMinLocation", 100.0f);
}   // namespace ns_init_fAIDistanceRadiusMinLocation

// @f4 0x1429dcb80
namespace ns_init_fAIDistanceTeammateDrawWeapon {
// src: PC_PDB_2019 0x1429dcb80: fAIDistanceTeammateDrawWeapon. One definition, two functions: its dynamic initializer 0x1429dcb80 and its atexit
// destructor 0x142b720d0.
SettingT<GameSettingCollection> fAIDistanceTeammateDrawWeapon("fAIDistanceTeammateDrawWeapon", 2000.0f);
}   // namespace ns_init_fAIDistanceTeammateDrawWeapon

// @f4 0x1429dcbf0
namespace ns_init_fAIEnergyLevelBase {
// src: PC_PDB_2019 0x1429dcbf0: fAIEnergyLevelBase. One definition, two functions: its dynamic initializer 0x1429dcbf0 and its atexit
// destructor 0x142b72110.
SettingT<GameSettingCollection> fAIEnergyLevelBase("fAIEnergyLevelBase", 0.0f);
}   // namespace ns_init_fAIEnergyLevelBase

// @f4 0x1429dcc60
namespace ns_init_fAIEnergyLevelMult {
// src: PC_PDB_2019 0x1429dcc60: fAIEnergyLevelMult. One definition, two functions: its dynamic initializer 0x1429dcc60 and its atexit
// destructor 0x142b72150.
SettingT<GameSettingCollection> fAIEnergyLevelMult("fAIEngergyLevelMult", 1.0f);
}   // namespace ns_init_fAIEnergyLevelMult

// @f4 0x1429dccd0
namespace ns_init_fAIEscortFastTravelMaxDistFromPath {
// src: PC_PDB_2019 0x1429dccd0: fAIEscortFastTravelMaxDistFromPath. One definition, two functions: its dynamic initializer 0x1429dccd0 and its atexit
// destructor 0x142b72190.
SettingT<GameSettingCollection> fAIEscortFastTravelMaxDistFromPath("fAIEscortFastTravelMaxDistFromPath", 5000.0f);
}   // namespace ns_init_fAIEscortFastTravelMaxDistFromPath

// @f4 0x1429dcd40
namespace ns_init_fAIEscortHysteresisWidth {
// src: PC_PDB_2019 0x1429dcd40: fAIEscortHysteresisWidth. One definition, two functions: its dynamic initializer 0x1429dcd40 and its atexit
// destructor 0x142b721d0.
SettingT<GameSettingCollection> fAIEscortHysteresisWidth("fAIEscortHysteresisWidth", 50.0f);
}   // namespace ns_init_fAIEscortHysteresisWidth

// @f4 0x1429dcdb0
namespace ns_init_fAIEscortStartStopDelayTime {
// src: PC_PDB_2019 0x1429dcdb0: fAIEscortStartStopDelayTime. One definition, two functions: its dynamic initializer 0x1429dcdb0 and its atexit
// destructor 0x142b72210.
SettingT<GameSettingCollection> fAIEscortStartStopDelayTime("fAIEscortStartStopDelayTime", 1.0f);
}   // namespace ns_init_fAIEscortStartStopDelayTime

// @f4 0x1429dce20
namespace ns_init_fAIEscortWaitDistanceExterior {
// src: PC_PDB_2019 0x1429dce20: fAIEscortWaitDistanceExterior. One definition, two functions: its dynamic initializer 0x1429dce20 and its atexit
// destructor 0x142b72250.
SettingT<GameSettingCollection> fAIEscortWaitDistanceExterior("fAIEscortWaitDistanceExterior", 2.0f);
}   // namespace ns_init_fAIEscortWaitDistanceExterior

// @f4 0x1429dce90
namespace ns_init_fAIEscortWaitDistanceInterior {
// src: PC_PDB_2019 0x1429dce90: fAIEscortWaitDistanceInterior. One definition, two functions: its dynamic initializer 0x1429dce90 and its atexit
// destructor 0x142b72290.
SettingT<GameSettingCollection> fAIEscortWaitDistanceInterior("fAIEscortWaitDistanceInterior", 512.0f);
}   // namespace ns_init_fAIEscortWaitDistanceInterior

// @f4 0x1429dcf00
namespace ns_init_fAIExclusiveGreetingTimer {
// src: PC_PDB_2019 0x1429dcf00: fAIExclusiveGreetingTimer. One definition, two functions: its dynamic initializer 0x1429dcf00 and its atexit
// destructor 0x142b722d0.
SettingT<GameSettingCollection> fAIExclusiveGreetingTimer("fAIExclusiveGreetingTimer", 2.0f);
}   // namespace ns_init_fAIExclusiveGreetingTimer

// @f4 0x1429dcf70
namespace ns_init_fAIExteriorSpectatorDetection {
// src: PC_PDB_2019 0x1429dcf70: fAIExteriorSpectatorDetection. One definition, two functions: its dynamic initializer 0x1429dcf70 and its atexit
// destructor 0x142b72310.
SettingT<GameSettingCollection> fAIExteriorSpectatorDetection("fAIExteriorSpectatorDetection", 1000.0f);
}   // namespace ns_init_fAIExteriorSpectatorDetection

// @f4 0x1429dcfe0
namespace ns_init_fAIExteriorSpectatorDistance {
// src: PC_PDB_2019 0x1429dcfe0: fAIExteriorSpectatorDistance. One definition, two functions: its dynamic initializer 0x1429dcfe0 and its atexit
// destructor 0x142b72350.
SettingT<GameSettingCollection> fAIExteriorSpectatorDistance("fAIExteriorSpectatorDistance", 450.0f);
}   // namespace ns_init_fAIExteriorSpectatorDistance

// @f4 0x1429dd050
namespace ns_init_fAIFindBedChairsDistance {
// src: PC_PDB_2019 0x1429dd050: fAIFindBedChairsDistance. One definition, two functions: its dynamic initializer 0x1429dd050 and its atexit
// destructor 0x142b72390.
SettingT<GameSettingCollection> fAIFindBedChairsDistance("fAIFindBedChairsDistance", 8000.0f);
}   // namespace ns_init_fAIFindBedChairsDistance

// @f4 0x1429dd0c0
namespace ns_init_fAIForceGreetingTimer {
// src: PC_PDB_2019 0x1429dd0c0: fAIForceGreetingTimer. One definition, two functions: its dynamic initializer 0x1429dd0c0 and its atexit
// destructor 0x142b723d0.
SettingT<GameSettingCollection> fAIForceGreetingTimer("fAIForceGreetingTimer", 3.0f);
}   // namespace ns_init_fAIForceGreetingTimer

// @f4 0x1429dd1a0
namespace ns_init_fAIGreetingTimer {
// src: PC_PDB_2019 0x1429dd1a0: fAIGreetingTimer. One definition, two functions: its dynamic initializer 0x1429dd1a0 and its atexit
// destructor 0x142b72450.
SettingT<GameSettingCollection> fAIGreetingTimer("fAIGreetingTimer", 20.0f);
}   // namespace ns_init_fAIGreetingTimer

// @f4 0x1429dd210
namespace ns_init_fAIHeadTrackDialogueOffsetRandomValue {
// src: PC_PDB_2019 0x1429dd210: fAIHeadTrackDialogueOffsetRandomValue. One definition, two functions: its dynamic initializer 0x1429dd210 and its atexit
// destructor 0x142b72490.
SettingT<GameSettingCollection> fAIHeadTrackDialogueOffsetRandomValue("fAIHeadTrackDialogueOffsetRandomValue", 30.0f);
}   // namespace ns_init_fAIHeadTrackDialogueOffsetRandomValue

// @f4 0x1429dd280
namespace ns_init_fAIHeadTrackDialoguePickNewOffsetTimer {
// src: PC_PDB_2019 0x1429dd280: fAIHeadTrackDialoguePickNewOffsetTimer. One definition, two functions: its dynamic initializer 0x1429dd280 and its atexit
// destructor 0x142b724d0.
SettingT<GameSettingCollection> fAIHeadTrackDialoguePickNewOffsetTimer("fAIHeadTrackDialoguePickNewOffsetTimer", 5.0f);
}   // namespace ns_init_fAIHeadTrackDialoguePickNewOffsetTimer

// @f4 0x1429dd2f0
namespace ns_init_fAIHeadTrackDialogueResetPositionTimer {
// src: PC_PDB_2019 0x1429dd2f0: fAIHeadTrackDialogueResetPositionTimer. One definition, two functions: its dynamic initializer 0x1429dd2f0 and its atexit
// destructor 0x142b72510.
SettingT<GameSettingCollection> fAIHeadTrackDialogueResetPositionTimer("fAIHeadTrackDialogueResetPositionTimer", 10.0f);
}   // namespace ns_init_fAIHeadTrackDialogueResetPositionTimer

// @f4 0x1429dd360
namespace ns_init_fAIHeadTrackDialogueStayInOffsetMax {
// src: PC_PDB_2019 0x1429dd360: fAIHeadTrackDialogueStayInOffsetMax. One definition, two functions: its dynamic initializer 0x1429dd360 and its atexit
// destructor 0x142b72550.
SettingT<GameSettingCollection> fAIHeadTrackDialogueStayInOffsetMax("fAIHeadTrackDialogueStayInOffsetMax", 4.0f);
}   // namespace ns_init_fAIHeadTrackDialogueStayInOffsetMax

// @f4 0x1429dd3d0
namespace ns_init_fAIHeadTrackDialogueStayInOffsetMin {
// src: PC_PDB_2019 0x1429dd3d0: fAIHeadTrackDialogueStayInOffsetMin. One definition, two functions: its dynamic initializer 0x1429dd3d0 and its atexit
// destructor 0x142b72590.
SettingT<GameSettingCollection> fAIHeadTrackDialogueStayInOffsetMin("fAIHeadTrackDialogueStayInOffsetMin", 1.0f);
}   // namespace ns_init_fAIHeadTrackDialogueStayInOffsetMin

// @f4 0x1429dd440
namespace ns_init_fAIHeadTrackOffsetRandomValueMax {
// src: PC_PDB_2019 0x1429dd440: fAIHeadTrackOffsetRandomValueMax. One definition, two functions: its dynamic initializer 0x1429dd440 and its atexit
// destructor 0x142b725d0.
SettingT<GameSettingCollection> fAIHeadTrackOffsetRandomValueMax("fAIHeadTrackOffsetRandomValueMax", 60.0f);
}   // namespace ns_init_fAIHeadTrackOffsetRandomValueMax

// @f4 0x1429dd4b0
namespace ns_init_fAIHeadTrackOffsetRandomValueMin {
// src: PC_PDB_2019 0x1429dd4b0: fAIHeadTrackOffsetRandomValueMin. One definition, two functions: its dynamic initializer 0x1429dd4b0 and its atexit
// destructor 0x142b72610.
SettingT<GameSettingCollection> fAIHeadTrackOffsetRandomValueMin("fAIHeadTrackOffsetRandomValueMin", 30.0f);
}   // namespace ns_init_fAIHeadTrackOffsetRandomValueMin

// @f4 0x1429dd520
namespace ns_init_fAIHeadTrackPickNewOffsetTimer {
// src: PC_PDB_2019 0x1429dd520: fAIHeadTrackPickNewOffsetTimer. One definition, two functions: its dynamic initializer 0x1429dd520 and its atexit
// destructor 0x142b72650.
SettingT<GameSettingCollection> fAIHeadTrackPickNewOffsetTimer("fAIHeadTrackPickNewOffsetTimer", 2.0f);
}   // namespace ns_init_fAIHeadTrackPickNewOffsetTimer

// @f4 0x1429dd590
namespace ns_init_fAIHeadTrackResetPositionTimer {
// src: PC_PDB_2019 0x1429dd590: fAIHeadTrackResetPositionTimer. One definition, two functions: its dynamic initializer 0x1429dd590 and its atexit
// destructor 0x142b72690.
SettingT<GameSettingCollection> fAIHeadTrackResetPositionTimer("fAIHeadTrackResetPositionTimer", 10.0f);
}   // namespace ns_init_fAIHeadTrackResetPositionTimer

// @f4 0x1429dd670
namespace ns_init_fAIHeadTrackStayInOffsetMin {
// src: PC_PDB_2019 0x1429dd670: fAIHeadTrackStayInOffsetMin. One definition, two functions: its dynamic initializer 0x1429dd670 and its atexit
// destructor 0x142b72710.
SettingT<GameSettingCollection> fAIHeadTrackStayInOffsetMin("fAIHeadTrackStayInOffsetMin", 3.0f);
}   // namespace ns_init_fAIHeadTrackStayInOffsetMin

// @f4 0x1429dd6e0
namespace ns_init_fAIHelloTimer {
// src: PC_PDB_2019 0x1429dd6e0: fAIHelloTimer. One definition, two functions: its dynamic initializer 0x1429dd6e0 and its atexit
// destructor 0x142b72750.
SettingT<GameSettingCollection> fAIHelloTimer("fAIHelloTimer", 5.0f);
}   // namespace ns_init_fAIHelloTimer

// @f4 0x1429dd750
namespace ns_init_fAIHoldDefaultHeadTrackTimer {
// src: PC_PDB_2019 0x1429dd750: fAIHoldDefaultHeadTrackTimer. One definition, two functions: its dynamic initializer 0x1429dd750 and its atexit
// destructor 0x142b72790.
SettingT<GameSettingCollection> fAIHoldDefaultHeadTrackTimer("fAIHoldDefaultHeadTrackTimer", 5.0f);
}   // namespace ns_init_fAIHoldDefaultHeadTrackTimer

// @f4 0x1429dd7c0
namespace ns_init_fAIHorseSearchDistance {
// src: PC_PDB_2019 0x1429dd7c0: fAIHorseSearchDistance. One definition, two functions: its dynamic initializer 0x1429dd7c0 and its atexit
// destructor 0x142b727d0.
SettingT<GameSettingCollection> fAIHorseSearchDistance("fAIHorseSearchDistance", 3000.0f);
}   // namespace ns_init_fAIHorseSearchDistance

// @f4 0x1429dd830
namespace ns_init_fAIIdleAnimationDistance {
// src: PC_PDB_2019 0x1429dd830: fAIIdleAnimationDistance. One definition, two functions: its dynamic initializer 0x1429dd830 and its atexit
// destructor 0x142b72810.
SettingT<GameSettingCollection> fAIIdleAnimationDistance("fAIIdleAnimationDistance", 2000.0f);
}   // namespace ns_init_fAIIdleAnimationDistance

// @f4 0x1429dd8a0
namespace ns_init_fAIIdleAnimationLargeCreatureDistanceMult {
// src: PC_PDB_2019 0x1429dd8a0: fAIIdleAnimationLargeCreatureDistanceMult. One definition, two functions: its dynamic initializer 0x1429dd8a0 and its atexit
// destructor 0x142b72850.
SettingT<GameSettingCollection> fAIIdleAnimationLargeCreatureDistanceMult("fAIIdleAnimationLargeCreatureDistanceMult", 3.0f);
}   // namespace ns_init_fAIIdleAnimationLargeCreatureDistanceMult

// @f4 0x1429dd910
namespace ns_init_fAIIdleChatterDistance {
// src: PC_PDB_2019 0x1429dd910: fAIIdleChatterDistance. One definition, two functions: its dynamic initializer 0x1429dd910 and its atexit
// destructor 0x142b72890.
SettingT<GameSettingCollection> fAIIdleChatterDistance("fAIIdleChatterDistance", 1000.0f);
}   // namespace ns_init_fAIIdleChatterDistance

// @f4 0x1429dd980
namespace ns_init_fAIIdleWaitTime {
// src: PC_PDB_2019 0x1429dd980: fAIIdleWaitTime. One definition, two functions: its dynamic initializer 0x1429dd980 and its atexit
// destructor 0x142b728d0.
SettingT<GameSettingCollection> fAIIdleWaitTime("fAIIdleWaitTime", 1.0f);
}   // namespace ns_init_fAIIdleWaitTime

// @f4 0x1429dd9f0
namespace ns_init_fAIIdleWaitTimeComplexScene {
// src: PC_PDB_2019 0x1429dd9f0: fAIIdleWaitTimeComplexScene. One definition, two functions: its dynamic initializer 0x1429dd9f0 and its atexit
// destructor 0x142b72910.
SettingT<GameSettingCollection> fAIIdleWaitTimeComplexScene("fAIIdleWaitTimeComplexScene", 3.0f);
}   // namespace ns_init_fAIIdleWaitTimeComplexScene

// @f4 0x1429dda60
namespace ns_init_fAIInDialogueCameraPlayerDistanceEntry {
// src: PC_PDB_2019 0x1429dda60: fAIInDialogueCameraPlayerDistanceEntry. One definition, two functions: its dynamic initializer 0x1429dda60 and its atexit
// destructor 0x142b72950.
SettingT<GameSettingCollection> fAIInDialogueCameraPlayerDistanceEntry("fAIInDialogueCameraPlayerDistanceEntry", 250.0f);
}   // namespace ns_init_fAIInDialogueCameraPlayerDistanceEntry

// @f4 0x1429ddad0
namespace ns_init_fAIInDialogueCameraPlayerDistanceExit {
// src: PC_PDB_2019 0x1429ddad0: fAIInDialogueCameraPlayerDistanceExit. One definition, two functions: its dynamic initializer 0x1429ddad0 and its atexit
// destructor 0x142b72990.
SettingT<GameSettingCollection> fAIInDialogueCameraPlayerDistanceExit("fAIInDialogueCameraPlayerDistanceExit", 300.0f);
}   // namespace ns_init_fAIInDialogueCameraPlayerDistanceExit

// @f4 0x1429ddb40
namespace ns_init_fAIInDialogueModeSlowDownPlayerDistance {
// src: PC_PDB_2019 0x1429ddb40: fAIInDialogueModeSlowDownPlayerDistance. One definition, two functions: its dynamic initializer 0x1429ddb40 and its atexit
// destructor 0x142b729d0.
SettingT<GameSettingCollection> fAIInDialogueModeSlowDownPlayerDistance("fAIInDialogueModeSlowDownPlayerDistance", 190.0f);
}   // namespace ns_init_fAIInDialogueModeSlowDownPlayerDistance

// @f4 0x1429ddc90
namespace ns_init_fAIInspectCommandTimer {
// src: PC_PDB_2019 0x1429ddc90: fAIInspectCommandTimer. One definition, two functions: its dynamic initializer 0x1429ddc90 and its atexit
// destructor 0x142b72a90.
SettingT<GameSettingCollection> fAIInspectCommandTimer("fAIInspectCommandTimer", 5.0f);
}   // namespace ns_init_fAIInspectCommandTimer

// @f4 0x1429ddd00
namespace ns_init_fAIInteriorHeadTrackMult {
// src: PC_PDB_2019 0x1429ddd00: fAIInteriorHeadTrackMult. One definition, two functions: its dynamic initializer 0x1429ddd00 and its atexit
// destructor 0x142b72ad0.
SettingT<GameSettingCollection> fAIInteriorHeadTrackMult("fAIInteriorHeadTrackMult", 0.5f);
}   // namespace ns_init_fAIInteriorHeadTrackMult

// @f4 0x1429ddde0
namespace ns_init_fAIInteriorSpectatorDistance {
// src: PC_PDB_2019 0x1429ddde0: fAIInteriorSpectatorDistance. One definition, two functions: its dynamic initializer 0x1429ddde0 and its atexit
// destructor 0x142b72b50.
SettingT<GameSettingCollection> fAIInteriorSpectatorDistance("fAIInteriorSpectatorDistance", 200.0f);
}   // namespace ns_init_fAIInteriorSpectatorDistance

// @f4 0x1429dde50
namespace ns_init_fAILockDoorsSeenRecentlySeconds {
// src: PC_PDB_2019 0x1429dde50: fAILockDoorsSeenRecentlySeconds. One definition, two functions: its dynamic initializer 0x1429dde50 and its atexit
// destructor 0x142b72b90.
SettingT<GameSettingCollection> fAILockDoorsSeenRecentlySeconds("fAILockDoorsSeenRecentlySeconds", 5.0f);
}   // namespace ns_init_fAILockDoorsSeenRecentlySeconds

// @f4 0x1429ddec0
namespace ns_init_fAIMarkerDestinationRadius {
// src: PC_PDB_2019 0x1429ddec0: fAIMarkerDestinationRadius. One definition, two functions: its dynamic initializer 0x1429ddec0 and its atexit
// destructor 0x142b72bd0.
SettingT<GameSettingCollection> fAIMarkerDestinationRadius("fAIMarkerDestinationRadius", 25.0f);
}   // namespace ns_init_fAIMarkerDestinationRadius

// @f4 0x1429ddf30
namespace ns_init_fAIMaxAngleRangeMovingToStartSceneDialogue {
// src: PC_PDB_2019 0x1429ddf30: fAIMaxAngleRangeMovingToStartSceneDialogue. One definition, two functions: its dynamic initializer 0x1429ddf30 and its atexit
// destructor 0x142b72c10.
SettingT<GameSettingCollection> fAIMaxAngleRangeMovingToStartSceneDialogue("fAIMaxAngleRangeMovingToStartSceneDialogue", 80.0f);
}   // namespace ns_init_fAIMaxAngleRangeMovingToStartSceneDialogue

// @f4 0x1429ddfa0
namespace ns_init_fAIMaxAngleRangeToStartSceneDialogue {
// src: PC_PDB_2019 0x1429ddfa0: fAIMaxAngleRangeToStartSceneDialogue. One definition, two functions: its dynamic initializer 0x1429ddfa0 and its atexit
// destructor 0x142b72c50.
SettingT<GameSettingCollection> fAIMaxAngleRangeToStartSceneDialogue("fAIMinAngleRangeToStartSceneDialogue", 10.0f);
}   // namespace ns_init_fAIMaxAngleRangeToStartSceneDialogue

// @f4 0x1429de010
namespace ns_init_fAIMaxHeadTrackDistance {
// src: PC_PDB_2019 0x1429de010: fAIMaxHeadTrackDistance. One definition, two functions: its dynamic initializer 0x1429de010 and its atexit
// destructor 0x142b72c90.
SettingT<GameSettingCollection> fAIMaxHeadTrackDistance("fAIMaxHeadTrackDistance", 400.0f);
}   // namespace ns_init_fAIMaxHeadTrackDistance

// @f4 0x1429de080
namespace ns_init_fAIMaxHeadTrackDistanceFar {
// src: PC_PDB_2019 0x1429de080: fAIMaxHeadTrackDistanceFar. One definition, two functions: its dynamic initializer 0x1429de080 and its atexit
// destructor 0x142b72cd0.
SettingT<GameSettingCollection> fAIMaxHeadTrackDistanceFar("fAIMaxHeadTrackDistanceFar", 3000.0f);
}   // namespace ns_init_fAIMaxHeadTrackDistanceFar

// @f4 0x1429de0f0
namespace ns_init_fAIMaxHeadTrackDistanceFromPC {
// src: PC_PDB_2019 0x1429de0f0: fAIMaxHeadTrackDistanceFromPC. One definition, two functions: its dynamic initializer 0x1429de0f0 and its atexit
// destructor 0x142b72d10.
SettingT<GameSettingCollection> fAIMaxHeadTrackDistanceFromPC("fAIMaxHeadTrackDistanceFromPC", 2000.0f);
}   // namespace ns_init_fAIMaxHeadTrackDistanceFromPC

// @f4 0x1429de160
namespace ns_init_fAIMaxHeadTrackDistanceWhileMoving {
// src: PC_PDB_2019 0x1429de160: fAIMaxHeadTrackDistanceWhileMoving. One definition, two functions: its dynamic initializer 0x1429de160 and its atexit
// destructor 0x142b72d50.
SettingT<GameSettingCollection> fAIMaxHeadTrackDistanceWhileMoving("fAIMaxHeadTrackDistanceWhileMoving", 250.0f);
}   // namespace ns_init_fAIMaxHeadTrackDistanceWhileMoving

// @f4 0x1429de1d0
namespace ns_init_fAIMaxLargeCreatureHeadTrackDistance {
// src: PC_PDB_2019 0x1429de1d0: fAIMaxLargeCreatureHeadTrackDistance. One definition, two functions: its dynamic initializer 0x1429de1d0 and its atexit
// destructor 0x142b72d90.
SettingT<GameSettingCollection> fAIMaxLargeCreatureHeadTrackDistance("fAIMaxLargeCreatureHeadTrackDistance", 12000.0f);
}   // namespace ns_init_fAIMaxLargeCreatureHeadTrackDistance

// @f4 0x1429de240
namespace ns_init_fAIMaxRangeOverrideMod {
// src: PC_PDB_2019 0x1429de240: fAIMaxRangeOverrideMod. One definition, two functions: its dynamic initializer 0x1429de240 and its atexit
// destructor 0x142b72dd0.
SettingT<GameSettingCollection> fAIMaxRangeOverrideMod("fAIMaxRangeOverrideMod", 2.0f);
}   // namespace ns_init_fAIMaxRangeOverrideMod

// @f4 0x1429de2b0
namespace ns_init_fAIMaxWanderTime {
// src: PC_PDB_2019 0x1429de2b0: fAIMaxWanderTime. One definition, two functions: its dynamic initializer 0x1429de2b0 and its atexit
// destructor 0x142b72e10.
SettingT<GameSettingCollection> fAIMaxWanderTime("fAIMaxWanderTime", 100.0f);
}   // namespace ns_init_fAIMaxWanderTime

// @f4 0x1429de320
namespace ns_init_fAIMinGreetingDistance {
// src: PC_PDB_2019 0x1429de320: fAIMinGreetingDistance. One definition, two functions: its dynamic initializer 0x1429de320 and its atexit
// destructor 0x142b72e50.
SettingT<GameSettingCollection> fAIMinGreetingDistance("fAIMinGreetingDistance", 150.0f);
}   // namespace ns_init_fAIMinGreetingDistance

// @f4 0x1429de390
namespace ns_init_fAIMinLocationHeight {
// src: PC_PDB_2019 0x1429de390: fAIMinLocationHeight. One definition, two functions: its dynamic initializer 0x1429de390 and its atexit
// destructor 0x142b72e90.
SettingT<GameSettingCollection> fAIMinLocationHeight("fAIMinLocationHeight", 100.0f);
}   // namespace ns_init_fAIMinLocationHeight

// @f4 0x1429de400
namespace ns_init_fAIMinRangeOverrideMod {
// src: PC_PDB_2019 0x1429de400: fAIMinRangeOverrideMod. One definition, two functions: its dynamic initializer 0x1429de400 and its atexit
// destructor 0x142b72ed0.
SettingT<GameSettingCollection> fAIMinRangeOverrideMod("fAIMinRangeOverrideMod", 0.5f);
}   // namespace ns_init_fAIMinRangeOverrideMod

// @f4 0x1429de470
namespace ns_init_fAIMoveCommandTimer {
// src: PC_PDB_2019 0x1429de470: fAIMoveCommandTimer. One definition, two functions: its dynamic initializer 0x1429de470 and its atexit
// destructor 0x142b72f10.
SettingT<GameSettingCollection> fAIMoveCommandTimer("fAIMoveCommandTimer", 20.0f);
}   // namespace ns_init_fAIMoveCommandTimer

// @f4 0x1429de4e0
namespace ns_init_fAIMoveDistanceToRecalcFollowPath {
// src: PC_PDB_2019 0x1429de4e0: fAIMoveDistanceToRecalcFollowPath. One definition, two functions: its dynamic initializer 0x1429de4e0 and its atexit
// destructor 0x142b72f50.
SettingT<GameSettingCollection> fAIMoveDistanceToRecalcFollowPath("fAIMoveDistanceToRecalcFollowPath", 300.0f);
}   // namespace ns_init_fAIMoveDistanceToRecalcFollowPath

// @f4 0x1429de550
namespace ns_init_fAIMoveDistanceToRecalcTravelPath {
// src: PC_PDB_2019 0x1429de550: fAIMoveDistanceToRecalcTravelPath. One definition, two functions: its dynamic initializer 0x1429de550 and its atexit
// destructor 0x142b72f90.
SettingT<GameSettingCollection> fAIMoveDistanceToRecalcTravelPath("fAIMoveDistanceToRecalcTravelPath", 300.0f);
}   // namespace ns_init_fAIMoveDistanceToRecalcTravelPath

// @f4 0x1429de5c0
namespace ns_init_fAIMoveDistanceToRecalcTravelToActor {
// src: PC_PDB_2019 0x1429de5c0: fAIMoveDistanceToRecalcTravelToActor. One definition, two functions: its dynamic initializer 0x1429de5c0 and its atexit
// destructor 0x142b72fd0.
SettingT<GameSettingCollection> fAIMoveDistanceToRecalcTravelToActor("fAIMoveDistanceToRecalcTravelToActor", 100.0f);
}   // namespace ns_init_fAIMoveDistanceToRecalcTravelToActor

// @f4 0x1429de630
namespace ns_init_fAIPatrolHysteresisWidth {
// src: PC_PDB_2019 0x1429de630: fAIPatrolHysteresisWidth. One definition, two functions: its dynamic initializer 0x1429de630 and its atexit
// destructor 0x142b73010.
SettingT<GameSettingCollection> fAIPatrolHysteresisWidth("fAIPatrolHysteresisWidth", 25.0f);
}   // namespace ns_init_fAIPatrolHysteresisWidth

// @f4 0x1429de6a0
namespace ns_init_fAIPatrolMinSecondsAtNormalFurniture {
// src: PC_PDB_2019 0x1429de6a0: fAIPatrolMinSecondsAtNormalFurniture. One definition, two functions: its dynamic initializer 0x1429de6a0 and its atexit
// destructor 0x142b73050.
SettingT<GameSettingCollection> fAIPatrolMinSecondsAtNormalFurniture("fAIPatrolMinSecondsAtNormalFurniture", 0.0f);
}   // namespace ns_init_fAIPatrolMinSecondsAtNormalFurniture

// @f4 0x1429de710
namespace ns_init_fAIPercentPCapSpokenRunEndResult {
// src: PC_PDB_2019 0x1429de710: fAIPercentPCapSpokenRunEndResult. One definition, two functions: its dynamic initializer 0x1429de710 and its atexit
// destructor 0x142b73090.
SettingT<GameSettingCollection> fAIPercentPCapSpokenRunEndResult("fAIPercentPCapSpokenRunEndResult", 0.3f);
}   // namespace ns_init_fAIPercentPCapSpokenRunEndResult

// @f4 0x1429de780
namespace ns_init_fAIPercentSpokenRunEndResult {
// src: PC_PDB_2019 0x1429de780: fAIPercentSpokenRunEndResult. One definition, two functions: its dynamic initializer 0x1429de780 and its atexit
// destructor 0x142b730d0.
SettingT<GameSettingCollection> fAIPercentSpokenRunEndResult("fAIPercentSpokenRunEndResult", 0.3f);
}   // namespace ns_init_fAIPercentSpokenRunEndResult

// @f4 0x1429de7f0
namespace ns_init_fAIPercentSpokenRunStartSceneEnd {
// src: PC_PDB_2019 0x1429de7f0: fAIPercentSpokenRunStartSceneEnd. One definition, two functions: its dynamic initializer 0x1429de7f0 and its atexit
// destructor 0x142b73110.
SettingT<GameSettingCollection> fAIPercentSpokenRunStartSceneEnd("fAIPercentSpokenRunStartSceneEnd", 0.5f);
}   // namespace ns_init_fAIPercentSpokenRunStartSceneEnd

// @f4 0x1429de860
namespace ns_init_fAIPercentVoicePlayListenIdle {
// src: PC_PDB_2019 0x1429de860: fAIPercentVoicePlayListenIdle. One definition, two functions: its dynamic initializer 0x1429de860 and its atexit
// destructor 0x142b73150.
SettingT<GameSettingCollection> fAIPercentVoicePlayListenIdle("fAIPercentVoicePlayListenIdle", 70.0f);
}   // namespace ns_init_fAIPercentVoicePlayListenIdle

// @f4 0x1429de8d0
namespace ns_init_fAIPursueDistanceLineOfSight {
// src: PC_PDB_2019 0x1429de8d0: fAIPursueDistanceLineOfSight. One definition, two functions: its dynamic initializer 0x1429de8d0 and its atexit
// destructor 0x142b73190.
SettingT<GameSettingCollection> fAIPursueDistanceLineOfSight("fAIPursueDistanceLineOfSight", 2500.0f);
}   // namespace ns_init_fAIPursueDistanceLineOfSight

// @f4 0x1429de940
namespace ns_init_fAIRandomChancePlayerInterrupt {
// src: PC_PDB_2019 0x1429de940: fAIRandomChancePlayerInterrupt. One definition, two functions: its dynamic initializer 0x1429de940 and its atexit
// destructor 0x142b731d0.
SettingT<GameSettingCollection> fAIRandomChancePlayerInterrupt("fAIRandomChancePlayerInterrupt", 100.0f);
}   // namespace ns_init_fAIRandomChancePlayerInterrupt

// @f4 0x1429de9b0
namespace ns_init_fAIRandomizeInitialLocationMinRadius {
// src: PC_PDB_2019 0x1429de9b0: fAIRandomizeInitialLocationMinRadius. One definition, two functions: its dynamic initializer 0x1429de9b0 and its atexit
// destructor 0x142b73210.
SettingT<GameSettingCollection> fAIRandomizeInitialLocationMinRadius("fAIRandomizeInitialLocationMinRadius", 200.0f);
}   // namespace ns_init_fAIRandomizeInitialLocationMinRadius

// @f4 0x1429dea20
namespace ns_init_fAIRangeLineFormationSpacing {
// src: PC_PDB_2019 0x1429dea20: fAIRangeLineFormationSpacing. One definition, two functions: its dynamic initializer 0x1429dea20 and its atexit
// destructor 0x142b73250.
SettingT<GameSettingCollection> fAIRangeLineFormationSpacing("fAIRangeLineFormationSpacing", 50.0f);
}   // namespace ns_init_fAIRangeLineFormationSpacing

// @f4 0x1429dea90
namespace ns_init_fAIRangeMinOffScreenRangingSpeed {
// src: PC_PDB_2019 0x1429dea90: fAIRangeMinOffScreenRangingSpeed. One definition, two functions: its dynamic initializer 0x1429dea90 and its atexit
// destructor 0x142b73290.
SettingT<GameSettingCollection> fAIRangeMinOffScreenRangingSpeed("fAIRangeMinOffScreenRangingSpeed", 2.5f);
}   // namespace ns_init_fAIRangeMinOffScreenRangingSpeed

// @f4 0x1429deb70
namespace ns_init_fAIRangeStartIdlingCooldown {
// src: PC_PDB_2019 0x1429deb70: fAIRangeStartIdlingCooldown. One definition, two functions: its dynamic initializer 0x1429deb70 and its atexit
// destructor 0x142b73310.
SettingT<GameSettingCollection> fAIRangeStartIdlingCooldown("fAIRangeStartIdlingCooldown", 15.0f);
}   // namespace ns_init_fAIRangeStartIdlingCooldown

// @f4 0x1429debe0
namespace ns_init_fAIRangeWaypointVelocityFactor {
// src: PC_PDB_2019 0x1429debe0: fAIRangeWaypointVelocityFactor. One definition, two functions: its dynamic initializer 0x1429debe0 and its atexit
// destructor 0x142b73350.
SettingT<GameSettingCollection> fAIRangeWaypointVelocityFactor("fAIRangeWaypointVelocityFactor", 2.0f);
}   // namespace ns_init_fAIRangeWaypointVelocityFactor

// @f4 0x1429dec50
namespace ns_init_fAIReturnFaceTimer {
// src: PC_PDB_2019 0x1429dec50: fAIReturnFaceTimer. One definition, two functions: its dynamic initializer 0x1429dec50 and its atexit
// destructor 0x142b73390.
SettingT<GameSettingCollection> fAIReturnFaceTimer("fAIReturnFaceTimer", 20.0f);
}   // namespace ns_init_fAIReturnFaceTimer

// @f4 0x1429decc0
namespace ns_init_fAIRevertToScriptTracking {
// src: PC_PDB_2019 0x1429decc0: fAIRevertToScriptTracking. One definition, two functions: its dynamic initializer 0x1429decc0 and its atexit
// destructor 0x142b733d0.
SettingT<GameSettingCollection> fAIRevertToScriptTracking("fAIRevertToScriptTracking", -3.0f);
}   // namespace ns_init_fAIRevertToScriptTracking

// @f4 0x1429ded30
namespace ns_init_fAIShoutMinAimSeconds {
// src: PC_PDB_2019 0x1429ded30: fAIShoutMinAimSeconds. One definition, two functions: its dynamic initializer 0x1429ded30 and its atexit
// destructor 0x142b73410.
SettingT<GameSettingCollection> fAIShoutMinAimSeconds("fAIShoutMinAimSeconds", 2.0f);
}   // namespace ns_init_fAIShoutMinAimSeconds

// @f4 0x1429deda0
namespace ns_init_fAIShoutRetryDelaySeconds {
// src: PC_PDB_2019 0x1429deda0: fAIShoutRetryDelaySeconds. One definition, two functions: its dynamic initializer 0x1429deda0 and its atexit
// destructor 0x142b73450.
SettingT<GameSettingCollection> fAIShoutRetryDelaySeconds("fAIShoutRetryDelaySeconds", 4.0f);
}   // namespace ns_init_fAIShoutRetryDelaySeconds

// @f4 0x1429dee10
namespace ns_init_fAIShoutToleranceDegrees {
// src: PC_PDB_2019 0x1429dee10: fAIShoutToleranceDegrees. One definition, two functions: its dynamic initializer 0x1429dee10 and its atexit
// destructor 0x142b73490.
SettingT<GameSettingCollection> fAIShoutToleranceDegrees("fAIShoutToleranceDegrees", 5.0f);
}   // namespace ns_init_fAIShoutToleranceDegrees

// @f4 0x1429dee80
namespace ns_init_fAISocialRadiusToTriggerConversation {
// src: PC_PDB_2019 0x1429dee80: fAISocialRadiusToTriggerConversation. One definition, two functions: its dynamic initializer 0x1429dee80 and its atexit
// destructor 0x142b734d0.
SettingT<GameSettingCollection> fAISocialRadiusToTriggerConversation("fAISocialRadiusToTriggerConversation", 900.0f);
}   // namespace ns_init_fAISocialRadiusToTriggerConversation

// @f4 0x1429deef0
namespace ns_init_fAISocialRadiusToTriggerConversationInterior {
// src: PC_PDB_2019 0x1429deef0: fAISocialRadiusToTriggerConversationInterior. One definition, two functions: its dynamic initializer 0x1429deef0 and its atexit
// destructor 0x142b73510.
SettingT<GameSettingCollection> fAISocialRadiusToTriggerConversationInterior("fAISocialRadiusToTriggerConversationInterior", 500.0f);
}   // namespace ns_init_fAISocialRadiusToTriggerConversationInterior

// @f4 0x1429def60
namespace ns_init_fAISocialTimerForConversationsMax {
// src: PC_PDB_2019 0x1429def60: fAISocialTimerForConversationsMax. One definition, two functions: its dynamic initializer 0x1429def60 and its atexit
// destructor 0x142b73550.
SettingT<GameSettingCollection> fAISocialTimerForConversationsMax("fAISocialTimerForConversationsMax", 30.0f);
}   // namespace ns_init_fAISocialTimerForConversationsMax

// @f4 0x1429defd0
namespace ns_init_fAISocialTimerForConversationsMin {
// src: PC_PDB_2019 0x1429defd0: fAISocialTimerForConversationsMin. One definition, two functions: its dynamic initializer 0x1429defd0 and its atexit
// destructor 0x142b73590.
SettingT<GameSettingCollection> fAISocialTimerForConversationsMin("fAISocialTimerForConversationsMin", 5.0f);
}   // namespace ns_init_fAISocialTimerForConversationsMin

// @f4 0x1429df040
namespace ns_init_fAISocialTimerToWaitForEvent {
// src: PC_PDB_2019 0x1429df040: fAISocialTimerToWaitForEvent. One definition, two functions: its dynamic initializer 0x1429df040 and its atexit
// destructor 0x142b735d0.
SettingT<GameSettingCollection> fAISocialTimerToWaitForEvent("fAISocialTimerToWaitForEvent", 20.0f);
}   // namespace ns_init_fAISocialTimerToWaitForEvent

// @f4 0x1429df0b0
namespace ns_init_fAISocialchanceForConversation {
// src: PC_PDB_2019 0x1429df0b0: fAISocialchanceForConversation. One definition, two functions: its dynamic initializer 0x1429df0b0 and its atexit
// destructor 0x142b73610.
SettingT<GameSettingCollection> fAISocialchanceForConversation("fAISocialchanceForConversation", 60.0f);
}   // namespace ns_init_fAISocialchanceForConversation

// @f4 0x1429df120
namespace ns_init_fAISocialchanceForConversationInterior {
// src: PC_PDB_2019 0x1429df120: fAISocialchanceForConversationInterior. One definition, two functions: its dynamic initializer 0x1429df120 and its atexit
// destructor 0x142b73650.
SettingT<GameSettingCollection> fAISocialchanceForConversationInterior("fAISocialchanceForConversationInterior", 25.0f);
}   // namespace ns_init_fAISocialchanceForConversationInterior

// @f4 0x1429df200
namespace ns_init_fAISpectatorRememberThreatTimer {
// src: PC_PDB_2019 0x1429df200: fAISpectatorRememberThreatTimer. One definition, two functions: its dynamic initializer 0x1429df200 and its atexit
// destructor 0x142b736d0.
SettingT<GameSettingCollection> fAISpectatorRememberThreatTimer("fAISpectatorRememberThreatTimer", 20.0f);
}   // namespace ns_init_fAISpectatorRememberThreatTimer

// @f4 0x1429df270
namespace ns_init_fAISpectatorShutdownDistance {
// src: PC_PDB_2019 0x1429df270: fAISpectatorShutdownDistance. One definition, two functions: its dynamic initializer 0x1429df270 and its atexit
// destructor 0x142b73710.
SettingT<GameSettingCollection> fAISpectatorShutdownDistance("fAISpectatorShutdownDistance", 1000.0f);
}   // namespace ns_init_fAISpectatorShutdownDistance

// @f4 0x1429df2e0
namespace ns_init_fAISpectatorThreatDistExplosion {
// src: PC_PDB_2019 0x1429df2e0: fAISpectatorThreatDistExplosion. One definition, two functions: its dynamic initializer 0x1429df2e0 and its atexit
// destructor 0x142b73750.
SettingT<GameSettingCollection> fAISpectatorThreatDistExplosion("fAISpectatorThreatDistExplosion", 512.0f);
}   // namespace ns_init_fAISpectatorThreatDistExplosion

// @f4 0x1429df350
namespace ns_init_fAISpectatorThreatDistMelee {
// src: PC_PDB_2019 0x1429df350: fAISpectatorThreatDistMelee. One definition, two functions: its dynamic initializer 0x1429df350 and its atexit
// destructor 0x142b73790.
SettingT<GameSettingCollection> fAISpectatorThreatDistMelee("fAISpectatorThreatDistMelee", 512.0f);
}   // namespace ns_init_fAISpectatorThreatDistMelee

// @f4 0x1429df3c0
namespace ns_init_fAISpectatorThreatDistMine {
// src: PC_PDB_2019 0x1429df3c0: fAISpectatorThreatDistMine. One definition, two functions: its dynamic initializer 0x1429df3c0 and its atexit
// destructor 0x142b737d0.
SettingT<GameSettingCollection> fAISpectatorThreatDistMine("fAISpectatorThreatDistMine", 256.0f);
}   // namespace ns_init_fAISpectatorThreatDistMine

// @f4 0x1429df430
namespace ns_init_fAISpectatorThreatDistRanged {
// src: PC_PDB_2019 0x1429df430: fAISpectatorThreatDistRanged. One definition, two functions: its dynamic initializer 0x1429df430 and its atexit
// destructor 0x142b73810.
SettingT<GameSettingCollection> fAISpectatorThreatDistRanged("fAISpectatorThreatDistRanged", 256.0f);
}   // namespace ns_init_fAISpectatorThreatDistRanged

// @f4 0x1429df4a0
namespace ns_init_fAISpeechChallengeRewardDelay {
// src: PC_PDB_2019 0x1429df4a0: fAISpeechChallengeRewardDelay. One definition, two functions: its dynamic initializer 0x1429df4a0 and its atexit
// destructor 0x142b73850.
SettingT<GameSettingCollection> fAISpeechChallengeRewardDelay("fAISpeechChallengeRewardDelay", 1.0f);
}   // namespace ns_init_fAISpeechChallengeRewardDelay

// @f4 0x1429df510
namespace ns_init_fAIStayAwayHysteresis {
// src: PC_PDB_2019 0x1429df510: fAIStayAwayHysteresis. One definition, two functions: its dynamic initializer 0x1429df510 and its atexit
// destructor 0x142b73890.
SettingT<GameSettingCollection> fAIStayAwayHysteresis("fAIStayAwayHysteresis", 25.0f);
}   // namespace ns_init_fAIStayAwayHysteresis

// @f4 0x1429df580
namespace ns_init_fAIStayonScriptHeadtrack {
// src: PC_PDB_2019 0x1429df580: fAIStayonScriptHeadtrack. One definition, two functions: its dynamic initializer 0x1429df580 and its atexit
// destructor 0x142b738d0.
SettingT<GameSettingCollection> fAIStayonScriptHeadtrack("fAIStayonScriptHeadtrack", 20.0f);
}   // namespace ns_init_fAIStayonScriptHeadtrack

// @f4 0x1429df5f0
namespace ns_init_fAISwitchHeadtrackTargetTimerMax {
// src: PC_PDB_2019 0x1429df5f0: fAISwitchHeadtrackTargetTimerMax. One definition, two functions: its dynamic initializer 0x1429df5f0 and its atexit
// destructor 0x142b73910.
SettingT<GameSettingCollection> fAISwitchHeadtrackTargetTimerMax("fAISwitchHeadtrackTargetTimerMax", 10.0f);
}   // namespace ns_init_fAISwitchHeadtrackTargetTimerMax

// @f4 0x1429df660
namespace ns_init_fAISwitchHeadtrackTargetTimerMin {
// src: PC_PDB_2019 0x1429df660: fAISwitchHeadtrackTargetTimerMin. One definition, two functions: its dynamic initializer 0x1429df660 and its atexit
// destructor 0x142b73950.
SettingT<GameSettingCollection> fAISwitchHeadtrackTargetTimerMin("fAISwitchHeadtrackTargetTimerMin", 2.0f);
}   // namespace ns_init_fAISwitchHeadtrackTargetTimerMin

// @f4 0x1429df6d0
namespace ns_init_fAITeammateKeepWeaponDrawnAfterCombatTimer {
// src: PC_PDB_2019 0x1429df6d0: fAITeammateKeepWeaponDrawnAfterCombatTimer. One definition, two functions: its dynamic initializer 0x1429df6d0 and its atexit
// destructor 0x142b73990.
SettingT<GameSettingCollection> fAITeammateKeepWeaponDrawnAfterCombatTimer("fAITeammateKeepWeaponDrawnAfterCombatTimer", 20.0f);
}   // namespace ns_init_fAITeammateKeepWeaponDrawnAfterCombatTimer

// @f4 0x1429df740
namespace ns_init_fAITrespassWarningTimer {
// src: PC_PDB_2019 0x1429df740: fAITrespassWarningTimer. One definition, two functions: its dynamic initializer 0x1429df740 and its atexit
// destructor 0x142b739d0.
SettingT<GameSettingCollection> fAITrespassWarningTimer("fAITrespassWarningTimer", 10.0f);
}   // namespace ns_init_fAITrespassWarningTimer

// @f4 0x1429df7b0
namespace ns_init_fAIUseMagicToleranceDegrees {
// src: PC_PDB_2019 0x1429df7b0: fAIUseMagicToleranceDegrees. One definition, two functions: its dynamic initializer 0x1429df7b0 and its atexit
// destructor 0x142b73a10.
SettingT<GameSettingCollection> fAIUseMagicToleranceDegrees("fAIUseMagicToleranceDegrees", 5.0f);
}   // namespace ns_init_fAIUseMagicToleranceDegrees

// @f4 0x1429df890
namespace ns_init_fAIUseWeaponDistance {
// src: PC_PDB_2019 0x1429df890: fAIUseWeaponDistance. One definition, two functions: its dynamic initializer 0x1429df890 and its atexit
// destructor 0x142b73a90.
SettingT<GameSettingCollection> fAIUseWeaponDistance("fAIUseWeaponDistance", 5000.0f);
}   // namespace ns_init_fAIUseWeaponDistance

// @f4 0x1429df900
namespace ns_init_fAIUseWeaponToleranceDegrees {
// src: PC_PDB_2019 0x1429df900: fAIUseWeaponToleranceDegrees. One definition, two functions: its dynamic initializer 0x1429df900 and its atexit
// destructor 0x142b73ad0.
SettingT<GameSettingCollection> fAIUseWeaponToleranceDegrees("fAIUseWeaponToleranceDegrees", 20.0f);
}   // namespace ns_init_fAIUseWeaponToleranceDegrees

// @f4 0x1429df970
namespace ns_init_fAIWaitingforScriptCallback {
// src: PC_PDB_2019 0x1429df970: fAIWaitingforScriptCallback. One definition, two functions: its dynamic initializer 0x1429df970 and its atexit
// destructor 0x142b73b10.
SettingT<GameSettingCollection> fAIWaitingforScriptCallback("fAIWaitingforScriptCallback", 5.0f);
}   // namespace ns_init_fAIWaitingforScriptCallback

// @f4 0x1429dfa50
namespace ns_init_fAIWanderDefaultMinDist {
// src: PC_PDB_2019 0x1429dfa50: fAIWanderDefaultMinDist. One definition, two functions: its dynamic initializer 0x1429dfa50 and its atexit
// destructor 0x142b73b90.
SettingT<GameSettingCollection> fAIWanderDefaultMinDist("fAIWanderDefaultMinDist", 200.0f);
}   // namespace ns_init_fAIWanderDefaultMinDist

// @f4 0x1429dfac0
namespace ns_init_fAItalktoNPCtimer {
// src: PC_PDB_2019 0x1429dfac0: fAItalktoNPCtimer. One definition, two functions: its dynamic initializer 0x1429dfac0 and its atexit
// destructor 0x142b73bd0.
SettingT<GameSettingCollection> fAItalktoNPCtimer("fAItalktoNPCtimer", 60.0f);
}   // namespace ns_init_fAItalktoNPCtimer

// @f4 0x1429dfb30
namespace ns_init_fAItalktosameNPCtimer {
// src: PC_PDB_2019 0x1429dfb30: fAItalktosameNPCtimer. One definition, two functions: its dynamic initializer 0x1429dfb30 and its atexit
// destructor 0x142b73c10.
SettingT<GameSettingCollection> fAItalktosameNPCtimer("fAItalktosameNPCtimer", 120.0f);
}   // namespace ns_init_fAItalktosameNPCtimer

// @f4 0x1429dfba0
namespace ns_init_fAVDActionPointsBase {
// src: PC_PDB_2019 0x1429dfba0: fAVDActionPointsBase. One definition, two functions: its dynamic initializer 0x1429dfba0 and its atexit
// destructor 0x142b73c50.
SettingT<GameSettingCollection> fAVDActionPointsBase("fAVDActionPointsBase", 65.0f);
}   // namespace ns_init_fAVDActionPointsBase

// @f4 0x1429dfc10
namespace ns_init_fAVDActionPointsMult {
// src: PC_PDB_2019 0x1429dfc10: fAVDActionPointsMult. One definition, two functions: its dynamic initializer 0x1429dfc10 and its atexit
// destructor 0x142b73c90.
SettingT<GameSettingCollection> fAVDActionPointsMult("fAVDActionPointsMult", 2.0f);
}   // namespace ns_init_fAVDActionPointsMult

// @f4 0x1429dfc80
namespace ns_init_fAVDCarryWeightBase {
// src: PC_PDB_2019 0x1429dfc80: fAVDCarryWeightBase. One definition, two functions: its dynamic initializer 0x1429dfc80 and its atexit
// destructor 0x142b73cd0.
SettingT<GameSettingCollection> fAVDCarryWeightBase("fAVDCarryWeightBase", 150.0f);
}   // namespace ns_init_fAVDCarryWeightBase

// @f4 0x1429dfcf0
namespace ns_init_fAVDCarryWeightMult {
// src: PC_PDB_2019 0x1429dfcf0: fAVDCarryWeightMult. One definition, two functions: its dynamic initializer 0x1429dfcf0 and its atexit
// destructor 0x142b73d10.
SettingT<GameSettingCollection> fAVDCarryWeightMult("fAVDCarryWeightMult", 25.0f);
}   // namespace ns_init_fAVDCarryWeightMult

// @f4 0x1429dfd60
namespace ns_init_fAVDCharismaBaseEasy {
// src: PC_PDB_2019 0x1429dfd60: fAVDCharismaBaseEasy. One definition, two functions: its dynamic initializer 0x1429dfd60 and its atexit
// destructor 0x142b73d50.
SettingT<GameSettingCollection> fAVDCharismaBaseEasy("fAVDCharismaBaseEasy", 50.0f);
}   // namespace ns_init_fAVDCharismaBaseEasy

// @f4 0x1429dfdd0
namespace ns_init_fAVDCharismaBaseHard {
// src: PC_PDB_2019 0x1429dfdd0: fAVDCharismaBaseHard. One definition, two functions: its dynamic initializer 0x1429dfdd0 and its atexit
// destructor 0x142b73d90.
SettingT<GameSettingCollection> fAVDCharismaBaseHard("fAVDCharismaBaseHard", 0.0f);
}   // namespace ns_init_fAVDCharismaBaseHard

// @f4 0x1429dfe40
namespace ns_init_fAVDCharismaBaseMedium {
// src: PC_PDB_2019 0x1429dfe40: fAVDCharismaBaseMedium. One definition, two functions: its dynamic initializer 0x1429dfe40 and its atexit
// destructor 0x142b73dd0.
SettingT<GameSettingCollection> fAVDCharismaBaseMedium("fAVDCharismaBaseMedium", 25.0f);
}   // namespace ns_init_fAVDCharismaBaseMedium

// @f4 0x1429dfeb0
namespace ns_init_fAVDCharismaMax {
// src: PC_PDB_2019 0x1429dfeb0: fAVDCharismaMax. One definition, two functions: its dynamic initializer 0x1429dfeb0 and its atexit
// destructor 0x142b73e10.
SettingT<GameSettingCollection> fAVDCharismaMax("fAVDCharismaMax", 95.0f);
}   // namespace ns_init_fAVDCharismaMax

// @f4 0x1429dff20
namespace ns_init_fAVDCharismaMin {
// src: PC_PDB_2019 0x1429dff20: fAVDCharismaMin. One definition, two functions: its dynamic initializer 0x1429dff20 and its atexit
// destructor 0x142b73e50.
SettingT<GameSettingCollection> fAVDCharismaMin("fAVDCharismaMin", 5.0f);
}   // namespace ns_init_fAVDCharismaMin

// @f4 0x1429dff90
namespace ns_init_fAVDCharismaMultEasy {
// src: PC_PDB_2019 0x1429dff90: fAVDCharismaMultEasy. One definition, two functions: its dynamic initializer 0x1429dff90 and its atexit
// destructor 0x142b73e90.
SettingT<GameSettingCollection> fAVDCharismaMultEasy("fAVDCharismaMultEasy", 5.0f);
}   // namespace ns_init_fAVDCharismaMultEasy

// @f4 0x1429e0000
namespace ns_init_fAVDCharismaMultHard {
// src: PC_PDB_2019 0x1429e0000: fAVDCharismaMultHard. One definition, two functions: its dynamic initializer 0x1429e0000 and its atexit
// destructor 0x142b73ed0.
SettingT<GameSettingCollection> fAVDCharismaMultHard("fAVDCharismaMultHard", 3.0f);
}   // namespace ns_init_fAVDCharismaMultHard

// @f4 0x1429e0070
namespace ns_init_fAVDCharismaMultMedium {
// src: PC_PDB_2019 0x1429e0070: fAVDCharismaMultMedium. One definition, two functions: its dynamic initializer 0x1429e0070 and its atexit
// destructor 0x142b73f10.
SettingT<GameSettingCollection> fAVDCharismaMultMedium("fAVDCharismaMultMedium", 4.0f);
}   // namespace ns_init_fAVDCharismaMultMedium

// @f4 0x1429e00e0
namespace ns_init_fAVDCharismaXPEasy {
// src: PC_PDB_2019 0x1429e00e0: fAVDCharismaXPEasy. One definition, two functions: its dynamic initializer 0x1429e00e0 and its atexit
// destructor 0x142b73f50.
SettingT<GameSettingCollection> fAVDCharismaXPEasy("fAVDCharismaXPEasy", 5.0f);
}   // namespace ns_init_fAVDCharismaXPEasy

// @f4 0x1429e0150
namespace ns_init_fAVDCharismaXPHard {
// src: PC_PDB_2019 0x1429e0150: fAVDCharismaXPHard. One definition, two functions: its dynamic initializer 0x1429e0150 and its atexit
// destructor 0x142b73f90.
SettingT<GameSettingCollection> fAVDCharismaXPHard("fAVDCharismaXPHard", 15.0f);
}   // namespace ns_init_fAVDCharismaXPHard

// @f4 0x1429e01c0
namespace ns_init_fAVDCharismaXPMedium {
// src: PC_PDB_2019 0x1429e01c0: fAVDCharismaXPMedium. One definition, two functions: its dynamic initializer 0x1429e01c0 and its atexit
// destructor 0x142b73fd0.
SettingT<GameSettingCollection> fAVDCharismaXPMedium("fAVDCharismaXPMedium", 10.0f);
}   // namespace ns_init_fAVDCharismaXPMedium

// @f4 0x1429e0230
namespace ns_init_fAVDHealthStartEndMult {
// src: PC_PDB_2019 0x1429e0230: fAVDHealthStartEndMult. One definition, two functions: its dynamic initializer 0x1429e0230 and its atexit
// destructor 0x142b74010.
SettingT<GameSettingCollection> fAVDHealthStartEndMult("fAVDHealthStartEndMult", 10.0f);
}   // namespace ns_init_fAVDHealthStartEndMult

// @f4 0x1429e02a0
namespace ns_init_fAVDMeleeDamageMult {
// src: PC_PDB_2019 0x1429e02a0: fAVDMeleeDamageMult. One definition, two functions: its dynamic initializer 0x1429e02a0 and its atexit
// destructor 0x142b74050.
SettingT<GameSettingCollection> fAVDMeleeDamageMult("fAVDMeleeDamageMult", 0.01f);
}   // namespace ns_init_fAVDMeleeDamageMult

// @f4 0x1429e0380
namespace ns_init_fActionPointsRegenDelayMax {
// src: PC_PDB_2019 0x1429e0380: fActionPointsRegenDelayMax. One definition, two functions: its dynamic initializer 0x1429e0380 and its atexit
// destructor 0x142b740d0.
SettingT<GameSettingCollection> fActionPointsRegenDelayMax("fActionPointsRegenDelayMax", 5.0f);
}   // namespace ns_init_fActionPointsRegenDelayMax

// @f4 0x1429e03f0
namespace ns_init_fActorAlertSoundTimer {
// src: PC_PDB_2019 0x1429e03f0: fActorAlertSoundTimer. One definition, two functions: its dynamic initializer 0x1429e03f0 and its atexit
// destructor 0x142b74110.
SettingT<GameSettingCollection> fActorAlertSoundTimer("fActorAlertSoundTimer", 2.0f);
}   // namespace ns_init_fActorAlertSoundTimer

// @f4 0x1429e0460
namespace ns_init_fActorAlphaFadeSeconds {
// src: PC_PDB_2019 0x1429e0460: fActorAlphaFadeSeconds. One definition, two functions: its dynamic initializer 0x1429e0460 and its atexit
// destructor 0x142b74150.
SettingT<GameSettingCollection> fActorAlphaFadeSeconds("fActorAlphaFadeSeconds", 1.0f);
}   // namespace ns_init_fActorAlphaFadeSeconds

// @f4 0x1429e04d0
namespace ns_init_fActorDefaultTurningSpeed {
// src: PC_PDB_2019 0x1429e04d0: fActorDefaultTurningSpeed. One definition, two functions: its dynamic initializer 0x1429e04d0 and its atexit
// destructor 0x142b74190.
SettingT<GameSettingCollection> fActorDefaultTurningSpeed("fActorDefaultTurningSpeed", 6.2831855f);
}   // namespace ns_init_fActorDefaultTurningSpeed

// @f4 0x1429e0540
namespace ns_init_fActorLookingHeightMult {
// src: PC_PDB_2019 0x1429e0540: fActorLookingHeightMult. One definition, two functions: its dynamic initializer 0x1429e0540 and its atexit
// destructor 0x142b741d0.
SettingT<GameSettingCollection> fActorLookingHeightMult("fActorLookingHeightMult", 0.75f);
}   // namespace ns_init_fActorLookingHeightMult

// @f4 0x1429e05b0
namespace ns_init_fActorTeleportFadeSeconds {
// src: PC_PDB_2019 0x1429e05b0: fActorTeleportFadeSeconds. One definition, two functions: its dynamic initializer 0x1429e05b0 and its atexit
// destructor 0x142b74210.
SettingT<GameSettingCollection> fActorTeleportFadeSeconds("fActorTeleportFadeSeconds", 0.5f);
}   // namespace ns_init_fActorTeleportFadeSeconds

// @f4 0x1429e0620
namespace ns_init_fAggroRadiusViolatedAttackRadiusMult {
// src: PC_PDB_2019 0x1429e0620: fAggroRadiusViolatedAttackRadiusMult. One definition, two functions: its dynamic initializer 0x1429e0620 and its atexit
// destructor 0x142b74250.
SettingT<GameSettingCollection> fAggroRadiusViolatedAttackRadiusMult("fAggroRadiusViolatedAttackRadiusMult", 0.67f);
}   // namespace ns_init_fAggroRadiusViolatedAttackRadiusMult

// @f4 0x1429e0690
namespace ns_init_fAggroRadiusViolatedCheckProjectileDistance {
// src: PC_PDB_2019 0x1429e0690: fAggroRadiusViolatedCheckProjectileDistance. One definition, two functions: its dynamic initializer 0x1429e0690 and its atexit
// destructor 0x142b74290.
SettingT<GameSettingCollection> fAggroRadiusViolatedCheckProjectileDistance("fAggroRadiusViolatedCheckProjectileDistance", 384.0f);
}   // namespace ns_init_fAggroRadiusViolatedCheckProjectileDistance

// @f4 0x1429e0770
namespace ns_init_fAggroRadiusViolatedWarnAttackRadiusMult {
// src: PC_PDB_2019 0x1429e0770: fAggroRadiusViolatedWarnAttackRadiusMult. One definition, two functions: its dynamic initializer 0x1429e0770 and its atexit
// destructor 0x142b74310.
SettingT<GameSettingCollection> fAggroRadiusViolatedWarnAttackRadiusMult("fAggroRadiusViolatedWarnAttackRadiusMult", 0.33f);
}   // namespace ns_init_fAggroRadiusViolatedWarnAttackRadiusMult

// @f4 0x1429e07e0
namespace ns_init_fAiAcquireKillBase {
// src: PC_PDB_2019 0x1429e07e0: fAiAcquireKillBase. One definition, two functions: its dynamic initializer 0x1429e07e0 and its atexit
// destructor 0x142b74350.
SettingT<GameSettingCollection> fAiAcquireKillBase("fAiAcquireKillBase", 50.0f);
}   // namespace ns_init_fAiAcquireKillBase

// @f4 0x1429e0850
namespace ns_init_fAiAcquireKillMult {
// src: PC_PDB_2019 0x1429e0850: fAiAcquireKillMult. One definition, two functions: its dynamic initializer 0x1429e0850 and its atexit
// destructor 0x142b74390.
SettingT<GameSettingCollection> fAiAcquireKillMult("fAiAcquireKillMult", -1.0f);
}   // namespace ns_init_fAiAcquireKillMult

// @f4 0x1429e08c0
namespace ns_init_fAiAcquirePickBase {
// src: PC_PDB_2019 0x1429e08c0: fAiAcquirePickBase. One definition, two functions: its dynamic initializer 0x1429e08c0 and its atexit
// destructor 0x142b743d0.
SettingT<GameSettingCollection> fAiAcquirePickBase("fAiAcquirePickBase", 0.0f);
}   // namespace ns_init_fAiAcquirePickBase

// @f4 0x1429e0930
namespace ns_init_fAiAcquirePickMult {
// src: PC_PDB_2019 0x1429e0930: fAiAcquirePickMult. One definition, two functions: its dynamic initializer 0x1429e0930 and its atexit
// destructor 0x142b74410.
SettingT<GameSettingCollection> fAiAcquirePickMult("fAiAcquirePickMult", -1.0f);
}   // namespace ns_init_fAiAcquirePickMult

// @f4 0x1429e09a0
namespace ns_init_fAiAcquireStealBase {
// src: PC_PDB_2019 0x1429e09a0: fAiAcquireStealBase. One definition, two functions: its dynamic initializer 0x1429e09a0 and its atexit
// destructor 0x142b74450.
SettingT<GameSettingCollection> fAiAcquireStealBase("fAiAcquireStealBase", 0.0f);
}   // namespace ns_init_fAiAcquireStealBase

// @f4 0x1429e0a10
namespace ns_init_fAiAcquireStealMult {
// src: PC_PDB_2019 0x1429e0a10: fAiAcquireStealMult. One definition, two functions: its dynamic initializer 0x1429e0a10 and its atexit
// destructor 0x142b74490.
SettingT<GameSettingCollection> fAiAcquireStealMult("fAiAcquireStealMult", -1.0f);
}   // namespace ns_init_fAiAcquireStealMult

// @f4 0x1429e0a80
namespace ns_init_fAmbushOverRideRadiusforPlayerDetection {
// src: PC_PDB_2019 0x1429e0a80: fAmbushOverRideRadiusforPlayerDetection. One definition, two functions: its dynamic initializer 0x1429e0a80 and its atexit
// destructor 0x142b744d0.
SettingT<GameSettingCollection> fAmbushOverRideRadiusforPlayerDetection("fAmbushOverRideRadiusforPlayerDetection", 1000.0f);
}   // namespace ns_init_fAmbushOverRideRadiusforPlayerDetection

// @f4 0x1429e0af0
namespace ns_init_fAttractionObjectRememberOccluded {
// src: PC_PDB_2019 0x1429e0af0: fAttractionObjectRememberOccluded. One definition, two functions: its dynamic initializer 0x1429e0af0 and its atexit
// destructor 0x142b74510.
SettingT<GameSettingCollection> fAttractionObjectRememberOccluded("fAttractionObjectRememberOccluded", 1.0f);
}   // namespace ns_init_fAttractionObjectRememberOccluded

// @f4 0x1429e0b60
namespace ns_init_fAttractionObjectRememberVisible {
// src: PC_PDB_2019 0x1429e0b60: fAttractionObjectRememberVisible. One definition, two functions: its dynamic initializer 0x1429e0b60 and its atexit
// destructor 0x142b74550.
SettingT<GameSettingCollection> fAttractionObjectRememberVisible("fAttractionObjectRememberVisible", 10.0f);
}   // namespace ns_init_fAttractionObjectRememberVisible

// @f4 0x1429e0bd0
namespace ns_init_fAvoidPlayerDistance {
// src: PC_PDB_2019 0x1429e0bd0: fAvoidPlayerDistance. One definition, two functions: its dynamic initializer 0x1429e0bd0 and its atexit
// destructor 0x142b74590.
SettingT<GameSettingCollection> fAvoidPlayerDistance("fAvoidPlayerDistance", 100.0f);
}   // namespace ns_init_fAvoidPlayerDistance

// @f4 0x1429e0c60
namespace ns_init_fBarterBuyMax {
// src: PC_PDB_2019 0x1429e0c60: fBarterBuyMax. One definition, two functions: its dynamic initializer 0x1429e0c60 and its atexit
// destructor 0x142b745d0.
SettingT<GameSettingCollection> fBarterBuyMax("fBarterBuyMax", 1.05f);
}   // namespace ns_init_fBarterBuyMax

// @f4 0x1429e0cd0
namespace ns_init_fBarterMax {
// src: PC_PDB_2019 0x1429e0cd0: fBarterMax. One definition, two functions: its dynamic initializer 0x1429e0cd0 and its atexit
// destructor 0x142b74610.
SettingT<GameSettingCollection> fBarterMax("fBarterMax", 2.5f);
}   // namespace ns_init_fBarterMax

// @f4 0x1429e0d40
namespace ns_init_fBarterMin {
// src: PC_PDB_2019 0x1429e0d40: fBarterMin. One definition, two functions: its dynamic initializer 0x1429e0d40 and its atexit
// destructor 0x142b74650.
SettingT<GameSettingCollection> fBarterMin("fBarterMin", 1.5f);
}   // namespace ns_init_fBarterMin

// @f4 0x1429e0db0
namespace ns_init_fBarterSellMax {
// src: PC_PDB_2019 0x1429e0db0: fBarterSellMax. One definition, two functions: its dynamic initializer 0x1429e0db0 and its atexit
// destructor 0x142b74690.
SettingT<GameSettingCollection> fBarterSellMax("fBarterSellMax", 0.95f);
}   // namespace ns_init_fBarterSellMax

// @f4 0x1429e0e20
namespace ns_init_fBigBumpSpeed {
// src: PC_PDB_2019 0x1429e0e20: fBigBumpSpeed. One definition, two functions: its dynamic initializer 0x1429e0e20 and its atexit
// destructor 0x142b746d0.
SettingT<GameSettingCollection> fBigBumpSpeed("fBigBumpSpeed", 600.0f);
}   // namespace ns_init_fBigBumpSpeed

// @f4 0x1429e0f00
namespace ns_init_fBleedoutDefault {
// src: PC_PDB_2019 0x1429e0f00: fBleedoutDefault. One definition, two functions: its dynamic initializer 0x1429e0f00 and its atexit
// destructor 0x142b74750.
SettingT<GameSettingCollection> fBleedoutDefault("fBleedoutDefault", 0.2f);
}   // namespace ns_init_fBleedoutDefault

// @f4 0x1429e0f70
namespace ns_init_fBleedoutMin {
// src: PC_PDB_2019 0x1429e0f70: fBleedoutMin. One definition, two functions: its dynamic initializer 0x1429e0f70 and its atexit
// destructor 0x142b74790.
SettingT<GameSettingCollection> fBleedoutMin("fBleedoutMin", 5.0f);
}   // namespace ns_init_fBleedoutMin

// @f4 0x1429e0fe0
namespace ns_init_fBleedoutRate {
// src: PC_PDB_2019 0x1429e0fe0: fBleedoutRate. One definition, two functions: its dynamic initializer 0x1429e0fe0 and its atexit
// destructor 0x142b747d0.
SettingT<GameSettingCollection> fBleedoutRate("fBleedoutRate", 15.0f);
}   // namespace ns_init_fBleedoutRate

// @f4 0x1429e1050
namespace ns_init_fBleedoutRecover {
// src: PC_PDB_2019 0x1429e1050: fBleedoutRecover. One definition, two functions: its dynamic initializer 0x1429e1050 and its atexit
// destructor 0x142b74810.
SettingT<GameSettingCollection> fBleedoutRecover("fBleedoutRecover", 0.0f);
}   // namespace ns_init_fBleedoutRecover

// @f4 0x1429e10c0
namespace ns_init_fBowHoldTimer {
// src: PC_PDB_2019 0x1429e10c0: fBowHoldTimer. One definition, two functions: its dynamic initializer 0x1429e10c0 and its atexit
// destructor 0x142b74850.
SettingT<GameSettingCollection> fBowHoldTimer("fBowHoldTimer", 0.8f);
}   // namespace ns_init_fBowHoldTimer

// @f4 0x1429e1130
namespace ns_init_fBribeCostCurve {
// src: PC_PDB_2019 0x1429e1130: fBribeCostCurve. One definition, two functions: its dynamic initializer 0x1429e1130 and its atexit
// destructor 0x142b74890.
SettingT<GameSettingCollection> fBribeCostCurve("fBribeCostCurve", 1.5f);
}   // namespace ns_init_fBribeCostCurve

// @f4 0x1429e11a0
namespace ns_init_fBribeMoralityMult {
// src: PC_PDB_2019 0x1429e11a0: fBribeMoralityMult. One definition, two functions: its dynamic initializer 0x1429e11a0 and its atexit
// destructor 0x142b748d0.
SettingT<GameSettingCollection> fBribeMoralityMult("fBribeMoralityMult", 1.0f);
}   // namespace ns_init_fBribeMoralityMult

// @f4 0x1429e1210
namespace ns_init_fBribeNPCLevelMult {
// src: PC_PDB_2019 0x1429e1210: fBribeNPCLevelMult. One definition, two functions: its dynamic initializer 0x1429e1210 and its atexit
// destructor 0x142b74910.
SettingT<GameSettingCollection> fBribeNPCLevelMult("fBribeNPCLevelMult", 0.1f);
}   // namespace ns_init_fBribeNPCLevelMult

// @f4 0x1429e1280
namespace ns_init_fBribeScale {
// src: PC_PDB_2019 0x1429e1280: fBribeScale. One definition, two functions: its dynamic initializer 0x1429e1280 and its atexit
// destructor 0x142b74950.
SettingT<GameSettingCollection> fBribeScale("fBribeScale", 1.0f);
}   // namespace ns_init_fBribeScale

// @f4 0x1429e12f0
namespace ns_init_fBribeSpeechcraftMult {
// src: PC_PDB_2019 0x1429e12f0: fBribeSpeechcraftMult. One definition, two functions: its dynamic initializer 0x1429e12f0 and its atexit
// destructor 0x142b74990.
SettingT<GameSettingCollection> fBribeSpeechcraftMult("fBribeSpeechcraftMult", 0.03f);
}   // namespace ns_init_fBribeSpeechcraftMult

// @f4 0x1429e1360
namespace ns_init_fBumpReactionIdealMoveDist {
// src: PC_PDB_2019 0x1429e1360: fBumpReactionIdealMoveDist. One definition, two functions: its dynamic initializer 0x1429e1360 and its atexit
// destructor 0x142b749d0.
SettingT<GameSettingCollection> fBumpReactionIdealMoveDist("fBumpReactionIdealMoveDist", 150.0f);
}   // namespace ns_init_fBumpReactionIdealMoveDist

// @f4 0x1429e13d0
namespace ns_init_fBumpReactionMaxMoveDist {
// src: PC_PDB_2019 0x1429e13d0: fBumpReactionMaxMoveDist. One definition, two functions: its dynamic initializer 0x1429e13d0 and its atexit
// destructor 0x142b74a10.
SettingT<GameSettingCollection> fBumpReactionMaxMoveDist("fBumpReactionMaxMoveDist", 500.0f);
}   // namespace ns_init_fBumpReactionMaxMoveDist

// @f4 0x1429e1440
namespace ns_init_fBumpReactionMinMoveDist {
// src: PC_PDB_2019 0x1429e1440: fBumpReactionMinMoveDist. One definition, two functions: its dynamic initializer 0x1429e1440 and its atexit
// destructor 0x142b74a50.
SettingT<GameSettingCollection> fBumpReactionMinMoveDist("fBumpReactionMinMoveDist", 50.0f);
}   // namespace ns_init_fBumpReactionMinMoveDist

// @f4 0x1429e14b0
namespace ns_init_fBumpReactionSmallDelayTime {
// src: PC_PDB_2019 0x1429e14b0: fBumpReactionSmallDelayTime. One definition, two functions: its dynamic initializer 0x1429e14b0 and its atexit
// destructor 0x142b74a90.
SettingT<GameSettingCollection> fBumpReactionSmallDelayTime("fBumpReactionSmallDelayTime", 5.0f);
}   // namespace ns_init_fBumpReactionSmallDelayTime

// @f4 0x1429e1520
namespace ns_init_fBumpReactionSmallWaitTimer {
// src: PC_PDB_2019 0x1429e1520: fBumpReactionSmallWaitTimer. One definition, two functions: its dynamic initializer 0x1429e1520 and its atexit
// destructor 0x142b74ad0.
SettingT<GameSettingCollection> fBumpReactionSmallWaitTimer("fBumpReactionSmallWaitTimer", 5.0f);
}   // namespace ns_init_fBumpReactionSmallWaitTimer

// @f4 0x1429e1590
namespace ns_init_fCheckDeadBodyTimer {
// src: PC_PDB_2019 0x1429e1590: fCheckDeadBodyTimer. One definition, two functions: its dynamic initializer 0x1429e1590 and its atexit
// destructor 0x142b74b10.
SettingT<GameSettingCollection> fCheckDeadBodyTimer("fCheckDeadBodyTimer", 20.0f);
}   // namespace ns_init_fCheckDeadBodyTimer

// @f4 0x1429e1600
namespace ns_init_fClosetoPlayerDistance {
// src: PC_PDB_2019 0x1429e1600: fClosetoPlayerDistance. One definition, two functions: its dynamic initializer 0x1429e1600 and its atexit
// destructor 0x142b74b50.
SettingT<GameSettingCollection> fClosetoPlayerDistance("fClosetoPlayerDistance", 800.0f);
}   // namespace ns_init_fClosetoPlayerDistance

// @f4 0x1429e1670
namespace ns_init_fCombatActionPointsRegenRateMult {
// src: PC_PDB_2019 0x1429e1670: fCombatActionPointsRegenRateMult. One definition, two functions: its dynamic initializer 0x1429e1670 and its atexit
// destructor 0x142b74b90.
SettingT<GameSettingCollection> fCombatActionPointsRegenRateMult("fCombatActionPointsRegenRateMult", 0.75f);
}   // namespace ns_init_fCombatActionPointsRegenRateMult

// @f4 0x1429e16e0
namespace ns_init_fCombatAngleTolerance {
// src: PC_PDB_2019 0x1429e16e0: fCombatAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e16e0 and its atexit
// destructor 0x142b74bd0.
SettingT<GameSettingCollection> fCombatAngleTolerance("fCombatAngleTolerance", 1.0f);
}   // namespace ns_init_fCombatAngleTolerance

// @f4 0x1429e1750
namespace ns_init_fCombatConditionRegenRateMult {
// src: PC_PDB_2019 0x1429e1750: fCombatConditionRegenRateMult. One definition, two functions: its dynamic initializer 0x1429e1750 and its atexit
// destructor 0x142b74c10.
SettingT<GameSettingCollection> fCombatConditionRegenRateMult("fCombatConditionRegenRateMult", 0.2f);
}   // namespace ns_init_fCombatConditionRegenRateMult

// @f4 0x1429e17c0
namespace ns_init_fCombatHealthRegenRateMult {
// src: PC_PDB_2019 0x1429e17c0: fCombatHealthRegenRateMult. One definition, two functions: its dynamic initializer 0x1429e17c0 and its atexit
// destructor 0x142b74c50.
SettingT<GameSettingCollection> fCombatHealthRegenRateMult("fCombatHealthRegenRateMult", 0.75f);
}   // namespace ns_init_fCombatHealthRegenRateMult

// @f4 0x1429e1830
namespace ns_init_fCombatRoundAmount {
// src: PC_PDB_2019 0x1429e1830: fCombatRoundAmount. One definition, two functions: its dynamic initializer 0x1429e1830 and its atexit
// destructor 0x142b74c90.
SettingT<GameSettingCollection> fCombatRoundAmount("fCombatRoundAmount", 3.0f);
}   // namespace ns_init_fCombatRoundAmount

// @f4 0x1429e1910
namespace ns_init_fCommandRunDistance {
// src: PC_PDB_2019 0x1429e1910: fCommandRunDistance. One definition, two functions: its dynamic initializer 0x1429e1910 and its atexit
// destructor 0x142b74d10.
SettingT<GameSettingCollection> fCommandRunDistance("fCommandRunDistance", 500.0f);
}   // namespace ns_init_fCommandRunDistance

// @f4 0x1429e1980
namespace ns_init_fConditionRegenDelayMax {
// src: PC_PDB_2019 0x1429e1980: fConditionRegenDelayMax. One definition, two functions: its dynamic initializer 0x1429e1980 and its atexit
// destructor 0x142b74d50.
SettingT<GameSettingCollection> fConditionRegenDelayMax("fConditionRegenDelayMax", 15.0f);
}   // namespace ns_init_fConditionRegenDelayMax

// @f4 0x1429e19f0
namespace ns_init_fCrimeAlarmRespMult {
// src: PC_PDB_2019 0x1429e19f0: fCrimeAlarmRespMult. One definition, two functions: its dynamic initializer 0x1429e19f0 and its atexit
// destructor 0x142b74d90.
SettingT<GameSettingCollection> fCrimeAlarmRespMult("fCrimeAlarmRespMult", 1.7f);
}   // namespace ns_init_fCrimeAlarmRespMult

// @f4 0x1429e1a60
namespace ns_init_fCrimeFavorMult {
// src: PC_PDB_2019 0x1429e1a60: fCrimeFavorMult. One definition, two functions: its dynamic initializer 0x1429e1a60 and its atexit
// destructor 0x142b74dd0.
SettingT<GameSettingCollection> fCrimeFavorMult("fCrimeFavorMult", 1.0f);
}   // namespace ns_init_fCrimeFavorMult

// @f4 0x1429e1ad0
namespace ns_init_fCrimePersonalRegardMult {
// src: PC_PDB_2019 0x1429e1ad0: fCrimePersonalRegardMult. One definition, two functions: its dynamic initializer 0x1429e1ad0 and its atexit
// destructor 0x142b74e10.
SettingT<GameSettingCollection> fCrimePersonalRegardMult("fCrimePersonalRegardMult", 1.0f);
}   // namespace ns_init_fCrimePersonalRegardMult

// @f4 0x1429e1bb0
namespace ns_init_fCrimeSoundBase {
// src: PC_PDB_2019 0x1429e1bb0: fCrimeSoundBase. One definition, two functions: its dynamic initializer 0x1429e1bb0 and its atexit
// destructor 0x142b74e90.
SettingT<GameSettingCollection> fCrimeSoundBase("fCrimeSoundBase", 1.0f);
}   // namespace ns_init_fCrimeSoundBase

// @f4 0x1429e1c20
namespace ns_init_fCrimeSoundMult {
// src: PC_PDB_2019 0x1429e1c20: fCrimeSoundMult. One definition, two functions: its dynamic initializer 0x1429e1c20 and its atexit
// destructor 0x142b74ed0.
SettingT<GameSettingCollection> fCrimeSoundMult("fCrimeSoundMult", 1.0f);
}   // namespace ns_init_fCrimeSoundMult

// @f4 0x1429e1c90
namespace ns_init_fCrimeWitnessRegardMult {
// src: PC_PDB_2019 0x1429e1c90: fCrimeWitnessRegardMult. One definition, two functions: its dynamic initializer 0x1429e1c90 and its atexit
// destructor 0x142b74f10.
SettingT<GameSettingCollection> fCrimeWitnessRegardMult("fCrimeWitnessRegardMult", 0.25f);
}   // namespace ns_init_fCrimeWitnessRegardMult

// @f4 0x1429e1d00
namespace ns_init_fDeadReactionDistance {
// src: PC_PDB_2019 0x1429e1d00: fDeadReactionDistance. One definition, two functions: its dynamic initializer 0x1429e1d00 and its atexit
// destructor 0x142b74f50.
SettingT<GameSettingCollection> fDeadReactionDistance("fDeadReactionDistance", 400.0f);
}   // namespace ns_init_fDeadReactionDistance

// @f4 0x1429e1d70
namespace ns_init_fDefaultAngleTolerance {
// src: PC_PDB_2019 0x1429e1d70: fDefaultAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e1d70 and its atexit
// destructor 0x142b74f90.
SettingT<GameSettingCollection> fDefaultAngleTolerance("fDefaultAngleTolerance", 5.0f);
}   // namespace ns_init_fDefaultAngleTolerance

// @f4 0x1429e1de0
namespace ns_init_fDefaultBowSpeedBonus {
// src: PC_PDB_2019 0x1429e1de0: fDefaultBowSpeedBonus. One definition, two functions: its dynamic initializer 0x1429e1de0 and its atexit
// destructor 0x142b74fd0.
SettingT<GameSettingCollection> fDefaultBowSpeedBonus("fDefaultBowSpeedBonus", 0.5f);
}   // namespace ns_init_fDefaultBowSpeedBonus

// @f4 0x1429e1e50
namespace ns_init_fDetectEventDistanceNPC {
// src: PC_PDB_2019 0x1429e1e50: fDetectEventDistanceNPC. One definition, two functions: its dynamic initializer 0x1429e1e50 and its atexit
// destructor 0x142b75010.
SettingT<GameSettingCollection> fDetectEventDistanceNPC("fDetectEventDistanceNPC", 512.0f);
}   // namespace ns_init_fDetectEventDistanceNPC

// @f4 0x1429e1ec0
namespace ns_init_fDetectEventDistancePlayer {
// src: PC_PDB_2019 0x1429e1ec0: fDetectEventDistancePlayer. One definition, two functions: its dynamic initializer 0x1429e1ec0 and its atexit
// destructor 0x142b75050.
SettingT<GameSettingCollection> fDetectEventDistancePlayer("fDetectEventDistancePlayer", 2048.0f);
}   // namespace ns_init_fDetectEventDistancePlayer

// @f4 0x1429e1f30
namespace ns_init_fDetectEventDistanceVeryLoudMult {
// src: PC_PDB_2019 0x1429e1f30: fDetectEventDistanceVeryLoudMult. One definition, two functions: its dynamic initializer 0x1429e1f30 and its atexit
// destructor 0x142b75090.
SettingT<GameSettingCollection> fDetectEventDistanceVeryLoudMult("fDetectEventDistanceVeryLoudMult", 2.0f);
}   // namespace ns_init_fDetectEventDistanceVeryLoudMult

// @f4 0x1429e1fa0
namespace ns_init_fDetectEventMaxDistanceMult {
// src: PC_PDB_2019 0x1429e1fa0: fDetectEventMaxDistanceMult. One definition, two functions: its dynamic initializer 0x1429e1fa0 and its atexit
// destructor 0x142b750d0.
SettingT<GameSettingCollection> fDetectEventMaxDistanceMult("fDetectEventMaxDistanceMult", 2.0f);
}   // namespace ns_init_fDetectEventMaxDistanceMult

// @f4 0x1429e2010
namespace ns_init_fDetectProjectileDistanceNPC {
// src: PC_PDB_2019 0x1429e2010: fDetectProjectileDistanceNPC. One definition, two functions: its dynamic initializer 0x1429e2010 and its atexit
// destructor 0x142b75110.
SettingT<GameSettingCollection> fDetectProjectileDistanceNPC("fDetectProjectileDistanceNPC", 256.0f);
}   // namespace ns_init_fDetectProjectileDistanceNPC

// @f4 0x1429e2080
namespace ns_init_fDetectProjectileDistancePlayer {
// src: PC_PDB_2019 0x1429e2080: fDetectProjectileDistancePlayer. One definition, two functions: its dynamic initializer 0x1429e2080 and its atexit
// destructor 0x142b75150.
SettingT<GameSettingCollection> fDetectProjectileDistancePlayer("fDetectProjectileDistancePlayer", 512.0f);
}   // namespace ns_init_fDetectProjectileDistancePlayer

// @f4 0x1429e20f0
namespace ns_init_fDetectProjectileTime {
// src: PC_PDB_2019 0x1429e20f0: fDetectProjectileTime. One definition, two functions: its dynamic initializer 0x1429e20f0 and its atexit
// destructor 0x142b75190.
SettingT<GameSettingCollection> fDetectProjectileTime("fDetectProjectileTime", 0.33f);
}   // namespace ns_init_fDetectProjectileTime

// @f4 0x1429e2160
namespace ns_init_fDetectionActionTimer {
// src: PC_PDB_2019 0x1429e2160: fDetectionActionTimer. One definition, two functions: its dynamic initializer 0x1429e2160 and its atexit
// destructor 0x142b751d0.
SettingT<GameSettingCollection> fDetectionActionTimer("fDetectionActionTimer", 1.2f);
}   // namespace ns_init_fDetectionActionTimer

// @f4 0x1429e21d0
namespace ns_init_fDetectionCheckShouldHelpDeadAllyTime {
// src: PC_PDB_2019 0x1429e21d0: fDetectionCheckShouldHelpDeadAllyTime. One definition, two functions: its dynamic initializer 0x1429e21d0 and its atexit
// destructor 0x142b75210.
SettingT<GameSettingCollection> fDetectionCheckShouldHelpDeadAllyTime("fDetectionCheckShouldHelpDeadAllyTime", 5.0f);
}   // namespace ns_init_fDetectionCheckShouldHelpDeadAllyTime

// @f4 0x1429e22b0
namespace ns_init_fDetectionCombatNonTargetDistanceMult {
// src: PC_PDB_2019 0x1429e22b0: fDetectionCombatNonTargetDistanceMult. One definition, two functions: its dynamic initializer 0x1429e22b0 and its atexit
// destructor 0x142b75290.
SettingT<GameSettingCollection> fDetectionCombatNonTargetDistanceMult("fDetectionCombatNonTargetDistanceMult", 0.75f);
}   // namespace ns_init_fDetectionCombatNonTargetDistanceMult

// @f4 0x1429e2320
namespace ns_init_fDetectionCommentTimer {
// src: PC_PDB_2019 0x1429e2320: fDetectionCommentTimer. One definition, two functions: its dynamic initializer 0x1429e2320 and its atexit
// destructor 0x142b752d0.
SettingT<GameSettingCollection> fDetectionCommentTimer("fDetectionCommentTimer", 20.0f);
}   // namespace ns_init_fDetectionCommentTimer

// @f4 0x1429e2390
namespace ns_init_fDetectionCoverDistance {
// src: PC_PDB_2019 0x1429e2390: fDetectionCoverDistance. One definition, two functions: its dynamic initializer 0x1429e2390 and its atexit
// destructor 0x142b75310.
SettingT<GameSettingCollection> fDetectionCoverDistance("fDetectionCoverDistance", 192.0f);
}   // namespace ns_init_fDetectionCoverDistance

// @f4 0x1429e2400
namespace ns_init_fDetectionCoverOffset {
// src: PC_PDB_2019 0x1429e2400: fDetectionCoverOffset. One definition, two functions: its dynamic initializer 0x1429e2400 and its atexit
// destructor 0x142b75350.
SettingT<GameSettingCollection> fDetectionCoverOffset("fDetectionCoverOffset", 12.0f);
}   // namespace ns_init_fDetectionCoverOffset

// @f4 0x1429e2470
namespace ns_init_fDetectionCoverVerticalDistanceMult {
// src: PC_PDB_2019 0x1429e2470: fDetectionCoverVerticalDistanceMult. One definition, two functions: its dynamic initializer 0x1429e2470 and its atexit
// destructor 0x142b75390.
SettingT<GameSettingCollection> fDetectionCoverVerticalDistanceMult("fDetectionCoverVerticalDistanceMult", 2.0f);
}   // namespace ns_init_fDetectionCoverVerticalDistanceMult

// @f4 0x1429e24e0
namespace ns_init_fDetectionCoverVerticalHeight {
// src: PC_PDB_2019 0x1429e24e0: fDetectionCoverVerticalHeight. One definition, two functions: its dynamic initializer 0x1429e24e0 and its atexit
// destructor 0x142b753d0.
SettingT<GameSettingCollection> fDetectionCoverVerticalHeight("fDetectionCoverVerticalHeight", 256.0f);
}   // namespace ns_init_fDetectionCoverVerticalHeight

// @f4 0x1429e2550
namespace ns_init_fDetectionCoverVerticalOffset {
// src: PC_PDB_2019 0x1429e2550: fDetectionCoverVerticalOffset. One definition, two functions: its dynamic initializer 0x1429e2550 and its atexit
// destructor 0x142b75410.
SettingT<GameSettingCollection> fDetectionCoverVerticalOffset("fDetectionCoverVerticalOffset", 18.0f);
}   // namespace ns_init_fDetectionCoverVerticalOffset

// @f4 0x1429e2630
namespace ns_init_fDetectionForceDetectTime {
// src: PC_PDB_2019 0x1429e2630: fDetectionForceDetectTime. One definition, two functions: its dynamic initializer 0x1429e2630 and its atexit
// destructor 0x142b75490.
SettingT<GameSettingCollection> fDetectionForceDetectTime("fDetectionForceDetectTime", 1.0f);
}   // namespace ns_init_fDetectionForceDetectTime

// @f4 0x1429e26a0
namespace ns_init_fDetectionLOSDistanceAngle {
// src: PC_PDB_2019 0x1429e26a0: fDetectionLOSDistanceAngle. One definition, two functions: its dynamic initializer 0x1429e26a0 and its atexit
// destructor 0x142b754d0.
SettingT<GameSettingCollection> fDetectionLOSDistanceAngle("fDetectionLOSDistanceAngle", 45.0f);
}   // namespace ns_init_fDetectionLOSDistanceAngle

// @f4 0x1429e2710
namespace ns_init_fDetectionLOSDistanceMultExterior {
// src: PC_PDB_2019 0x1429e2710: fDetectionLOSDistanceMultExterior. One definition, two functions: its dynamic initializer 0x1429e2710 and its atexit
// destructor 0x142b75510.
SettingT<GameSettingCollection> fDetectionLOSDistanceMultExterior("fDetectionLOSDistanceMultExterior", 0.5f);
}   // namespace ns_init_fDetectionLOSDistanceMultExterior

// @f4 0x1429e2780
namespace ns_init_fDetectionLOSDistanceMultInterior {
// src: PC_PDB_2019 0x1429e2780: fDetectionLOSDistanceMultInterior. One definition, two functions: its dynamic initializer 0x1429e2780 and its atexit
// destructor 0x142b75550.
SettingT<GameSettingCollection> fDetectionLOSDistanceMultInterior("fDetectionLOSDistanceMultInterior", 0.5f);
}   // namespace ns_init_fDetectionLOSDistanceMultInterior

// @f4 0x1429e30b0
namespace ns_init_fDetectionVisualDistanceMultExterior {
// src: PC_PDB_2019 0x1429e30b0: fDetectionVisualDistanceMultExterior. One definition, two functions: its dynamic initializer 0x1429e30b0 and its atexit
// destructor 0x142b75a90.
SettingT<GameSettingCollection> fDetectionVisualDistanceMultExterior("fDetectionVisualDistanceMultExterior", 0.33f);
}   // namespace ns_init_fDetectionVisualDistanceMultExterior

// @f4 0x1429e9c50
namespace ns_init_fSpellCastingDetectionMod {
// src: PC_PDB_2019 0x1429e9c50: fSpellCastingDetectionMod. One definition, two functions: its dynamic initializer 0x1429e9c50 and its atexit
// destructor 0x142b797d0.
SettingT<GameSettingCollection> fSpellCastingDetectionMod("fSpellCastingDetectionMod", 10.0f);
}   // namespace ns_init_fSpellCastingDetectionMod

// @f4 0x1429ea580
namespace ns_init_iAIMaxSocialDistanceToTriggerEvent {
// src: PC_PDB_2019 0x1429ea580: iAIMaxSocialDistanceToTriggerEvent. One definition, two functions: its dynamic initializer 0x1429ea580 and its atexit
// destructor 0x142b79d10.
SettingT<GameSettingCollection> iAIMaxSocialDistanceToTriggerEvent("iAIMaxSocialDistanceToTriggerEvent", 500);
}   // namespace ns_init_iAIMaxSocialDistanceToTriggerEvent

// @f4 0x1429ea5e0
namespace ns_init_iAINumberActorsComplexScene {
// src: PC_PDB_2019 0x1429ea5e0: iAINumberActorsComplexScene. One definition, two functions: its dynamic initializer 0x1429ea5e0 and its atexit
// destructor 0x142b79d50.
SettingT<GameSettingCollection> iAINumberActorsComplexScene("iAINumberActorsComplexScene", 20);
}   // namespace ns_init_iAINumberActorsComplexScene

// @f4 0x1429ea640
namespace ns_init_iAINumberDaysToStayAngryforCrime {
// src: PC_PDB_2019 0x1429ea640: iAINumberDaysToStayAngryforCrime. One definition, two functions: its dynamic initializer 0x1429ea640 and its atexit
// destructor 0x142b79d90.
SettingT<GameSettingCollection> iAINumberDaysToStayAngryforCrime("iAINumberDaysToStayAngryforCrime", 1);
}   // namespace ns_init_iAINumberDaysToStayAngryforCrime

// @f4 0x1429ea6a0
namespace ns_init_iAINumberDaysToStayBribed {
// src: PC_PDB_2019 0x1429ea6a0: iAINumberDaysToStayBribed. One definition, two functions: its dynamic initializer 0x1429ea6a0 and its atexit
// destructor 0x142b79dd0.
SettingT<GameSettingCollection> iAINumberDaysToStayBribed("iAINumberDaysToStayBribed", 1);
}   // namespace ns_init_iAINumberDaysToStayBribed

// @f4 0x1429ea700
namespace ns_init_iAINumberDaysToStayIntimidated {
// src: PC_PDB_2019 0x1429ea700: iAINumberDaysToStayIntimidated. One definition, two functions: its dynamic initializer 0x1429ea700 and its atexit
// destructor 0x142b79e10.
SettingT<GameSettingCollection> iAINumberDaysToStayIntimidated("iAINumberDaysToStayIntimidated", 1);
}   // namespace ns_init_iAINumberDaysToStayIntimidated

// @f4 0x1429ea760
namespace ns_init_iAISocialDistanceToTriggerEvent {
// src: PC_PDB_2019 0x1429ea760: iAISocialDistanceToTriggerEvent. One definition, two functions: its dynamic initializer 0x1429ea760 and its atexit
// destructor 0x142b79e50.
SettingT<GameSettingCollection> iAISocialDistanceToTriggerEvent("iAISocialDistanceToTriggerEvent", 90);
}   // namespace ns_init_iAISocialDistanceToTriggerEvent

// @f4 0x1429ea7c0
namespace ns_init_iAIVoicefileFadeOut {
// src: PC_PDB_2019 0x1429ea7c0: iAIVoicefileFadeOut. One definition, two functions: its dynamic initializer 0x1429ea7c0 and its atexit
// destructor 0x142b79e90.
SettingT<GameSettingCollection> iAIVoicefileFadeOut("iAIVoicefileFadeOut", 1000);
}   // namespace ns_init_iAIVoicefileFadeOut

// @f4 0x1429ea820
namespace ns_init_iActorIntelligenceHigh {
// src: PC_PDB_2019 0x1429ea820: iActorIntelligenceHigh. One definition, two functions: its dynamic initializer 0x1429ea820 and its atexit
// destructor 0x142b79ed0.
SettingT<GameSettingCollection> iActorIntelligenceHigh("iActorIntelligenceHigh", 7);
}   // namespace ns_init_iActorIntelligenceHigh

// @f4 0x1429ea880
namespace ns_init_iActorIntelligenceModerate {
// src: PC_PDB_2019 0x1429ea880: iActorIntelligenceModerate. One definition, two functions: its dynamic initializer 0x1429ea880 and its atexit
// destructor 0x142b79f10.
SettingT<GameSettingCollection> iActorIntelligenceModerate("iActorIntelligenceModerate", 3);
}   // namespace ns_init_iActorIntelligenceModerate

// @f4 0x1429ea8e0
namespace ns_init_iActorIntelligenceNone {
// src: PC_PDB_2019 0x1429ea8e0: iActorIntelligenceNone. One definition, two functions: its dynamic initializer 0x1429ea8e0 and its atexit
// destructor 0x142b79f50.
SettingT<GameSettingCollection> iActorIntelligenceNone("iActorIntelligenceNone", 0);
}   // namespace ns_init_iActorIntelligenceNone

// @f4 0x1429ea940
namespace ns_init_iActorIntelligenceNormal {
// src: PC_PDB_2019 0x1429ea940: iActorIntelligenceNormal. One definition, two functions: its dynamic initializer 0x1429ea940 and its atexit
// destructor 0x142b79f90.
SettingT<GameSettingCollection> iActorIntelligenceNormal("iActorIntelligenceNormal", 5);
}   // namespace ns_init_iActorIntelligenceNormal

// @f4 0x1429ea9a0
namespace ns_init_iActorKeepTurnDegree {
// src: PC_PDB_2019 0x1429ea9a0: iActorKeepTurnDegree. One definition, two functions: its dynamic initializer 0x1429ea9a0 and its atexit
// destructor 0x142b79fd0.
SettingT<GameSettingCollection> iActorKeepTurnDegree("iActorKeepTurnDegree", 10);
}   // namespace ns_init_iActorKeepTurnDegree

// @f4 0x1429eaa00
namespace ns_init_iActorTorsoMaxRotation {
// src: PC_PDB_2019 0x1429eaa00: iActorTorsoMaxRotation. One definition, two functions: its dynamic initializer 0x1429eaa00 and its atexit
// destructor 0x142b7a010.
SettingT<GameSettingCollection> iActorTorsoMaxRotation("iActorTorsoMaxRotation", 45);
}   // namespace ns_init_iActorTorsoMaxRotation

// @f4 0x1429eaa60
namespace ns_init_iAlertAgressionMin {
// src: PC_PDB_2019 0x1429eaa60: iAlertAgressionMin. One definition, two functions: its dynamic initializer 0x1429eaa60 and its atexit
// destructor 0x142b7a050.
SettingT<GameSettingCollection> iAlertAgressionMin("iAlertAgressionMin", 50);
}   // namespace ns_init_iAlertAgressionMin

// @f4 0x1429eaac0
namespace ns_init_iAllyHitCombatAllowed {
// src: PC_PDB_2019 0x1429eaac0: iAllyHitCombatAllowed. One definition, two functions: its dynamic initializer 0x1429eaac0 and its atexit
// destructor 0x142b7a090.
SettingT<GameSettingCollection> iAllyHitCombatAllowed("iAllyHitCombatAllowed", 1000);
}   // namespace ns_init_iAllyHitCombatAllowed

// @f4 0x1429eab20
namespace ns_init_iAllyHitNonCombatAllowed {
// src: PC_PDB_2019 0x1429eab20: iAllyHitNonCombatAllowed. One definition, two functions: its dynamic initializer 0x1429eab20 and its atexit
// destructor 0x142b7a0d0.
SettingT<GameSettingCollection> iAllyHitNonCombatAllowed("iAllyHitNonCombatAllowed", 3);
}   // namespace ns_init_iAllyHitNonCombatAllowed

// @f4 0x1429eab80
namespace ns_init_iArrestOnSightNonViolent {
// src: PC_PDB_2019 0x1429eab80: iArrestOnSightNonViolent. One definition, two functions: its dynamic initializer 0x1429eab80 and its atexit
// destructor 0x142b7a110.
SettingT<GameSettingCollection> iArrestOnSightNonViolent("iArrestOnSightNonViolent", 1000);
}   // namespace ns_init_iArrestOnSightNonViolent

// @f4 0x1429eabe0
namespace ns_init_iArrestOnSightViolent {
// src: PC_PDB_2019 0x1429eabe0: iArrestOnSightViolent. One definition, two functions: its dynamic initializer 0x1429eabe0 and its atexit
// destructor 0x142b7a150.
SettingT<GameSettingCollection> iArrestOnSightViolent("iArrestOnSightViolent", 999);
}   // namespace ns_init_iArrestOnSightViolent

// @f4 0x1429eac40
namespace ns_init_iAttackOnSightNonViolent {
// src: PC_PDB_2019 0x1429eac40: iAttackOnSightNonViolent. One definition, two functions: its dynamic initializer 0x1429eac40 and its atexit
// destructor 0x142b7a190.
SettingT<GameSettingCollection> iAttackOnSightNonViolent("iAttackOnSightNonViolent", 0);
}   // namespace ns_init_iAttackOnSightNonViolent

// @f4 0x1429eaca0
namespace ns_init_iAttackOnSightViolent {
// src: PC_PDB_2019 0x1429eaca0: iAttackOnSightViolent. One definition, two functions: its dynamic initializer 0x1429eaca0 and its atexit
// destructor 0x142b7a1d0.
SettingT<GameSettingCollection> iAttackOnSightViolent("iAttackOnSightViolent", 2999);
}   // namespace ns_init_iAttackOnSightViolent

// @f4 0x1429ead00
namespace ns_init_iBoneLODDistMult {
// src: PC_PDB_2019 0x1429ead00: iBoneLODDistMult. One definition, two functions: its dynamic initializer 0x1429ead00 and its atexit
// destructor 0x142b7a210.
SettingT<GameSettingCollection> iBoneLODDistMult("iBoneLODDistMult", 1000);
}   // namespace ns_init_iBoneLODDistMult

// @f4 0x1429ead60
namespace ns_init_iCombatCurrentTargetBonus {
// src: PC_PDB_2019 0x1429ead60: iCombatCurrentTargetBonus. One definition, two functions: its dynamic initializer 0x1429ead60 and its atexit
// destructor 0x142b7a250.
SettingT<GameSettingCollection> iCombatCurrentTargetBonus("iCurrentTargetBonus", 50);
}   // namespace ns_init_iCombatCurrentTargetBonus

// @f4 0x1429eadc0
namespace ns_init_iCrimeAlarmLowRecDistance {
// src: PC_PDB_2019 0x1429eadc0: iCrimeAlarmLowRecDistance. One definition, two functions: its dynamic initializer 0x1429eadc0 and its atexit
// destructor 0x142b7a290.
SettingT<GameSettingCollection> iCrimeAlarmLowRecDistance("iCrimeAlarmLowRecDistance", 2000);
}   // namespace ns_init_iCrimeAlarmLowRecDistance

// @f4 0x1429eae20
namespace ns_init_iCrimeAlarmRecDistance {
// src: PC_PDB_2019 0x1429eae20: iCrimeAlarmRecDistance. One definition, two functions: its dynamic initializer 0x1429eae20 and its atexit
// destructor 0x142b7a2d0.
SettingT<GameSettingCollection> iCrimeAlarmRecDistance("iCrimeAlarmRecDistance", 4000);
}   // namespace ns_init_iCrimeAlarmRecDistance

// @f4 0x1429eae80
namespace ns_init_iCrimeCommentNumber {
// src: PC_PDB_2019 0x1429eae80: iCrimeCommentNumber. One definition, two functions: its dynamic initializer 0x1429eae80 and its atexit
// destructor 0x142b7a310.
SettingT<GameSettingCollection> iCrimeCommentNumber("iCrimeCommentNumber", 2);
}   // namespace ns_init_iCrimeCommentNumber

// @f4 0x1429eaee0
namespace ns_init_iCrimeEnemyCoolDownTimer {
// src: PC_PDB_2019 0x1429eaee0: iCrimeEnemyCoolDownTimer. One definition, two functions: its dynamic initializer 0x1429eaee0 and its atexit
// destructor 0x142b7a350.
SettingT<GameSettingCollection> iCrimeEnemyCoolDownTimer("iCrimeEnemyCoolDownTimer", 24);
}   // namespace ns_init_iCrimeEnemyCoolDownTimer

// @f4 0x1429eaf40
namespace ns_init_iCrimeFavorBaseValue {
// src: PC_PDB_2019 0x1429eaf40: iCrimeFavorBaseValue. One definition, two functions: its dynamic initializer 0x1429eaf40 and its atexit
// destructor 0x142b7a390.
SettingT<GameSettingCollection> iCrimeFavorBaseValue("iCrimeFavorBaseValue", 0);
}   // namespace ns_init_iCrimeFavorBaseValue

// @f4 0x1429eafa0
namespace ns_init_iCrimeRegardBaseValue {
// src: PC_PDB_2019 0x1429eafa0: iCrimeRegardBaseValue. One definition, two functions: its dynamic initializer 0x1429eafa0 and its atexit
// destructor 0x142b7a3d0.
SettingT<GameSettingCollection> iCrimeRegardBaseValue("iCrimeRegardBaseValue", 0);
}   // namespace ns_init_iCrimeRegardBaseValue

// @f4 0x1429eb000
namespace ns_init_iCrimeStealDontCareValue {
// src: PC_PDB_2019 0x1429eb000: iCrimeStealDontCareValue. One definition, two functions: its dynamic initializer 0x1429eb000 and its atexit
// destructor 0x142b7a410.
SettingT<GameSettingCollection> iCrimeStealDontCareValue("iCrimeStealDontCareValue", 3);
}   // namespace ns_init_iCrimeStealDontCareValue

// @f4 0x1429eb060
namespace ns_init_iDetectEventLightLevelExterior {
// src: PC_PDB_2019 0x1429eb060: iDetectEventLightLevelExterior. One definition, two functions: its dynamic initializer 0x1429eb060 and its atexit
// destructor 0x142b7a450.
SettingT<GameSettingCollection> iDetectEventLightLevelExterior("iDetectEventLightLevelExterior", 100);
}   // namespace ns_init_iDetectEventLightLevelExterior

// @f4 0x1429eb0c0
namespace ns_init_iDetectEventLightLevelInterior {
// src: PC_PDB_2019 0x1429eb0c0: iDetectEventLightLevelInterior. One definition, two functions: its dynamic initializer 0x1429eb0c0 and its atexit
// destructor 0x142b7a490.
SettingT<GameSettingCollection> iDetectEventLightLevelInterior("iDetectEventLightLevelInterior", 100);
}   // namespace ns_init_iDetectEventLightLevelInterior

// @f4 0x1429eb120
namespace ns_init_iDetectionObjectVisibilityMax {
// src: PC_PDB_2019 0x1429eb120: iDetectionObjectVisibilityMax. One definition, two functions: its dynamic initializer 0x1429eb120 and its atexit
// destructor 0x142b7a4d0.
SettingT<GameSettingCollection> iDetectionObjectVisibilityMax("iDetectionObjectVisibilityMax", 3);
}   // namespace ns_init_iDetectionObjectVisibilityMax

// @f4 0x1429eb180
namespace ns_init_iDispKaramMax {
// src: PC_PDB_2019 0x1429eb180: iDispKaramMax. One definition, two functions: its dynamic initializer 0x1429eb180 and its atexit
// destructor 0x142b7a510.
SettingT<GameSettingCollection> iDispKaramMax("iDispKaramMax", 20);
}   // namespace ns_init_iDispKaramMax

// @f4 0x1429eb1e0
namespace ns_init_iDistancetoAttackedTarget {
// src: PC_PDB_2019 0x1429eb1e0: iDistancetoAttackedTarget. One definition, two functions: its dynamic initializer 0x1429eb1e0 and its atexit
// destructor 0x142b7a550.
SettingT<GameSettingCollection> iDistancetoAttackedTarget("iDistancetoAttackedTarget", 384);
}   // namespace ns_init_iDistancetoAttackedTarget

// @f4 0x1429eb240
namespace ns_init_iFavorAcquaintanceValue {
// src: PC_PDB_2019 0x1429eb240: iFavorAcquaintanceValue. One definition, two functions: its dynamic initializer 0x1429eb240 and its atexit
// destructor 0x142b7a590.
SettingT<GameSettingCollection> iFavorAcquaintanceValue("iFavorAcquaintanceValue", 0);
}   // namespace ns_init_iFavorAcquaintanceValue

// @f4 0x1429eb2a0
namespace ns_init_iFavorAllyValue {
// src: PC_PDB_2019 0x1429eb2a0: iFavorAllyValue. One definition, two functions: its dynamic initializer 0x1429eb2a0 and its atexit
// destructor 0x142b7a5d0.
SettingT<GameSettingCollection> iFavorAllyValue("iFavorAllyValue", 300);
}   // namespace ns_init_iFavorAllyValue

// @f4 0x1429eb300
namespace ns_init_iFavorArchnemesisValue {
// src: PC_PDB_2019 0x1429eb300: iFavorArchnemesisValue. One definition, two functions: its dynamic initializer 0x1429eb300 and its atexit
// destructor 0x142b7a610.
SettingT<GameSettingCollection> iFavorArchnemesisValue("iFavorArchnemesisValue", 0);
}   // namespace ns_init_iFavorArchnemesisValue

// @f4 0x1429eb360
namespace ns_init_iFavorConfidantValue {
// src: PC_PDB_2019 0x1429eb360: iFavorConfidantValue. One definition, two functions: its dynamic initializer 0x1429eb360 and its atexit
// destructor 0x142b7a650.
SettingT<GameSettingCollection> iFavorConfidantValue("iFavorConfidantValue", 200);
}   // namespace ns_init_iFavorConfidantValue

// @f4 0x1429eb3c0
namespace ns_init_iFavorEnemyValue {
// src: PC_PDB_2019 0x1429eb3c0: iFavorEnemyValue. One definition, two functions: its dynamic initializer 0x1429eb3c0 and its atexit
// destructor 0x142b7a690.
SettingT<GameSettingCollection> iFavorEnemyValue("iFavorEnemyValue", 0);
}   // namespace ns_init_iFavorEnemyValue

// @f4 0x1429eb420
namespace ns_init_iFavorFoeValue {
// src: PC_PDB_2019 0x1429eb420: iFavorFoeValue. One definition, two functions: its dynamic initializer 0x1429eb420 and its atexit
// destructor 0x142b7a6d0.
SettingT<GameSettingCollection> iFavorFoeValue("iFavorFoeValue", 0);
}   // namespace ns_init_iFavorFoeValue

// @f4 0x1429eb480
namespace ns_init_iFavorFriendValue {
// src: PC_PDB_2019 0x1429eb480: iFavorFriendValue. One definition, two functions: its dynamic initializer 0x1429eb480 and its atexit
// destructor 0x142b7a710.
SettingT<GameSettingCollection> iFavorFriendValue("iFavorFriendValue", 100);
}   // namespace ns_init_iFavorFriendValue

// @f4 0x1429eb4e0
namespace ns_init_iFavorLoverValue {
// src: PC_PDB_2019 0x1429eb4e0: iFavorLoverValue. One definition, two functions: its dynamic initializer 0x1429eb4e0 and its atexit
// destructor 0x142b7a750.
SettingT<GameSettingCollection> iFavorLoverValue("iFavorLoverValue", 400);
}   // namespace ns_init_iFavorLoverValue

// @f4 0x1429eb540
namespace ns_init_iFavorPointsRestore {
// src: PC_PDB_2019 0x1429eb540: iFavorPointsRestore. One definition, two functions: its dynamic initializer 0x1429eb540 and its atexit
// destructor 0x142b7a790.
SettingT<GameSettingCollection> iFavorPointsRestore("iFavorPointsRestore", 4);
}   // namespace ns_init_iFavorPointsRestore

// @f4 0x1429eb5a0
namespace ns_init_iFavorRivalValue {
// src: PC_PDB_2019 0x1429eb5a0: iFavorRivalValue. One definition, two functions: its dynamic initializer 0x1429eb5a0 and its atexit
// destructor 0x142b7a7d0.
SettingT<GameSettingCollection> iFavorRivalValue("iFavorRivalValue", 0);
}   // namespace ns_init_iFavorRivalValue

// @f4 0x1429eb600
namespace ns_init_iFriendHitCombatAllowed {
// src: PC_PDB_2019 0x1429eb600: iFriendHitCombatAllowed. One definition, two functions: its dynamic initializer 0x1429eb600 and its atexit
// destructor 0x142b7a810.
SettingT<GameSettingCollection> iFriendHitCombatAllowed("iFriendHitCombatAllowed", 3);
}   // namespace ns_init_iFriendHitCombatAllowed

// @f4 0x1429eb660
namespace ns_init_iFriendHitNonCombatAllowed {
// src: PC_PDB_2019 0x1429eb660: iFriendHitNonCombatAllowed. One definition, two functions: its dynamic initializer 0x1429eb660 and its atexit
// destructor 0x142b7a850.
SettingT<GameSettingCollection> iFriendHitNonCombatAllowed("iFriendHitNonCombatAllowed", 0);
}   // namespace ns_init_iFriendHitNonCombatAllowed

// @f4 0x1429eb6c0
namespace ns_init_iGuardWarnings {
// src: PC_PDB_2019 0x1429eb6c0: iGuardWarnings. One definition, two functions: its dynamic initializer 0x1429eb6c0 and its atexit
// destructor 0x142b7a890.
SettingT<GameSettingCollection> iGuardWarnings("iGuardWarnings", 2);
}   // namespace ns_init_iGuardWarnings

// @f4 0x1429eb720
namespace ns_init_iKarmaMax {
// src: PC_PDB_2019 0x1429eb720: iKarmaMax. One definition, two functions: its dynamic initializer 0x1429eb720 and its atexit
// destructor 0x142b7a8d0.
SettingT<GameSettingCollection> iKarmaMax("iKarmaMax", 1000);
}   // namespace ns_init_iKarmaMax

// @f4 0x1429eb780
namespace ns_init_iKarmaMin {
// src: PC_PDB_2019 0x1429eb780: iKarmaMin. One definition, two functions: its dynamic initializer 0x1429eb780 and its atexit
// destructor 0x142b7a910.
SettingT<GameSettingCollection> iKarmaMin("iKarmaMin", -1000);
}   // namespace ns_init_iKarmaMin

// @f4 0x1429eb7e0
namespace ns_init_iLightLevelExteriorMod {
// src: PC_PDB_2019 0x1429eb7e0: iLightLevelExteriorMod. One definition, two functions: its dynamic initializer 0x1429eb7e0 and its atexit
// destructor 0x142b7a950.
SettingT<GameSettingCollection> iLightLevelExteriorMod("iLightLevelExteriorMod", 0);
}   // namespace ns_init_iLightLevelExteriorMod

// @f4 0x1429eb840
namespace ns_init_iLightLevelInteriorMod {
// src: PC_PDB_2019 0x1429eb840: iLightLevelInteriorMod. One definition, two functions: its dynamic initializer 0x1429eb840 and its atexit
// destructor 0x142b7a990.
SettingT<GameSettingCollection> iLightLevelInteriorMod("iLightLevelInteriorMod", 50);
}   // namespace ns_init_iLightLevelInteriorMod

// @f4 0x1429eb8a0
namespace ns_init_iLightLevelMax {
// src: PC_PDB_2019 0x1429eb8a0: iLightLevelMax. One definition, two functions: its dynamic initializer 0x1429eb8a0 and its atexit
// destructor 0x142b7a9d0.
SettingT<GameSettingCollection> iLightLevelMax("iLightLevelMax", 300);
}   // namespace ns_init_iLightLevelMax

// @f4 0x1429eb900
namespace ns_init_iMoodFaceValue {
// src: PC_PDB_2019 0x1429eb900: iMoodFaceValue. One definition, two functions: its dynamic initializer 0x1429eb900 and its atexit
// destructor 0x142b7aa10.
SettingT<GameSettingCollection> iMoodFaceValue("iMoodFaceValue", 50);
}   // namespace ns_init_iMoodFaceValue

// @f4 0x1429eb960
namespace ns_init_iNumberActorsAllowedToFollowPlayer {
// src: PC_PDB_2019 0x1429eb960: iNumberActorsAllowedToFollowPlayer. One definition, two functions: its dynamic initializer 0x1429eb960 and its atexit
// destructor 0x142b7aa50.
SettingT<GameSettingCollection> iNumberActorsAllowedToFollowPlayer("iNumberActorsAllowedToFollowPlayer", 6);
}   // namespace ns_init_iNumberActorsAllowedToFollowPlayer

// @f4 0x1429eb9c0
namespace ns_init_iNumberActorsInCombatPlayer {
// src: PC_PDB_2019 0x1429eb9c0: iNumberActorsInCombatPlayer. One definition, two functions: its dynamic initializer 0x1429eb9c0 and its atexit
// destructor 0x142b7aa90.
SettingT<GameSettingCollection> iNumberActorsInCombatPlayer("iNumberActorsInCombatPlayer", 20);
}   // namespace ns_init_iNumberActorsInCombatPlayer

// @f4 0x1429eba20
namespace ns_init_iNumberGuardsCrimeResponse {
// src: PC_PDB_2019 0x1429eba20: iNumberGuardsCrimeResponse. One definition, two functions: its dynamic initializer 0x1429eba20 and its atexit
// destructor 0x142b7aad0.
SettingT<GameSettingCollection> iNumberGuardsCrimeResponse("iNumberGuardsCrimeResponse", 4);
}   // namespace ns_init_iNumberGuardsCrimeResponse

// @f4 0x1429eba80
namespace ns_init_iPickPocketWarnings {
// src: PC_PDB_2019 0x1429eba80: iPickPocketWarnings. One definition, two functions: its dynamic initializer 0x1429eba80 and its atexit
// destructor 0x142b7ab10.
SettingT<GameSettingCollection> iPickPocketWarnings("iPickPocketWarnings", 2);
}   // namespace ns_init_iPickPocketWarnings

// @f4 0x1429ebae0
namespace ns_init_iRelationshipAcquaintanceValue {
// src: PC_PDB_2019 0x1429ebae0: iRelationshipAcquaintanceValue. One definition, two functions: its dynamic initializer 0x1429ebae0 and its atexit
// destructor 0x142b7ab50.
SettingT<GameSettingCollection> iRelationshipAcquaintanceValue("iRelationshipAcquaintanceValue", 0);
}   // namespace ns_init_iRelationshipAcquaintanceValue

// @f4 0x1429ebb40
namespace ns_init_iRelationshipAllyValue {
// src: PC_PDB_2019 0x1429ebb40: iRelationshipAllyValue. One definition, two functions: its dynamic initializer 0x1429ebb40 and its atexit
// destructor 0x142b7ab90.
SettingT<GameSettingCollection> iRelationshipAllyValue("iRelationshipAllyValue", 300);
}   // namespace ns_init_iRelationshipAllyValue

// @f4 0x1429ebba0
namespace ns_init_iRelationshipArchnemesisValue {
// src: PC_PDB_2019 0x1429ebba0: iRelationshipArchnemesisValue. One definition, two functions: its dynamic initializer 0x1429ebba0 and its atexit
// destructor 0x142b7abd0.
SettingT<GameSettingCollection> iRelationshipArchnemesisValue("iRelationshipArchnemesisValue", -400);
}   // namespace ns_init_iRelationshipArchnemesisValue

// @f4 0x1429ebc00
namespace ns_init_iRelationshipConfidantValue {
// src: PC_PDB_2019 0x1429ebc00: iRelationshipConfidantValue. One definition, two functions: its dynamic initializer 0x1429ebc00 and its atexit
// destructor 0x142b7ac10.
SettingT<GameSettingCollection> iRelationshipConfidantValue("iRelationshipConfidantValue", 200);
}   // namespace ns_init_iRelationshipConfidantValue

// @f4 0x1429ebc60
namespace ns_init_iRelationshipEnemyValue {
// src: PC_PDB_2019 0x1429ebc60: iRelationshipEnemyValue. One definition, two functions: its dynamic initializer 0x1429ebc60 and its atexit
// destructor 0x142b7ac50.
SettingT<GameSettingCollection> iRelationshipEnemyValue("iRelationshipEnemyValue", -300);
}   // namespace ns_init_iRelationshipEnemyValue

// @f4 0x1429ebcc0
namespace ns_init_iRelationshipFoeValue {
// src: PC_PDB_2019 0x1429ebcc0: iRelationshipFoeValue. One definition, two functions: its dynamic initializer 0x1429ebcc0 and its atexit
// destructor 0x142b7ac90.
SettingT<GameSettingCollection> iRelationshipFoeValue("iRelationshipFoeValue", -200);
}   // namespace ns_init_iRelationshipFoeValue

// @f4 0x1429ebd20
namespace ns_init_iRelationshipFriendValue {
// src: PC_PDB_2019 0x1429ebd20: iRelationshipFriendValue. One definition, two functions: its dynamic initializer 0x1429ebd20 and its atexit
// destructor 0x142b7acd0.
SettingT<GameSettingCollection> iRelationshipFriendValue("iRelationshipFriendValue", 100);
}   // namespace ns_init_iRelationshipFriendValue

// @f4 0x1429ebd80
namespace ns_init_iRelationshipLoverValue {
// src: PC_PDB_2019 0x1429ebd80: iRelationshipLoverValue. One definition, two functions: its dynamic initializer 0x1429ebd80 and its atexit
// destructor 0x142b7ad10.
SettingT<GameSettingCollection> iRelationshipLoverValue("iRelationshipLoverValue", 400);
}   // namespace ns_init_iRelationshipLoverValue

// @f4 0x1429ebde0
namespace ns_init_iRelationshipRivalValue {
// src: PC_PDB_2019 0x1429ebde0: iRelationshipRivalValue. One definition, two functions: its dynamic initializer 0x1429ebde0 and its atexit
// destructor 0x142b7ad50.
SettingT<GameSettingCollection> iRelationshipRivalValue("iRelationshipRivalValue", -100);
}   // namespace ns_init_iRelationshipRivalValue

// @f4 0x1429ebe40
namespace ns_init_iSecondsToSleepPerUpdate {
// src: PC_PDB_2019 0x1429ebe40: iSecondsToSleepPerUpdate. One definition, two functions: its dynamic initializer 0x1429ebe40 and its atexit
// destructor 0x142b7ad90.
SettingT<GameSettingCollection> iSecondsToSleepPerUpdate("iSecondsToSleepPerUpdate", 900);
}   // namespace ns_init_iSecondsToSleepPerUpdate

// @f4 0x1429ebea0
namespace ns_init_iSkillPointsTagSkillMult {
// src: PC_PDB_2019 0x1429ebea0: iSkillPointsTagSkillMult. One definition, two functions: its dynamic initializer 0x1429ebea0 and its atexit
// destructor 0x142b7add0.
SettingT<GameSettingCollection> iSkillPointsTagSkillMult("iSkillPointsTagSkillMult", 1);
}   // namespace ns_init_iSkillPointsTagSkillMult

// @f4 0x1429ebf00
namespace ns_init_iSneakSkillUseDistance {
// src: PC_PDB_2019 0x1429ebf00: iSneakSkillUseDistance. One definition, two functions: its dynamic initializer 0x1429ebf00 and its atexit
// destructor 0x142b7ae10.
SettingT<GameSettingCollection> iSneakSkillUseDistance("iSneakSkillUseDistance", 1000);
}   // namespace ns_init_iSneakSkillUseDistance

// @f4 0x1429ebf60
namespace ns_init_iSoundLevelLoud {
// src: PC_PDB_2019 0x1429ebf60: iSoundLevelLoud. One definition, two functions: its dynamic initializer 0x1429ebf60 and its atexit
// destructor 0x142b7ae50.
SettingT<GameSettingCollection> iSoundLevelLoud("iSoundLevelLoud", 100);
}   // namespace ns_init_iSoundLevelLoud

// @f4 0x1429ebfc0
namespace ns_init_iSoundLevelNormal {
// src: PC_PDB_2019 0x1429ebfc0: iSoundLevelNormal. One definition, two functions: its dynamic initializer 0x1429ebfc0 and its atexit
// destructor 0x142b7ae90.
SettingT<GameSettingCollection> iSoundLevelNormal("iSoundLevelNormal", 50);
}   // namespace ns_init_iSoundLevelNormal

// @f4 0x1429ec020
namespace ns_init_iSoundLevelQuiet {
// src: PC_PDB_2019 0x1429ec020: iSoundLevelQuiet. One definition, two functions: its dynamic initializer 0x1429ec020 and its atexit
// destructor 0x142b7aed0.
SettingT<GameSettingCollection> iSoundLevelQuiet("iSoundLevelQuiet", 25);
}   // namespace ns_init_iSoundLevelQuiet

// @f4 0x1429ec080
namespace ns_init_iSoundLevelSilent {
// src: PC_PDB_2019 0x1429ec080: iSoundLevelSilent. One definition, two functions: its dynamic initializer 0x1429ec080 and its atexit
// destructor 0x142b7af10.
SettingT<GameSettingCollection> iSoundLevelSilent("iSoundLevelSilent", 10);
}   // namespace ns_init_iSoundLevelSilent

// @f4 0x1429ec0e0
namespace ns_init_iSoundLevelVeryLoud {
// src: PC_PDB_2019 0x1429ec0e0: iSoundLevelVeryLoud. One definition, two functions: its dynamic initializer 0x1429ec0e0 and its atexit
// destructor 0x142b7af50.
SettingT<GameSettingCollection> iSoundLevelVeryLoud("iSoundLevelVeryLoud", 200);
}   // namespace ns_init_iSoundLevelVeryLoud

// @f4 0x1429ec140
namespace ns_init_iStealWarnings {
// src: PC_PDB_2019 0x1429ec140: iStealWarnings. One definition, two functions: its dynamic initializer 0x1429ec140 and its atexit
// destructor 0x142b7af90.
SettingT<GameSettingCollection> iStealWarnings("iStealWarnings", 2);
}   // namespace ns_init_iStealWarnings

// @f4 0x1429ec1a0
namespace ns_init_iTrespassWarnings {
// src: PC_PDB_2019 0x1429ec1a0: iTrespassWarnings. One definition, two functions: its dynamic initializer 0x1429ec1a0 and its atexit
// destructor 0x142b7afd0.
SettingT<GameSettingCollection> iTrespassWarnings("iTrespassWarnings", 2);
}   // namespace ns_init_iTrespassWarnings

// @f4 0x1429ec200
namespace ns_init_iVoicePointsDefault {
// src: PC_PDB_2019 0x1429ec200: iVoicePointsDefault. One definition, two functions: its dynamic initializer 0x1429ec200 and its atexit
// destructor 0x142b7b010.
SettingT<GameSettingCollection> iVoicePointsDefault("iVoicePointsDefault", 50);
}   // namespace ns_init_iVoicePointsDefault

// @f4 0x142b71bd0
namespace ns_atexit_fAIAcquireObjectDistance {
// src: PC_PDB_2019 0x1429dc2c0: fAIAcquireObjectDistance. One definition, two functions: its dynamic initializer 0x1429dc2c0 and its atexit
// destructor 0x142b71bd0.
SettingT<GameSettingCollection> fAIAcquireObjectDistance("fAIAcquireObjectDistance", 4000.0f);
}   // namespace ns_atexit_fAIAcquireObjectDistance

// @f4 0x142b71c10
namespace ns_atexit_fAIActivateHeight {
// src: PC_PDB_2019 0x1429dc330: fAIActivateHeight. One definition, two functions: its dynamic initializer 0x1429dc330 and its atexit
// destructor 0x142b71c10.
SettingT<GameSettingCollection> fAIActivateHeight("fAIActivateHeight", 200.0f);
}   // namespace ns_atexit_fAIActivateHeight

// @f4 0x142b71c50
namespace ns_atexit_fAIActivateReach {
// src: PC_PDB_2019 0x1429dc3a0: fAIActivateReach. One definition, two functions: its dynamic initializer 0x1429dc3a0 and its atexit
// destructor 0x142b71c50.
SettingT<GameSettingCollection> fAIActivateReach("fAIActivateReach", 300.0f);
}   // namespace ns_atexit_fAIActivateReach

// @f4 0x142b71c90
namespace ns_atexit_fAIActorPackTargetHeadTrackMod {
// src: PC_PDB_2019 0x1429dc410: fAIActorPackTargetHeadTrackMod. One definition, two functions: its dynamic initializer 0x1429dc410 and its atexit
// destructor 0x142b71c90.
SettingT<GameSettingCollection> fAIActorPackTargetHeadTrackMod("fAIActorPackTargetHeadTrackMod", 2.0f);
}   // namespace ns_atexit_fAIActorPackTargetHeadTrackMod

// @f4 0x142b71cd0
namespace ns_atexit_fAIAimBlockedHalfCircleRadius {
// src: PC_PDB_2019 0x1429dc480: fAIAimBlockedHalfCircleRadius. One definition, two functions: its dynamic initializer 0x1429dc480 and its atexit
// destructor 0x142b71cd0.
SettingT<GameSettingCollection> fAIAimBlockedHalfCircleRadius("fAIAimBlockedHalfCircleRadius", 250.0f);
}   // namespace ns_atexit_fAIAimBlockedHalfCircleRadius

// @f4 0x142b71d10
namespace ns_atexit_fAIAimBlockedToleranceDegrees {
// src: PC_PDB_2019 0x1429dc4f0: fAIAimBlockedToleranceDegrees. One definition, two functions: its dynamic initializer 0x1429dc4f0 and its atexit
// destructor 0x142b71d10.
SettingT<GameSettingCollection> fAIAimBlockedToleranceDegrees("fAIAimBlockedToleranceDegrees", 10.0f);
}   // namespace ns_atexit_fAIAimBlockedToleranceDegrees

// @f4 0x142b71d50
namespace ns_atexit_fAIAwareofPlayerTimer {
// src: PC_PDB_2019 0x1429dc560: fAIAwareofPlayerTimer. One definition, two functions: its dynamic initializer 0x1429dc560 and its atexit
// destructor 0x142b71d50.
SettingT<GameSettingCollection> fAIAwareofPlayerTimer("fAIAwareofPlayerTimer", 5.0f);
}   // namespace ns_atexit_fAIAwareofPlayerTimer

// @f4 0x142b71d90
namespace ns_atexit_fAIBestHeadTrackDistance {
// src: PC_PDB_2019 0x1429dc5d0: fAIBestHeadTrackDistance. One definition, two functions: its dynamic initializer 0x1429dc5d0 and its atexit
// destructor 0x142b71d90.
SettingT<GameSettingCollection> fAIBestHeadTrackDistance("fAIBestHeadTrackDistance", 500.0f);
}   // namespace ns_atexit_fAIBestHeadTrackDistance

// @f4 0x142b71dd0
namespace ns_atexit_fAIButtonDelayOnInterrupt {
// src: PC_PDB_2019 0x1429dc640: fAIButtonDelayOnInterrupt. One definition, two functions: its dynamic initializer 0x1429dc640 and its atexit
// destructor 0x142b71dd0.
SettingT<GameSettingCollection> fAIButtonDelayOnInterrupt("fAIButtonDelayOnInterrupt", 0.08f);
}   // namespace ns_atexit_fAIButtonDelayOnInterrupt

// @f4 0x142b71e10
namespace ns_atexit_fAICallCommandDistance {
// src: PC_PDB_2019 0x1429dc6b0: fAICallCommandDistance. One definition, two functions: its dynamic initializer 0x1429dc6b0 and its atexit
// destructor 0x142b71e10.
SettingT<GameSettingCollection> fAICallCommandDistance("fAICallCommandDistance", 1500.0f);
}   // namespace ns_atexit_fAICallCommandDistance

// @f4 0x142b71e50
namespace ns_atexit_fAICanInterruptGreetingTimer {
// src: PC_PDB_2019 0x1429dc720: fAICanInterruptGreetingTimer. One definition, two functions: its dynamic initializer 0x1429dc720 and its atexit
// destructor 0x142b71e50.
SettingT<GameSettingCollection> fAICanInterruptGreetingTimer("fAICanInterruptGreetingTimer", 2.0f);
}   // namespace ns_atexit_fAICanInterruptGreetingTimer

// @f4 0x142b71e90
namespace ns_atexit_fAICommentTimeWindow {
// src: PC_PDB_2019 0x1429dc790: fAICommentTimeWindow. One definition, two functions: its dynamic initializer 0x1429dc790 and its atexit
// destructor 0x142b71e90.
SettingT<GameSettingCollection> fAICommentTimeWindow("fAICommentTimeWindow", 1.0f);
}   // namespace ns_atexit_fAICommentTimeWindow

// @f4 0x142b71ed0
namespace ns_atexit_fAICommentWaitingForPlayerInput {
// src: PC_PDB_2019 0x1429dc800: fAICommentWaitingForPlayerInput. One definition, two functions: its dynamic initializer 0x1429dc800 and its atexit
// destructor 0x142b71ed0.
SettingT<GameSettingCollection> fAICommentWaitingForPlayerInput("fAICommentWaitingForPlayerInput", 10.0f);
}   // namespace ns_atexit_fAICommentWaitingForPlayerInput

// @f4 0x142b71f10
namespace ns_atexit_fAIConversationExploreTime {
// src: PC_PDB_2019 0x1429dc870: fAIConversationExploreTime. One definition, two functions: its dynamic initializer 0x1429dc870 and its atexit
// destructor 0x142b71f10.
SettingT<GameSettingCollection> fAIConversationExploreTime("fAIConversationExploreTime", 0.25f);
}   // namespace ns_atexit_fAIConversationExploreTime

// @f4 0x142b71f50
namespace ns_atexit_fAIDefaultSpeechMult {
// src: PC_PDB_2019 0x1429dc8e0: fAIDefaultSpeechMult. One definition, two functions: its dynamic initializer 0x1429dc8e0 and its atexit
// destructor 0x142b71f50.
SettingT<GameSettingCollection> fAIDefaultSpeechMult("fAIDefaultSpeechMult", 0.05f);
}   // namespace ns_atexit_fAIDefaultSpeechMult

// @f4 0x142b71f90
namespace ns_atexit_fAIDelayShowDialogueMenuonFocus {
// src: PC_PDB_2019 0x1429dc950: fAIDelayShowDialogueMenuonFocus. One definition, two functions: its dynamic initializer 0x1429dc950 and its atexit
// destructor 0x142b71f90.
SettingT<GameSettingCollection> fAIDelayShowDialogueMenuonFocus("fAIDelayShowDialogueMenuonFocus", 1.0f);
}   // namespace ns_atexit_fAIDelayShowDialogueMenuonFocus

// @f4 0x142b71fd0
namespace ns_atexit_fAIDialogueDistance {
// src: PC_PDB_2019 0x1429dc9c0: fAIDialogueDistance. One definition, two functions: its dynamic initializer 0x1429dc9c0 and its atexit
// destructor 0x142b71fd0.
SettingT<GameSettingCollection> fAIDialogueDistance("fAIDialogueDistance", 170.0f);
}   // namespace ns_atexit_fAIDialogueDistance

// @f4 0x142b72010
namespace ns_atexit_fAIDialogueGunDownTimer {
// src: PC_PDB_2019 0x1429dca30: fAIDialogueGunDownTimer. One definition, two functions: its dynamic initializer 0x1429dca30 and its atexit
// destructor 0x142b72010.
SettingT<GameSettingCollection> fAIDialogueGunDownTimer("fAIDialogueGunDownTimer", 0.5f);
}   // namespace ns_atexit_fAIDialogueGunDownTimer

// @f4 0x142b72050
namespace ns_atexit_fAIDistanceRadiusForceToMinLocation {
// src: PC_PDB_2019 0x1429dcaa0: fAIDistanceRadiusForceToMinLocation. One definition, two functions: its dynamic initializer 0x1429dcaa0 and its atexit
// destructor 0x142b72050.
SettingT<GameSettingCollection> fAIDistanceRadiusForceToMinLocation("fAIDistanceRadiusForceToMinLocation", 25.0f);
}   // namespace ns_atexit_fAIDistanceRadiusForceToMinLocation

// @f4 0x142b72090
namespace ns_atexit_fAIDistanceRadiusMinLocation {
// src: PC_PDB_2019 0x1429dcb10: fAIDistanceRadiusMinLocation. One definition, two functions: its dynamic initializer 0x1429dcb10 and its atexit
// destructor 0x142b72090.
SettingT<GameSettingCollection> fAIDistanceRadiusMinLocation("fAIDistanceRadiusMinLocation", 100.0f);
}   // namespace ns_atexit_fAIDistanceRadiusMinLocation

// @f4 0x142b720d0
namespace ns_atexit_fAIDistanceTeammateDrawWeapon {
// src: PC_PDB_2019 0x1429dcb80: fAIDistanceTeammateDrawWeapon. One definition, two functions: its dynamic initializer 0x1429dcb80 and its atexit
// destructor 0x142b720d0.
SettingT<GameSettingCollection> fAIDistanceTeammateDrawWeapon("fAIDistanceTeammateDrawWeapon", 2000.0f);
}   // namespace ns_atexit_fAIDistanceTeammateDrawWeapon

// @f4 0x142b72110
namespace ns_atexit_fAIEnergyLevelBase {
// src: PC_PDB_2019 0x1429dcbf0: fAIEnergyLevelBase. One definition, two functions: its dynamic initializer 0x1429dcbf0 and its atexit
// destructor 0x142b72110.
SettingT<GameSettingCollection> fAIEnergyLevelBase("fAIEnergyLevelBase", 0.0f);
}   // namespace ns_atexit_fAIEnergyLevelBase

// @f4 0x142b72150
namespace ns_atexit_fAIEnergyLevelMult {
// src: PC_PDB_2019 0x1429dcc60: fAIEnergyLevelMult. One definition, two functions: its dynamic initializer 0x1429dcc60 and its atexit
// destructor 0x142b72150.
SettingT<GameSettingCollection> fAIEnergyLevelMult("fAIEngergyLevelMult", 1.0f);
}   // namespace ns_atexit_fAIEnergyLevelMult

// @f4 0x142b72190
namespace ns_atexit_fAIEscortFastTravelMaxDistFromPath {
// src: PC_PDB_2019 0x1429dccd0: fAIEscortFastTravelMaxDistFromPath. One definition, two functions: its dynamic initializer 0x1429dccd0 and its atexit
// destructor 0x142b72190.
SettingT<GameSettingCollection> fAIEscortFastTravelMaxDistFromPath("fAIEscortFastTravelMaxDistFromPath", 5000.0f);
}   // namespace ns_atexit_fAIEscortFastTravelMaxDistFromPath

// @f4 0x142b721d0
namespace ns_atexit_fAIEscortHysteresisWidth {
// src: PC_PDB_2019 0x1429dcd40: fAIEscortHysteresisWidth. One definition, two functions: its dynamic initializer 0x1429dcd40 and its atexit
// destructor 0x142b721d0.
SettingT<GameSettingCollection> fAIEscortHysteresisWidth("fAIEscortHysteresisWidth", 50.0f);
}   // namespace ns_atexit_fAIEscortHysteresisWidth

// @f4 0x142b72210
namespace ns_atexit_fAIEscortStartStopDelayTime {
// src: PC_PDB_2019 0x1429dcdb0: fAIEscortStartStopDelayTime. One definition, two functions: its dynamic initializer 0x1429dcdb0 and its atexit
// destructor 0x142b72210.
SettingT<GameSettingCollection> fAIEscortStartStopDelayTime("fAIEscortStartStopDelayTime", 1.0f);
}   // namespace ns_atexit_fAIEscortStartStopDelayTime

// @f4 0x142b72250
namespace ns_atexit_fAIEscortWaitDistanceExterior {
// src: PC_PDB_2019 0x1429dce20: fAIEscortWaitDistanceExterior. One definition, two functions: its dynamic initializer 0x1429dce20 and its atexit
// destructor 0x142b72250.
SettingT<GameSettingCollection> fAIEscortWaitDistanceExterior("fAIEscortWaitDistanceExterior", 2.0f);
}   // namespace ns_atexit_fAIEscortWaitDistanceExterior

// @f4 0x142b72290
namespace ns_atexit_fAIEscortWaitDistanceInterior {
// src: PC_PDB_2019 0x1429dce90: fAIEscortWaitDistanceInterior. One definition, two functions: its dynamic initializer 0x1429dce90 and its atexit
// destructor 0x142b72290.
SettingT<GameSettingCollection> fAIEscortWaitDistanceInterior("fAIEscortWaitDistanceInterior", 512.0f);
}   // namespace ns_atexit_fAIEscortWaitDistanceInterior

// @f4 0x142b722d0
namespace ns_atexit_fAIExclusiveGreetingTimer {
// src: PC_PDB_2019 0x1429dcf00: fAIExclusiveGreetingTimer. One definition, two functions: its dynamic initializer 0x1429dcf00 and its atexit
// destructor 0x142b722d0.
SettingT<GameSettingCollection> fAIExclusiveGreetingTimer("fAIExclusiveGreetingTimer", 2.0f);
}   // namespace ns_atexit_fAIExclusiveGreetingTimer

// @f4 0x142b72310
namespace ns_atexit_fAIExteriorSpectatorDetection {
// src: PC_PDB_2019 0x1429dcf70: fAIExteriorSpectatorDetection. One definition, two functions: its dynamic initializer 0x1429dcf70 and its atexit
// destructor 0x142b72310.
SettingT<GameSettingCollection> fAIExteriorSpectatorDetection("fAIExteriorSpectatorDetection", 1000.0f);
}   // namespace ns_atexit_fAIExteriorSpectatorDetection

// @f4 0x142b72350
namespace ns_atexit_fAIExteriorSpectatorDistance {
// src: PC_PDB_2019 0x1429dcfe0: fAIExteriorSpectatorDistance. One definition, two functions: its dynamic initializer 0x1429dcfe0 and its atexit
// destructor 0x142b72350.
SettingT<GameSettingCollection> fAIExteriorSpectatorDistance("fAIExteriorSpectatorDistance", 450.0f);
}   // namespace ns_atexit_fAIExteriorSpectatorDistance

// @f4 0x142b72390
namespace ns_atexit_fAIFindBedChairsDistance {
// src: PC_PDB_2019 0x1429dd050: fAIFindBedChairsDistance. One definition, two functions: its dynamic initializer 0x1429dd050 and its atexit
// destructor 0x142b72390.
SettingT<GameSettingCollection> fAIFindBedChairsDistance("fAIFindBedChairsDistance", 8000.0f);
}   // namespace ns_atexit_fAIFindBedChairsDistance

// @f4 0x142b723d0
namespace ns_atexit_fAIForceGreetingTimer {
// src: PC_PDB_2019 0x1429dd0c0: fAIForceGreetingTimer. One definition, two functions: its dynamic initializer 0x1429dd0c0 and its atexit
// destructor 0x142b723d0.
SettingT<GameSettingCollection> fAIForceGreetingTimer("fAIForceGreetingTimer", 3.0f);
}   // namespace ns_atexit_fAIForceGreetingTimer

// @f4 0x142b72410
namespace ns_atexit_fAIFurnitureDestinationRadius {
// src: PC_PDB_2019 0x1429dd130: fAIFurnitureDestinationRadius. One definition, two functions: its dynamic initializer 0x1429dd130 and its atexit
// destructor 0x142b72410.
SettingT<GameSettingCollection> fAIFurnitureDestinationRadius("fAIFurnitureDestinationRadius", 25.0f);
}   // namespace ns_atexit_fAIFurnitureDestinationRadius

// @f4 0x142b72450
namespace ns_atexit_fAIGreetingTimer {
// src: PC_PDB_2019 0x1429dd1a0: fAIGreetingTimer. One definition, two functions: its dynamic initializer 0x1429dd1a0 and its atexit
// destructor 0x142b72450.
SettingT<GameSettingCollection> fAIGreetingTimer("fAIGreetingTimer", 20.0f);
}   // namespace ns_atexit_fAIGreetingTimer

// @f4 0x142b72490
namespace ns_atexit_fAIHeadTrackDialogueOffsetRandomValue {
// src: PC_PDB_2019 0x1429dd210: fAIHeadTrackDialogueOffsetRandomValue. One definition, two functions: its dynamic initializer 0x1429dd210 and its atexit
// destructor 0x142b72490.
SettingT<GameSettingCollection> fAIHeadTrackDialogueOffsetRandomValue("fAIHeadTrackDialogueOffsetRandomValue", 30.0f);
}   // namespace ns_atexit_fAIHeadTrackDialogueOffsetRandomValue

// @f4 0x142b724d0
namespace ns_atexit_fAIHeadTrackDialoguePickNewOffsetTimer {
// src: PC_PDB_2019 0x1429dd280: fAIHeadTrackDialoguePickNewOffsetTimer. One definition, two functions: its dynamic initializer 0x1429dd280 and its atexit
// destructor 0x142b724d0.
SettingT<GameSettingCollection> fAIHeadTrackDialoguePickNewOffsetTimer("fAIHeadTrackDialoguePickNewOffsetTimer", 5.0f);
}   // namespace ns_atexit_fAIHeadTrackDialoguePickNewOffsetTimer

// @f4 0x142b72510
namespace ns_atexit_fAIHeadTrackDialogueResetPositionTimer {
// src: PC_PDB_2019 0x1429dd2f0: fAIHeadTrackDialogueResetPositionTimer. One definition, two functions: its dynamic initializer 0x1429dd2f0 and its atexit
// destructor 0x142b72510.
SettingT<GameSettingCollection> fAIHeadTrackDialogueResetPositionTimer("fAIHeadTrackDialogueResetPositionTimer", 10.0f);
}   // namespace ns_atexit_fAIHeadTrackDialogueResetPositionTimer

// @f4 0x142b72550
namespace ns_atexit_fAIHeadTrackDialogueStayInOffsetMax {
// src: PC_PDB_2019 0x1429dd360: fAIHeadTrackDialogueStayInOffsetMax. One definition, two functions: its dynamic initializer 0x1429dd360 and its atexit
// destructor 0x142b72550.
SettingT<GameSettingCollection> fAIHeadTrackDialogueStayInOffsetMax("fAIHeadTrackDialogueStayInOffsetMax", 4.0f);
}   // namespace ns_atexit_fAIHeadTrackDialogueStayInOffsetMax

// @f4 0x142b72590
namespace ns_atexit_fAIHeadTrackDialogueStayInOffsetMin {
// src: PC_PDB_2019 0x1429dd3d0: fAIHeadTrackDialogueStayInOffsetMin. One definition, two functions: its dynamic initializer 0x1429dd3d0 and its atexit
// destructor 0x142b72590.
SettingT<GameSettingCollection> fAIHeadTrackDialogueStayInOffsetMin("fAIHeadTrackDialogueStayInOffsetMin", 1.0f);
}   // namespace ns_atexit_fAIHeadTrackDialogueStayInOffsetMin

// @f4 0x142b725d0
namespace ns_atexit_fAIHeadTrackOffsetRandomValueMax {
// src: PC_PDB_2019 0x1429dd440: fAIHeadTrackOffsetRandomValueMax. One definition, two functions: its dynamic initializer 0x1429dd440 and its atexit
// destructor 0x142b725d0.
SettingT<GameSettingCollection> fAIHeadTrackOffsetRandomValueMax("fAIHeadTrackOffsetRandomValueMax", 60.0f);
}   // namespace ns_atexit_fAIHeadTrackOffsetRandomValueMax

// @f4 0x142b72610
namespace ns_atexit_fAIHeadTrackOffsetRandomValueMin {
// src: PC_PDB_2019 0x1429dd4b0: fAIHeadTrackOffsetRandomValueMin. One definition, two functions: its dynamic initializer 0x1429dd4b0 and its atexit
// destructor 0x142b72610.
SettingT<GameSettingCollection> fAIHeadTrackOffsetRandomValueMin("fAIHeadTrackOffsetRandomValueMin", 30.0f);
}   // namespace ns_atexit_fAIHeadTrackOffsetRandomValueMin

// @f4 0x142b72650
namespace ns_atexit_fAIHeadTrackPickNewOffsetTimer {
// src: PC_PDB_2019 0x1429dd520: fAIHeadTrackPickNewOffsetTimer. One definition, two functions: its dynamic initializer 0x1429dd520 and its atexit
// destructor 0x142b72650.
SettingT<GameSettingCollection> fAIHeadTrackPickNewOffsetTimer("fAIHeadTrackPickNewOffsetTimer", 2.0f);
}   // namespace ns_atexit_fAIHeadTrackPickNewOffsetTimer

// @f4 0x142b72690
namespace ns_atexit_fAIHeadTrackResetPositionTimer {
// src: PC_PDB_2019 0x1429dd590: fAIHeadTrackResetPositionTimer. One definition, two functions: its dynamic initializer 0x1429dd590 and its atexit
// destructor 0x142b72690.
SettingT<GameSettingCollection> fAIHeadTrackResetPositionTimer("fAIHeadTrackResetPositionTimer", 10.0f);
}   // namespace ns_atexit_fAIHeadTrackResetPositionTimer

// @f4 0x142b726d0
namespace ns_atexit_fAIHeadTrackStayInOffsetMax {
// src: PC_PDB_2019 0x1429dd600: fAIHeadTrackStayInOffsetMax. One definition, two functions: its dynamic initializer 0x1429dd600 and its atexit
// destructor 0x142b726d0.
SettingT<GameSettingCollection> fAIHeadTrackStayInOffsetMax("fAIHeadTrackStayInOffsetMax", 6.0f);
}   // namespace ns_atexit_fAIHeadTrackStayInOffsetMax

// @f4 0x142b72710
namespace ns_atexit_fAIHeadTrackStayInOffsetMin {
// src: PC_PDB_2019 0x1429dd670: fAIHeadTrackStayInOffsetMin. One definition, two functions: its dynamic initializer 0x1429dd670 and its atexit
// destructor 0x142b72710.
SettingT<GameSettingCollection> fAIHeadTrackStayInOffsetMin("fAIHeadTrackStayInOffsetMin", 3.0f);
}   // namespace ns_atexit_fAIHeadTrackStayInOffsetMin

// @f4 0x142b72750
namespace ns_atexit_fAIHelloTimer {
// src: PC_PDB_2019 0x1429dd6e0: fAIHelloTimer. One definition, two functions: its dynamic initializer 0x1429dd6e0 and its atexit
// destructor 0x142b72750.
SettingT<GameSettingCollection> fAIHelloTimer("fAIHelloTimer", 5.0f);
}   // namespace ns_atexit_fAIHelloTimer

// @f4 0x142b72790
namespace ns_atexit_fAIHoldDefaultHeadTrackTimer {
// src: PC_PDB_2019 0x1429dd750: fAIHoldDefaultHeadTrackTimer. One definition, two functions: its dynamic initializer 0x1429dd750 and its atexit
// destructor 0x142b72790.
SettingT<GameSettingCollection> fAIHoldDefaultHeadTrackTimer("fAIHoldDefaultHeadTrackTimer", 5.0f);
}   // namespace ns_atexit_fAIHoldDefaultHeadTrackTimer

// @f4 0x142b727d0
namespace ns_atexit_fAIHorseSearchDistance {
// src: PC_PDB_2019 0x1429dd7c0: fAIHorseSearchDistance. One definition, two functions: its dynamic initializer 0x1429dd7c0 and its atexit
// destructor 0x142b727d0.
SettingT<GameSettingCollection> fAIHorseSearchDistance("fAIHorseSearchDistance", 3000.0f);
}   // namespace ns_atexit_fAIHorseSearchDistance

// @f4 0x142b72810
namespace ns_atexit_fAIIdleAnimationDistance {
// src: PC_PDB_2019 0x1429dd830: fAIIdleAnimationDistance. One definition, two functions: its dynamic initializer 0x1429dd830 and its atexit
// destructor 0x142b72810.
SettingT<GameSettingCollection> fAIIdleAnimationDistance("fAIIdleAnimationDistance", 2000.0f);
}   // namespace ns_atexit_fAIIdleAnimationDistance

// @f4 0x142b72850
namespace ns_atexit_fAIIdleAnimationLargeCreatureDistanceMult {
// src: PC_PDB_2019 0x1429dd8a0: fAIIdleAnimationLargeCreatureDistanceMult. One definition, two functions: its dynamic initializer 0x1429dd8a0 and its atexit
// destructor 0x142b72850.
SettingT<GameSettingCollection> fAIIdleAnimationLargeCreatureDistanceMult("fAIIdleAnimationLargeCreatureDistanceMult", 3.0f);
}   // namespace ns_atexit_fAIIdleAnimationLargeCreatureDistanceMult

// @f4 0x142b72890
namespace ns_atexit_fAIIdleChatterDistance {
// src: PC_PDB_2019 0x1429dd910: fAIIdleChatterDistance. One definition, two functions: its dynamic initializer 0x1429dd910 and its atexit
// destructor 0x142b72890.
SettingT<GameSettingCollection> fAIIdleChatterDistance("fAIIdleChatterDistance", 1000.0f);
}   // namespace ns_atexit_fAIIdleChatterDistance

// @f4 0x142b728d0
namespace ns_atexit_fAIIdleWaitTime {
// src: PC_PDB_2019 0x1429dd980: fAIIdleWaitTime. One definition, two functions: its dynamic initializer 0x1429dd980 and its atexit
// destructor 0x142b728d0.
SettingT<GameSettingCollection> fAIIdleWaitTime("fAIIdleWaitTime", 1.0f);
}   // namespace ns_atexit_fAIIdleWaitTime

// @f4 0x142b72910
namespace ns_atexit_fAIIdleWaitTimeComplexScene {
// src: PC_PDB_2019 0x1429dd9f0: fAIIdleWaitTimeComplexScene. One definition, two functions: its dynamic initializer 0x1429dd9f0 and its atexit
// destructor 0x142b72910.
SettingT<GameSettingCollection> fAIIdleWaitTimeComplexScene("fAIIdleWaitTimeComplexScene", 3.0f);
}   // namespace ns_atexit_fAIIdleWaitTimeComplexScene

// @f4 0x142b72950
namespace ns_atexit_fAIInDialogueCameraPlayerDistanceEntry {
// src: PC_PDB_2019 0x1429dda60: fAIInDialogueCameraPlayerDistanceEntry. One definition, two functions: its dynamic initializer 0x1429dda60 and its atexit
// destructor 0x142b72950.
SettingT<GameSettingCollection> fAIInDialogueCameraPlayerDistanceEntry("fAIInDialogueCameraPlayerDistanceEntry", 250.0f);
}   // namespace ns_atexit_fAIInDialogueCameraPlayerDistanceEntry

// @f4 0x142b72990
namespace ns_atexit_fAIInDialogueCameraPlayerDistanceExit {
// src: PC_PDB_2019 0x1429ddad0: fAIInDialogueCameraPlayerDistanceExit. One definition, two functions: its dynamic initializer 0x1429ddad0 and its atexit
// destructor 0x142b72990.
SettingT<GameSettingCollection> fAIInDialogueCameraPlayerDistanceExit("fAIInDialogueCameraPlayerDistanceExit", 300.0f);
}   // namespace ns_atexit_fAIInDialogueCameraPlayerDistanceExit

// @f4 0x142b729d0
namespace ns_atexit_fAIInDialogueModeSlowDownPlayerDistance {
// src: PC_PDB_2019 0x1429ddb40: fAIInDialogueModeSlowDownPlayerDistance. One definition, two functions: its dynamic initializer 0x1429ddb40 and its atexit
// destructor 0x142b729d0.
SettingT<GameSettingCollection> fAIInDialogueModeSlowDownPlayerDistance("fAIInDialogueModeSlowDownPlayerDistance", 190.0f);
}   // namespace ns_atexit_fAIInDialogueModeSlowDownPlayerDistance

// @f4 0x142b72a10
namespace ns_atexit_fAIInDialogueModeWithPlayerDistance {
// src: PC_PDB_2019 0x1429ddbb0: fAIInDialogueModeWithPlayerDistance. One definition, two functions: its dynamic initializer 0x1429ddbb0 and its atexit
// destructor 0x142b72a10.
SettingT<GameSettingCollection> fAIInDialogueModeWithPlayerDistance("fAIInDialogueModeWithPlayerDistance", 250.0f);
}   // namespace ns_atexit_fAIInDialogueModeWithPlayerDistance

// @f4 0x142b72a50
namespace ns_atexit_fAIInDialogueModewithPlayerTimer {
// src: PC_PDB_2019 0x1429ddc20: fAIInDialogueModewithPlayerTimer. One definition, two functions: its dynamic initializer 0x1429ddc20 and its atexit
// destructor 0x142b72a50.
SettingT<GameSettingCollection> fAIInDialogueModewithPlayerTimer("fAIInDialogueModewithPlayerTimer", 30.0f);
}   // namespace ns_atexit_fAIInDialogueModewithPlayerTimer

// @f4 0x142b72a90
namespace ns_atexit_fAIInspectCommandTimer {
// src: PC_PDB_2019 0x1429ddc90: fAIInspectCommandTimer. One definition, two functions: its dynamic initializer 0x1429ddc90 and its atexit
// destructor 0x142b72a90.
SettingT<GameSettingCollection> fAIInspectCommandTimer("fAIInspectCommandTimer", 5.0f);
}   // namespace ns_atexit_fAIInspectCommandTimer

// @f4 0x142b72ad0
namespace ns_atexit_fAIInteriorHeadTrackMult {
// src: PC_PDB_2019 0x1429ddd00: fAIInteriorHeadTrackMult. One definition, two functions: its dynamic initializer 0x1429ddd00 and its atexit
// destructor 0x142b72ad0.
SettingT<GameSettingCollection> fAIInteriorHeadTrackMult("fAIInteriorHeadTrackMult", 0.5f);
}   // namespace ns_atexit_fAIInteriorHeadTrackMult

// @f4 0x142b72b10
namespace ns_atexit_fAIInteriorSpectatorDetection {
// src: PC_PDB_2019 0x1429ddd70: fAIInteriorSpectatorDetection. One definition, two functions: its dynamic initializer 0x1429ddd70 and its atexit
// destructor 0x142b72b10.
SettingT<GameSettingCollection> fAIInteriorSpectatorDetection("fAIInteriorSpectatorDetection", 600.0f);
}   // namespace ns_atexit_fAIInteriorSpectatorDetection

// @f4 0x142b72b50
namespace ns_atexit_fAIInteriorSpectatorDistance {
// src: PC_PDB_2019 0x1429ddde0: fAIInteriorSpectatorDistance. One definition, two functions: its dynamic initializer 0x1429ddde0 and its atexit
// destructor 0x142b72b50.
SettingT<GameSettingCollection> fAIInteriorSpectatorDistance("fAIInteriorSpectatorDistance", 200.0f);
}   // namespace ns_atexit_fAIInteriorSpectatorDistance

// @f4 0x142b72b90
namespace ns_atexit_fAILockDoorsSeenRecentlySeconds {
// src: PC_PDB_2019 0x1429dde50: fAILockDoorsSeenRecentlySeconds. One definition, two functions: its dynamic initializer 0x1429dde50 and its atexit
// destructor 0x142b72b90.
SettingT<GameSettingCollection> fAILockDoorsSeenRecentlySeconds("fAILockDoorsSeenRecentlySeconds", 5.0f);
}   // namespace ns_atexit_fAILockDoorsSeenRecentlySeconds

// @f4 0x142b72bd0
namespace ns_atexit_fAIMarkerDestinationRadius {
// src: PC_PDB_2019 0x1429ddec0: fAIMarkerDestinationRadius. One definition, two functions: its dynamic initializer 0x1429ddec0 and its atexit
// destructor 0x142b72bd0.
SettingT<GameSettingCollection> fAIMarkerDestinationRadius("fAIMarkerDestinationRadius", 25.0f);
}   // namespace ns_atexit_fAIMarkerDestinationRadius

// @f4 0x142b72c10
namespace ns_atexit_fAIMaxAngleRangeMovingToStartSceneDialogue {
// src: PC_PDB_2019 0x1429ddf30: fAIMaxAngleRangeMovingToStartSceneDialogue. One definition, two functions: its dynamic initializer 0x1429ddf30 and its atexit
// destructor 0x142b72c10.
SettingT<GameSettingCollection> fAIMaxAngleRangeMovingToStartSceneDialogue("fAIMaxAngleRangeMovingToStartSceneDialogue", 80.0f);
}   // namespace ns_atexit_fAIMaxAngleRangeMovingToStartSceneDialogue

// @f4 0x142b72c50
namespace ns_atexit_fAIMaxAngleRangeToStartSceneDialogue {
// src: PC_PDB_2019 0x1429ddfa0: fAIMaxAngleRangeToStartSceneDialogue. One definition, two functions: its dynamic initializer 0x1429ddfa0 and its atexit
// destructor 0x142b72c50.
SettingT<GameSettingCollection> fAIMaxAngleRangeToStartSceneDialogue("fAIMinAngleRangeToStartSceneDialogue", 10.0f);
}   // namespace ns_atexit_fAIMaxAngleRangeToStartSceneDialogue

// @f4 0x142b72c90
namespace ns_atexit_fAIMaxHeadTrackDistance {
// src: PC_PDB_2019 0x1429de010: fAIMaxHeadTrackDistance. One definition, two functions: its dynamic initializer 0x1429de010 and its atexit
// destructor 0x142b72c90.
SettingT<GameSettingCollection> fAIMaxHeadTrackDistance("fAIMaxHeadTrackDistance", 400.0f);
}   // namespace ns_atexit_fAIMaxHeadTrackDistance

// @f4 0x142b72cd0
namespace ns_atexit_fAIMaxHeadTrackDistanceFar {
// src: PC_PDB_2019 0x1429de080: fAIMaxHeadTrackDistanceFar. One definition, two functions: its dynamic initializer 0x1429de080 and its atexit
// destructor 0x142b72cd0.
SettingT<GameSettingCollection> fAIMaxHeadTrackDistanceFar("fAIMaxHeadTrackDistanceFar", 3000.0f);
}   // namespace ns_atexit_fAIMaxHeadTrackDistanceFar

// @f4 0x142b72d10
namespace ns_atexit_fAIMaxHeadTrackDistanceFromPC {
// src: PC_PDB_2019 0x1429de0f0: fAIMaxHeadTrackDistanceFromPC. One definition, two functions: its dynamic initializer 0x1429de0f0 and its atexit
// destructor 0x142b72d10.
SettingT<GameSettingCollection> fAIMaxHeadTrackDistanceFromPC("fAIMaxHeadTrackDistanceFromPC", 2000.0f);
}   // namespace ns_atexit_fAIMaxHeadTrackDistanceFromPC

// @f4 0x142b72d50
namespace ns_atexit_fAIMaxHeadTrackDistanceWhileMoving {
// src: PC_PDB_2019 0x1429de160: fAIMaxHeadTrackDistanceWhileMoving. One definition, two functions: its dynamic initializer 0x1429de160 and its atexit
// destructor 0x142b72d50.
SettingT<GameSettingCollection> fAIMaxHeadTrackDistanceWhileMoving("fAIMaxHeadTrackDistanceWhileMoving", 250.0f);
}   // namespace ns_atexit_fAIMaxHeadTrackDistanceWhileMoving

// @f4 0x142b72d90
namespace ns_atexit_fAIMaxLargeCreatureHeadTrackDistance {
// src: PC_PDB_2019 0x1429de1d0: fAIMaxLargeCreatureHeadTrackDistance. One definition, two functions: its dynamic initializer 0x1429de1d0 and its atexit
// destructor 0x142b72d90.
SettingT<GameSettingCollection> fAIMaxLargeCreatureHeadTrackDistance("fAIMaxLargeCreatureHeadTrackDistance", 12000.0f);
}   // namespace ns_atexit_fAIMaxLargeCreatureHeadTrackDistance

// @f4 0x142b72dd0
namespace ns_atexit_fAIMaxRangeOverrideMod {
// src: PC_PDB_2019 0x1429de240: fAIMaxRangeOverrideMod. One definition, two functions: its dynamic initializer 0x1429de240 and its atexit
// destructor 0x142b72dd0.
SettingT<GameSettingCollection> fAIMaxRangeOverrideMod("fAIMaxRangeOverrideMod", 2.0f);
}   // namespace ns_atexit_fAIMaxRangeOverrideMod

// @f4 0x142b72e10
namespace ns_atexit_fAIMaxWanderTime {
// src: PC_PDB_2019 0x1429de2b0: fAIMaxWanderTime. One definition, two functions: its dynamic initializer 0x1429de2b0 and its atexit
// destructor 0x142b72e10.
SettingT<GameSettingCollection> fAIMaxWanderTime("fAIMaxWanderTime", 100.0f);
}   // namespace ns_atexit_fAIMaxWanderTime

// @f4 0x142b72e50
namespace ns_atexit_fAIMinGreetingDistance {
// src: PC_PDB_2019 0x1429de320: fAIMinGreetingDistance. One definition, two functions: its dynamic initializer 0x1429de320 and its atexit
// destructor 0x142b72e50.
SettingT<GameSettingCollection> fAIMinGreetingDistance("fAIMinGreetingDistance", 150.0f);
}   // namespace ns_atexit_fAIMinGreetingDistance

// @f4 0x142b72e90
namespace ns_atexit_fAIMinLocationHeight {
// src: PC_PDB_2019 0x1429de390: fAIMinLocationHeight. One definition, two functions: its dynamic initializer 0x1429de390 and its atexit
// destructor 0x142b72e90.
SettingT<GameSettingCollection> fAIMinLocationHeight("fAIMinLocationHeight", 100.0f);
}   // namespace ns_atexit_fAIMinLocationHeight

// @f4 0x142b72ed0
namespace ns_atexit_fAIMinRangeOverrideMod {
// src: PC_PDB_2019 0x1429de400: fAIMinRangeOverrideMod. One definition, two functions: its dynamic initializer 0x1429de400 and its atexit
// destructor 0x142b72ed0.
SettingT<GameSettingCollection> fAIMinRangeOverrideMod("fAIMinRangeOverrideMod", 0.5f);
}   // namespace ns_atexit_fAIMinRangeOverrideMod

// @f4 0x142b72f10
namespace ns_atexit_fAIMoveCommandTimer {
// src: PC_PDB_2019 0x1429de470: fAIMoveCommandTimer. One definition, two functions: its dynamic initializer 0x1429de470 and its atexit
// destructor 0x142b72f10.
SettingT<GameSettingCollection> fAIMoveCommandTimer("fAIMoveCommandTimer", 20.0f);
}   // namespace ns_atexit_fAIMoveCommandTimer

// @f4 0x142b72f50
namespace ns_atexit_fAIMoveDistanceToRecalcFollowPath {
// src: PC_PDB_2019 0x1429de4e0: fAIMoveDistanceToRecalcFollowPath. One definition, two functions: its dynamic initializer 0x1429de4e0 and its atexit
// destructor 0x142b72f50.
SettingT<GameSettingCollection> fAIMoveDistanceToRecalcFollowPath("fAIMoveDistanceToRecalcFollowPath", 300.0f);
}   // namespace ns_atexit_fAIMoveDistanceToRecalcFollowPath

// @f4 0x142b72f90
namespace ns_atexit_fAIMoveDistanceToRecalcTravelPath {
// src: PC_PDB_2019 0x1429de550: fAIMoveDistanceToRecalcTravelPath. One definition, two functions: its dynamic initializer 0x1429de550 and its atexit
// destructor 0x142b72f90.
SettingT<GameSettingCollection> fAIMoveDistanceToRecalcTravelPath("fAIMoveDistanceToRecalcTravelPath", 300.0f);
}   // namespace ns_atexit_fAIMoveDistanceToRecalcTravelPath

// @f4 0x142b72fd0
namespace ns_atexit_fAIMoveDistanceToRecalcTravelToActor {
// src: PC_PDB_2019 0x1429de5c0: fAIMoveDistanceToRecalcTravelToActor. One definition, two functions: its dynamic initializer 0x1429de5c0 and its atexit
// destructor 0x142b72fd0.
SettingT<GameSettingCollection> fAIMoveDistanceToRecalcTravelToActor("fAIMoveDistanceToRecalcTravelToActor", 100.0f);
}   // namespace ns_atexit_fAIMoveDistanceToRecalcTravelToActor

// @f4 0x142b73010
namespace ns_atexit_fAIPatrolHysteresisWidth {
// src: PC_PDB_2019 0x1429de630: fAIPatrolHysteresisWidth. One definition, two functions: its dynamic initializer 0x1429de630 and its atexit
// destructor 0x142b73010.
SettingT<GameSettingCollection> fAIPatrolHysteresisWidth("fAIPatrolHysteresisWidth", 25.0f);
}   // namespace ns_atexit_fAIPatrolHysteresisWidth

// @f4 0x142b73050
namespace ns_atexit_fAIPatrolMinSecondsAtNormalFurniture {
// src: PC_PDB_2019 0x1429de6a0: fAIPatrolMinSecondsAtNormalFurniture. One definition, two functions: its dynamic initializer 0x1429de6a0 and its atexit
// destructor 0x142b73050.
SettingT<GameSettingCollection> fAIPatrolMinSecondsAtNormalFurniture("fAIPatrolMinSecondsAtNormalFurniture", 0.0f);
}   // namespace ns_atexit_fAIPatrolMinSecondsAtNormalFurniture

// @f4 0x142b73090
namespace ns_atexit_fAIPercentPCapSpokenRunEndResult {
// src: PC_PDB_2019 0x1429de710: fAIPercentPCapSpokenRunEndResult. One definition, two functions: its dynamic initializer 0x1429de710 and its atexit
// destructor 0x142b73090.
SettingT<GameSettingCollection> fAIPercentPCapSpokenRunEndResult("fAIPercentPCapSpokenRunEndResult", 0.3f);
}   // namespace ns_atexit_fAIPercentPCapSpokenRunEndResult

// @f4 0x142b730d0
namespace ns_atexit_fAIPercentSpokenRunEndResult {
// src: PC_PDB_2019 0x1429de780: fAIPercentSpokenRunEndResult. One definition, two functions: its dynamic initializer 0x1429de780 and its atexit
// destructor 0x142b730d0.
SettingT<GameSettingCollection> fAIPercentSpokenRunEndResult("fAIPercentSpokenRunEndResult", 0.3f);
}   // namespace ns_atexit_fAIPercentSpokenRunEndResult

// @f4 0x142b73110
namespace ns_atexit_fAIPercentSpokenRunStartSceneEnd {
// src: PC_PDB_2019 0x1429de7f0: fAIPercentSpokenRunStartSceneEnd. One definition, two functions: its dynamic initializer 0x1429de7f0 and its atexit
// destructor 0x142b73110.
SettingT<GameSettingCollection> fAIPercentSpokenRunStartSceneEnd("fAIPercentSpokenRunStartSceneEnd", 0.5f);
}   // namespace ns_atexit_fAIPercentSpokenRunStartSceneEnd

// @f4 0x142b73150
namespace ns_atexit_fAIPercentVoicePlayListenIdle {
// src: PC_PDB_2019 0x1429de860: fAIPercentVoicePlayListenIdle. One definition, two functions: its dynamic initializer 0x1429de860 and its atexit
// destructor 0x142b73150.
SettingT<GameSettingCollection> fAIPercentVoicePlayListenIdle("fAIPercentVoicePlayListenIdle", 70.0f);
}   // namespace ns_atexit_fAIPercentVoicePlayListenIdle

// @f4 0x142b73190
namespace ns_atexit_fAIPursueDistanceLineOfSight {
// src: PC_PDB_2019 0x1429de8d0: fAIPursueDistanceLineOfSight. One definition, two functions: its dynamic initializer 0x1429de8d0 and its atexit
// destructor 0x142b73190.
SettingT<GameSettingCollection> fAIPursueDistanceLineOfSight("fAIPursueDistanceLineOfSight", 2500.0f);
}   // namespace ns_atexit_fAIPursueDistanceLineOfSight

// @f4 0x142b731d0
namespace ns_atexit_fAIRandomChancePlayerInterrupt {
// src: PC_PDB_2019 0x1429de940: fAIRandomChancePlayerInterrupt. One definition, two functions: its dynamic initializer 0x1429de940 and its atexit
// destructor 0x142b731d0.
SettingT<GameSettingCollection> fAIRandomChancePlayerInterrupt("fAIRandomChancePlayerInterrupt", 100.0f);
}   // namespace ns_atexit_fAIRandomChancePlayerInterrupt

// @f4 0x142b73210
namespace ns_atexit_fAIRandomizeInitialLocationMinRadius {
// src: PC_PDB_2019 0x1429de9b0: fAIRandomizeInitialLocationMinRadius. One definition, two functions: its dynamic initializer 0x1429de9b0 and its atexit
// destructor 0x142b73210.
SettingT<GameSettingCollection> fAIRandomizeInitialLocationMinRadius("fAIRandomizeInitialLocationMinRadius", 200.0f);
}   // namespace ns_atexit_fAIRandomizeInitialLocationMinRadius

// @f4 0x142b73250
namespace ns_atexit_fAIRangeLineFormationSpacing {
// src: PC_PDB_2019 0x1429dea20: fAIRangeLineFormationSpacing. One definition, two functions: its dynamic initializer 0x1429dea20 and its atexit
// destructor 0x142b73250.
SettingT<GameSettingCollection> fAIRangeLineFormationSpacing("fAIRangeLineFormationSpacing", 50.0f);
}   // namespace ns_atexit_fAIRangeLineFormationSpacing

// @f4 0x142b73290
namespace ns_atexit_fAIRangeMinOffScreenRangingSpeed {
// src: PC_PDB_2019 0x1429dea90: fAIRangeMinOffScreenRangingSpeed. One definition, two functions: its dynamic initializer 0x1429dea90 and its atexit
// destructor 0x142b73290.
SettingT<GameSettingCollection> fAIRangeMinOffScreenRangingSpeed("fAIRangeMinOffScreenRangingSpeed", 2.5f);
}   // namespace ns_atexit_fAIRangeMinOffScreenRangingSpeed

// @f4 0x142b732d0
namespace ns_atexit_fAIRangeSideSwitchCooldown {
// src: PC_PDB_2019 0x1429deb00: fAIRangeSideSwitchCooldown. One definition, two functions: its dynamic initializer 0x1429deb00 and its atexit
// destructor 0x142b732d0.
SettingT<GameSettingCollection> fAIRangeSideSwitchCooldown("fAIRangeSideSwitchCooldown", 5.0f);
}   // namespace ns_atexit_fAIRangeSideSwitchCooldown

// @f4 0x142b73310
namespace ns_atexit_fAIRangeStartIdlingCooldown {
// src: PC_PDB_2019 0x1429deb70: fAIRangeStartIdlingCooldown. One definition, two functions: its dynamic initializer 0x1429deb70 and its atexit
// destructor 0x142b73310.
SettingT<GameSettingCollection> fAIRangeStartIdlingCooldown("fAIRangeStartIdlingCooldown", 15.0f);
}   // namespace ns_atexit_fAIRangeStartIdlingCooldown

// @f4 0x142b73350
namespace ns_atexit_fAIRangeWaypointVelocityFactor {
// src: PC_PDB_2019 0x1429debe0: fAIRangeWaypointVelocityFactor. One definition, two functions: its dynamic initializer 0x1429debe0 and its atexit
// destructor 0x142b73350.
SettingT<GameSettingCollection> fAIRangeWaypointVelocityFactor("fAIRangeWaypointVelocityFactor", 2.0f);
}   // namespace ns_atexit_fAIRangeWaypointVelocityFactor

// @f4 0x142b73390
namespace ns_atexit_fAIReturnFaceTimer {
// src: PC_PDB_2019 0x1429dec50: fAIReturnFaceTimer. One definition, two functions: its dynamic initializer 0x1429dec50 and its atexit
// destructor 0x142b73390.
SettingT<GameSettingCollection> fAIReturnFaceTimer("fAIReturnFaceTimer", 20.0f);
}   // namespace ns_atexit_fAIReturnFaceTimer

// @f4 0x142b733d0
namespace ns_atexit_fAIRevertToScriptTracking {
// src: PC_PDB_2019 0x1429decc0: fAIRevertToScriptTracking. One definition, two functions: its dynamic initializer 0x1429decc0 and its atexit
// destructor 0x142b733d0.
SettingT<GameSettingCollection> fAIRevertToScriptTracking("fAIRevertToScriptTracking", -3.0f);
}   // namespace ns_atexit_fAIRevertToScriptTracking

// @f4 0x142b73410
namespace ns_atexit_fAIShoutMinAimSeconds {
// src: PC_PDB_2019 0x1429ded30: fAIShoutMinAimSeconds. One definition, two functions: its dynamic initializer 0x1429ded30 and its atexit
// destructor 0x142b73410.
SettingT<GameSettingCollection> fAIShoutMinAimSeconds("fAIShoutMinAimSeconds", 2.0f);
}   // namespace ns_atexit_fAIShoutMinAimSeconds

// @f4 0x142b73450
namespace ns_atexit_fAIShoutRetryDelaySeconds {
// src: PC_PDB_2019 0x1429deda0: fAIShoutRetryDelaySeconds. One definition, two functions: its dynamic initializer 0x1429deda0 and its atexit
// destructor 0x142b73450.
SettingT<GameSettingCollection> fAIShoutRetryDelaySeconds("fAIShoutRetryDelaySeconds", 4.0f);
}   // namespace ns_atexit_fAIShoutRetryDelaySeconds

// @f4 0x142b73490
namespace ns_atexit_fAIShoutToleranceDegrees {
// src: PC_PDB_2019 0x1429dee10: fAIShoutToleranceDegrees. One definition, two functions: its dynamic initializer 0x1429dee10 and its atexit
// destructor 0x142b73490.
SettingT<GameSettingCollection> fAIShoutToleranceDegrees("fAIShoutToleranceDegrees", 5.0f);
}   // namespace ns_atexit_fAIShoutToleranceDegrees

// @f4 0x142b734d0
namespace ns_atexit_fAISocialRadiusToTriggerConversation {
// src: PC_PDB_2019 0x1429dee80: fAISocialRadiusToTriggerConversation. One definition, two functions: its dynamic initializer 0x1429dee80 and its atexit
// destructor 0x142b734d0.
SettingT<GameSettingCollection> fAISocialRadiusToTriggerConversation("fAISocialRadiusToTriggerConversation", 900.0f);
}   // namespace ns_atexit_fAISocialRadiusToTriggerConversation

// @f4 0x142b73510
namespace ns_atexit_fAISocialRadiusToTriggerConversationInterior {
// src: PC_PDB_2019 0x1429deef0: fAISocialRadiusToTriggerConversationInterior. One definition, two functions: its dynamic initializer 0x1429deef0 and its atexit
// destructor 0x142b73510.
SettingT<GameSettingCollection> fAISocialRadiusToTriggerConversationInterior("fAISocialRadiusToTriggerConversationInterior", 500.0f);
}   // namespace ns_atexit_fAISocialRadiusToTriggerConversationInterior

// @f4 0x142b73550
namespace ns_atexit_fAISocialTimerForConversationsMax {
// src: PC_PDB_2019 0x1429def60: fAISocialTimerForConversationsMax. One definition, two functions: its dynamic initializer 0x1429def60 and its atexit
// destructor 0x142b73550.
SettingT<GameSettingCollection> fAISocialTimerForConversationsMax("fAISocialTimerForConversationsMax", 30.0f);
}   // namespace ns_atexit_fAISocialTimerForConversationsMax

// @f4 0x142b73590
namespace ns_atexit_fAISocialTimerForConversationsMin {
// src: PC_PDB_2019 0x1429defd0: fAISocialTimerForConversationsMin. One definition, two functions: its dynamic initializer 0x1429defd0 and its atexit
// destructor 0x142b73590.
SettingT<GameSettingCollection> fAISocialTimerForConversationsMin("fAISocialTimerForConversationsMin", 5.0f);
}   // namespace ns_atexit_fAISocialTimerForConversationsMin

// @f4 0x142b735d0
namespace ns_atexit_fAISocialTimerToWaitForEvent {
// src: PC_PDB_2019 0x1429df040: fAISocialTimerToWaitForEvent. One definition, two functions: its dynamic initializer 0x1429df040 and its atexit
// destructor 0x142b735d0.
SettingT<GameSettingCollection> fAISocialTimerToWaitForEvent("fAISocialTimerToWaitForEvent", 20.0f);
}   // namespace ns_atexit_fAISocialTimerToWaitForEvent

// @f4 0x142b73610
namespace ns_atexit_fAISocialchanceForConversation {
// src: PC_PDB_2019 0x1429df0b0: fAISocialchanceForConversation. One definition, two functions: its dynamic initializer 0x1429df0b0 and its atexit
// destructor 0x142b73610.
SettingT<GameSettingCollection> fAISocialchanceForConversation("fAISocialchanceForConversation", 60.0f);
}   // namespace ns_atexit_fAISocialchanceForConversation
