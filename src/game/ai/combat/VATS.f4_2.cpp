// Functions of game/ai/combat/VATS in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140fe0780
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_VATS_SetMode {
#define NIPOINT3_SPECIAL_MEMBERS

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer(T *apObject) : m_pObject(apObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  NiPointer &operator=(const NiPointer &rhs) {
    if (m_pObject != rhs.m_pObject) {
      T *old = m_pObject;
      T *next = rhs.m_pObject;
      if (next)
        next->IncRefCount();
      m_pObject = next;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
};

class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff))
      DeleteThis();
  }
};
class TESObjectCELL;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  void IncRefCount() { BSHandleRefObject::IncRefCount(); }
  void DecRefCount() { BSHandleRefObject::DecRefCount(); }
  char refData[0xb8 - 0x30];
  TESObjectCELL *pParentCell;
  char orientation[16];
  NiPoint3 Location;
};
class BGSEquipIndex;
class TESObjectWEAP;
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long uiRefCount;
};
template <class T> class BGSObjectInstanceT {
public:
  T *pObject;
  TBO_InstanceData *spInstanceData;
  ~BGSObjectInstanceT() {
    TBO_InstanceData *old = spInstanceData;
    if (old && !_InterlockedDecrement(&old->uiRefCount))
      delete old;
  }
};
class Actor : public TESObjectREFR {
public:
  BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex) const;
  char actorState[0x43c - 0xe0];
  unsigned uiFlags;
  struct Methods {
    void *refMethods[176];
    void (*Disable)(Actor *);
    void *actorMethods[74];
    void (*StopCombat)(Actor *);
  };
  Methods &GetMethods() { return **reinterpret_cast<Methods **>(this); }
};
class BGSEquipIndex {
public:
  unsigned index;
};
class NiAVObject : public NiRefObject {};
template <int I, int J> class BSUntypedPointerHandle {
public:
  unsigned iBits;
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other) : iBits(other.iBits) {}
};
template <class T, class H> class BSPointerHandle : public H {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  T *pPointer;
  T *operator->() const { return pPointer; }
};
class VATSCommand {
public:
  unsigned refCount;
  int eAction;
  ObjectRefHandle hTarget;
  int eLimb;
  NiPointer<NiAVObject> spAimAtObj;
  char commandData[0x10c - 0x18];
  float fMinActionTime;
  char shotData[0x120 - 0x110];
  unsigned char ucFireShots, executionFlags;
  unsigned char flags;
};
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned i) { return static_cast<T *>(this->data)[i]; }
};
class VATSCameraContext;
class VATS {
public:
  enum VATS_MODE_ENUM { Inactive, Playback };
  void SetMode(VATS_MODE_ENUM aeMode);
  static void
  SetupSightedCommand(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> &aspSightCommand,
                      ObjectRefHandle ahTarget, const NiPointer<NiAVObject> &aspAimObj);
  void *weaponFiredSink, *projectileBeginSink, *hitSink, *deathSink;
  char singletonState[8];
  BSTArray<BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> CommandsA;
  VATS_MODE_ENUM eMode;
  VATSCameraContext *rCameraContext;
  float fCastingAfterKillDelay;
  NiPointer<TESObjectREFR> spFirstProjectile, spLastProjectile;
  float fFakeShotCounter;
  void *pMeleeAttack, *spVATSLight;
  int iKillCount;
  float fMagicTimeSlowdown, fPlayerMagicTimeSlowdown;
  NiPointer<TESObjectREFR> spVATSTarget;
  NiPointer<Actor> spVATSAttacker, spStranger;
  NiPointer<TESObjectREFR> spPredictionProjectile;
  BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spReloadCommand, spSightedCommand;
  float fVATSPlaybackTimer, fVATSCommandTimer;
  bool bProjectileNearTarget, bApplyCritical, bFirstAttackExecuted, bFirstAttackFired, bReadyForShutdown,
      bWantsStranger;
  BSSpinLock kSpinLock;
};
class BGSKeyword;
class BGSPerk;
class BGSSoundCategorySnapshot;
class BSTimer;
class HUDModeType;
class PlayerCamera;
class PlayerControls;
class TESWorldSpace;
extern void VATSCameraContext_StartPlayback(VATSCameraContext *self);
extern void BGSCameraShot_ResetContext();
extern class HUDModeType const &HUDMode_QVATSPlayback();
extern void SendHUDMessage_PushHudMode(class HUDModeType const &arHUDMode);
extern void PlayerControls_SetupHeldStatesForForceRelease(PlayerControls *self);
extern void TESObjectWEAP_RegisterWeaponFiredEvent(void *apSink);
extern void Projectile_Manager_RegisterForProjectileCreated(void *self, void *arSink);
extern void TESObjectREFR_Events_RegisterForDeath(void *apSink);
extern void TESObjectREFR_Events_RegisterForHit(void *apSink);
extern unsigned char Actor_GetPerkRank(Actor *self, class BGSPerk const *apPerk);
extern bool ActionPoints_IsAttackAction(int aeAction);
extern float BSRandom_Float0To1();
extern void TESObjectREFR_Enable(TESObjectREFR *self, bool aResetInventory);
extern class TESWorldSpace *TESObjectREFR_GetWorldSpace(TESObjectREFR const *self);
extern void Actor_WarpTo(Actor *self, NiPoint3 const &arPos, float fHeading, float fPitch,
                          class TESObjectCELL *apInterior, class TESWorldSpace *apWorld, bool abUpdateData,
                          bool abFromMount, bool abIgnorePlayerFollowerWarpRestrictions);
