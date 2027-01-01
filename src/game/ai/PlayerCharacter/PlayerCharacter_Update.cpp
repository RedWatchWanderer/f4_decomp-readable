#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "Actor.h"
#include "ActorValue.h"
#include "NiPoint2.h"
#include "AIProcess.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "Setting.h"
#include <float.h>
#include <intrin.h>
#include "BSSoundHandle.h"
#include "hkPlanarPrelude.h"
#include "shared/BGSEquipIndex.h"
#include "types/BGSAction.h"
#include "types/BSInputEnableManager.h"
#include "types/BSTimer.h"
#include "enums/ACTOR_SOUND_HANDLE.h"
#include "enums/EXTRA_DATA_TYPE.h"

#define VPAD(n) virtual void VirtualPad##n();

class ExtraDataList;
class NiAVObject;
class PlayerCamera;
class SubtitleManager;
class TESIdleForm;
class TESTopic;
class TESTopicInfo;
class UI;
class VATS;
class bhkRagdollPenetrationUtil;
class hknpBSMouseSpringAction;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

enum PLAYER_ACTION {};

// Restore the thread's previous allocation context on every exit.
struct BSMemoryContextScope {
    explicit BSMemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~BSMemoryContextScope() { etMemContextS = uiPrevious; }
    unsigned int uiPrevious;
};

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(T* apObject) : m_pObject(apObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& other) { return *this = other.m_pObject; }
    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            T* pold = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    void reset() {
        if (m_pObject) {
            NiPointer<T> previous;
            previous.m_pObject = m_pObject;
            m_pObject = 0;
        }
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& aHandle, NiPointer<Actor>& spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<Actor*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut.reset();
    }
    return spSmartPointerOut.m_pObject != 0;
}

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        T* pobject = pPtr;
        if (pobject && _InterlockedDecrement(reinterpret_cast<long*>(&pobject->uiRefCount)) == 0)
            delete pobject;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class NiAVObject : public NiRefObject {};

class bhkRagdollPenetrationUtil {
public:
    virtual ~bhkRagdollPenetrationUtil();
    unsigned int uiRefCount;
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    unsigned int uiRefCount;
};

class TESBoundObject : public TESForm {};

class TESObjectWEAP : public TESBoundObject {
public:
    struct InstanceData : public TBO_InstanceData {};
    char components[0x2cf - sizeof(TESBoundObject)];
    signed char eWeaponType;   // WeaponData.eType (0x198 + 0x137)
};

class BGSObjectInstance {
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
    T* GetObject() const { return static_cast<T*>(pObject); }
    const typename T::InstanceData* GetInstanceData() const {
        return static_cast<const typename T::InstanceData*>(spInstanceData.pPtr);
    }
};


class ActionInput {
public:
    enum ACTIONPRIORITY { Immediate = 0, Queued = 1, Normal = 2 };
    struct Data {
        union {
            float f;
            unsigned u;
        };
        Data(float value) : f(value) {}
    };

protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR*, BGSAction*, TESObjectREFR*, Data);

public:
    virtual ~ActionInput();
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    TESObjectREFR* spRef;
    TESObjectREFR* spTargetRef;
    BGSAction* pAction;
    unsigned ePriority;
    Data ActionData;
};
class ActionOutput {
public:
    BSFixedString AnimEvent, TargetAnimEvent;
    unsigned iResult;
    TESIdleForm* pSequence;
    const TESIdleForm* pAnimObjIdle;
    unsigned uiSequenceIndex;
    ActionOutput() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
    virtual ~BGSActionData() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();
    unsigned uiFlags;
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target, Data data)
        : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();
    TESActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target, Data data)
        : BGSActionData(priority, source, action, target, data) {}
};

class BGSDefaultObjectManager : public TESForm {
public:
    BGSAction* pObjectArray[394];
};

class bhkCharacterController {
public:
    VPAD(0) VPAD(1) VPAD(2) VPAD(3) VPAD(4) VPAD(5) VPAD(6) VPAD(7) VPAD(8) VPAD(9) VPAD(10) VPAD(11)
    VPAD(12) VPAD(13) VPAD(14) VPAD(15) VPAD(16) VPAD(17) VPAD(18) VPAD(19) VPAD(20) VPAD(21) VPAD(22) VPAD(23)
    VPAD(24) VPAD(25) VPAD(26) VPAD(27) VPAD(28) VPAD(29) VPAD(30) VPAD(31) VPAD(32) VPAD(33) VPAD(34) VPAD(35)
    VPAD(36) VPAD(37) VPAD(38) VPAD(39) VPAD(40) VPAD(41) VPAD(42) VPAD(43) VPAD(44) VPAD(45) VPAD(46) VPAD(47)
    VPAD(48) VPAD(49) VPAD(50) VPAD(51) VPAD(52) VPAD(53) VPAD(54) VPAD(55) VPAD(56) VPAD(57)
    virtual void SetLinearVelocityImpl(const hkVector4f& arVelocity);   // slot 58 (+0x1d0)
    unsigned int m_uiRefCount;
    NiAVObject* m_pkSceneObject;   // +0x10
};
extern const hkVector4f g_vectorfConstants_2_m128_f32_0;   // the zero vector of the Havok constant table

