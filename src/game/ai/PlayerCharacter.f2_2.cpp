// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x140eb71f0
namespace ns_PlayerCharacter_CloseEnoughForPlayerToActivate {
extern float fActivatePickLength_G_uValue_str;

struct BSFixedString
{
    uint8_t data[0x10];
};

struct UI
{
    bool GetMenuOpen(const BSFixedString& name);
};

extern UI* BSTSingletonSDMBase_pinstanceS_26;

struct __declspec(align(16)) NiPoint3A
{
    float x;
    float y;
    float z;
    float w;
};

struct OBJ_REFR
{
    uint8_t pad[0x10];
    NiPoint3A Location;
};

struct TESObjectREFR
{
    uint8_t pad[0xc0];
    OBJ_REFR data;
};

struct PlayerCharacter
{
    uint8_t pad[0xd0];
    NiPoint3A Location;
    uint8_t pad2[0xbf4];
    float fTelekinesisDistance;

    bool CloseEnoughForPlayerToActivate(const TESObjectREFR* apRef) const;
};

const BSFixedString& InterfaceStrings_QWorkshopMenu();

// src: PC_PDB_2019 0x140eb71f0
bool PlayerCharacter::CloseEnoughForPlayerToActivate(const TESObjectREFR* apRef) const
{
    bool result = false;
    if (apRef != nullptr)
    {
        UI* ui = BSTSingletonSDMBase_pinstanceS_26;
        if (!ui->GetMenuOpen(InterfaceStrings_QWorkshopMenu()))
        {
            float telek = fTelekinesisDistance;
            float range = fActivatePickLength_G_uValue_str;
            __m128 delta = _mm_sub_ps(_mm_load_ps(&apRef->data.Location.x), _mm_load_ps(&this->Location.x));
            if (range <= telek)
                range = telek;
            float dx = delta.m128_f32[0];
            float dy = delta.m128_f32[1];
            float dz = delta.m128_f32[2];
            float dist2 = dy * dy;
            dist2 += dx * dx;
            dist2 += dz * dz;
            if (range * range >= dist2)
                result = true;
        }
    }
    return result;
}
}   // namespace ns_PlayerCharacter_CloseEnoughForPlayerToActivate

