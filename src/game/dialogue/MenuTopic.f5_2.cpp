// Functions of game/dialogue/MenuTopic in the original source (src: PDB 1.10.155).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSTSingletonSDM.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <float.h>
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"

// @f4 0x140ca32e0
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_MenuTopicManager_UpdateSpeaker {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
template <class H> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The handle lookup takes the input handle and output reference without a manager object.
// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    BSHandleRefObject *object = rEntry.spPointer;
    spSmartPointerOut = static_cast<TESObjectREFR *>(object);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

// The handle lookup takes the input handle and output reference without a manager object.
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    BSHandleRefObject *object = rEntry.spPointer;
    spSmartPointerOut = static_cast<TESObjectREFR *>(object);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = nullptr;
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

class BGSScene;
class DialogueItem;
class DialogueResponse;
class TESIdleForm;
class TESTopicInfo;

// Scene calls use the primary reference table immediately after the form slots.
template <class Base> class DialogueMethods : public Base {
public:
  virtual void unresolved_vfunc_74();
  virtual void unresolved_vfunc_75();
  virtual void unresolved_vfunc_76();
  virtual void unresolved_vfunc_77();
  virtual bool IsTalking() const;
  virtual void unresolved_vfunc_79();
  virtual void unresolved_vfunc_80();
  virtual void unresolved_vfunc_81();
  virtual void unresolved_vfunc_82();
  virtual void unresolved_vfunc_83();
  virtual void unresolved_vfunc_84();
  virtual void unresolved_vfunc_85();
  virtual void unresolved_vfunc_86();
  virtual void unresolved_vfunc_87();
  virtual void unresolved_vfunc_88();
  virtual void unresolved_vfunc_89();
  virtual void unresolved_vfunc_90();
  virtual void unresolved_vfunc_91();
  virtual BGSScene *GetCurrentScene() const;
  virtual void SetCurrentScene(BGSScene *apScene);
  virtual bool UpdateInDialogue(DialogueResponse *response, bool force);
  bool IsInScene(const BGSScene *scene) const { return GetCurrentScene() == scene; }
  Actor *AsActor() {
    return this->cFormType == 0x41 ? static_cast<Actor *>(static_cast<TESObjectREFR *>(this)) : 0;
  }
};

extern void AIProcess_SetTalkingtoPC(AIProcess *self, bool abTalking);
extern DialogueItem *AIProcess_GetGreetingInfo(AIProcess *self);
extern DialogueResponse *DialogueItem_GetCurrentResponse(const DialogueItem *self);
extern bool AIProcess_GetPickNewIdle(const AIProcess *self);
// The caller tests the low byte of the result before setting the idle flag.
extern bool AIProcess_GetSkipVoiceEndIdleStop(const AIProcess *self);
extern void AIProcess_SetPickNewIdle(AIProcess *self, bool abNew);
// The default action is passed as an integer in the third argument.
extern bool AIProcess_SetupSpecialIdle(AIProcess *self, Actor &arActor, int aeDefaultAction, TESIdleForm *apIdle,
                          bool abTestConditions, TESObjectREFR *apTargetOverride);

class DialogueResponse {
public:
  char pad[0x20];
  void *pSound;
};

class PlayerCharacter : public DialogueMethods<Actor> {
public:
  static PlayerCharacter *GetSingleton();
};
extern PlayerCharacter *pPlayer_2;
// The dialogue input is passed as the integer value four.
extern void PlayerCharacter_SetLastDialogueInput(PlayerCharacter *self, int aeInput);
extern bool Actor_Request360LOS(Actor *self, Actor *apTarget, int aePriority);

// This entry follows the parent scene recursively and tests its dialogue flag.
// It receives only the scene pointer.
extern bool BGSScene_QPlayerDialogueScene(const BGSScene *self);
extern bool BGSScene_DisplayPlayerSpeechChallenge(BGSScene *self);
extern void BGSScene_SetPlayerWalkAway(BGSScene *self, bool abFlag);
class BGSScene {
public:
  char pad00[0x28];
  unsigned sceneFlags;
  char pad2c[0xb0 - 0x2c];
  BGSScene *pParent;
  unsigned flags;
  __forceinline bool IsPlayerDialogue() const {
    if (pParent)
      return BGSScene_QPlayerDialogueScene(pParent);
    return (flags >> 5) & 1;
  }
  __forceinline bool IsInterruptible() const {
    if (pParent)
      return (pParent->flags >> 6) & 1;
    return (flags >> 6) & 1;
  }
  bool TestFlag(unsigned bit) const { return (sceneFlags >> bit) & 1; }
};

inline PlayerCharacter *PlayerCharacter::GetSingleton() { return pPlayer_2; }

class RefPtr : public NiPointer<TESObjectREFR> {
public:
  explicit RefPtr(RefHandle &h) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(h, *this); }
  explicit RefPtr(const RefHandle &h) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(h, *this); }
  DialogueMethods<TESObjectREFR> *operator->() const {
    return static_cast<DialogueMethods<TESObjectREFR> *>(m_pObject);
  }
};