class PlayerCharacter : public Actor {
public:
          
               
               
               
               
            
     
               
               
               
               
    
            
       
    virtual void Update(float afDelta);   // slot 207 (+0x678)
               
               
               
               
               
               
               
            

    void UpdateHighSpeedLoadingFlag();
    bool UpdateDialogueMenuFOV(bool abClose);
    TESObjectREFR* GetBumpedRef();
    void AddPlayerAction(PLAYER_ACTION aeAction, TESObjectREFR* apActObject);
    void RemovePlayerAction(PLAYER_ACTION aeAction, TESObjectREFR* apActObject);
    bool IsStandingOnFurniture();
    void ReturnToLastKnownGoodPosition(bool abPositionPlayer);
    bool TryDialogueCamera(bool abForceResume, bool abPlayerIsSpeaker);
    void UpdateDialogueRotation();
    void DestroyMouseSprings();
    void UpdateCamera();
    void CheckPlayerGreetFlag();
    void HavokActivateDroppedReference();
    void PlayerSleep();
    void CheckBorderRegion();
    void UpdateMouseSprings();
    void ShowStealthMeter(float afDelta);
    void CheckOverEncumbered(bool abInventoryChange);
    void UpdateCover(float afDelta);
    void UpdateLastKnownGoodNavmeshPosition();
    BGSObjectInstanceT<TESObjectWEAP> Actor_GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;   // Actor::GetCurrentWeapon

protected:
    void UpdatePlayerActions();
    void PreloadLinkedAreas();
    void UpdateControllerSprint();
    void UpdateWhenAIControlledOrDead(float afDelta);

public:
    char playerData0[0xa1c - sizeof(Actor)];
    AITimeStamp UsingTeleportDoorTimeStamp;   // 0xa1c
    char playerData1[0xa58 - 0xa20];
    ObjectRefHandle hForceActivateRef;   // 0xa58
    ObjectRefHandle hLoopingActivateRef;   // 0xa5c
    unsigned int uiDialogueCameraLastSceneID;   // 0xa60
    struct PlayerActionObject {
        float fTimer;
        ObjectRefHandle hRefObj;
        int eNext;
    } PlayerActionObjectsA[15];   // 0xa64
    char playerData2[0xb38 - 0xb18];
    BSTArray<hkRefPtr<hknpBSMouseSpringAction>, BSTArrayHeapAllocator> GrabSpringA;   // 0xb38
    char playerData3[0xb94 - 0xb50];
    float fGreetTimer;   // 0xb94
    char playerData4[0xba0 - 0xb98];
    float fAutoReloadTimer;   // 0xba0
    char playerData5[0xc48 - 0xba4];
    float fDropAngleMod;   // 0xc48
    float fLastDropAngleMod;   // 0xc4c
    char playerData6[0xc70 - 0xc50];
    NiPointer<NiAVObject> spTargeted3D;   // 0xc70
    char playerData7[0xcb8 - 0xc78];
    float fYieldTimer;   // 0xcb8
    float fChaseTimer;   // 0xcbc
    float fDrawSheatheSafetyTimer;   // 0xcc0
    char playerData8[0xce8 - 0xcc4];
    int eGrabType;   // 0xce8
    char playerData9[0xd68 - 0xcec];
    ObjectRefHandle hWorkstationBeingLeft;   // 0xd68
    ActorHandle hActorLeavingWorkstation;   // 0xd6c
    char playerData10[0xdfc - 0xd70];
    bool bInsideMemoryHUDMode : 1;   // 0xdfc
    bool bXPSyncedWithHUDNotification : 1;
    bool bTravelUseDoor : 1;
    bool bTransporting : 1;
    bool bOverAutoAimTarget : 1;
    bool bShowQuestItemsInInventory : 1;
    bool bHostileDetection : 1;
    bool bEscaping : 1;
    bool bForceQuestTargetRepath : 1;   // 0xdfd
    bool bSpeaking : 1;
    bool bIsSleeping : 1;
    bool bActorinSneakRange : 1;
    bool bGreetingPlayer : 1;
    bool bBeenAttacked : 1;
    bool bAllowEGMCacheClear : 1;
    bool bAiControlledToPos : 1;
    bool bAiControlledFromPos : 1;   // 0xdfe
    bool bAiControlledPackage : 1;
    bool bReturnToLastKnownGoodPosition : 1;
};
#undef VPAD

extern PlayerCharacter* pPlayer_2;   // the player

