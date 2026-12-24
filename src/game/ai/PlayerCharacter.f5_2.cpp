// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <stdint.h>
#include <math.h>
#include <new.h>
#include "NiRefObject.h"
#include "BSTSingletonImplicit.h"

// @f4 0x140e9c730
namespace ns_PlayerCharacter_CanFastTravel {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() {
    _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount));
  }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) &
         0x3ff) == 0)
      DeleteThis();
  }
  uint32_t uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

template <class T, class H> class BSPointerHandle : public H {};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
class BGSKeyword;
class ActorValueInfo;
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const;
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
  virtual bool HasKeyword(const BGSKeyword *, unsigned) const;
};
class MagicTarget {
public:
  virtual ~MagicTarget();
  bool IsTakingHealthDamageFromActiveEffect();
};
class TESObjectCELL;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0x50 - 0x30];
  IKeywordFormBase keywords;
  ActorValueOwner actorValues;
  char worldState[0xb8 - 0x60];
  TESObjectCELL *parentCell;
  char cellState[0x110 - 0xc0];
  ObjectHandle GetHandle();
};
class Actor : public TESObjectREFR, public MagicTarget {
public:
  char actorState[0x43c - 0x118];
  unsigned uiFlags;
  bool IsRestrained() const { return ((uiFlags >> 3) & 1) != 0; }
};
class RefrInteraction {
public:
  virtual ~RefrInteraction();
  virtual void slot1();
  virtual void slot2();
  virtual int GetType() const;
  long refCount;
};
struct InteractionPtr {
  RefrInteraction *pObject;
  InteractionPtr() : pObject(0) {}
  ~InteractionPtr() {
    RefrInteraction *p = pObject;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
class DynamicMemoryManagementPol;
template <class Char, int N, class Policy> class BSStringT {
public:
  bool Set(const Char *, unsigned __int64 = 0);
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
class ProcessLists;
class BSInputEnableManager;
class BGSSynchronizedAnimationManager {
public:
  bool IsReferenceInSynchronizedScene(ObjectHandle) const;
};
class PipboyMapData {
public:
  ObjectHandle GetTravelLocationRefr(unsigned) const;
};
class PipboyDataManager {
public:
  char otherData[0x7f0];
  PipboyMapData map;
};
class PlayerCharacter : public Actor {
public:
  char playerState[0xdfe - 0x440];
  unsigned char travelFlags;
  bool GetCanTravelToDestByFlyingMount(ObjectHandle) const;
  bool CanFastTravel(unsigned auiMarkerID, BSString &arFailureMessage);
};
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_15;
extern PlayerCharacter *pPlayer_2;
extern BSInputEnableManager *BSTSingletonSDMBase_pinstanceS_20;
extern ActorValueInfo *FastTravelSkipEncumberanceTest_DO_pForm;
extern BGSSynchronizedAnimationManager *BSTSingletonSDMBase_pinstanceS_73;
extern BGSKeyword *PassengerMountCanFastTravel_DO_pForm;
extern PipboyDataManager *BSTSingletonSDMBase_pinstanceS_40;
extern bool Actor_IsPassengerOnMount(Actor const *self);
extern bool ProcessLists_AreHostileActorsNear(ProcessLists *self, void *apHostileActorArray);
extern bool ProcessLists_IsActorTargetingREFinPackage(ProcessLists *self,
                          class TESObjectREFR const *apActor, int apType,
                          bool bOnlyHigh);

extern bool BSInputEnableManager_OtherEventEnabled_u_int(BSInputEnableManager const *self,
                          unsigned int auiOtherEventFlags);
extern bool Actor_IsOverEncumbered(Actor const *self);
extern bool Actor_IsJumping(Actor *self);
extern bool Actor_IsKnockedOut(Actor const *self);
extern bool TESObjectREFR_GetInteraction(TESObjectREFR const *self, void *arspOut);
extern bool RefrInteraction_GetTargetAsActor(RefrInteraction const *self, void *arspActor);
extern class TESWorldSpace *TESObjectREFR_GetWorldSpace(TESObjectREFR const *self);
extern bool TESObjectCELL_CantTravelFrom(TESObjectCELL *self);
extern bool TESWorldSpace_CantTravelFrom(TESWorldSpace const *self);
extern bool Actor_IsOnMount(Actor const *self);
extern const char *sNoFastTravelHostileActorsNear_uValue_str;
extern const char *sNoFastTravelAlarm_uValue_str;
extern const char *sFastTravelNoTravelHealthDamage_uValue_str;
extern const char *sNoFastTravelScriptBlock_uValue_str;
extern const char *sNoFastTravelOverencumbered_uValue_str;
extern const char *sNoFastTravelInAir_uValue_str;
extern const char *sNoFastTravelDefault_uValue_str;
extern const char *sNoFastTravelCell_uValue_str;
extern const char *sNoFastTravelVertibirdExterior_uValue_str;
inline bool IsInScene(BGSSynchronizedAnimationManager *mgr,
                      TESObjectREFR &ref) {
  return mgr->IsReferenceInSynchronizedScene(ref.GetHandle());
}
// src: PC_PDB_2019 0x140e9c730
bool PlayerCharacter::CanFastTravel(unsigned auiMarkerID,
                                    BSString &arFailureMessage) {
  bool allowed = true;
  bool passenger = Actor_IsPassengerOnMount(this);
  if (!passenger && ProcessLists_AreHostileActorsNear(BSTSingletonSDMBase_pinstanceS_15, 0)) {
    arFailureMessage.Set(sNoFastTravelHostileActorsNear_uValue_str);
    allowed = false;
  } else if (ProcessLists_IsActorTargetingREFinPackage(BSTSingletonSDMBase_pinstanceS_15, pPlayer_2, 21, false)) {
    arFailureMessage.Set(sNoFastTravelAlarm_uValue_str);
    allowed = false;
  } else if (IsTakingHealthDamageFromActiveEffect()) {
    arFailureMessage.Set(sFastTravelNoTravelHealthDamage_uValue_str);
    allowed = false;
  } else if (!BSInputEnableManager_OtherEventEnabled_u_int(BSTSingletonSDMBase_pinstanceS_20, 4)) {
    arFailureMessage.Set(sNoFastTravelScriptBlock_uValue_str);
    allowed = false;
  } else if ((!FastTravelSkipEncumberanceTest_DO_pForm ||
              actorValues.GetActorValue(*FastTravelSkipEncumberanceTest_DO_pForm) == 0.f) &&
             Actor_IsOverEncumbered(pPlayer_2)) {
    arFailureMessage.Set(sNoFastTravelOverencumbered_uValue_str);
    allowed = false;
  } else if (!passenger && Actor_IsJumping(this)) {
    arFailureMessage.Set(sNoFastTravelInAir_uValue_str);
    allowed = false;
  } else if (Actor_IsKnockedOut(this) || IsRestrained() ||
             IsInScene(BSTSingletonSDMBase_pinstanceS_73, *this) || (travelFlags & 2)) {
    arFailureMessage.Set(sNoFastTravelDefault_uValue_str);
    allowed = false;
  } else {
    if (passenger) {
      InteractionPtr spint;
      if (TESObjectREFR_GetInteraction(this, &spint) && spint.pObject->GetType() == 1) {
        NiPointer<Actor> spmount;
        if (RefrInteraction_GetTargetAsActor(spint.pObject, &spmount) &&
            !spmount->keywords.HasKeyword(PassengerMountCanFastTravel_DO_pForm, 0)) {
          arFailureMessage.Set(sNoFastTravelDefault_uValue_str);
          allowed = false;
        }
      }
    }
    if (allowed) {
      TESObjectCELL *cell = parentCell;
      TESWorldSpace *world = TESObjectREFR_GetWorldSpace(this);
      if ((cell && TESObjectCELL_CantTravelFrom(cell)) || (world && TESWorldSpace_CantTravelFrom(world))) {
        arFailureMessage.Set(sNoFastTravelCell_uValue_str);
        allowed = false;
      } else if (auiMarkerID != ~0u && Actor_IsOnMount(this) &&
                 !GetCanTravelToDestByFlyingMount(
                     BSTSingletonSDMBase_pinstanceS_40->map.GetTravelLocationRefr(auiMarkerID))) {
        arFailureMessage.Set(sNoFastTravelVertibirdExterior_uValue_str);
        allowed = false;
      }
    }
  }
  return allowed;
}
}   // namespace ns_PlayerCharacter_CanFastTravel

// @f4 0x140ea5ab0
namespace ns_PlayerCharacter_UpdateAnimation {
// Stand-in declarations of the classes this function touches; fields the shared headers do not have yet
// are named at their offsets.
class Actor;
class BipedAnim;
class NiPoint3;
class IPostAnimationChannelUpdateFunctor;
struct BSTSmartPointerIntrusiveRefCount;

// The engine's reference-counting pointer.
template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* pPtr;
};

// What one animation graph update needs to know.
struct BSAnimationUpdateData {
    BSAnimationUpdateData(float afDeltaTime,
                          const NiPoint3* apOptionalEyePosition = NULL,
                          IPostAnimationChannelUpdateFunctor* apUpdateFunctor = NULL,
                          unsigned short ausMinUpdateBones = 0,
                          bool abForceUpdate = false,
                          bool abCanInterpolate = true,
                          bool abVisible = true,
                          bool abEnableFootIK = true)
        : fDeltaTime(afDeltaTime)
        , pOptionalEyePosition(apOptionalEyePosition)
        , pUpdateFunctor(apUpdateFunctor)
        , usMinUpdateBones(ausMinUpdateBones)
        , bForceUpdate(abForceUpdate)
        , bCanInterpolate(abCanInterpolate)
        , bVisible(abVisible)
        , bEnableFootIK(abEnableFootIK)
    {
    }

    float fDeltaTime;
    const NiPoint3* pOptionalEyePosition;
    IPostAnimationChannelUpdateFunctor* pUpdateFunctor;
    unsigned short usMinUpdateBones;
    bool bForceUpdate;
    bool bCanInterpolate;
    bool bVisible;
    bool bEnableFootIK;
};

// The animation graph variables of one holder.
class IAnimationGraphManagerHolder {
public:
    virtual void unkvf000() = 0;
    virtual void unkvf008() = 0;
    virtual void unkvf010() = 0;
    virtual void unkvf018() = 0;
    virtual void unkvf020() = 0;
    virtual void unkvf028() = 0;
    virtual void unkvf030() = 0;
    virtual void unkvf038() = 0;
    virtual void unkvf040() = 0;
    virtual void unkvf048() = 0;
    virtual void unkvf050() = 0;
    virtual void unkvf058() = 0;
    virtual void unkvf060() = 0;
    virtual void unkvf068() = 0;
    virtual void unkvf070() = 0;
    virtual void unkvf078() = 0;
    virtual void unkvf080() = 0;
    virtual void unkvf088() = 0;
    virtual void unkvf090() = 0;
    virtual bool GetGraphVariableImpl(const BSFixedString& arName, float& arValue) const = 0;

    bool GetGraphVariable(const BSFixedString& arName, float& arValue) const
    {
        return GetGraphVariableImpl(arName, arValue);
    }

    bool SetGraphVariable(const BSFixedString& arName, float afValue);
    bool UpdateAnimationGraphManager(const BSAnimationUpdateData& arData);
};

// The form and handle part of a reference, with the primary virtual table.
class TESObjectREFRBase {
public:
    virtual void unkvf000() = 0;
    virtual void unkvf008() = 0;
    virtual void unkvf010() = 0;
    virtual void unkvf018() = 0;
    virtual void unkvf020() = 0;
    virtual void unkvf028() = 0;
    virtual void unkvf030() = 0;
    virtual void unkvf038() = 0;
    virtual void unkvf040() = 0;
    virtual void unkvf048() = 0;
    virtual void unkvf050() = 0;
    virtual void unkvf058() = 0;
    virtual void unkvf060() = 0;
    virtual void unkvf068() = 0;
    virtual void unkvf070() = 0;
    virtual void unkvf078() = 0;
    virtual void unkvf080() = 0;
    virtual void unkvf088() = 0;
    virtual void unkvf090() = 0;
    virtual void unkvf098() = 0;
    virtual void unkvf0A0() = 0;
    virtual void unkvf0A8() = 0;
    virtual void unkvf0B0() = 0;
    virtual void unkvf0B8() = 0;
    virtual void unkvf0C0() = 0;
    virtual void unkvf0C8() = 0;
    virtual void unkvf0D0() = 0;
    virtual void unkvf0D8() = 0;
    virtual void unkvf0E0() = 0;
    virtual void unkvf0E8() = 0;
    virtual void unkvf0F0() = 0;
    virtual void unkvf0F8() = 0;
    virtual void unkvf100() = 0;
    virtual void unkvf108() = 0;
    virtual void unkvf110() = 0;
    virtual void unkvf118() = 0;
    virtual void unkvf120() = 0;
    virtual void unkvf128() = 0;
    virtual void unkvf130() = 0;
    virtual void unkvf138() = 0;
    virtual void unkvf140() = 0;
    virtual void unkvf148() = 0;
    virtual void unkvf150() = 0;
    virtual void unkvf158() = 0;
    virtual void unkvf160() = 0;
    virtual void unkvf168() = 0;
    virtual void unkvf170() = 0;
    virtual void unkvf178() = 0;
    virtual void unkvf180() = 0;
    virtual void unkvf188() = 0;
    virtual void unkvf190() = 0;
    virtual void unkvf198() = 0;
    virtual void unkvf1A0() = 0;
    virtual void unkvf1A8() = 0;
    virtual void unkvf1B0() = 0;
    virtual void unkvf1B8() = 0;
    virtual void unkvf1C0() = 0;
    virtual void unkvf1C8() = 0;
    virtual void unkvf1D0() = 0;
    virtual void unkvf1D8() = 0;
    virtual void unkvf1E0() = 0;
    virtual void unkvf1E8() = 0;
    virtual void unkvf1F0() = 0;
    virtual void unkvf1F8() = 0;
    virtual void unkvf200() = 0;
    virtual void unkvf208() = 0;
    virtual void unkvf210() = 0;
    virtual void unkvf218() = 0;
    virtual void unkvf220() = 0;
    virtual void unkvf228() = 0;
    virtual void unkvf230() = 0;
    virtual void unkvf238() = 0;
    virtual void unkvf240() = 0;
    virtual void unkvf248() = 0;
    virtual void unkvf250() = 0;
    virtual void unkvf258() = 0;
    virtual void unkvf260() = 0;
    virtual void unkvf268() = 0;
    virtual void unkvf270() = 0;
    virtual void unkvf278() = 0;
    virtual void unkvf280() = 0;
    virtual void unkvf288() = 0;
    virtual void unkvf290() = 0;
    virtual void unkvf298() = 0;
    virtual void unkvf2A0() = 0;
    virtual void unkvf2A8() = 0;
    virtual void unkvf2B0() = 0;
    virtual void unkvf2B8() = 0;
    virtual void unkvf2C0() = 0;
    virtual void unkvf2C8() = 0;
    virtual void unkvf2D0() = 0;
    virtual void unkvf2D8() = 0;
    virtual void unkvf2E0() = 0;
    virtual void unkvf2E8() = 0;
    virtual void unkvf2F0() = 0;
    virtual void unkvf2F8() = 0;
    virtual void unkvf300() = 0;
    virtual void unkvf308() = 0;
    virtual void unkvf310() = 0;
    virtual void unkvf318() = 0;
    virtual void unkvf320() = 0;
    virtual void unkvf328() = 0;
    virtual void unkvf330() = 0;
    virtual void unkvf338() = 0;
    virtual void unkvf340() = 0;
    virtual void unkvf348() = 0;
    virtual void unkvf350() = 0;
    virtual void unkvf358() = 0;
    virtual void unkvf360() = 0;
    virtual void unkvf368() = 0;
    virtual void unkvf370() = 0;
    virtual void unkvf378() = 0;
    virtual void unkvf380() = 0;
    virtual void unkvf388() = 0;
    virtual void unkvf390() = 0;
    virtual void unkvf398() = 0;
    virtual void unkvf3A0() = 0;
    virtual void unkvf3A8() = 0;
    virtual void unkvf3B0() = 0;
    virtual void unkvf3B8() = 0;
    virtual void unkvf3C0() = 0;
    virtual void unkvf3C8() = 0;
    virtual void unkvf3D0() = 0;
    virtual void unkvf3D8() = 0;
    virtual void unkvf3E0() = 0;
    virtual void unkvf3E8() = 0;
    virtual void unkvf3F0() = 0;
    virtual void unkvf3F8() = 0;
    virtual void unkvf400() = 0;
    virtual void unkvf408() = 0;
    virtual void unkvf410() = 0;
    virtual void unkvf418() = 0;
    virtual void unkvf420() = 0;
    virtual void unkvf428() = 0;
    virtual void unkvf430() = 0;
    virtual void unkvf438() = 0;
    virtual void unkvf440() = 0;
    virtual void unkvf448() = 0;
    virtual void unkvf450() = 0;
    virtual void unkvf458() = 0;
    virtual void unkvf460() = 0;
    virtual void unkvf468() = 0;
    virtual void unkvf470() = 0;
    virtual void unkvf478() = 0;
    virtual void unkvf480() = 0;
    virtual void unkvf488() = 0;
    virtual void unkvf490() = 0;
    virtual void unkvf498() = 0;
    virtual void unkvf4A0() = 0;
    virtual void unkvf4A8() = 0;
    virtual void unkvf4B0() = 0;
    virtual void unkvf4B8() = 0;
    virtual void unkvf4C0() = 0;
    virtual void unkvf4C8() = 0;
    virtual void unkvf4D0() = 0;
    virtual void unkvf4D8() = 0;
    virtual void unkvf4E0() = 0;
    virtual void unkvf4E8() = 0;
    virtual void unkvf4F0() = 0;
    virtual void unkvf4F8() = 0;
    virtual void unkvf500() = 0;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped(
        bool abFirstPerson) const = 0;

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
};

class TESObjectREFR : public TESObjectREFRBase, public IAnimationGraphManagerHolder {
public:
    const BSAnimationUpdateData& SetupAnimationUpdateDataForReference(BSAnimationUpdateData& arData);

protected:
    bool UpdateWeaponAnimations(
        const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& arspBiped,
        const BSAnimationUpdateData& arData);

public:
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
};

// What an actor is doing right now.
struct IMovementInterface {
    virtual void unkvf000() = 0;
};

struct IMovementState : public IMovementInterface {
};

class ActorState : public IMovementState {
public:
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;

    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};

class MagicTarget {
public:
    virtual void unkvf000() = 0;

    uint64_t unk008;
    uint64_t unk010;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
};

// The gun states an actor's weapon can be in.
enum GUN_STATE {
    kGunStateFireSighted = 6,
    kGunStateReloadSighted = 8
};

class CombatFormulas {
public:
    static float CalculateAimCrippleWobble(const Actor& arActor);
    static float CalculateAimModelWobble(Actor& arActor);
};

class PlayerCharacter : public Actor {
public:
    virtual void UpdateAnimation(float afDelta);

    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t unk9C0;
    uint64_t unk9C8;
    uint64_t unk9D0;
    uint64_t unk9D8;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t unk9F8;
    uint64_t unkA00;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t unkA20;
    uint64_t unkA28;
    uint64_t unkA30;
    uint64_t unkA38;
    uint64_t unkA40;
    uint64_t unkA48;
    uint64_t unkA50;
    uint64_t unkA58;
    uint64_t unkA60;
    uint64_t unkA68;
    uint64_t unkA70;
    uint64_t unkA78;
    uint64_t unkA80;
    uint64_t unkA88;
    uint64_t unkA90;
    uint64_t unkA98;
    uint64_t unkAA0;
    uint64_t unkAA8;
    uint64_t unkAB0;
    uint64_t unkAB8;
    uint64_t unkAC0;
    uint64_t unkAC8;
    uint64_t unkAD0;
    uint64_t unkAD8;
    uint64_t unkAE0;
    uint64_t unkAE8;
    uint64_t unkAF0;
    uint64_t unkAF8;
    uint64_t unkB00;
    uint64_t unkB08;
    uint64_t unkB10;
    uint64_t unkB18;
    uint64_t unkB20;
    uint64_t unkB28;
    uint64_t unkB30;
    uint64_t unkB38;
    uint64_t unkB40;
    uint64_t unkB48;
    uint64_t unkB50;
    uint64_t unkB58;
    uint64_t unkB60;
    uint64_t unkB68;
    uint64_t unkB70;
    uint64_t unkB78;
    uint64_t unkB80;
    uint64_t unkB88;
    uint64_t unkB90;
    uint64_t unkB98;
    uint64_t unkBA0;
    uint64_t unkBA8;
    uint64_t unkBB0;
    uint64_t unkBB8;
    uint64_t unkBC0;
    uint64_t unkBC8;
    uint64_t unkBD0;
    uint64_t unkBD8;
    uint64_t unkBE0;
    uint64_t unkBE8;
    uint64_t unkBF0;
    uint64_t unkBF8;
    uint64_t unkC00;
    uint64_t unkC08;
    uint64_t unkC10;
    uint64_t unkC18;
    uint64_t unkC20;
    uint64_t unkC28;
    uint64_t unkC30;
    uint64_t unkC38;
    uint64_t unkC40;
    uint64_t unkC48;
    uint64_t unkC50;
    uint64_t unkC58;
    uint64_t unkC60;
    uint64_t unkC68;
    uint64_t unkC70;
    uint64_t unkC78;
    uint64_t unkC80;
    uint64_t unkC88;
    uint64_t unkC90;
    uint64_t unkC98;
    uint64_t unkCA0;
    uint64_t unkCA8;
    uint64_t unkCB0;
    uint64_t unkCB8;
    uint64_t unkCC0;
    uint64_t unkCC8;
    uint64_t unkCD0;
    uint64_t unkCD8;
    uint64_t unkCE0;
    uint64_t unkCE8;
    uint64_t unkCF0;
    uint64_t unkCF8;
    uint64_t unkD00;
    uint64_t unkD08;
    uint64_t unkD10;
    uint64_t unkD18;
    uint64_t unkD20;
    uint64_t unkD28;
    uint64_t unkD30;
    uint64_t unkD38;
    uint64_t unkD40;
    uint64_t unkD48;
    uint64_t unkD50;
    uint64_t unkD58;
    uint64_t unkD60;
    uint64_t unkD68;
    uint64_t unkD70;
    uint64_t unkD78;
    uint64_t unkD80;
    uint64_t unkD88;
    uint64_t unkD90;
    uint64_t unkD98;
    uint64_t unkDA0;
    uint64_t unkDA8;
    uint64_t unkDB0;
    uint64_t unkDB8;
    uint64_t unkDC0;
    uint64_t unkDC8;
    uint64_t unkDD0;
    uint64_t unkDD8;
    uint64_t unkDE0;
    uint64_t unkDE8;
    uint64_t unkDF0;
    uint32_t CharGenHUDMode;
    bool bInsideMemoryHUDMode : 1;
    bool bXPSyncedWithHUDNotification : 1;
    bool bTravelUseDoor : 1;
    bool bTransporting : 1;
    bool bOverAutoAimTarget : 1;
    bool bShowQuestItemsInInventory : 1;
    bool bHostileDetection : 1;
    bool bEscaping : 1;
    bool bForceQuestTargetRepath : 1;
    bool bSpeaking : 1;
    bool bIsSleeping : 1;
    bool bActorinSneakRange : 1;
    bool bGreetingPlayer : 1;
    bool bBeenAttacked : 1;
    bool bAllowEGMCacheClear : 1;
    bool bAiControlledToPos : 1;
    bool bAiControlledFromPos : 1;
    bool bAiControlledPackage : 1;
    bool bReturnToLastKnownGoodPosition : 1;
    bool bBeingChased : 1;
    bool bIs3rdPersonModelShown : 1;
    bool bHideFirstPersonGeometry : 1;
    bool bInsufficientChargeMessageShownL : 1;
    bool bInsufficientChargeMessageShownR : 1;
    bool bTarget3DDistant : 1;
    bool bPlayerInCombat : 1;
    bool bAttemptedYieldInCurrentCombat : 1;
    bool bCurrentAlchemyIsPoison : 1;
    bool bPositioning : 1;
    bool bCrimeReporting : 1;
    bool bHealthTutorialShown : 1;
    bool bMagickaTutorialShown : 1;
    bool bStaminaTutorialShown : 1;
    bool bGoToJailQueued : 1;
    bool bDoorAutosaveQueued : 1;
    bool bSprintToggled : 1;
    bool bUseHighSpeedLoading : 1;
    bool bSceneActionActive : 1;
    bool bSayingHello : 1;
    bool bDisabledRadio : 1;
    bool bUpdateAutoAimActor : 1;
    bool bAutoReload : 1;
    bool bUsingScopeWithOverlay : 1;
    bool bSteadyingWeapon : 1;
    bool bSpeechChallengeReward : 1;
    bool bBlendOutFirstPersonOffset : 1;
    bool bDialogueCameraConsiderResume : 1;
    bool bShouldFollowerSupressIdleChatter : 1;
    bool bIdleChatter : 1;
    bool bSwitchingPerspectives : 1;
    bool bOnElevator : 1;
    bool bSayCommandResponse : 1;
    bool bInLooksMenu : 1;
    bool bPlayingTimeFrozen : 1;
    bool bEverModded : 1;
};

extern PlayerCharacter* pPlayer_2;
extern BSFixedString FixedStrings_strAimWobble;
extern BSFixedString FixedStrings_strAimWobbleSpeedMult;
extern BSFixedString FixedStrings_strAimCrippleWobble;
extern float fAimStabilityHoldBreathSpeed_uValue_str;
extern __declspec(thread) uint32_t etMemContextS_2;
// The per-thread allocation context, restored when the scope ends.
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext)
        : uiPreviousContext(etMemContextS_2)
    {
        etMemContextS_2 = auiContext;
    }