extern void Actor_SetAlphaMult(Actor *self, float afAlpha);
extern unsigned int Actor_GetCurrentAmmoCount(Actor const *self, class BGSEquipIndex aEquipIndex);
extern bool BSTArray_Insert_VATS(void *self, unsigned int aiIndex, void *aValue);
extern void VATS_ClearCommandList(VATS *self);
extern void MysteriousStrangerVisits_NotifyOfMysteriousStrangerVisits();
extern void TESObjectREFR_SetLinkedRef(TESObjectREFR *self, class TESObjectREFR *apRef, class BGSKeyword *apKeyword);
extern bool TESObjectREFR_MoveToEditorLocation(TESObjectREFR *self, TESForm *apLocationForm, bool abAllowUnloadedMove);
extern void TESAudio_RemoveCategorySnapshot(class BGSSoundCategorySnapshot const *apSnapshot);
extern void BSTimer_SetGlobalTimeMultiplier(BSTimer *self, float afMult, bool abNow);
extern void VATSCameraContext_EndPlayback(VATSCameraContext *self);
extern void PlayerControls_ForceReleaseHeldStateHandlers(PlayerControls *self);
extern void SendHUDMessage_PopHudMode(class HUDModeType const &arHUDMode);
extern bool Actor_PerformAction_u_int_TESObjectREFR(Actor *self, unsigned int auiAction, class TESObjectREFR *apTarget);
extern void TESObjectWEAP_UnregisterWeaponFiredEvent(void *apSink);
extern void Projectile_Manager_UnregisterForProjectileCreated(void *self, void *arSink);
extern void TESObjectREFR_Events_UnregisterForDeath(void *apSink);
extern void TESObjectREFR_Events_UnregisterForHit(void *apSink);
extern void PlayerCamera_StopVATSMode(PlayerCamera *self);
extern BSFixedString const &InterfaceStrings_QScopeMenu();
extern void BSUIMessageData_SendUIMessage(BSFixedString const &arMenuName, int aeType, unsigned int auiData);
extern void *QModeChangeSource_void();
extern void BSTEventSource_VATSEvents_ModeChange_Notify(void *self, void *arEvent);

extern Actor *pPlayer_2;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern BGSPerk *VATSMysteriousStrangerPerk_pForm;
extern BGSSoundCategorySnapshot *VATSMysteriousStrangerSoundCategorySnapshot_pForm;
extern BSTimer appTimer_2;
extern PlayerControls *BSTSingletonSDMBase_pinstanceS_85;
extern void *BSTSingletonSDMBase_pinstanceS_42;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_6;
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
extern float fVATSCastingAfterKillDelay_uValue_str;
extern bool bVATSCriticalDeathPlayback_uValue_str;
class TESGlobal : public TESForm {
public:
  char globalData[0x30 - sizeof(TESForm)];
  float value;
};
extern TESGlobal *VATSStrangerChance_pForm;
struct ModeChange {
  VATS::VATS_MODE_ENUM oldMode, newMode;
};

extern const float fVATSSightedEnterSec_uValue_str;

// @f4-second-body 0x140fe04d0
void VATS::SetupSightedCommand(
    const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> &aspSightCommand,
    ObjectRefHandle ahTarget, const NiPointer<NiAVObject> &aspAimObj) {
  VATSCommand *command = aspSightCommand.pPointer;
  const ObjectRefHandle &target = ObjectRefHandle(ahTarget);
  pPlayer_2->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
  command->eAction = 11;
  command->hTarget = target;
  unsigned char &executionFlags = command->executionFlags;
  executionFlags &= ~16;
  command->ucFireShots = 1;
  aspSightCommand->executionFlags |= 8;
  aspSightCommand->fMinActionTime = fVATSSightedEnterSec_uValue_str;
  aspSightCommand->spAimAtObj = aspAimObj.m_pObject;
}