// Actor stores its flag word in the byte array m_uFlags.
inline unsigned int& ActorFlags(Actor* apActor) { return *reinterpret_cast<unsigned int*>(apActor->m_uFlags); }

// The two unnamed virtual slots return a state and a boolean, respectively.
inline int DoGetSitSleepState(const ActorState* apState) {
    typedef int (*Fn)(const ActorState*);
    return (*reinterpret_cast<Fn* const*>(apState))[36](apState);
}
inline bool IsInvulnerable(const MagicTarget* apTarget) {
    typedef bool (*Fn)(const MagicTarget*);
    return (*reinterpret_cast<Fn* const*>(apTarget))[4](apTarget);
}
// ActorState adds DoGetSprinting after the unnamed base slots. Dispatch by
// index to keep the observed calls in slots 33 and 34.
inline bool SetWeaponMagicDrawn(ActorState* apState, bool abTF) {
    typedef bool (*Fn)(ActorState*, bool);
    return (*reinterpret_cast<Fn* const*>(apState))[33](apState, abTF);
}
inline bool SetWeaponState(ActorState* apState, WEAPON_STATE aeState) {
    typedef bool (*Fn)(ActorState*, WEAPON_STATE);
    return (*reinterpret_cast<Fn* const*>(apState))[34](apState, aeState);
}
// ActorValueOwner::GetActorValue through the base pointer (the game calls it through the ActorValueOwner subobject).
inline float GetAV(const ActorValueOwner* apOwner, const ActorValueInfo& arInfo) { return apOwner->GetActorValue(arInfo); }

// Both handle results use a hidden return pointer after the process pointer.
class AIProcessCalls {
public:
    ObjectRefHandle AIProcess_GetOccupiedFurniture() const;   // AIProcess::GetOccupiedFurniture
    ObjectRefHandle AIProcess_GetCurrentHeadTrackTarget_AIProcess_High() const;   // AIProcess::GetCurrentHeadTrackTarget
};
inline const AIProcessCalls* Calls(const AIProcess* apProcess) { return reinterpret_cast<const AIProcessCalls*>(apProcess); }

// The equipped item visitor forwards its captures through two nested closures.
struct MuzzleFlashUpdateClosure {
    float* pfDelta;
    PlayerCharacter* pPlayer;
};
struct EquippedItemClosure {
    MuzzleFlashUpdateClosure* pFunctor;
};
struct lambda_65b6c220d309e753342ba8b46d6d2240 {
    EquippedItemClosure* arFunctor;
};
extern int AIProcess_ForEachEquippedItem_lambda_65b6c220(const AIProcess* self, unsigned char aeFormType, const lambda_65b6c220d309e753342ba8b46d6d2240& arFunctor);

extern NiPoint2 NiPoint2_ZERO;   // NiPoint2::ZERO
struct PlayerControlsData {
    char pad[0x44];
    NiPoint2 MoveInput;   // +0x44
};
extern PlayerControlsData* BSTSingletonSDMBase_pinstanceS_PlayerControls;   // PlayerControls

struct MenuTopicManagerData {
    char pad[0x14];
    ObjectRefHandle hSpeaker;   // +0x14
    char pad2[0x4c - 0x18];
    bool bIsInDialogue;   // +0x4c
    char pad3[0x51 - 0x4d];
    bool bDialogueMenuOpen;   // +0x51
};
extern MenuTopicManagerData* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;   // MenuTopicManager
struct PlayerCameraData {
    char pad[0x1a5];
    bool bBowZoom;   // +0x1a5
};
extern PlayerCameraData* BSTSingletonSDMBase_pinstanceS_PlayerCamera;   // PlayerCamera
extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern SubtitleManager* BSTSingletonSDMBase_pinstanceS_SubtitleManager;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern bool TES_bCollisionDisable;
extern unsigned int iActorsDismemberedThisFrame;

extern BSTimer appTimer;
extern float AITimer_fTimer;   // current game time stamp
extern float BSTimer_fGlobalTimeMultiplierTarget;   // the time scale divisor (1.0)
inline float GetRealFrameDelta() { return appTimer.fRealTimeDelta; }
inline float GetFrameDelta() { return appTimer.fDelta; }
inline UI* GetUI() { return BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer; }   // UI::GetSingleton
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
extern BGSEquipIndex BGSEquipIndex_INVALID;
extern BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;   // the null handle
extern BSFixedString FixedStrings_strBowZoom;   // the bow zoom graph variable

extern SettingT<GameSettingCollection> iSoundLevelLoud;
extern SettingT<GameSettingCollection> fBowZoomActionPointsDrainMult;
extern SettingT<GameSettingCollection> fBowZoomActionPointsRegenDelay;
extern SettingT<INISettingCollection> fPlayerAutoReloadDelaySec;
extern SettingT<INISettingCollection> bDisablePlayerCollision;

