// Functions of game/ai/combat/VATS in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "BSSimpleList.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "Actor.h"
#include "NiPointer.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x140fedea0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_VATSCameraContext_UpdateCamera {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

class BGSCameraPath;
class BGSCameraPathManager;

class BSTimer;
class PlayerCamera;
class TaskQueueInterface;
class VATSCameraContext;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct HandleEntry {
  unsigned int iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut->m_uiRefCount) >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

class VATSCommand;

extern void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(VATSCommand *apPtr); // BSTSmartPointerIntrusiveRefCount<VATSCommand>::Release
template <class T, template <class> class Policy> class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer(const BSTSmartPointer &o) : pPtr(o.pPtr) {
    if (pPtr)
      _InterlockedIncrement(reinterpret_cast<long *>(&pPtr->uiRefCount));
  }
  ~BSTSmartPointer() { BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(pPtr); }
  BSTSmartPointer &operator=(const BSTSmartPointer &o) {
    T *pNew = o.pPtr;
    if (pNew != pPtr) {
      T *pOld = pPtr;
      if (pNew)
        _InterlockedIncrement(reinterpret_cast<long *>(&pNew->uiRefCount));
      pPtr = pNew;
      BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(pOld);
    }
    return *this;
  }
};

class VATSCommand : public BSIntrusiveRefCounted {
public:
  int eAction; // 0x4
  RefHandle hTarget;
  char commandData[0x120 - 0xc];
  unsigned char ucFlags0;
  unsigned char ucFlags1; // 0x121: bit 3 = the hit-frame flag, bit 4 = keeps the calculate flag
  unsigned char ucFlags2; // 0x122: bit 2 = synced animation
};
class NiAVObject : public NiRefObject {
public:
  char sceneData[0x90];
  NiPoint3 worldTranslate; // 0xa0
};

// The indirect call takes the reference and a first-person flag through slot 0x458.
struct RefSlots {
  char pad0[0x458];
  NiAVObject *(*Get3D)(TESObjectREFR *self, bool abFirstPerson);
};

class ImageSpaceModifierInstanceForm {
public:
  char pad[0x18];
  NiPointer<NiAVObject> spTarget; // 0x18
  void SetTarget(NiAVObject *apTarget) { spTarget = apTarget; }
};
class ImageSpaceModifierInstanceRB {
public:
  char pad[0x10];
  float fStrength; // 0x10
};

class Projectile;

class BGSCameraShot {
public:
  bool IsFirstPerson() const {
    unsigned int uiFlags = flags;
    return (uiFlags >> 3) & 1;
  }
  char shotHeader[0x60];
  int eCamAction; // 0x60
  char shotData[8];
  unsigned int flags; // 0x6c
  char timingData[8];
  float fTimeMultiplier; // 0x78
};

class BGSEquipIndex {
public:
  unsigned int uiIndex;
};
extern BGSEquipIndex BGSEquipIndex_DEFAULT;