    ~MemoryContextScope() { etMemContextS_2 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// src: PC_PDB_2019 0x140ea5ab0
void PlayerCharacter::UpdateAnimation(float afDelta)
{
    PlayerCharacter* pPlayer = pPlayer_2;
    pPlayer->SetGraphVariable(FixedStrings_strAimCrippleWobble, CombatFormulas::CalculateAimCrippleWobble(*pPlayer));

    if (nGunState == kGunStateFireSighted || nGunState == kGunStateReloadSighted) {
        pPlayer_2->SetGraphVariable(
            FixedStrings_strAimWobble,
            bUsingScopeWithOverlay ? CombatFormulas::CalculateAimModelWobble(*pPlayer_2) : 0.0f);

        float fcurrentWobbleSpeed = 1.0f;
        pPlayer_2->GetGraphVariable(FixedStrings_strAimWobbleSpeedMult, fcurrentWobbleSpeed);
        if (bSteadyingWeapon) {
            float fFadedOut = fcurrentWobbleSpeed - fAimStabilityHoldBreathSpeed_uValue_str * afDelta;
            fcurrentWobbleSpeed = fFadedOut < 0.0f ? 0.0f : fFadedOut;
        } else {
            float fFadedIn = fcurrentWobbleSpeed + fAimStabilityHoldBreathSpeed_uValue_str * afDelta;
            fcurrentWobbleSpeed = fFadedIn > 1.0f ? 1.0f : fFadedIn;
        }
        pPlayer_2->SetGraphVariable(FixedStrings_strAimWobbleSpeedMult, fcurrentWobbleSpeed);
    }

    MemoryContextScope contextScope(0x73);
    BSAnimationUpdateData updateData(afDelta);
    if (UpdateAnimationGraphManager(SetupAnimationUpdateDataForReference(updateData))) {
        updateData.pUpdateFunctor = NULL;
        UpdateWeaponAnimations(GetBiped(true), updateData);
        UpdateWeaponAnimations(GetBiped(false), updateData);
    }
}
}   // namespace ns_PlayerCharacter_UpdateAnimation

// @f4 0x140eb9410
namespace ns_PlayerCharacter_ShowPipboyLight {
class BGSKeyword;
class NiAVObject;
class NiNode;
class NiLight;
class BSLight;
class TESObjectLIGH;
class TESDataHandler;
class BGSAddonNode;
class BGSDefaultObjectManager;
class ShadowSceneNode;
class PipboyLightEvent;

template<class TPointee> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TPointee* pObject) : m_pObject(0) { *this = pObject; }
    NiPointer(const NiPointer& other) : m_pObject(0) { *this = other; }
    ~NiPointer() { TPointee* pObject = m_pObject; if (pObject) pObject->DecRefCount(); }
    NiPointer& operator=(TPointee* pObject)
    {
        TPointee* pOld = m_pObject;
        if (pOld != pObject)
        {
            if (pObject) pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& other)
    {
        if (m_pObject != other.m_pObject)
        {
            TPointee* pOld = m_pObject;
            m_pObject = other.m_pObject;
            if (m_pObject) m_pObject->IncRefCount();
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    operator bool() const { return m_pObject != 0; }
    operator TPointee*() const { return m_pObject; }
    TPointee* operator->() const { return m_pObject; }
    TPointee* m_pObject;
};

struct AddonListNode
{
    uint8_t unknown000[8];
    AddonListNode* unknown008;
};

class NiObject : public NiRefObject
{
public:
    virtual AddonListNode* unknownVirtual010();
    virtual void unknownVirtual018();
    virtual NiNode* IsNode();
};

class NiAVObject : public NiObject
{
public:
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual void unknownVirtual058();
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual void unknownVirtual070();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0a0();
    virtual void unknownVirtual0a8();
    virtual void unknownVirtual0b0();
    virtual void unknownVirtual0b8();
    virtual void unknownVirtual0c0();
    virtual void unknownVirtual0c8();
    virtual void unknownVirtual0d0();
    virtual void unknownVirtual0d8();
    virtual void unknownVirtual0e0();
    virtual void unknownVirtual0e8();
    virtual void unknownVirtual0f0();
    virtual void unknownVirtual0f8();
    virtual void unknownVirtual100();
    virtual void unknownVirtual108();
    virtual void unknownVirtual110();
    virtual void unknownVirtual118();
    virtual void unknownVirtual120();
    virtual void unknownVirtual128();
    virtual void unknownVirtual130();
    virtual void unknownVirtual138();
    virtual void unknownVirtual140();
    virtual void unknownVirtual148();
    virtual void unknownVirtual150();
    virtual void unknownVirtual158();
    virtual void unknownVirtual160();
    virtual void unknown168(bool abCulled);
    uint8_t unknown010[0x18];
    NiNode* unknown028;
    uint8_t unknown030[0x114];
    uint32_t unknown144;
};

class NiNode : public NiAVObject
{
public:
    virtual void unknownVirtual170();
    virtual void unknownVirtual178();
    virtual void unknownVirtual180();
    virtual void unknownVirtual188();
    virtual void unknownVirtual190();
    virtual void unknownVirtual198();
    virtual void unknownVirtual1a0();
    virtual void unknownVirtual1a8();
    virtual void unknownVirtual1b0();
    virtual void unknownVirtual1b8();
    virtual void unknownVirtual1c0();
    virtual void unknownVirtual1c8();
    virtual void unknownVirtual1d0();
    virtual void unknownVirtual1d8();
    virtual void unknownVirtual1e0();
    virtual void DetachChild(NiAVObject* pChild);
};

class NiLight : public NiAVObject
{
};

class BSLight : public NiLight
{
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    bool WornHasKeyword(BGSKeyword* pKeyword) const;
};

class Actor : public TESObjectREFR
{
};

class TESObjectLIGH : public TESForm
{
public:
    NiLight* GenDynamic(TESObjectREFR* pRef, NiAVObject* pObject, bool ab1, bool ab2, bool ab3, NiPointer<BSLight>* pLight, float f1, bool ab4);
    uint8_t unknown020[0x130];
    uint32_t unknown150;
    uint32_t unknown154;
};

class BGSAddonNode
{
public:
    uint8_t unknown000[0xb8];
    TESObjectLIGH* unknown0b8;
};

class TESDataHandler
{
public:
    BGSAddonNode* GetAddonNode(unsigned int uiIndex);
};

class BGSDefaultObjectManager
{
public:
    uint8_t unknown000[0xbc8];
    TESForm* unknown0bc8;
};

template<class TEvent> class BSTEventSource
{
public:
    void Notify(const TEvent& event);
    uint8_t unknown000[0x58];
};

class PipboyLightEvent
{
public:
    bool unknown000;
    bool unknown001;
};

class BSTGlobalEvent
{
public:
    class KillSDMEventSource
    {
    };

    template<class TEvent> class EventSource
    {
    public:
        EventSource(KillSDMEventSource* pSource);
        uint8_t unknown000[0x10];
        BSTEventSource<TEvent> unknown010;
    };

    uint8_t unknown000[0x10];
    KillSDMEventSource unknown010;
};

class ShadowSceneNode
{
public:
    void RemoveLight(const NiPointer<BSLight>& spLight);
};

namespace PowerArmor
{
    BGSKeyword* GetPipboyLightOverrideKeyword();
    TESObjectLIGH* GetPipboyLightOverride();
    bool QActorInPowerArmor(const Actor& actor);
}

int BSVisit_TraverseScenegraphNodes_lambda_72a26a41(NiAVObject* pObject, const void* pLambda); // BSVisit::TraverseScenegraphNodes (src: PDB 1.10.155)
int BSVisit_TraverseScenegraphAVObjects_lambda_06eeb997(NiAVObject* pObject, const void* pLambda); // BSVisit::TraverseScenegraphAVObjects (src: PDB 1.10.155)
void EnableLightEffects_NiNode_bool_bool(NiNode* pNode, bool abShow, bool abSkip); // EnableLightEffects (src: f4decomp symbol map)

extern bool bStartPipboyLight;
extern bool bPipboyEffectColorOnLight_uValue_str;
extern float fPipboyEffectColorG_uValue_str;
extern float fPipboyEffectColorB_uValue_str;
extern float real_437f0000;
extern float fPipboyEffectColorR_uValue_str;
extern float real_3f400000;
extern float real_3f63d70a;
extern float real_3f4ccccd;
extern float fPipboyEffectColorSaturationOnLight_uValue_str;
extern float fPipboyLightShadowDepthBias_uValue_str;
extern ShadowSceneNode* BSShaderManager_St;
extern BSTGlobalEvent::EventSource<PipboyLightEvent>* BSTSingletonSDMBase_pinstanceS_238;
extern BSTGlobalEvent::EventSource<PipboyLightEvent> BSTSingletonSDMOpStaticBuffer_cBuffer_136;
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_8;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;
extern AddonListNode BSValueNode_ms_RTTI;

class PlayerCharacter : public Actor
{
public:
    virtual ~PlayerCharacter();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual void unknownVirtual058();
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual void unknownVirtual070();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0a0();
    virtual void unknownVirtual0a8();
    virtual void unknownVirtual0b0();
    virtual void unknownVirtual0b8();
    virtual void unknownVirtual0c0();
    virtual void unknownVirtual0c8();
    virtual void unknownVirtual0d0();
    virtual void unknownVirtual0d8();
    virtual void unknownVirtual0e0();
    virtual void unknownVirtual0e8();
    virtual void unknownVirtual0f0();
    virtual void unknownVirtual0f8();
    virtual void unknownVirtual100();
    virtual void unknownVirtual108();
    virtual void unknownVirtual110();
    virtual void unknownVirtual118();
    virtual void unknownVirtual120();
    virtual void unknownVirtual128();
    virtual void unknownVirtual130();
    virtual void unknownVirtual138();
    virtual void unknownVirtual140();
    virtual void unknownVirtual148();
    virtual void unknownVirtual150();
    virtual void unknownVirtual158();
    virtual void unknownVirtual160();
    virtual void unknownVirtual168();
    virtual void unknownVirtual170();
    virtual void unknownVirtual178();
    virtual void unknownVirtual180();
    virtual void unknownVirtual188();
    virtual void unknownVirtual190();
    virtual void unknownVirtual198();
    virtual void unknownVirtual1a0();
    virtual void unknownVirtual1a8();
    virtual void unknownVirtual1b0();
    virtual void unknownVirtual1b8();
    virtual void unknownVirtual1c0();
    virtual void unknownVirtual1c8();
    virtual void unknownVirtual1d0();
    virtual void unknownVirtual1d8();
    virtual void unknownVirtual1e0();
    virtual void unknownVirtual1e8();
    virtual void unknownVirtual1f0();
    virtual void unknownVirtual1f8();
    virtual void unknownVirtual200();
    virtual void unknownVirtual208();
    virtual void unknownVirtual210();
    virtual void unknownVirtual218();
    virtual void unknownVirtual220();
    virtual void unknownVirtual228();
    virtual void unknownVirtual230();
    virtual void unknownVirtual238();
    virtual void unknownVirtual240();
    virtual void unknownVirtual248();
    virtual void unknownVirtual250();
    virtual void unknownVirtual258();
    virtual void unknownVirtual260();
    virtual void unknownVirtual268();
    virtual void unknownVirtual270();
    virtual void unknownVirtual278();
    virtual void unknownVirtual280();
    virtual void unknownVirtual288();
    virtual void unknownVirtual290();
    virtual void unknownVirtual298();
    virtual void unknownVirtual2a0();
    virtual void unknownVirtual2a8();
    virtual void unknownVirtual2b0();
    virtual void unknownVirtual2b8();
    virtual void unknownVirtual2c0();
    virtual void unknownVirtual2c8();
    virtual void unknownVirtual2d0();
    virtual void unknownVirtual2d8();
    virtual void unknownVirtual2e0();
    virtual void unknownVirtual2e8();
    virtual void unknownVirtual2f0();
    virtual void unknownVirtual2f8();
    virtual void unknownVirtual300();
    virtual void unknownVirtual308();
    virtual void unknownVirtual310();
    virtual void unknownVirtual318();
    virtual void unknownVirtual320();
    virtual void unknownVirtual328();
    virtual void unknownVirtual330();
    virtual void unknownVirtual338();
    virtual void unknownVirtual340();
    virtual void unknownVirtual348();
    virtual void unknownVirtual350();
    virtual void unknownVirtual358();
    virtual void unknownVirtual360();
    virtual void unknownVirtual368();
    virtual void unknownVirtual370();
    virtual void unknownVirtual378();
    virtual void unknownVirtual380();
    virtual void unknownVirtual388();
    virtual void unknownVirtual390();
    virtual void unknownVirtual398();
    virtual void unknownVirtual3a0();
    virtual void unknownVirtual3a8();
    virtual void unknownVirtual3b0();
    virtual void unknownVirtual3b8();
    virtual void unknownVirtual3c0();
    virtual void unknownVirtual3c8();
    virtual void unknownVirtual3d0();
    virtual void unknownVirtual3d8();
    virtual void unknownVirtual3e0();
    virtual void unknownVirtual3e8();
    virtual void unknownVirtual3f0();
    virtual void unknownVirtual3f8();
    virtual void unknownVirtual400();
    virtual void unknownVirtual408();
    virtual void unknownVirtual410();
    virtual void unknownVirtual418();
    virtual void unknownVirtual420();
    virtual void unknownVirtual428();
    virtual void unknownVirtual430();
    virtual void unknownVirtual438();
    virtual void unknownVirtual440();
    virtual void unknownVirtual448();
    virtual void unknownVirtual450();
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
    virtual NiAVObject* GetFullyLoaded3D() const;
    virtual bool Is3rdPersonVisible() const;
    void ShowPipboyLight(bool abShow, bool abSkipEffects);
protected:
    void ShowHidePipboyFX(bool abShow);
public:
    uint8_t unknown008[0xb70];
    NiPointer<NiNode> sp1stPerson3D;
    uint8_t unknown0b80[0xb8];
    NiPointer<BSLight> spPipboyLight;
    NiPointer<NiLight> spNiPipboyLight;
    uint8_t unknown0c48[0x1c8];
};

// src: PC_PDB_2019 0x140eb9410
void PlayerCharacter::ShowPipboyLight(bool abShow, bool abSkipEffects)
{
    TESObjectLIGH* plightObj = 0;
    bool bDefaultLight; // Q14: marks the default light object, kept for the bytes (the PDB lists no such local)
    NiPointer<NiNode> spNode;
    bDefaultLight = false;
    NiAVObject* pObject3D = Get3D(false); // Q14: the player's third-person object, kept for the bytes (the PDB lists no such local)
    {
        TESObjectLIGH** ppLight = &plightObj;
        TESObjectLIGH* pFound = 0;
        NiPointer<NiNode> spFoundNode;
        auto traverseLambda = [&](NiAVObject* pObject2) -> int {
            if (pObject2)
            {
                AddonListNode* pNode = pObject2->unknownVirtual010();
                while (pNode && pNode != &BSValueNode_ms_RTTI)
                    pNode = pNode->unknown008;
                if (pNode)
                {
                    BGSAddonNode* pAddon = BSTSingletonSDMBase_pinstanceS_17->GetAddonNode(pObject2->unknown144);
                    if (pAddon)
                        pFound = pAddon->unknown0b8;
                    if (pFound && ((pFound->unknown154 >> 5) & 1))
                        spFoundNode = (NiNode*)pObject2;
                }
            }
            return pFound ? 1 : 0;
        };
        BSVisit_TraverseScenegraphNodes_lambda_72a26a41(pObject3D, &traverseLambda);
        if (pFound && spFoundNode)
            *ppLight = pFound;
        spNode = spFoundNode;
    }
    if (abShow)
    {
        if (!spPipboyLight)
        {
            if (!spNode && !pObject3D)
            {
                bStartPipboyLight = true;
            }
            else
            {
                if (!plightObj)
                {
                    if (WornHasKeyword(PowerArmor::GetPipboyLightOverrideKeyword()))
                    {
                        plightObj = PowerArmor::GetPipboyLightOverride();
                    }
                    else
                    {
                        TESForm* pForm = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().unknown0bc8;
                        if (pForm && pForm->cFormType == 0x22) // kFormTypeLIGH
                            plightObj = (TESObjectLIGH*)pForm;
                        else
                            plightObj = 0;
                        bDefaultLight = true;
                    }
                }
                if (plightObj)
                {
                    if (bPipboyEffectColorOnLight_uValue_str && bDefaultLight)
                    {
                        float fScale = real_437f0000;
                        float fBlue = fPipboyEffectColorG_uValue_str * fScale;
                        float fGreen = fPipboyEffectColorB_uValue_str * fScale;
                        float fRed = fPipboyEffectColorR_uValue_str * fScale;
                        float fLength = fBlue * fBlue * real_3f63d70a;
                        fLength += fRed * fRed * real_3f400000;
                        fLength += fGreen * fGreen * real_3f4ccccd;
                        fLength = sqrtf(fLength);
                        fRed = (fRed - fLength) * fPipboyEffectColorSaturationOnLight_uValue_str + fLength;
                        fBlue = (fBlue - fLength) * fPipboyEffectColorSaturationOnLight_uValue_str + fLength;
                        fGreen = (fGreen - fLength) * fPipboyEffectColorSaturationOnLight_uValue_str + fLength;
                        if (fRed > fScale)
                            fRed = fScale;
                        else if (fRed < 0.0f)
                            fRed = 0.0f;
                        if (fBlue > fScale)
                            fBlue = fScale;
                        else if (fBlue < 0.0f)
                            fBlue = 0.0f;
                        if (fGreen > fScale)
                            fGreen = fScale;
                        else if (fGreen < 0.0f)
                            fGreen = 0.0f;
                        plightObj->unknown150 = (uint32_t)(((unsigned char)(int)fRed | ((unsigned short)(unsigned char)(int)fBlue << 8)) | ((uint32_t)(unsigned char)(int)fGreen << 16));
                    }
                    spNiPipboyLight = plightObj->GenDynamic(0, spNode ? (NiAVObject*)spNode : pObject3D, true, true, false, &spPipboyLight, fPipboyLightShadowDepthBias_uValue_str, false);
                    if (spPipboyLight && !Is3rdPersonVisible())
                    {
                        if (spNiPipboyLight && spNiPipboyLight->unknown028)
                            spNiPipboyLight->unknown028->DetachChild(spNiPipboyLight);
                    }
                }
                goto effects;
                }
            }
        }
    else if (spPipboyLight)
    {
        if (BSShaderManager_St)
            BSShaderManager_St->RemoveLight(spPipboyLight);
        if (spNiPipboyLight && spNiPipboyLight->unknown028)
            spNiPipboyLight->unknown028->DetachChild(spNiPipboyLight);
        spPipboyLight = 0;
        spNiPipboyLight = 0;
        goto effects;
    }
    goto notify;
effects:
    if (!abSkipEffects)
    {
        if (spNode)
        {
            auto traverseLambda2 = [&](NiAVObject* pObject) { pObject->unknown168(!abShow); };
            BSVisit_TraverseScenegraphAVObjects_lambda_06eeb997(spNode.m_pObject, &traverseLambda2);
            if (!PowerArmor::QActorInPowerArmor(*this))
                ShowHidePipboyFX(false);
        }
        else if (!WornHasKeyword(PowerArmor::GetPipboyLightOverrideKeyword()))
        {
            ShowHidePipboyFX(abShow);
        }
        else
        {
            NiAVObject* pObject = Get3D(false);
            if (pObject)
                EnableLightEffects_NiNode_bool_bool(pObject->IsNode(), abShow, false);
            if (sp1stPerson3D)
                EnableLightEffects_NiNode_bool_bool(sp1stPerson3D, abShow, false);
        }
    }
notify:
    ;
    PipboyLightEvent event;
    event.unknown000 = spPipboyLight ? true : false;
    event.unknown001 = true;
    if (!BSTSingletonSDMBase_pinstanceS_238)
        BSTSingletonSDMBase_pinstanceS_238 = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_136) BSTGlobalEvent::EventSource<PipboyLightEvent>(&BSTSingletonSDMBase_pinstanceS_8->unknown010);
    BSTSingletonSDMBase_pinstanceS_238->unknown010.Notify(event);
}
}   // namespace ns_PlayerCharacter_ShowPipboyLight