extern void Actor_CalculateEssentialProtected(Actor* self);   // Actor::CalculateEssentialProtected
extern TESObjectREFR* TESObjectREFR_FindReferenceFor3D(NiAVObject* apAVObjectIn);   // TESObjectREFR::FindReferenceFor3D
extern void AIProcess_Update3dModel(AIProcess* self, Actor* apActor, bool abQueueUpdate);   // AIProcess::Update3dModel
extern bhkCharacterController* Actor_GetCharController(const Actor* self);   // Actor::GetCharController
extern bhkCharacterController* bhkCharacterController_GetBumpedCharacterController(const bhkCharacterController* self);   // GetBumpedCharacterController
extern void Actor_SetActionSoundValue(Actor* self, int aiValue);   // Actor::SetActionSoundValue
extern void AIProcess_CalculateLightValue(AIProcess* self, Actor* apActor, bool abIgnoreTorch);   // AIProcess::CalculateLightValue
extern bool Actor_IsOnMount(const Actor* self);   // Actor::IsOnMount
extern bool TESObjectREFR_IsActivationBlocked(const TESObjectREFR* self);   // TESObjectREFR::IsActivationBlocked
extern bool BSInputEnableManager_UserEventEnabled(const BSInputEnableManager* self, unsigned int auiUserEventFlags);   // UserEventEnabled
extern bool TESObjectREFR_ActivateRef(TESObjectREFR* self, TESObjectREFR* apActionRef, TESBoundObject* apObjecttoGet, int aiCount,
                          bool abDefaultProcessingOnly, bool abFromScript, bool abLooping);   // TESObjectREFR::ActivateRef
extern void Actor_InitiateLeaveWorkstationPackage(Actor* self, TESObjectREFR* apWorkstation);   // Actor::InitiateLeaveWorkstationPackage
extern ObjectRefHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR* apPtr);   // CreateHandle
extern bool Actor_GetRagdollPenetrationUtil(const Actor* self, BSTSmartPointer<bhkRagdollPenetrationUtil>& arRagdollPen);
extern void bhkRagdollPenetrationUtil_Update(bhkRagdollPenetrationUtil* self);   // bhkRagdollPenetrationUtil::Update
extern void VATS_Update(VATS* self);   // VATS::Update
extern bool Actor_IsAttacking(const Actor* self, BGSEquipIndex aEquipIndex);   // Actor::IsAttacking
extern float TESObjectWEAP_QDefaultFOVMult();   // TESObjectWEAP::QDefaultFOVMult
extern float TESObjectWEAP_GetIronSightFOV(const TESObjectWEAP* self, const TESObjectWEAP::InstanceData* apData);   // GetIronSightFOV
extern bool BGSEntryPoint_HandleEntryPoint(int aeEntryPoint, Actor* apPerkOwner, ...);   // BGSEntryPoint::HandleEntryPoint
extern bool IAnimationGraphManagerHolder_SetGraphVariable_float(IAnimationGraphManagerHolder* self, const BSFixedString& arVariable, float afValue);
extern void SubtitleManager_UpdateSubtitles(SubtitleManager* self);   // SubtitleManager::UpdateSubtitles
extern int AIProcess_GetFadeState(const AIProcess* self);   // AIProcess::GetFadeState
extern bool AIProcess_FadeUpdate(AIProcess* self, Actor* apActor, float afFadeDuration);   // AIProcess::FadeUpdate
extern void Actor_Update(Actor* self, float afDelta);   // Actor::Update
extern void AIProcess_UpdateHoldFaceTimer(AIProcess* self, Actor* apActor);   // AIProcess::UpdateHoldFaceTimer
extern void AIProcess_ClearCurrentPackage(AIProcess* self, Actor& arActor);   // AIProcess::ClearCurrentPackage
extern TESPackage* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess* self);   // AIProcess::GetRunOncePackage
extern void AIProcess_ClearRunOncePackage(AIProcess* self, Actor& arActor);   // AIProcess::ClearRunOncePackage
extern bool AIProcess_GetGreetingFlag(const AIProcess* self);   // AIProcess::GetGreetingFlag
extern bool AIProcess_IsPCapLineFired(const AIProcess* self);   // AIProcess::IsPCapLineFired
extern bool AIProcess_ProcessGreet_TESTopic(AIProcess* self, Actor* apActor, TESTopic* apGreetTopic, TESTopicInfo* apGreetTopicInfo,
                          bool abForceSub, bool abStop, bool abQue, bool abSayCallBack);   // AIProcess::ProcessGreet