class NiAVObject;
struct ViewCasterData {
  RefHandle hActivatePickRef, hMagnetismRef, hTelekinesisPickRef, hDialoguePickRef;
  NiAVObject *pAVObject, *pShapeCastAVObject;
  unsigned uiCollisionGroup;
};
class ViewCasterBase {
public:
  ViewCasterData GetViewCasterData() const;
  RefHandle QActivatePickRef() const;
};
extern ViewCasterBase *BSTSingletonSDMBase_pinstanceS_58;

class PipboyManager {
public:
  char pad[0x1a8];
  unsigned uiState;
  char pad1ac[0x1c6 - 0x1ac];
  bool bTransitionIn, bTransitionOut;
};
extern PipboyManager *BSTSingletonSDMBase_pinstanceS_76;
extern bool PipboyManager_QPipboyActive(const PipboyManager *self);

class PlayerCamera;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_6;
extern bool PlayerCamera_QCameraEquals(const PlayerCamera *self, unsigned int auiState);
extern const BSFixedString &InterfaceStrings_QDialogueMenu();
class UI {
public:
  bool GetMenuOpen(const BSFixedString &aMenuName);
};
extern UI *BSTSingletonSDMBase_pinstanceS_26;
static inline UI *GetUI() { return BSTSingletonSDMBase_pinstanceS_26; }
extern void DialogueMenuUtils_OpenMenu();
extern void DialogueMenuUtils_SetLookingAtSpeaker(bool aFlag);
extern void DialogueMenuUtils_ShowButtons();
extern void DialogueMenuUtils_HideButtons();

extern float appTimer_fDelta;
extern float fAIDelayShowDialogueMenuonFocus_uValue_str;
static bool bUpdate_MenuTopic;
extern bool bDialogueUseFrustrumCheckNotPick_uValue_str;

struct MenuOpenCloseEvent;
struct PositionPlayerEvent;
class BSInputEnableLayer;
class MenuTopicManager : public BSTSingletonSDM<MenuTopicManager, BSTSingletonSDMOpStaticBuffer>,
                         public BSTEventSink<MenuOpenCloseEvent>,
                         public BSTEventSink<PositionPlayerEvent> {
public:
  RefHandle hSpeaker;
  RefHandle hLastSpeaker;
  // This routine never takes ownership of the input layer.
  BSInputEnableLayer *pInputLayer;
  float fReLookTimer;
  float fNotInMenuTimer;
  float fRestartMenuOnFocus;
  float fMenuStart;
  float fButtonShowTimer;
  NiPoint3 CenterPoint;
  unsigned uiNumRefsInScene;
  bool bMenuOpen;
  bool bShutMenu;
  bool bCanSkip;
  bool bShuttingDown;
  bool bMenuSlow;
  bool bDoneFOV;
  bool bLeaveMenuOpen;
  bool bShowhelpbutton;
  bool bNeedEnterDialogueAction;
  bool bAllowInput;
  bool b3rdPersonCameraReady;
  bool bSpeechChallengeAlwaysSucceed;
  bool bSpeechChallengeAlwaysFail;
  bool overSceneActor;
  bool bForceCameraRotationonStart;

  void UpdateSpeaker();
  void UpdateFocus(bool over);
  void SetSpeaker(TESObjectREFR *apRef);
  void SetCanSkip(bool abSkip);
  bool IsCraftingMenuOpen();
  bool Initialize(TESObjectREFR *apSpeaker, bool abForceGreet, TESTopicInfo *apGreetingInfo,
                     bool abSkipSpeakGreeting);
  void SpeakerShutMenu(TESObjectREFR *apRef, BGSScene *apCurrentScene, bool abShutMenu);
  Actor *GetSpeakerActor() {
    RefPtr spref(hSpeaker);
    return spref ? spref->AsActor() : 0;
  }
};
extern MenuTopicManager *BSTSingletonSDMBase_pinstanceS_7;