// @f4 0x140ebd2f0
namespace ns_PlayerCharacter_UpdateTimers {
// src: PC_PDB_2019 0x140ebd2f0 (declaration types; members are read and written at byte offsets)

extern float real_3fc00000;
extern float fSortActorDistanceListTimer_uValue_str;
extern float fChaseDetectionTimerSetting_uValue_str;
extern float fConcussionIModInterval_uValue_str;
extern float fLowHealthIModTimer;
extern float fConcussionIModTimer;
extern float fLowHealthIModInterval_uValue_str;
extern float appTimer_fDelta;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern uint64_t BSTSingletonSDMBase_pinstanceS_7;
extern uint64_t BSTSingletonSDMBase_pinstanceS_15;
extern uint8_t bshouldPlayLowHealthIMod;
extern uint8_t bShouldPlayConcussionIMod;
float TESObjectREFR_GetWeightInContainer(uint8_t*);
float Actor_GetHealthPercentage_void(uint8_t*);
float AIProcess_GetGreetingTimer(uint8_t*);
float AIProcess_GetDetectionModifierTimer(uint8_t*);
uint8_t* ImageSpaceModifierInstanceForm_Trigger(uint8_t*, float, uint8_t*);
uint8_t* TESImageSpaceModifier_GetConcussion();
void AIProcess_SetDetectionModifier(uint8_t*, float);
void AIProcess_SetGreetingTimer(uint64_t, float);
void AIProcess_ModDetectionModifierTimer(uint8_t*);
void AIProcess_HandleExtraArrow3DUpdate(uint8_t*, uint8_t*, bool);
void AIProcess_UpdateTimers(uint8_t*, uint8_t*, float);
void PlayerCharacter_CheckGetAwayFromGuards(uint8_t*);
void PlayerCharacter_UpdateTopicInfoSayOnce(uint8_t*);
void PlayerCharacter_UpdateRepeatableSpeechChallengeTopicInfo(uint8_t*);
void FireLowHealthIMod_float(float);
void ProcessLists_RebuildActorsCloseToPlayer(uint8_t*);

void PlayerCharacter_UpdateTimers(uint8_t* self, float a1)
{
    float v0;
    float v1;
    float v2;
    float v3;
    float v4;
    float v5;
    float v6;
    float v7;
    float v8;
    float v9;
    float v10;
    float v11;
    float v12;
    float t0;
    float t1;
    uint64_t t2;
    float r3;
    uint64_t t4;
    float t5;
    float t6;
    float t7;
    float t8;
    uint64_t t9;
    float t10;
    float t11;
    float r12;
    float t13;
    float t14;
    uint8_t* r15;
    float t16;
    uint64_t t17;
    float r18;
    uint64_t t19;
    float t20;
    float r21;
    float t22;
    float t23;
    float t24;
    t0 = *(float*)(self + 0x3a0);
    if (!(t0 <= 0.0f)) {
        t1 = appTimer_fDelta;
        *(float*)(self + 0x3a0) = (t0 - t1);
        v0 = (t0 - t1);
    } else {
        *(uint32_t*)(self + 0x39c) = 0;
        v0 = t0;
    }
    t2 = *(uint64_t*)(self + 0x300);
    r3 = AIProcess_GetDetectionModifierTimer((uint8_t*)t2);
    t4 = *(uint64_t*)(self + 0x300);
    if (!(r3 <= 0.0f)) {
        AIProcess_ModDetectionModifierTimer((uint8_t*)t4);
    } else {
        AIProcess_SetDetectionModifier((uint8_t*)t4, 0.0f);
    }
    if (((uint8_t)(*(uint8_t*)(self + 0xdfe) & (uint8_t)0x8) != (uint8_t)0x0)) {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)BSTSingletonSDMBase_pinstanceS_7 + 0x4c) == (uint8_t)0x0)) {
            t5 = *(float*)(self + 0xcbc);
            if (!(t5 > 0.0f)) {
                PlayerCharacter_CheckGetAwayFromGuards(self);
                v1 = fChaseDetectionTimerSetting_uValue_str;
            } else {
                v1 = (t5 - appTimer_fDelta);
            }
            *(float*)(self + 0xcbc) = v1;
        }
    }
    t6 = *(float*)(self + 0xa0c);
    if (!(t6 <= 0.0f)) {
        *(float*)(self + 0xa0c) = (t6 - a1);
        v2 = (t6 - a1);
    } else {
        *(uint32_t*)(self + 0xa0c) = 0xbf800000u;
        v2 = t6;
    }
    t7 = *(float*)(self + 0xa14);
    if (!(t7 <= 0.0f)) {
        *(float*)(self + 0xa14) = (t7 - a1);
        v3 = (t7 - a1);
    } else {
        *(uint32_t*)(self + 0xa14) = 0xbf800000u;
        v3 = t7;
    }
    t8 = *(float*)(self + 0xbbc);
    if (!(t8 > 0.0f)) {
        ProcessLists_RebuildActorsCloseToPlayer((uint8_t*)BSTSingletonSDMBase_pinstanceS_15);
        v4 = fSortActorDistanceListTimer_uValue_str;
    } else {
        v4 = (t8 - a1);
    }
    t9 = *(uint64_t*)(self + 0x300);
    *(float*)(self + 0xbbc) = v4;
    AIProcess_HandleExtraArrow3DUpdate((uint8_t*)t9, self, true);
    PlayerCharacter_UpdateTopicInfoSayOnce(self);
    PlayerCharacter_UpdateRepeatableSpeechChallengeTopicInfo(self);
    if (((uint8_t)((uint8_t)*(uint8_t*)(self + 0xdfe) & (uint8_t)0x1) == (uint8_t)0x0)) {
        if (((uint8_t)(*(uint8_t*)(self + 0xdfd) & (uint8_t)0x80) == (uint8_t)0x0)) {
            if (((uint8_t)((uint8_t)*(uint8_t*)(self + 0xdfe) & (uint8_t)0x2) == (uint8_t)0x0)) {
                AIProcess_UpdateTimers((uint8_t*)*(uint64_t*)(self + 0x300), self, a1);
            }
        }
    }
    TESObjectREFR_GetWeightInContainer(self);
    t10 = *(float*)(self + 0xb9c);
    if (!(t10 <= 0.0f)) {
        if (!((t10 - a1) >= 0.0f)) {
            v5 = 0.0f;
        } else {
            v5 = (t10 - a1);
        }
        *(float*)(self + 0xb9c) = v5;
        v6 = v5;
    } else {
        v6 = t10;
    }
    if ((bshouldPlayLowHealthIMod != (uint8_t)0x0)) {
        t11 = fLowHealthIModTimer;
        fLowHealthIModTimer = (t11 - a1);
        if (!((t11 - a1) > 0.0f)) {
            r12 = Actor_GetHealthPercentage_void(self);
            FireLowHealthIMod_float(r12);
            t13 = fLowHealthIModInterval_uValue_str;
            fLowHealthIModTimer = t13;
            v7 = t13;
        } else {
            v7 = (t11 - a1);
        }
        v8 = v7;
    } else {
        v8 = v6;
    }
    if ((bShouldPlayConcussionIMod != (uint8_t)0x0)) {
        t14 = fConcussionIModTimer;
        fConcussionIModTimer = (t14 - a1);
        if (!((t14 - a1) >= 0.0f)) {
            r15 = TESImageSpaceModifier_GetConcussion();
            ImageSpaceModifierInstanceForm_Trigger(r15, real_3fc00000, 0);
            t16 = fConcussionIModInterval_uValue_str;
            fConcussionIModTimer = t16;
            v9 = t16;
        } else {
            v9 = (t14 - a1);
        }
        v10 = v9;
    } else {
        v10 = v8;
    }
    t17 = *(uint64_t*)(self + 0x300);
    r18 = AIProcess_GetGreetingTimer((uint8_t*)t17);
    if (!(r18 <= 0.0f)) {
        t19 = *(uint64_t*)(self + 0x300);
        t20 = appTimer_fDelta;
        r21 = AIProcess_GetGreetingTimer((uint8_t*)t19);
        AIProcess_SetGreetingTimer(*(uint64_t*)(self + 0x300), (r21 - t20));
    } else {
        *(uint32_t*)(self + 0xd78) = BSUntypedPointerHandle_21_5_hNull;
    }
    t22 = *(float*)(self + 0xd8c);
    if (!(t22 <= 0.0f)) {
        *(float*)(self + 0xd8c) = (t22 - a1);
        v11 = (t22 - a1);
    } else {
        *(uint32_t*)(self + 0xd8c) = 0xbf800000u;
        v11 = t22;
    }
    t23 = *(float*)(self + 0xce0);
    if (!(t23 <= 0.0f)) {
        t24 = appTimer_fDelta;
        *(float*)(self + 0xce0) = (t23 - t24);
        v12 = (t23 - t24);
    } else {
        v12 = t23;
    }
}
}   // namespace ns_PlayerCharacter_UpdateTimers