extern void Actor_UpdateVoiceTimer(Actor* self, bool abForce);   // Actor::UpdateVoiceTimer
extern bool AIProcess_GetGreetingsQueued(const AIProcess* self);   // AIProcess::GetGreetingsQueued
extern void AIProcess_PlayQueuedGreeting(AIProcess* self, Actor* apActor);   // AIProcess::PlayQueuedGreeting
extern const BSSoundHandle& AIProcess_GetSoundHandle(const AIProcess* self, int aeType);   // AIProcess::GetSoundHandle
// The validity test uses only the low byte returned by GetSoundType.
extern bool BSSoundHandle_IsValid(const BSSoundHandle* self);
extern bool BSSoundHandle_IsPlaying(const BSSoundHandle* self);   // BSSoundHandle::IsPlaying
extern void AIProcess_UpdateDetection_AIProcess_High(AIProcess* self, Actor* apOwner);   // AIProcess::UpdateDetection
extern void AIProcess_SetRegenDelay(AIProcess* self, const ActorValueInfo& arInfo, float afValue);   // AIProcess::SetRegenDelay
extern void ExtraDataList_RemoveTrespassPackage(ExtraDataList* self);   // ExtraDataList::RemoveTrespassPackage
extern void AIProcess_UpdateKnockState(AIProcess* self, Actor& arActor);   // AIProcess::UpdateKnockState
extern void TESObjectREFR_SetNoCollision(TESObjectREFR* self, bool abNoCollide);   // TESObjectREFR::SetNoCollision
extern bool TESObjectREFR_GetNoCollision(const TESObjectREFR* self);   // TESObjectREFR::GetNoCollision
extern void bhkCharacterController_SetPosition_NiPoint3(bhkCharacterController* self, const NiPoint3& arPos);   // SetPosition
extern void BSThreadStagesManager_SetThreadStage(unsigned int auiStage);   // BSThreadStagesManager::SetThreadStage
extern void TESObjectCELL_AttachObjectToMultibounds(TESObjectCELL* self, TESObjectREFR* apRef, bool aForceRoomTest, bool aMultipleRoomTest);
extern void TESObjectCELL_UpdateSeenDataForPlayerLoc(const NiPoint3& aWorldCoord, TESObjectCELL* apParentCell);   // UpdateSeenDataForPlayerLoc
extern void AIProcess_CheckForExpiredDetectionEvent(AIProcess* self);   // AIProcess::CheckForExpiredDetectionEvent
extern bool Actor_IsSneaking(const Actor* self);   // Actor::IsSneaking
extern bool PlayerCamera_QCameraEquals(const PlayerCamera* self, unsigned int auiState);   // PlayerCamera::QCameraEquals
extern void AIProcess_SetScriptHeadTrackTarget(AIProcess* self, Actor* apForActor, TESObjectREFR* apRef);   // SetScriptHeadTrackTarget
extern int AIProcess_GetCurrentHeadTrackType(const AIProcess* self);   // AIProcess::GetCurrentHeadTrackType
// Only the low byte of the return value is tested here.
extern bool AIProcess_GetLookAt(const AIProcess* self);
extern void AIProcess_DisableLookAt(AIProcess* self, Actor& arActor);   // AIProcess::DisableLookAt
extern float VATS_GetPlayerUpdateMult(const VATS* self);   // VATS::GetPlayerUpdateMult
extern const BSFixedString& InterfaceStrings_QPauseMenu();   // InterfaceStrings::QPauseMenu
extern bool UI_GetMenuOpen_BSFixedString(UI* self, const BSFixedString& aMenuName);   // UI::GetMenuOpen
extern bool BuildABot_QEnabled();   // BuildABot::QEnabled
extern const BSFixedString& InterfaceStrings_QRobotModMenu();   // InterfaceStrings::QRobotModMenu
extern void BuildABot_Update();   // BuildABot::Update
extern bool ExtraDataList_HasExtra(const ExtraDataList* self, unsigned char acType);   // ExtraDataList::HasExtra
extern void PowerArmor_Update(Actor& arWearer, float afDelta);   // PowerArmor::Update
extern void PerkUtilities_UpdateHighlightedObjects();   // PerkUtilities::UpdateHighlightedObjects
extern void TESObjectREFR_ReenableInputForPlayer(TESObjectREFR* self);   // TESObjectREFR::ReenableInputForPlayer

static inline BGSDefaultObjectManager& GetDefaultObjects() { return BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance(); }
static inline NiPointer<TESObjectREFR> ResolveReference(const ObjectRefHandle &handle) {
    NiPointer<TESObjectREFR> ref;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, ref);
    return ref;
}