class TESObjectWEAP {
public:
  struct InstanceData {
    virtual ~InstanceData();
    volatile long refCount;
    char pad[0x110 - 0xc];
    unsigned int flags;
  };
  char pad[0x2a8];
  unsigned int flags;
};
template <class T> class BGSObjectInstanceT {
public:
  T *pObject;
  typename T::InstanceData *pInstance;
  bool TestFlag(unsigned int auiBit) const {
    if (pInstance)
      return (pInstance->flags >> auiBit) & 1;
    return (pObject->flags >> auiBit) & 1;
  }
  ~BGSObjectInstanceT() {
    typename T::InstanceData *p = pInstance;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
};
// The call takes the player in rcx and the returned instance in rdx.
class PlayerCharacter : public Actor {
public:
  BGSObjectInstanceT<TESObjectWEAP> Actor_GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
};

typedef BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> VATSCommandPtr;

class BGSCameraPath : public TESForm {
public:
  char pathData[8];
  BSSimpleList<BGSCameraShot *> cameraShots;
  unsigned char flags;
};

extern void VATSCameraContext_SetCameraTimes(VATSCameraContext *self, const NiPointer<Actor> &aspVATSAttacker,
                          const NiPointer<TESObjectREFR> &aspVATSTarget,
                          const NiPointer<Projectile> &aspFirstProjectile,
                          VATSCommandPtr aspCommand); // SetCameraTimes
extern void VATSCameraContext_ClearContext(VATSCameraContext *self);   // ClearContext
extern bool BGSCameraShot_IsInitialized(const BGSCameraShot *self); // BGSCameraShot::IsInitialized
extern BGSCameraPath *BGSCameraPathManager_GetCameraPathToPlay(BGSCameraPathManager *self, TESObjectREFR *apActionRef,
                                    TESObjectREFR *apTargetRef, float &afMaxTime);
extern void BGSCameraShot_ResetPath(); // BGSCameraShot::ResetPath
// The attack state and action enums each occupy a 32-bit argument register.
extern void VATSCameraContext_UpdateCurrentCameraAction(VATSCameraContext *self, const VATSCommand &arCommand, int aeAttackerState,
                          const NiPointer<Projectile> &aspFirstProjectile,
                          const NiPointer<Projectile> &aspLastProjectile); // UpdateCurrentCameraAction
extern bool ActionPoints_IsMeleeAttackAction(int aeAction);                                   // ActionPoints::IsMeleeAttackAction
extern bool GetTimeUntilImpactFrameSec_NiPointer_Actor_NiPointer_TESObjectREFR_float_bool_bool(const NiPointer<Actor> &arVATSAttacker, const NiPointer<TESObjectREFR> &arVATSTarget,
                          float &arHitFrameSec, bool abSyncedAnim,
                          bool abAutomaticMelee); // GetTimeUntilImpactFrameSec
extern void PlayerCamera_Force1stPerson(PlayerCamera *self);    // PlayerCamera::Force1stPerson
extern const BSFixedString &InterfaceStrings_QScopeMenu();      // InterfaceStrings::QScopeMenu
// The message type is passed as a 32-bit enum in edx.
extern void BSUIMessageData_SendUIMessage(const BSFixedString &arMenuName, int aeType, unsigned int auiData); // SendUIMessage
extern void TaskQueueInterface_QueueCullPlayerGeometry(TaskQueueInterface *self, bool abFirstPerson, bool abCull); // QueueCullPlayerGeometry
extern void BGSCameraShot_FreeCamera(BGSCameraShot *self);                                       // BGSCameraShot::FreeCamera
extern void PlayerCamera_ForceVATSMode(PlayerCamera *self); // PlayerCamera::ForceVATSMode
extern void VATSCameraContext_InitializeCamera(VATSCameraContext *self, const VATSCommand &arCommand,
                          const NiPointer<Actor> &aspVATSAttacker, const NiPointer<TESObjectREFR> &aspVATSTarget,
                          const NiPointer<Projectile> &aspFirstProjectile,
                          const NiPointer<Projectile> &aspLastProjectile);                // InitializeCamera
extern bool PlayerCamera_GetCameraPosition(PlayerCamera *self, NiPoint3 &arPosition, bool abAddPlayerPos); // GetCameraPosition
extern NiAVObject *BGSCameraShot_GetTargetNode(const BGSCameraShot *self); // BGSCameraShot::GetTargetNode
extern void BGSCameraShot_SetEnableFOVChange(bool abEnable);                    // SetEnableFOVChange
extern void BGSCameraShot_Update(BGSCameraShot *self, float afTime, NiPoint3 amidGroundPoint); // BGSCameraShot::Update
extern void UIUtils_PlayMenuSound_char(const char *apSoundNameA);                                    // UIUtils::PlayMenuSound
// The camera receives a pointer to a three-component point in rdx instead of three scalar angles.
extern void PlayerCamera_SetSpecialCameraPosition(PlayerCamera *self, const NiPoint3 &arRotation);
extern void BSTimer_SetGlobalTimeMultiplier(BSTimer *self, float afMult, bool abNow); // BSTimer::SetGlobalTimeMultiplier

extern SettingT<GameSettingCollection> fVATSCommandIntroTime;
extern SettingT<GameSettingCollection> fVATSCameraCutAwayDistance;
extern SettingT<GameSettingCollection> fVATSCameraDollyMin;
extern SettingT<GameSettingCollection> fVATSCamTransRBStrengthCap;

extern float appTimer_fRealTimeDelta;
extern NiPoint3 NiPoint3_INFINITY_POINT3;
extern BGSCameraPathManager *pCameraPathManager;
extern PlayerCharacter *pPlayer_2;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_6;
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern BSTimer appTimer_2;

class VATSCameraContext {
public:
  void UpdateCamera(const VATSCommandPtr &aspCurrentCommand, const NiPointer<Actor> &aspVATSAttacker,
                    const NiPointer<TESObjectREFR> &aspVATSTarget, float afCurrentCommandTime,
                    float afPlaybackTime, const NiPointer<Projectile> &aspFirstProjectile,
                    const NiPointer<Projectile> &aspLastProjectile, BGSCameraPath *apNewPath);

  BGSCameraPath *pForceCameraPath;                        // 0x0
  BGSCameraPath *pCameraPath;                             // 0x8
  BSSimpleList<BGSCameraShot *> *pCameraList;             // 0x10
  BGSCameraShot *pCamera;                                 // 0x18
  ImageSpaceModifierInstanceForm *pImagespaceMod;         // 0x20
  ImageSpaceModifierInstanceRB *pTransitionImagespaceMod; // 0x28
  int eCameraAction;                                      // 0x30
  char alignment[4];
  VATSCommandPtr spCameraCommand;   // 0x38
  VATSCommandPtr spPreviousCommand; // 0x40
  float fCameraTimer;               // 0x48
  float fCameraMinTimer;            // 0x4c
  float fDynamicCamCutTime;         // 0x50
  float fDynamicCamShotTimer;       // 0x54
  float fDynamicCamActionTime;      // 0x58
  float fDynamicCamIntroTime;       // 0x5c
  float fDynamicCamOutroTime;       // 0x60
  float fNextHitFrameSec;           // 0x64
  bool bAdvanceCameraShot;          // 0x68
  bool bHasFollowCamera;            // 0x69
  bool bHasHitCamera;               // 0x6a
  bool bDynamicCameraTimes;         // 0x6b
  bool bCalculateHitFrame;          // 0x6c
  bool bForce1stPerson;             // 0x6d
  bool bCameraPathFinished;         // 0x6e
  char pad6f;
  NiPoint3 DollyStartingPos;  // 0x70
  float fDollyStartTime;      // 0x7c
  float fDollyPercentage;     // 0x80
  float fDollyTime;           // 0x84
  bool bDollyToNewPos;        // 0x88
  bool bPlayCameraZoomSounds; // 0x89
};

// src: PC_PDB_2019 0x140fedea0
void VATSCameraContext::UpdateCamera(const VATSCommandPtr &aspCurrentCommand,
                                     const NiPointer<Actor> &aspVATSAttacker,
                                     const NiPointer<TESObjectREFR> &aspVATSTarget, float afCurrentCommandTime,
                                     float afPlaybackTime, const NiPointer<Projectile> &aspFirstProjectile,
                                     const NiPointer<Projectile> &aspLastProjectile, BGSCameraPath *apNewPath) {
  if (spCameraCommand.pPtr != aspCurrentCommand.pPtr) {
    spPreviousCommand = spCameraCommand;
    spCameraCommand = aspCurrentCommand;
    if (spPreviousCommand.pPtr && (spPreviousCommand.pPtr->eAction == 0xb || spPreviousCommand.pPtr->eAction == 5))
      VATSCameraContext_SetCameraTimes(this, aspVATSAttacker, aspVATSTarget, aspFirstProjectile, aspCurrentCommand);
    else
      VATSCameraContext_ClearContext(this);
  }

  if (pCamera && BGSCameraShot_IsInitialized(pCamera) && afCurrentCommandTime > fVATSCommandIntroTime.Float() &&
      aspCurrentCommand.pPtr->eAction != 0xb && aspCurrentCommand.pPtr->eAction != 5) {
    float fMin = fCameraMinTimer - appTimer_fRealTimeDelta;
    if (fMin < 0.0f)
      fMin = 0.0f;
    fCameraMinTimer = fMin;
    float fTimer = fCameraTimer - appTimer_fRealTimeDelta;
    if (fTimer < 0.0f)
      fTimer = 0.0f;
    fCameraTimer = fTimer;
    fDynamicCamShotTimer = appTimer_fRealTimeDelta + fDynamicCamShotTimer;
  }

  if (!pCameraList || apNewPath) {
    if (apNewPath)
      pCameraPath = apNewPath;
    else {
      float fcameraPathMaxTime = 0.0f;
      pCameraPath = pForceCameraPath ? pForceCameraPath
                                     : BGSCameraPathManager_GetCameraPathToPlay(pCameraPathManager, aspVATSAttacker,
                                                     aspVATSTarget, fcameraPathMaxTime);
    }
    BGSCameraShot_ResetPath();
    pCameraList = pCameraPath ? &pCameraPath->cameraShots : 0;
    bCameraPathFinished = false;
    if (pCameraPath)
      bDynamicCameraTimes = (pCameraPath->flags >> 2) & 1;
    for (BSSimpleList<BGSCameraShot *> *pNode = pCameraList; pNode && pNode->m_item; pNode = pNode->m_pkNext) {
      bHasFollowCamera = bHasFollowCamera || pNode->m_item->eCamAction == 1;
      bHasHitCamera = bHasHitCamera || pNode->m_item->eCamAction == 2;
    }
    bAdvanceCameraShot = true;
  }

  VATSCameraContext_UpdateCurrentCameraAction(this, *aspCurrentCommand.pPtr, aspVATSAttacker->nMeleeAttackState, aspFirstProjectile,
                aspLastProjectile);

  BGSObjectInstanceT<TESObjectWEAP> weapon = pPlayer_2->Actor_GetCurrentWeapon(BGSEquipIndex_DEFAULT);

  if (pCamera && ActionPoints_IsMeleeAttackAction(spCameraCommand.pPtr->eAction)) {
    if (pCamera->eCamAction == 0 && (spCameraCommand.pPtr->ucFlags1 & 8) && !(fDynamicCamCutTime < 0.0f))
      fDynamicCamCutTime = -1.0f;
    if (bCalculateHitFrame) {
      bCalculateHitFrame = false;
      bool bAutomaticMelee = weapon.pObject && weapon.TestFlag(15);
      GetTimeUntilImpactFrameSec_NiPointer_Actor_NiPointer_TESObjectREFR_float_bool_bool(aspVATSAttacker, aspVATSTarget, fNextHitFrameSec, (spCameraCommand.pPtr->ucFlags2 >> 2) & 1,
                    bAutomaticMelee);
      VATSCameraContext_SetCameraTimes(this, aspVATSAttacker, aspVATSTarget, aspFirstProjectile, spCameraCommand);
    }
  }

  if (pCamera) {
    if (bDynamicCameraTimes)
      bAdvanceCameraShot =
          bAdvanceCameraShot || (fDynamicCamCutTime >= 0.0f && fDynamicCamCutTime < fDynamicCamShotTimer);
    else
      bAdvanceCameraShot = bAdvanceCameraShot ||
                           (fCameraMinTimer <= 0.0f && eCameraAction > pCamera->eCamAction) ||
                           fCameraTimer <= 0.0f;
  }

  bool bScope = weapon.pObject && weapon.TestFlag(21);

  while (bAdvanceCameraShot) {
    BGSCameraShot *pOld = pCamera;
    BSSimpleList<BGSCameraShot *> *pNode = pCameraList;
    bAdvanceCameraShot = false;
    if (pOld) {
      while (pNode) {
        if (pNode->m_item == pOld) {
          pNode = pNode->m_pkNext;
          break;
        }
        pNode = pNode->m_pkNext;
      }
    }
    BGSCameraShot *pNext = pNode ? pNode->m_item : 0;
    if (pNext) {
      if (pOld)
        BGSCameraShot_FreeCamera(pOld);
      fDynamicCamCutTime = -1.0f;
      pCamera = pNext;
      fCameraTimer = 0.0f;
      fCameraMinTimer = 0.0f;
      fDynamicCamShotTimer = 0.0f;
      fDynamicCamActionTime = 0.0f;
      fDynamicCamIntroTime = 0.0f;
      fDynamicCamOutroTime = 0.0f;
    }
    bCameraPathFinished = pNext == 0;
    if (!bCameraPathFinished) {
      VATSCameraContext_SetCameraTimes(this, aspVATSAttacker, aspVATSTarget, aspFirstProjectile, aspCurrentCommand);
      if (pCamera && (pCamera->IsFirstPerson() || bForce1stPerson)) {
        PlayerCamera_Force1stPerson(BSTSingletonSDMBase_pinstanceS_6);
        if (bScope) {
          BSUIMessageData_SendUIMessage(InterfaceStrings_QScopeMenu(), 1, 2);
          TaskQueueInterface_QueueCullPlayerGeometry(TaskQueueInterface_pInstance, true, true);
        }
      } else {
        PlayerCamera_ForceVATSMode(BSTSingletonSDMBase_pinstanceS_6);
        if (bScope)
          BSUIMessageData_SendUIMessage(InterfaceStrings_QScopeMenu(), 3, 3);
      }
      if (pCamera && !BGSCameraShot_IsInitialized(pCamera)) {
        VATSCameraContext_InitializeCamera(this, *aspCurrentCommand.pPtr, aspVATSAttacker, aspVATSTarget, aspFirstProjectile,
                      aspLastProjectile);
        if (!BGSCameraShot_IsInitialized(pCamera))
          bAdvanceCameraShot = true;
      }
    }
  }

  if (pCamera) {
    if (BGSCameraShot_IsInitialized(pCamera)) {
      if (bDollyToNewPos && fDollyStartTime < 0.0f) {
        fDollyStartTime = afPlaybackTime;
        PlayerCamera_GetCameraPosition(BSTSingletonSDMBase_pinstanceS_6, DollyStartingPos, true);
      }
      NiPoint3 cameraPos;
      PlayerCamera_GetCameraPosition(BSTSingletonSDMBase_pinstanceS_6, cameraPos, true);
      NiPointer<NiAVObject> spTarget(BGSCameraShot_GetTargetNode(pCamera));
      if (spTarget) {
        if (!((spTarget->worldTranslate - cameraPos).Length() > fVATSCameraCutAwayDistance.Float()) &&
            aspCurrentCommand.pPtr->eAction != 9 && pCamera->eCamAction != 1) {
          BGSCameraShot_SetEnableFOVChange(false);
          PlayerCamera_Force1stPerson(BSTSingletonSDMBase_pinstanceS_6);
          NiPointer<TESObjectREFR> spcommandTarget;
          BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(spCameraCommand.pPtr->hTarget, spcommandTarget);
          TESObjectREFR *pTarget = spcommandTarget;
          if (pImagespaceMod && pTarget) {
            NiAVObject *p3D = (*reinterpret_cast<RefSlots **>(pTarget))->Get3D(pTarget, false);
            pImagespaceMod->SetTarget(p3D);
          }
          if (bScope) {
            unsigned int uiGunState = pPlayer_2->nGunState;
            // Only states 6 and 8 display the scope.
            if (((uiGunState - 6u) & ~2u) == 0) {
              BSUIMessageData_SendUIMessage(InterfaceStrings_QScopeMenu(), 1, 2);
              TaskQueueInterface_QueueCullPlayerGeometry(TaskQueueInterface_pInstance, true, true);
            }
          }
        }
      }
      BGSCameraShot_Update(pCamera, afPlaybackTime, NiPoint3_INFINITY_POINT3);
      if (bDollyToNewPos && fDollyTime > 0.0f) {
        NiPoint3 diff = cameraPos - DollyStartingPos;
        if (diff.Length() > fVATSCameraDollyMin.Float() && eCameraAction != 0) {
          if (fDollyPercentage == 0.0f && !bPlayCameraZoomSounds)
            UIUtils_PlayMenuSound_char("UIVATSCameraIn");
          fDollyPercentage = (afPlaybackTime - fDollyStartTime) / fDollyTime;
          if (fDollyPercentage < 1.0f) {
            NiPoint3 newPos = diff * fDollyPercentage + DollyStartingPos;
            PlayerCamera_SetSpecialCameraPosition(BSTSingletonSDMBase_pinstanceS_6, newPos);
          } else
            bDollyToNewPos = false;
        } else
          bDollyToNewPos = false;
      }
      if (bDollyToNewPos)
        BSTimer_SetGlobalTimeMultiplier(&appTimer_2, 0.001f, false);
      else
        BSTimer_SetGlobalTimeMultiplier(&appTimer_2, pCamera->fTimeMultiplier, false);
      if (pTransitionImagespaceMod) {
        // Mirror the normalized playback time about the midpoint of the transition.
        afPlaybackTime = fDollyPercentage;
        if (afPlaybackTime > 0.5f)
          afPlaybackTime = 1.0f - afPlaybackTime;
        pTransitionImagespaceMod->fStrength = fVATSCamTransRBStrengthCap.Float() * afPlaybackTime;
      }
    } else
      BSTimer_SetGlobalTimeMultiplier(&appTimer_2, 1.0f, false);
  }

  if (!pCamera && !(aspCurrentCommand.pPtr->ucFlags1 & 0x10))
    aspCurrentCommand.pPtr->ucFlags0 = 0;
}
}   // namespace ns_VATSCameraContext_UpdateCamera
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