// src: PC_PDB_2019 0x140fe0780
void VATS::SetMode(VATS_MODE_ENUM aeMode) {
  BSAutoLock<BSSpinLock> guard(kSpinLock);
  if (aeMode == eMode)
    return;
  switch (aeMode) {
  case Playback: {
    spVATSAttacker = pPlayer_2;
    iKillCount = 0;
    fVATSPlaybackTimer = fVATSCommandTimer = 0;
    fCastingAfterKillDelay = fVATSCastingAfterKillDelay_uValue_str;
    bProjectileNearTarget = false;
    bApplyCritical = false;
    bFirstAttackExecuted = false;
    bFirstAttackFired = false;
    bReadyForShutdown = false;
    bWantsStranger = false;
    VATSCameraContext_StartPlayback(rCameraContext);
    BGSCameraShot_ResetContext();
    SendHUDMessage_PushHudMode(HUDMode_QVATSPlayback());
    PlayerControls_SetupHeldStatesForForceRelease(BSTSingletonSDMBase_pinstanceS_85);
    TESObjectWEAP_RegisterWeaponFiredEvent(this);
    Projectile_Manager_RegisterForProjectileCreated(BSTSingletonSDMBase_pinstanceS_42, &projectileBeginSink);
    TESObjectREFR_Events_RegisterForDeath(&deathSink);
    if (!bVATSCriticalDeathPlayback_uValue_str)
      TESObjectREFR_Events_RegisterForHit(&hitSink);
    if (Actor_GetPerkRank(pPlayer_2, VATSMysteriousStrangerPerk_pForm) && CommandsA.size &&
        ActionPoints_IsAttackAction(CommandsA[0]->eAction) && VATSStrangerChance_pForm) {
      const float chance = VATSStrangerChance_pForm->value;
      if (!(BSRandom_Float0To1() > chance) && spStranger) {
        bWantsStranger = true;
        TESObjectREFR_Enable(spStranger, true);
        Actor *player = pPlayer_2;
        Actor *stranger = spStranger;
        TESObjectCELL *cell = player->pParentCell;
        TESWorldSpace *world = TESObjectREFR_GetWorldSpace(player);
        Actor_WarpTo(stranger, player->Location, 0, 0, cell, world, true, false, false);
        spStranger->uiFlags |= 0x20000;
        Actor_SetAlphaMult(spStranger, 0);
        spStranger->GetMethods().StopCombat(spStranger);
      }
    }
    if (CommandsA.size && Actor_GetCurrentAmmoCount(pPlayer_2, BGSEquipIndex_DEFAULT) && CommandsA[0]->eAction == 4 &&
        !(CommandsA[0]->flags & 1)) {
      NiPointer<NiAVObject> spaimAtObj;
      ObjectRefHandle target;
      for (unsigned i = 0; i < CommandsA.size && target.iBits == BSUntypedPointerHandle_21_5_hNull; ++i) {
        target = CommandsA[i]->hTarget;
        spaimAtObj = CommandsA[i]->spAimAtObj;
      }
      SetupSightedCommand(spSightedCommand, target, spaimAtObj);
      BSTArray_Insert_VATS(&CommandsA, 0, &spSightedCommand);
    }
    break;
  }
  case Inactive:
    VATS_ClearCommandList(this);
    if (spStranger) {
      if (bWantsStranger)
        MysteriousStrangerVisits_NotifyOfMysteriousStrangerVisits();
      TESObjectREFR_SetLinkedRef(spStranger, 0, 0);
      TESObjectREFR_MoveToEditorLocation(spStranger, 0, false);
      spStranger->GetMethods().Disable(spStranger);
    }
    if (VATSMysteriousStrangerSoundCategorySnapshot_pForm)
      TESAudio_RemoveCategorySnapshot(VATSMysteriousStrangerSoundCategorySnapshot_pForm);
    BSTimer_SetGlobalTimeMultiplier(&appTimer_2, 1, false);
    spVATSTarget = 0;
    VATSCameraContext_EndPlayback(rCameraContext);
    fCastingAfterKillDelay = 0;
    spFirstProjectile = 0;
    spLastProjectile = 0;
    PlayerControls_ForceReleaseHeldStateHandlers(BSTSingletonSDMBase_pinstanceS_85);
    SendHUDMessage_PopHudMode(HUDMode_QVATSPlayback());
    Actor_PerformAction_u_int_TESObjectREFR(pPlayer_2, 39, 0);
    TESObjectWEAP_UnregisterWeaponFiredEvent(this);
    Projectile_Manager_UnregisterForProjectileCreated(BSTSingletonSDMBase_pinstanceS_42, &projectileBeginSink);
    TESObjectREFR_Events_UnregisterForDeath(&deathSink);
    if (!bVATSCriticalDeathPlayback_uValue_str)
      TESObjectREFR_Events_UnregisterForHit(&hitSink);
    PlayerCamera_StopVATSMode(BSTSingletonSDMBase_pinstanceS_6);
    BSUIMessageData_SendUIMessage(InterfaceStrings_QScopeMenu(), 3, 3);
    break;
  }
  ModeChange event = {eMode, aeMode};
  eMode = aeMode;
  BSTEventSource_VATSEvents_ModeChange_Notify(QModeChangeSource_void(), &event);
  if (aeMode == Inactive)
    spVATSAttacker = 0;
}
}   // namespace ns_VATS_SetMode
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