// @f4 0x140ebdf00
namespace ns_PlayerCharacter_UpdateNearbyMapMarkers {
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned int uiHandle;
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other) throw()
      : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() throw() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
  operator T *() const throw() { return pObject; }
};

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

class MapMarkerData;
class TESWorldSpace;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xd0 - 0x30];
  NiPoint3A location;
  bool TestFlag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
  MapMarkerData *GetMapMarkerData() throw();
  TESWorldSpace *GetWorldspace() throw();
  float GetRadius() const throw();
};
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >>
         11) != iIndex) {
      aHandle.uiHandle = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}

template <class Event> class BSTEventSource {
public:
  void Notify(const Event &arEvent) throw();
};

namespace TravelMarkerStateChange {
struct Event {
  Event(const unsigned &handle, MapMarkerData *apMarkerData) throw() {
    pMarkerData = apMarkerData;
    hMarker = handle;
    eState = 0;
    bFlag = true;
  }
  unsigned int hMarker;
  MapMarkerData *pMarkerData;
  int eState;
  bool bFlag;
};
} // namespace TravelMarkerStateChange

extern BSTEventSource<TravelMarkerStateChange::Event> &TravelMarkerStateChange_QEventSource() throw();

class MapMarkerData {
public:
  bool GetVisible() const throw();
  bool GetTravelLoc() const throw();
  const char *GetLocationName() const throw();
  void SetVisible(bool) throw();
  void SetTravelLoc(bool) throw();
};
class TESObjectWEAP;
class Actor : public TESObjectREFR {
public:
  void RewardExperience(float, bool, TESObjectREFR *, TESObjectWEAP *) throw();
};
struct XPChangeData {
  unsigned playerLevel;
  float initialExperiencePoints, experiencePointsAdded;
  bool syncedXP;
};
template <class T> struct BSTOptional {
  T value;
  bool engaged;
  void Reset() {
    if (engaged) {
      engaged = false;
      value.~T();
    }
  }
};
namespace SendHUDMessage {
void ShowLocationName(const char *) throw();
void ShowDiscoveryNotification(const MapMarkerData &,
                               const XPChangeData &) throw();
} // namespace SendHUDMessage
class BGSEntryPoint {
public:
  enum ENTRY_POINT { ModifyDiscoveryExperience = 0x78 };
  static bool HandleEntryPoint(ENTRY_POINT, Actor *, ...) throw();
};
class BSPrecisionTimer {
public:
  static __int64 GetTimer() throw();
};
extern BSSpinLock MapMarkerLock_2;
extern TESObjectREFR *pPlayer_2;
extern unsigned S112_PlayerCharacter;
extern __int64 timeout_PlayerCharacter, timeout_iTargetTime;
extern unsigned timeout_uiUpdateCount;
extern bool timeout_bStopped;
extern float fMapMarkerUpdateTime_uValue_str, BSPrecisionTimer_fFrequencyMS;
extern int iXPRewardDiscoverMapMarker_uValue_str;
template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};
class PlayerCharacter : public Actor {
public:
  char actorState[0x738 - 0xe0];
  BSTArray<BSPointerHandle<TESObjectREFR>> CurrentMapMarkers;
  char playerState[0xa54 - 0x750];
  unsigned uiMapMarkerIterator;
  char locationState[0xde0 - 0xa58];
  BSTOptional<XPChangeData> syncedXPChange;
  char discoveryState[0xdfc - 0xde0 - sizeof(BSTOptional<XPChangeData>)];
  bool insideMemoryHUDMode : 1;
  bool xpSyncedWithHUDNotification : 1;

protected:
  void UpdateNearbyMapMarkers() throw();
};
// src: PC_PDB_2019 0x140ebdf00
void PlayerCharacter::UpdateNearbyMapMarkers() throw() {
  BSAutoLock<BSSpinLock> guard(MapMarkerLock_2);
  TESWorldSpace *world = pPlayer_2->GetWorldspace();
  if (world) {
    unsigned index = uiMapMarkerIterator;
    if (!(S112_PlayerCharacter & 1)) {
      S112_PlayerCharacter |= 1;
      timeout_PlayerCharacter = 0;
      timeout_iTargetTime = 0;
    }
    float budget = fMapMarkerUpdateTime_uValue_str;
    timeout_uiUpdateCount = 0;
    timeout_bStopped = false;
    timeout_PlayerCharacter = BSPrecisionTimer::GetTimer();
    timeout_iTargetTime = static_cast<__int64>(BSPrecisionTimer_fFrequencyMS * budget);
    for (; index < CurrentMapMarkers.size; ++index) {
      NiPointer<TESObjectREFR> spref;
      BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::
          GetSmartPointer(CurrentMapMarkers[index], spref);
      if (spref && !spref.pObject->TestFlag(11) &&
          spref.pObject->GetWorldspace() == world) {
        MapMarkerData *marker = spref.pObject->GetMapMarkerData();
        if (marker) {
          float distanceSq = (spref.pObject->location - location).SqrLength();
          float radius = spref.pObject->GetRadius();
          if (distanceSq < radius * radius) {
            if (marker->GetVisible() && marker->GetTravelLoc()) {
              SendHUDMessage::ShowLocationName(marker->GetLocationName());
            } else {
              marker->SetVisible(true);
              marker->SetTravelLoc(true);
              spref.pObject->AddChange(0x80000000);
              float fvalue = static_cast<float>(iXPRewardDiscoverMapMarker_uValue_str);
              BGSEntryPoint::HandleEntryPoint(
                  BGSEntryPoint::ModifyDiscoveryExperience, this, &fvalue);
              xpSyncedWithHUDNotification = true;
              RewardExperience(fvalue, false, 0, 0);
              SendHUDMessage::ShowDiscoveryNotification(*marker,
                                                        syncedXPChange.value);
              xpSyncedWithHUDNotification = false;
              syncedXPChange.Reset();
              const unsigned handle = CurrentMapMarkers[index].uiHandle;
              TravelMarkerStateChange_QEventSource().Notify(
                  TravelMarkerStateChange::Event(handle, marker));
            }
          }
        }
      }
      if (!timeout_bStopped && ++timeout_uiUpdateCount >= 5) {
        timeout_uiUpdateCount = 0;
        timeout_bStopped =
            BSPrecisionTimer::GetTimer() - timeout_PlayerCharacter > timeout_iTargetTime;
      }
      if (timeout_bStopped)
        break;
    }
    uiMapMarkerIterator = index < CurrentMapMarkers.size ? index : 0;
  }
}
}   // namespace ns_PlayerCharacter_UpdateNearbyMapMarkers