__forceinline void MenuTopicManager::UpdateFocus(bool over) {
  DialogueMenuUtils_SetLookingAtSpeaker(over);
  overSceneActor = over;
  BSTSingletonSDMBase_pinstanceS_7->fRestartMenuOnFocus = FLT_MAX;
}

// src: PC_PDB_2019 0x140ca32e0
void MenuTopicManager::UpdateSpeaker() {
  RefPtr spspeaker(hSpeaker);
  Actor *pactor = GetSpeakerActor();
  if (!spspeaker)
    return;
  if ((!pactor || pactor->pCurrentProcess) && spspeaker->GetCurrentScene() &&
      spspeaker->GetCurrentScene()->IsPlayerDialogue()) {
    BGSScene *pscene = spspeaker->GetCurrentScene();
    const ViewCasterData currentVCData = BSTSingletonSDMBase_pinstanceS_58->GetViewCasterData();
    RefPtr spcurrentpickref(currentVCData.hDialoguePickRef);
    RefPtr sppickRef(currentVCData.hActivatePickRef);
    if (fButtonShowTimer > 0.0f)
      fButtonShowTimer -= appTimer_fDelta;
    else
      fButtonShowTimer = 0.0f;
    fMenuStart += appTimer_fDelta;
    if (sppickRef) {
      if (sppickRef->GetCurrentScene() && sppickRef->GetCurrentScene()->IsPlayerDialogue() &&
          !sppickRef->IsInScene(spspeaker->GetCurrentScene())) {
        if ((!PlayerCharacter::GetSingleton()->GetCurrentScene() && spcurrentpickref) ||
            bUpdate_MenuTopic ||
            (!spcurrentpickref && sppickRef != spspeaker && sppickRef->GetCurrentScene() &&
             (!sppickRef->IsInScene(spspeaker->GetCurrentScene()) ||
              !PlayerCharacter::GetSingleton()->IsInScene(spspeaker->GetCurrentScene())))) {
          if (!sppickRef->IsTalking()) {
            Actor *ppickactor = sppickRef->AsActor();
            if (ppickactor && ppickactor->pCurrentProcess)
              AIProcess_SetTalkingtoPC(ppickactor->pCurrentProcess, true);
            SetSpeaker(sppickRef);
            spspeaker = sppickRef;
            PlayerCharacter_SetLastDialogueInput(pPlayer_2, 4);
            if (sppickRef->GetCurrentScene() &&
                PlayerCharacter::GetSingleton()->GetCurrentScene() != sppickRef->GetCurrentScene())
              PlayerCharacter::GetSingleton()->SetCurrentScene(sppickRef->GetCurrentScene());
            bool waiting = PlayerCharacter::GetSingleton()->GetCurrentScene() &&
                           !BGSScene_DisplayPlayerSpeechChallenge(PlayerCharacter::GetSingleton()->GetCurrentScene());
            bUpdate_MenuTopic = waiting;
            bShowhelpbutton = !waiting;
            bCanSkip = bShowhelpbutton;
          } else {
            SetCanSkip(true);
            bUpdate_MenuTopic = false;
          }
        }
      } else if (sppickRef->GetCurrentScene() &&
                 PlayerCharacter::GetSingleton()->GetCurrentScene() !=
                     sppickRef->GetCurrentScene()) {
        PlayerCharacter::GetSingleton()->SetCurrentScene(sppickRef->GetCurrentScene());
      }
    }
    if (spspeaker &&
        !((!bMenuOpen || PipboyManager_QPipboyActive(BSTSingletonSDMBase_pinstanceS_76) || BSTSingletonSDMBase_pinstanceS_76->bTransitionIn ||
           BSTSingletonSDMBase_pinstanceS_76->bTransitionOut || BSTSingletonSDMBase_pinstanceS_76->uiState != 0) &&
          spspeaker->AsActor())) {
      bool boveractor = false;
      bool bknockedout = false;
      RefPtr spdialoguepickref(BSTSingletonSDMBase_pinstanceS_58->QActivatePickRef());
      if (bNeedEnterDialogueAction && pactor) {
        bknockedout = bDialogueUseFrustrumCheckNotPick_uValue_str && (pactor->nVisFlags & 1);
        DialogueItem *pgreeting = AIProcess_GetGreetingInfo(pactor->pCurrentProcess);
        if (!pgreeting || !DialogueItem_GetCurrentResponse(pgreeting) || !DialogueItem_GetCurrentResponse(pgreeting)->pSound ||
            AIProcess_GetPickNewIdle(pactor->pCurrentProcess)) {
          if (!AIProcess_GetSkipVoiceEndIdleStop(pactor->pCurrentProcess))
            AIProcess_SetPickNewIdle(pactor->pCurrentProcess, true);
          AIProcess_SetupSpecialIdle(pactor->pCurrentProcess, *pactor, 0x59, 0, true, 0);
        }
        bNeedEnterDialogueAction = false;
      }
      spspeaker->UpdateInDialogue(nullptr, false);
      if (PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_6, 0xc) || spcurrentpickref || bknockedout)
        if (!BSTSingletonSDMBase_pinstanceS_7->IsCraftingMenuOpen())
          boveractor = true;
      if (BSTSingletonSDMBase_pinstanceS_7->fNotInMenuTimer <= 0.0f &&
          PlayerCharacter::GetSingleton()->GetCurrentScene() &&
          !PlayerCharacter::GetSingleton()->GetCurrentScene()->TestFlag(9) &&
          !GetUI()->GetMenuOpen(InterfaceStrings_QDialogueMenu())) {
        if (bMenuOpen) {
          DialogueMenuUtils_OpenMenu();
        } else {
          Initialize(spspeaker, false, 0, false);
          bNeedEnterDialogueAction = false;
          bUpdate_MenuTopic = true;
        }
      }
      if (boveractor != overSceneActor) {
        if (static_cast<int>(PlayerCharacter::GetSingleton()->nWeaponState) >= 3 && boveractor) {
          float &timer = BSTSingletonSDMBase_pinstanceS_7->fRestartMenuOnFocus;
          if (timer == FLT_MAX) {
            timer = fAIDelayShowDialogueMenuonFocus_uValue_str;
          } else if (timer > 0.0f) {
            timer -= appTimer_fDelta;
          } else {
            UpdateFocus(boveractor);
          }
        } else {
          UpdateFocus(boveractor);
        }
      } else if (pscene && !PlayerCharacter::GetSingleton()->GetCurrentScene() && boveractor &&
                 pscene->IsInterruptible() && pscene->TestFlag(2) && !pscene->TestFlag(6)) {
        pscene->sceneFlags &= ~4u;
        PlayerCharacter::GetSingleton()->SetCurrentScene(pscene);
        bShowhelpbutton = true;
        bNeedEnterDialogueAction = true;
        BGSScene_SetPlayerWalkAway(pscene, false);
      }
      if (boveractor && !bNeedEnterDialogueAction && fButtonShowTimer <= 0.0f &&
          PlayerCharacter::GetSingleton()->GetCurrentScene() && bShowhelpbutton &&
          (PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_6, 0xc) || !pactor ||
           Actor_Request360LOS(pPlayer_2, pactor, 3))) {
        if (!bAllowInput && BGSScene_DisplayPlayerSpeechChallenge(PlayerCharacter::GetSingleton()->GetCurrentScene())) {
          DialogueMenuUtils_ShowButtons();
          fMenuStart = 0.0f;
          bAllowInput = true;
        }
      } else {
        if (bAllowInput)
          DialogueMenuUtils_HideButtons();
        bAllowInput = false;
      }
    }
  } else if (BSTSingletonSDMBase_pinstanceS_7->bMenuOpen && !PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_6, 0xc) &&
             PlayerCharacter::GetSingleton()->GetCurrentScene() &&
             !PlayerCharacter::GetSingleton()->GetCurrentScene()->IsPlayerDialogue()) {
    SpeakerShutMenu(spspeaker, spspeaker->GetCurrentScene(), true);
  }
}
}   // namespace ns_MenuTopicManager_UpdateSpeaker
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