// src: PC_PDB_2019 0x140e9d530
void PlayerCharacter::Update(float afDelta) {
    BSMemoryContextScope kMemoryContext(0x66);
    UpdateHighSpeedLoadingFlag();
    if (!BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bDialogueMenuOpen)
        pPlayer_2->UpdateDialogueMenuFOV(true);
    Actor_CalculateEssentialProtected(this);
    iActorsDismemberedThisFrame = 0;
    {
        NiPointer<TESObjectREFR> spTargetedRef(TESObjectREFR_FindReferenceFor3D(spTargeted3D));
        spTargeted3D = 0;
        fDropAngleMod = 0.0f;
        fLastDropAngleMod = 0.0f;
        AIProcess_Update3dModel(pCurrentProcess, this, true);
    }
    if (GetBumpedRef())
        AddPlayerAction(PLAYER_ACTION(6), GetBumpedRef());
    bhkCharacterController* pController = Actor_GetCharController(this);
    if (pController) {
        bhkCharacterController* pBumped = bhkCharacterController_GetBumpedCharacterController(pController);
        if (pBumped) {
            Actor* pBumpedActor = 0;
            {
                NiPointer<TESObjectREFR> spBumpedRef(TESObjectREFR_FindReferenceFor3D(pBumped->m_pkSceneObject));
                if (spBumpedRef)
                    pBumpedActor = spBumpedRef->cFormType == ACHR_ID ? static_cast<Actor*>(spBumpedRef.m_pObject) : 0;
            }
            if (pBumpedActor && !(bool)((ActorFlags(pBumpedActor) >> 26) & 1) && fTimeronAction <= 0.0f)
                Actor_SetActionSoundValue(this, iSoundLevelLoud.uValue.i);
        }
    }
    UpdatePlayerActions();
    AIProcess_CalculateLightValue(pCurrentProcess, this, false);
    if (IsStandingOnFurniture() && DoGetSitSleepState() == 0) {
        if (PlayerActionObjectsA[7].eNext == 0x10)
            AddPlayerAction(PLAYER_ACTION(7), 0);
    } else {
        RemovePlayerAction(PLAYER_ACTION(7), 0);
    }
    if (!Actor_IsOnMount(this) && DoGetSitSleepState() == 3) {
        NiPointer<TESObjectREFR> spcurrFurniture = ResolveReference(Calls(pCurrentProcess)->AIProcess_GetOccupiedFurniture());
        if (spcurrFurniture) {
            if ((NiPoint2_ZERO.x != BSTSingletonSDMBase_pinstanceS_PlayerControls->MoveInput.x || NiPoint2_ZERO.y != BSTSingletonSDMBase_pinstanceS_PlayerControls->MoveInput.y) &&
                spcurrFurniture->data.pObjectReference->cFormType != TERM_ID && !TESObjectREFR_IsActivationBlocked(this) &&
                BSInputEnableManager_UserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 4)) {
                spcurrFurniture->AddChange(0x80000000);
                TESObjectREFR_ActivateRef(spcurrFurniture, this, 0, 1, false, false, false);
            }
        }
    }
    {
        NiPointer<Actor> spworkstationActor;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(hActorLeavingWorkstation, spworkstationActor);
        if (spworkstationActor && spworkstationActor->DoGetSitSleepState() == 0) {
            NiPointer<TESObjectREFR> spworkstation;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hWorkstationBeingLeft, spworkstation);
            Actor_InitiateLeaveWorkstationPackage(spworkstationActor, spworkstation);
            hActorLeavingWorkstation.iBits = BSUntypedPointerHandle_21_5_hNull.iBits;
            hWorkstationBeingLeft.iBits = BSUntypedPointerHandle_21_5_hNull.iBits;
        }
        if (bReturnToLastKnownGoodPosition) {
            bReturnToLastKnownGoodPosition = false;
            ReturnToLastKnownGoodPosition(true);
            return;
        }
        NiPointer<TESObjectREFR> spforce;
        ObjectRefHandle hForce = hForceActivateRef;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(hForce, spforce);
        if (spforce) {
            if (!nLifeState)
                TESObjectREFR_ActivateRef(spforce, this, 0, 1, false, false, false);
            // Copy the temporary handle before leaving this scope.
            ObjectRefHandle hNull = BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(0);
            hForceActivateRef = hNull;
            return;
        }
        BSTSmartPointer<bhkRagdollPenetrationUtil> spragdollPenUtil;
        if (Actor_GetRagdollPenetrationUtil(this, spragdollPenUtil))
            bhkRagdollPenetrationUtil_Update(spragdollPenUtil.pPtr);
        VATS_Update(BSTSingletonSDMBase_pinstanceS_VATS);
        TryDialogueCamera(false, false);
        UpdateDialogueRotation();
        BGSObjectInstanceT<TESObjectWEAP> weapon = Actor_GetCurrentWeapon(BGSEquipIndex_DEFAULT);
        if (weapon.pObject && weapon.GetObject()->eWeaponType == 7 && Actor_IsAttacking(this, BGSEquipIndex_INVALID)) {
            float fbowZoom = TESObjectWEAP_QDefaultFOVMult();
            if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->bBowZoom) {
                fbowZoom = TESObjectWEAP_GetIronSightFOV(weapon.GetObject(), weapon.GetInstanceData());
                BGSEntryPoint_HandleEntryPoint(0x14, this, &weapon, &fbowZoom);
            }
            IAnimationGraphManagerHolder_SetGraphVariable_float(this, FixedStrings_strBowZoom, fbowZoom);
        }
        SubtitleManager_UpdateSubtitles(BSTSingletonSDMBase_pinstanceS_SubtitleManager);
        if (AIProcess_GetFadeState(pCurrentProcess) && AIProcess_FadeUpdate(pCurrentProcess, this, 0.0f)) {
            if (GrabSpringA.size)
                DestroyMouseSprings();
            Actor_Update(this, afDelta);
            UpdateCamera();
            return;
        }
        if (bAiControlledFromPos || bAiControlledToPos || bAiControlledPackage || IsDead(false)) {
            UpdateWhenAIControlledOrDead(afDelta);
            return;
        }
        AIProcess_UpdateHoldFaceTimer(pCurrentProcess, this);
        if (pPlayer_2->pCurrentProcess->CurrentPackage.pPackage)
            AIProcess_ClearCurrentPackage(pCurrentProcess, *pPlayer_2);
        if (AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(pCurrentProcess))
            AIProcess_ClearRunOncePackage(pCurrentProcess, *pPlayer_2);
        if (AIProcess_GetGreetingFlag(pCurrentProcess)) {
            if (!AIProcess_IsPCapLineFired(pCurrentProcess))
                AIProcess_ProcessGreet_TESTopic(pCurrentProcess, this, 0, 0, false, false, true, false);
            Actor_UpdateVoiceTimer(this, false);
            UpdateSoundCallBack(true);
        } else if (AIProcess_GetGreetingsQueued(pCurrentProcess)) {
            AIProcess_PlayQueuedGreeting(pCurrentProcess, pPlayer_2);
            UpdateSoundCallBack(true);
            Actor_UpdateVoiceTimer(this, false);
        } else {
            ActorFlags(this) &= ~0x1000000u;
            if (fVoiceTimer > 0.0f) {
                if (!BSSoundHandle_IsValid(&AIProcess_GetSoundHandle(pCurrentProcess, ACTOR_SOUND_HANDLE_VOICE)) || !BSSoundHandle_IsPlaying(&AIProcess_GetSoundHandle(pCurrentProcess, ACTOR_SOUND_HANDLE_VOICE)))
                    fVoiceTimer = 0.0f;
            }
        }
        AIProcess_UpdateDetection_AIProcess_High(pCurrentProcess, this);
        if (bGreetingPlayer)
            fGreetTimer += appTimer.fDelta;
        CheckPlayerGreetFlag();
        const NiPoint3& currentPos = data.Location;
        NiPoint3 kOldPosition = currentPos;
        HavokActivateDroppedReference();
        if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->bBowZoom && !IsInvulnerable()) {
            float fActionPoints = GetAV(this, *ActorValue::QInstance().pACTION_POINTS);
            float fdrainMult = fBowZoomActionPointsDrainMult.uValue.f;
            BGSEntryPoint_HandleEntryPoint(0x1b, this, &weapon, &fdrainMult);

            float fTimeScale = BSTimer_fGlobalTimeMultiplierTarget;
            const ActorValueInfo* pActionPoints = ActorValue::QInstance().pACTION_POINTS;
            ModActorValue(ACTOR_VALUE_MODIFIER(2), *pActionPoints, -(afDelta / fTimeScale * fdrainMult));
            if (fActionPoints > 0.0f && !(GetAV(this, *ActorValue::QInstance().pACTION_POINTS) > 0.0f)) {
                float fRegenDelay = fBowZoomActionPointsRegenDelay.uValue.f;
                AIProcess_SetRegenDelay(pCurrentProcess, *ActorValue::QInstance().pACTION_POINTS, fRegenDelay);
                bWantBlocking = false;
            }
        }
        if (!(bool)((uiFlags >> 12) & 1))
            ExtraDataList_RemoveTrespassPackage(spExtraList.pPtr);
        AIProcess_UpdateKnockState(pCurrentProcess, *this);
        if (bIsSleeping)
            PlayerSleep();
        if (TES_bCollisionDisable || bDisablePlayerCollision.uValue.b) {
            if (!TESObjectREFR_GetNoCollision(this)) {
                bhkCharacterController* pCharController = Actor_GetCharController(this);
                if (pCharController) {
                    bhkCharacterController_SetPosition_NiPoint3(pCharController, currentPos);
                    pCharController->SetLinearVelocityImpl(g_vectorfConstants_2_m128_f32_0);
                }
                TESObjectREFR_SetNoCollision(this, true);
            }
            NiPoint3 kNewPosition(kOldPosition.x, kOldPosition.y, (currentPos.z - kOldPosition.z) * afDelta + kOldPosition.z);
            SetPosition(kNewPosition, true);
        } else {
            TESObjectREFR_SetNoCollision(this, false);
        }
    }
    Actor_Update(this, afDelta);
    CheckBorderRegion();
    BSThreadStagesManager_SetThreadStage(0);
    UpdateCamera();
    if (eGrabType == 1 && GrabSpringA.size)
        UpdateMouseSprings();
    PreloadLinkedAreas();
    TESObjectCELL_AttachObjectToMultibounds(pParentCell, this, true, false);
    MuzzleFlashUpdateClosure kUpdate = {&afDelta, this};
    EquippedItemClosure kForward = {&kUpdate};
    lambda_65b6c220d309e753342ba8b46d6d2240 kForEach = {&kForward};
    AIProcess_ForEachEquippedItem_lambda_65b6c220(pCurrentProcess, 0x2b, kForEach);
    TESObjectCELL_UpdateSeenDataForPlayerLoc(data.Location, pParentCell);
    AIProcess_CheckForExpiredDetectionEvent(pCurrentProcess);
    if (Actor_IsSneaking(this))
        ShowStealthMeter(afDelta);
    CheckOverEncumbered(false);
    {
        ObjectRefHandle hspeaker = BSTSingletonSDMBase_pinstanceS_MenuTopicManager->hSpeaker;
        if (PlayerCamera_QCameraEquals(reinterpret_cast<const PlayerCamera*>(BSTSingletonSDMBase_pinstanceS_PlayerCamera), 0) && BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bIsInDialogue &&
            hspeaker.iBits != BSUntypedPointerHandle_21_5_hNull.iBits && hspeaker.iBits != Calls(pCurrentProcess)->AIProcess_GetCurrentHeadTrackTarget_AIProcess_High().iBits) {
            NiPointer<TESObjectREFR> spspeaker;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hspeaker, spspeaker);
            if (spspeaker) {
                AIProcess_SetScriptHeadTrackTarget(pCurrentProcess, this, spspeaker);
                ProcessTracking(afDelta, Get3D(false));
            }
        } else if (Is3rdPersonVisible() || AIProcess_GetCurrentHeadTrackType(pCurrentProcess) >= 3) {
            ProcessTracking(afDelta, 0);
        } else if (pCurrentProcess && AIProcess_GetLookAt(pCurrentProcess)) {
            AIProcess_DisableLookAt(pCurrentProcess, *this);
        }
    }
    if (fYieldTimer > 0.0f) {
        fYieldTimer -= afDelta;
        fYieldTimer = fYieldTimer > 0.0f ? fYieldTimer : 0.0f;
    }
    if (fDrawSheatheSafetyTimer > 0.0f) {
        fDrawSheatheSafetyTimer -= VATS_GetPlayerUpdateMult(BSTSingletonSDMBase_pinstanceS_VATS) * GetFrameDelta();
        if (!(fDrawSheatheSafetyTimer > 0.0f)) {
            ::SetWeaponState(this, WEAPON_STATE(3));
            BGSDefaultObjectManager& rDefaults = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
            TESActionData actionData(ActionInput::Queued, this, rDefaults.pObjectArray[72], 0, 0.0f);
            if (!actionData.DoIt())
                ::SetWeaponMagicDrawn(this, false);
            fDrawSheatheSafetyTimer = -FLT_MAX;
        }
    }
    UpdateControllerSprint();
    BSThreadStagesManager_SetThreadStage(1);
    UpdateCover(afDelta);
    UpdateLastKnownGoodNavmeshPosition();
    if (!UI_GetMenuOpen_BSFixedString(GetUI(), InterfaceStrings_QPauseMenu()) && (BuildABot_QEnabled() || UI_GetMenuOpen_BSFixedString(GetUI(), InterfaceStrings_QRobotModMenu())))
        BuildABot_Update();
    if (ExtraDataList_HasExtra(spExtraList.pPtr, EXTRA_POWER_ARMOR))
        PowerArmor_Update(*this, afDelta);
    PerkUtilities_UpdateHighlightedObjects();
    if (fAutoReloadTimer >= 0.0f) {
        fAutoReloadTimer += GetRealFrameDelta();
        if (fAutoReloadTimer >= fPlayerAutoReloadDelaySec.uValue.f) {
            fAutoReloadTimer = -1.0f;
            TESActionData reloadAction(ActionInput::Normal, this, GetDefaultObjects().pObjectArray[108], 0, 0.0f);
            reloadAction.DoIt();
        }
    }
    if (UsingTeleportDoorTimeStamp.fTimeStamp > -FLT_MAX && !(UsingTeleportDoorTimeStamp.fTimeStamp - AITimer_fTimer > 0.0f)) {
        TESObjectREFR_ReenableInputForPlayer(this);
        UsingTeleportDoorTimeStamp.fTimeStamp = -FLT_MAX;
    }
}
