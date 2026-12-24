#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_Actor   // this unit's float mask table
#define HKMASKALIGN_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "NiMatrix3.h"
#include "BSReadWriteLock.h"
#include "Setting.h"
#include <DirectXMath.h>

class Actor;
class TESObjectREFR;
class NiAVObject;
class bhkCharacterController;

template<class T> inline T& Member(void* owner, size_t offset) {
    return *reinterpret_cast<T*>(static_cast<char*>(owner) + offset);
}
class AIProcess {
public:
    void SetKillQueued(bool queued);
    bhkCharacterController* GetCharController();
    unsigned GetProcessLevel() const { return Member<unsigned char>(const_cast<AIProcess*>(this), 0xdf); }
};
inline bool HasBit(unsigned flags, unsigned mask) {
    return (flags & mask) != 0;
}

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
    void DecRefCount() {
        if (!((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3ff))
            DeleteThis();
    }
};

struct Counted {
    virtual ~Counted();
    volatile long count;
    static void Release(Counted* object) {
        if (object && !_InterlockedDecrement(&object->count))
            delete object;
    }
};

class CountedOwner {
public:
    CountedOwner() : pointer(0) {}
    ~CountedOwner() { Counted::Release(pointer); }
    operator Counted*() const { return pointer; }
    Counted** Receive() { return &pointer; }

private:
    CountedOwner(const CountedOwner&);
    CountedOwner& operator=(const CountedOwner&);
    Counted* pointer;
};

struct IAnimationGraphManagerHolder {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual bool GetAnimationGraphManagerImpl(Counted**);
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void vf58();
    virtual void vf60();
    virtual void vf68();
    virtual void vf70();
    virtual void vf78();
    virtual void vf80();
    virtual bool GetGraphVariableBool(unsigned, bool*);
};

struct IKeywordFormBase {
    virtual void vf00();
    virtual bool HasKeyword(void*, bool);
};

struct ActorValueOwner {
    virtual void vf00();
    virtual float GetValue(void*);
    virtual void vf10();
    virtual float GetPermanentValue(void*);
    virtual void vf20();
    virtual void vf28();
    virtual void ModValue(unsigned, void*, float);
};

struct ActorState {
    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50(); virtual void vf58();
    virtual void vf60(); virtual void vf68(); virtual void vf70(); virtual void vf78();
    virtual void vf80(); virtual void vf88(); virtual void vf90(); virtual void vf98();
    virtual void vfa0(); virtual void vfa8(); virtual void vfb0(); virtual void vfb8();
    virtual void vfc0(); virtual void vfc8(); virtual void vfd0(); virtual void vfd8();
    virtual void vfe0(); virtual void vfe8(); virtual void vff0(); virtual void vff8();
    virtual void vf100();
    virtual void SetMode(unsigned);
    virtual void vf110(); virtual void vf118();
    virtual unsigned ReadState();
    unsigned int uiStateFlags1;
    unsigned int uiStateFlags2;
};

struct ActionObject {
    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50(); virtual void vf58();
    virtual void vf60(); virtual void vf68(); virtual void vf70(); virtual void vf78();
    virtual void vf80(); virtual void vf88(); virtual void vf90(); virtual void vf98();
    virtual void vfa0(); virtual void vfa8(); virtual void vfb0(); virtual void vfb8();
    virtual void vfc0(); virtual void vfc8(); virtual void vfd0(); virtual void vfd8();
    virtual void vfe0(); virtual void vfe8(); virtual void vff0(); virtual void vff8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170();
    virtual void Stop();
};

class CFilter {
public:
    CFilter() : flags(0) {}
    union {
        unsigned flags;
        struct { unsigned short layerAndFlags; unsigned short group; };
    };
};

class bhkNPCollisionObject {
public:
    CFilter GetCollisionFilterInfo() const;
};

class bhkCharacterController {
public:
    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50(); virtual void vf58();
    virtual void vf60(); virtual void vf68(); virtual void vf70(); virtual void vf78();
    virtual void vf80(); virtual void vf88(); virtual void vf90(); virtual void vf98();
    virtual void vfa0(); virtual void vfa8(); virtual void vfb0(); virtual void vfb8();
    virtual void vfc0(); virtual void vfc8(); virtual void vfd0(); virtual void vfd8();
    virtual void vfe0(); virtual void vfe8(); virtual void vff0(); virtual void vff8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1a0(); virtual void vf1a8(); virtual void vf1b0(); virtual void vf1b8();
    virtual void vf1c0();
    virtual void GetLinearVelocityImpl(hkVector4f& velocity);
    virtual void vf1d0(); virtual void vf1d8(); virtual void vf1e0(); virtual void vf1e8();
    virtual void vf1f0(); virtual void vf1f8(); virtual void vf200(); virtual void vf208();
    virtual void vf210(); virtual void vf218(); virtual void vf220(); virtual void vf228();
    virtual void vf230(); virtual void vf238(); virtual void vf240(); virtual void vf248();
    virtual void SetPosition(void*, bool);
};

class Actor {
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060();
    virtual void MarkChanged(unsigned);
    virtual void vf070(); virtual void vf078(); virtual void vf080(); virtual void vf088();
    virtual void vf090(); virtual void vf098(); virtual void vf0a0(); virtual void vf0a8();
    virtual void vf0b0(); virtual void vf0b8(); virtual void vf0c0(); virtual void vf0c8();
    virtual void vf0d0(); virtual void vf0d8(); virtual void vf0e0(); virtual void vf0e8();
    virtual void vf0f0(); virtual void vf0f8(); virtual void vf100(); virtual void vf108();
    virtual void vf110(); virtual void vf118(); virtual void vf120(); virtual void vf128();
    virtual void vf130(); virtual void vf138(); virtual void vf140(); virtual void vf148();
    virtual void vf150(); virtual void vf158(); virtual void vf160(); virtual void vf168();
    virtual void vf170(); virtual void vf178(); virtual void vf180(); virtual void vf188();
    virtual void vf190(); virtual void vf198(); virtual void vf1a0(); virtual void vf1a8();
    virtual void vf1b0(); virtual void vf1b8(); virtual void vf1c0(); virtual void vf1c8();
    virtual void vf1d0(); virtual void vf1d8(); virtual void vf1e0(); virtual void vf1e8();
    virtual void vf1f0(); virtual void vf1f8(); virtual void vf200(); virtual void vf208();
    virtual void vf210(); virtual void vf218(); virtual void vf220(); virtual void vf228();
    virtual void vf230(); virtual void vf238(); virtual void vf240(); virtual void vf248();
    virtual void vf250(); virtual void vf258(); virtual void vf260(); virtual void vf268();
    virtual void vf270(); virtual void vf278(); virtual void vf280(); virtual void vf288();
    virtual void vf290(); virtual void vf298(); virtual void vf2a0(); virtual void vf2a8();
    virtual void vf2b0(); virtual void vf2b8(); virtual void vf2c0(); virtual void vf2c8();
    virtual void vf2d0(); virtual void vf2d8();
    virtual void* GetObject();
    virtual void vf2e8(); virtual void vf2f0(); virtual void vf2f8(); virtual void vf300();
    virtual void SetState(bool);
    virtual void vf310(); virtual void vf318(); virtual void vf320(); virtual void vf328();
    virtual void vf330(); virtual void vf338(); virtual void vf340(); virtual void vf348();
    virtual void vf350(); virtual void vf358(); virtual void vf360(); virtual void vf368();
    virtual void vf370(); virtual void vf378(); virtual void vf380(); virtual void vf388();
    virtual void vf390(); virtual void vf398(); virtual void vf3a0(); virtual void vf3a8();
    virtual void vf3b0(); virtual void vf3b8(); virtual void vf3c0(); virtual void vf3c8();
    virtual void vf3d0(); virtual void vf3d8(); virtual void vf3e0(); virtual void vf3e8();
    virtual bool CheckActor();
    virtual void vf3f8(); virtual void vf400(); virtual void vf408(); virtual void vf410();
    virtual void vf418(); virtual void vf420(); virtual void vf428(); virtual void vf430();
    virtual void vf438(); virtual void vf440(); virtual void vf448(); virtual void vf450();
    virtual void vf458();
    virtual void* Get3D();
    virtual void vf468();
    virtual bool CheckPlayer();
    virtual void vf478(); virtual void vf480(); virtual void vf488(); virtual void vf490();
    virtual void vf498(); virtual void vf4a0(); virtual void vf4a8(); virtual void vf4b0();
    virtual void vf4b8(); virtual void vf4c0(); virtual void vf4c8(); virtual void vf4d0();
    virtual void vf4d8(); virtual void vf4e0(); virtual void vf4e8(); virtual void vf4f0();
    virtual void vf4f8(); virtual void vf500(); virtual void vf508(); virtual void vf510();
    virtual void vf518(); virtual void vf520(); virtual void vf528(); virtual void vf530();
    virtual void vf538(); virtual void vf540(); virtual void vf548(); virtual void vf550();
    virtual void vf558(); virtual void vf560(); virtual void vf568(); virtual void vf570();
    virtual void vf578(); virtual void vf580(); virtual void vf588(); virtual void vf590();
    virtual void vf598(); virtual void vf5a0(); virtual void vf5a8(); virtual void vf5b0();
    virtual void vf5b8(); virtual void vf5c0(); virtual void vf5c8(); virtual void vf5d0();
    virtual void vf5d8(); virtual void vf5e0(); virtual void vf5e8(); virtual void vf5f0();
    virtual void vf5f8();
    virtual bool IsDead(bool);
    virtual void vf608(); virtual void vf610(); virtual void vf618(); virtual void vf620();
    virtual void vf628(); virtual void vf630();
    virtual float GetHeading();
    virtual void vf640(); virtual void vf648(); virtual void vf650(); virtual void vf658();
    virtual void vf660(); virtual void vf668(); virtual void vf670(); virtual void vf678();
    virtual void vf680(); virtual void vf688(); virtual void vf690(); virtual void vf698();
    virtual void vf6a0(); virtual void vf6a8(); virtual void vf6b0(); virtual void vf6b8();
    virtual void vf6c0(); virtual void vf6c8(); virtual void vf6d0(); virtual void vf6d8();
    virtual void vf6e0(); virtual void vf6e8(); virtual void vf6f0(); virtual void vf6f8();
    virtual void vf700(); virtual void vf708(); virtual void vf710(); virtual void vf718();
    virtual void vf720(); virtual void vf728(); virtual void vf730(); virtual void vf738();
    virtual void vf740(); virtual void vf748(); virtual void vf750(); virtual void vf758();
    virtual void vf760(); virtual void vf768(); virtual void vf770(); virtual void vf778();
    virtual void vf780(); virtual void vf788();
    virtual void* GetHandler();
    virtual void vf798(); virtual void vf7a0(); virtual void vf7a8(); virtual void vf7b0();
    virtual void vf7b8(); virtual void vf7c0(); virtual void vf7c8(); virtual void vf7d0();
    virtual void vf7d8(); virtual void vf7e0(); virtual void vf7e8(); virtual void vf7f0();
    virtual void vf7f8();
    virtual void Update();
    virtual void vf808(); virtual void vf810(); virtual void vf818(); virtual void vf820();
    virtual void SetLife(unsigned);
    virtual void vf830(); virtual void vf838(); virtual void vf840(); virtual void vf848();
    virtual void vf850(); virtual void vf858(); virtual void vf860(); virtual void vf868();
    virtual void vf870(); virtual void vf878(); virtual void vf880(); virtual void vf888();
    virtual void vf890(); virtual void vf898(); virtual void vf8a0(); virtual void vf8a8();
    virtual void vf8b0();
protected:
    virtual void KillImpl(Actor* apAttacker, float, bool abSendEvent, bool abRagdollInstant); // src: PC_PDB_2019 0x140db27b0
public:
    bool IsDeferredKill();
    bool InitiateProceduralFlightCrashLanding();
    void CalculateEssentialProtected();
    void SetCommandState(bool commanded, bool update);
    bool IsSneaking() const;
    char pad08[0x18];
    BSHandleRefObject refObj;
    char pad30[0x2d0];
    AIProcess* pCurrentProcess;
    char pad308[0x134];
    unsigned uiFlags;
    AIProcess*& CurrentProcess() { return pCurrentProcess; }
    int GetProcessLevel() { return CurrentProcess() ? CurrentProcess()->GetProcessLevel() : 4; }
    unsigned& State() { return Member<unsigned>(this, 0x130); }
    unsigned& Flags() { return Member<unsigned>(this, 0x2d0); }
    IAnimationGraphManagerHolder* GraphHolder() { return &Member<IAnimationGraphManagerHolder>(this, 0x48); }
    IKeywordFormBase* KeywordBase() { return &Member<IKeywordFormBase>(this, 0x50); }
    ActorValueOwner* AVOwner() { return &Member<ActorValueOwner>(this, 0x58); }
    ActorState* GetActorState() { return &Member<ActorState>(this, 0x128); }
    void IncRefCount() {
        _InterlockedIncrement(&refObj.m_uiRefCount);
    }
    void DecRefCount() {
        refObj.DecRefCount();
    }
    void ReleaseHandle() {
        refObj.DecRefCount();
    }
};

extern Actor* pPlayer_2;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern void* BSTSingletonSDMBase_pinstanceS_57;
extern void* BSTSingletonSDMBase_pinstanceS_75;
extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;
extern void Actor_AddDeferredKill(Actor*);
extern unsigned* TESObjectREFR_GetHandle(Actor*, unsigned*);
struct ActorHandle {
    unsigned value;
    explicit ActorHandle(unsigned id) : value(id) {}
};
extern void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const unsigned*, NiPointer<Actor>*), TESObjectREFR_Events_SendDeferredKill(const NiPointer<Actor>*, const NiPointer<Actor>*);
extern void* TESObjectREFR_GetWorldSpace(Actor*);
extern void TESWorldSpace_RemoveFromSky(void*, Actor*);
namespace ActorSounds { void ReleaseLivingSounds(Actor& actor); }
struct UnequipFunctor {};
struct EquippedItemVisitor {
    explicit EquippedItemVisitor(const UnequipFunctor& aFunctor) : pFunctor(&aFunctor) {}
    const UnequipFunctor* pFunctor;
};
extern void AIProcess_ForEachEquippedItem_lambda_db9b5a7e(AIProcess*, unsigned char, const EquippedItemVisitor&);
extern void CombatManager_ForEachCombatant_lambda_c1df2447(void*, Actor**);
extern bool AIProcess_GetIsAggressor(AIProcess*);
extern void Actor_EndInterruptPackage(Actor*, bool), AIProcess_ClearQueueofGreetings(AIProcess*), AIProcess_SetCrimeReaction(AIProcess*, bool);
extern void AIProcess_ClearMuzzleFlashes(AIProcess*), AIProcess_RemoveAllQueuedItems(AIProcess*), AIProcess_ClearDetection(AIProcess*);
extern void BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_UpdateRagdollConstraints(Counted*, bool*);
extern void* TESObjectCELL_GetbhkWorld(void*);
extern void hknpBSWorld_markForWrite(void*), hknpBSWorld_unmarkForWrite(void*), bhkUtilFunctions_DetachCollisionObjects(void*, bool);
extern void hknpBSWorld_unmarkForRead(void*);
struct WorldLock {
    enum Mode { Read, Write, Disabled };
    Mode mode;
    void* lock;
    explicit WorldLock(void* world) : mode(Write) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (world) {
                lock = Member<void*>(world, 0x60);
                if (lock) hknpBSWorld_markForWrite(lock);
            } else {
                lock = 0;
            }
        } else {
            mode = Disabled;
            lock = 0;
        }
    }
    void Release() {
        if (lock) {
            if (mode == Read) hknpBSWorld_unmarkForRead(lock);
            else hknpBSWorld_unmarkForWrite(lock);
        }
    }
};
extern bool TESObjectREFR_HasInteraction(Actor*), TESObjectREFR_GetInteraction(Actor*, Counted**), RefrInteraction_IsInteractionTarget_TESObjectREFR(Counted*, Actor*);
extern void* InteractionUtils_GetStayInFurnitureOnDeathKeyword();
extern void* TESWorldSpace_GetCellFromWorldCoord(void*, NiPoint3*);
extern void AIProcess_KnockExplosion(AIProcess*, Actor*, NiPoint3*, float), Actor_StopInteractingQuick(Actor*, bool, bool, bool);
struct __declspec(align(16)) ActorVisitor {
    void* allocator;
    void* first;
    void** cursor;
    size_t count;
    __m128i elements01;
    void* element2;
    unsigned capacity;
};
extern void BSTObjectArenaScrapAllocBase_ctor(ActorVisitor*), TESObjectREFR_ForEachInteraction_lambda_0b4ea719(Actor*, ActorVisitor*), BSTObjectArena_ForEach_lambda_32101041(ActorVisitor*, void*), BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_dtor(ActorVisitor*);
extern bool AIProcess_GetRagdollPenetrationUtil(AIProcess*, Counted**);
extern void bhkRagdollPenetrationUtil_Initialize(Counted*, void*, unsigned);
extern void Actor_InterruptCast(Actor*, bool), Actor_SetSelectedSpell(Actor*, unsigned, bool), Actor_SetSelectedPower(Actor*, bool);

extern Actor* TESObjectREFR_pPlayerRefr;
extern void *BSTSingletonSDMBase_pinstanceS_73, *BSTSingletonSDMBase_pinstanceS_15;
extern bool bEssentialTakeNoDamage_uValue_str;
extern SettingT<GameSettingCollection> fEssentialHealthPercentReGain;
extern float real_41a00000;
extern bool Actor_CanKillMe(Actor*, Actor*), ActorState_DoGetMoveModeBits(void*, unsigned);
extern void* BSTSingletonImplicit_ActorValue_QInstance();
extern void* Actor_GetCurrentEditorPackage(Actor*);
extern void ExtraDataList_RemovePlayerCrimeListExtra(void*, Actor*);
extern void AIProcess_SetBreathTimer(AIProcess*, float), Actor_SetEssentialDown(Actor*, bool);
extern unsigned* AIProcess_GetCurrentFurniture(AIProcess*, unsigned*);
extern unsigned AIProcess_GetFurnitureIndex(AIProcess*);
extern void TESObjectREFR_SetMarkerUsed(Actor*, unsigned, Actor*, void*, bool);
extern void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const unsigned*, Actor**);
extern ActionObject* AIProcess_GetPoseBound(AIProcess*);
extern void TESNPC_MakeFriendIntoEnemyofPlayer(void*), TESObjectREFR_SetSceneDialogueActionsComplete(Actor*), BGSScene_EvaluateOutsideActorAction(void*, Actor*, void*, void*);
struct Item { void* base; Counted* instance; };
extern void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(Item*, Actor*, void*), BGSEntryPoint_HandleEntryPoint(unsigned, Actor*, Item*, void*);
extern bool CombatController_IsActoraCombatTarget(void*, Actor*), Actor_ShouldAttackWithoutCrime(Actor*, Actor*);
extern void* Actor_GetCrimeTrackingFaction(Actor*);
extern unsigned Actor_GetFactionFightReaction_Actor(Actor*, Actor*);
extern void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(unsigned*, Actor*), ProcessLists_RemoveAliveActor(void*, unsigned*), AIProcess_SetGreetingFlag(AIProcess*, bool);
extern unsigned* AIProcess_GetCommandingActor(AIProcess*, unsigned*);
extern void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(unsigned*, NiPointer<Actor>*);
struct ActorPair { Actor* attacker; Actor* victim; };
extern void* ActorKill_QEventSource();
extern void BSTEventSource_ActorKill_Event_Notify(void*, ActorPair*), PlayerCharacter_SetIsAMurderer(Actor*);
extern bool BGSSynchronizedAnimationManager_AreReferencesInSameScene(void*, unsigned*, unsigned*), GamePlayFormulas_ShouldRewardExperienceForKill(float, float);
extern void* ExtraDataList_GetInstanceData(void*);
extern short TESNPC_GetXPValue(void*, void*);
extern unsigned PlayerCharacter_GetDifficultyLevel(Actor*);
extern float GamePlayFormulas_GetExperienceReward(unsigned, unsigned, float);
extern unsigned BGSEquipIndex_DEFAULT;
extern void Actor_GetCurrentWeapon(Actor*, Item*, unsigned), Actor_RewardExperience(Actor*, float, unsigned, Actor*, void*);
extern void BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_HasRagdollFunctor(Counted*, bool*);
extern void BGSSynchronizedAnimationManager_RemoveScenesContainingReference(void*, unsigned*), Actor_ClearFurnitureReservation(Actor*);
extern void* Actor_GetBodyPartData(Actor*);
extern void BGSBodyPart_RemoveOnCrippleArtObject(void*, Actor*);
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
private:
    BSReadWriteLock* pLock;
};
extern bool BaseExtraList_HasExtra(void*, unsigned char);
extern void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(unsigned*, Actor**);
struct ActionTarget { Actor* target; bool secondary, queued, force; };
extern void Actor_RagdollInstant(Actor*, ActionTarget*);
extern void* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
class TESActionData {
public:
    const void* dispatch;
    TESObjectREFR* actorRef;
    TESObjectREFR* targetRef;
    void* definition;
    unsigned priority;
    unsigned inputFlags;
    BSFixedString start, end;
    unsigned phase;
    void* unk40;
    void* unk48;
    unsigned result;
    unsigned actionFlags;
    unsigned context;
    struct Data {
        float f[1];
        Data() { f[0] = 0.0f; }
    };
    TESActionData(Actor* actor, void* definition, Actor* target);
    ~TESActionData();
};

static_assert(sizeof(TESActionData) == 96, "Animation action data layout");

typedef TESActionData::Data ActionFlags;
extern const char TESActionData_vftable, BGSActionData_vftable;
extern void ActionInput_ctor(TESActionData*, unsigned, Actor*, void*, Actor*, ActionFlags);
extern void BSFixedString_ctor_void(BSFixedString*), BSFixedString_dtor(BSFixedString*), ActionInput_dtor(TESActionData*);
inline TESActionData::TESActionData(Actor* actor, void* type, Actor* target) {
    Data fl;
    ActionInput_ctor(this, 2, actor, type, target, fl);
    BSFixedString_ctor_void(&start);
    BSFixedString_ctor_void(&end);
    phase = 0;
    unk40 = 0;
    unk48 = 0;
    result = 0;
    context = 0;
    dispatch = &TESActionData_vftable;
}
inline TESActionData::~TESActionData() {
    dispatch = &BGSActionData_vftable;
    BSFixedString_dtor(&end);
    BSFixedString_dtor(&start);
    ActionInput_dtor(this);
}
extern bool BGSAnimationSystemUtils_RunActionOnActor_Actor_TESActionData_bool(Actor*, TESActionData*, bool), TESActionData_DoIt(TESActionData*);
namespace AnimationSystemUtils { float GetAnimationMaxDuration(const TESObjectREFR& actor); }
extern void AIProcess_ClearAllHeadTrackTargets(AIProcess*, Actor*), AIProcess_QueueDeathDialogue(AIProcess*, Actor*), AIProcess_SetEyeTrackingState(AIProcess*, bool, bool);
extern unsigned Main_iSceneIsComplex;
extern float fDeathSoundMaxDistance_uValue_str;
extern float TESObjectREFR_GetDistanceSqFromReference(Actor*, Actor*, bool, bool, bool);
extern void TESObjectREFR_Events_SendDying(const NiPointer<Actor>*, const NiPointer<Actor>*);
struct DeathEvent { unsigned victim, killer; void* location; unsigned flags, relationship; };
extern int BGSRelationship_GetRelationshipLevel_TESNPC_TESNPC(void*, void*);
extern unsigned BGSRelationship_iNumericValueForRelationShip[], BGSKillActorEvent_uiIndex;
extern void* TESObjectREFR_GetCurrentLocation(Actor*), *BSTSingletonImplicit_BGSStoryEventManager_QInstance(), *PowerArmor_GetLinkedFurnitureKeyword();
extern void BGSKillActorEvent_ctor(DeathEvent*, Actor*, Actor*, void*, unsigned, unsigned), BGSStoryEventManager_AddEvent(void*, unsigned, DeathEvent*);
extern void AIProcess_SetDyingFromBleedout(AIProcess*, bool), AIProcess_ClearKnockState(AIProcess*, Actor*, bool);
extern bool PowerArmor_QActorInPowerArmor(Actor*);
extern void PowerArmor_HandleKill(Actor*), TESObjectREFR_SetLinkedRef(Actor*, void*, void*);
extern NiAVObject* TESObjectREFR_Get3D_void(Actor*);
extern void *BSTSingletonSDMBase_pinstanceS_26, *BSTSingletonSDMBase_pinstanceS_6, *BSTSingletonSDMBase_pinstanceS_71, *BSTSingletonSDMBase_pinstanceS_34, *tes_2;
extern bool bVATSPlayerDeath_uValue_str;
extern float fActorAlertSoundTimer_uValue_str, fDyingTimer_uValue_str;
extern unsigned iDeathDropWeaponChance_uValue_str;
extern void UI_CloseAllMenus(void*), bhkNPCollisionObject_ResetSim(void*, bool), VATS_InitPlayerDeath(void*), BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(void*), PlayerCamera_StartBleedoutMode(void*);
extern bool VATS_GetCurrentAction(void*, void**), Actor_CanBeDisarmed(Actor*);
struct StopCollisionVelocityFunctor {};
extern void BSVisit_TraverseScenegraphNPCollision_lambda_71c87d0d(void*, const StopCollisionVelocityFunctor&);
enum SOUND_LEVEL { SOUND_LEVEL_SNEAK_KILL = 2, SOUND_LEVEL_KILL = 4 };
class AiFormulas {
public:
    static int GetSoundLevelValue(SOUND_LEVEL level, float multiplier);
};
extern const float real_3f800000;
extern unsigned BSRandom_UnsignedInt_u_int(unsigned);
extern void CombatGroup_NotifyMemberKilled(void*, Actor*, Actor*), Actor_AddDeathItems(Actor*), Actor_DropAddOnObjects(Actor*);
extern void* Actor_GetMagicEquipSlot(Actor*, unsigned);
extern void ActorEquipManager_UnequipSpell_Actor_SpellItem_BGSEquipSlot(void*, Actor*, void*, void*), Actor_ClearCachedFactionFightReaction_bool(Actor*, bool);
extern void AIProcess_CloseEyes(AIProcess*, Actor*), AIProcess_ComputeLastTimeProcessed(AIProcess*), AIProcess_SetDeathTime(AIProcess*, float);
extern float Calendar_GetHoursPassedExact(void*);
extern void* ExtraDataList_GetLevCreaOriginalBase(void*);
extern void TES_AddDeadCount(void*, void*, unsigned), BGSLocation_SetRefMetaDataFlag(unsigned, unsigned, bool), BGSLocation_CheckLocationCleared(void*, bool, bool);
extern bool TESObjectREFR_HasLocationRefType(Actor*, bool), BGSLocation_IsBoss(Actor*);
extern void ExtraDataList_RemoveTrespassPackage(void*), AIProcess_SetDyingTimer(AIProcess*, float), Actor_DoDeathStuff(Actor*);
struct GraphWorld { void* world; bool enabled; GraphWorld(void* apWorld, bool abEnabled) : world(apWorld), enabled(abEnabled) {} };
struct GraphMode { unsigned mode; bool immediate; };
struct GraphBlend { bool blendIn, blendOut; };
struct RagdollSetup { unsigned mode; void* skeleton; void* pose; unsigned short f0, f1; RagdollSetup() : mode(0), skeleton(0), pose(0), f0(0), f1(0) {} };
extern void bhkUtilFunctions_SetLayer(void*, unsigned), TESHavokUtilities_NotifyReferenceOfDynamicMovement(Actor*, bool);
extern void BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_AddRagdollToWorldFunctor(Counted*, bool*), BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_ChangeMotionOnAttachments(Counted*, GraphMode*), BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_SetUnlockedBoneConstraintsEnabledFunctor(Counted*, GraphBlend*);
extern void NiAVObject_Update(void*, RagdollSetup*), bhkWorld_SetMotion(void*, unsigned, bool, bool, bool);
extern bool AIProcess_GetAllowDeathForce(AIProcess*);
extern void AIProcess_ClearDeathForce(AIProcess*);
extern float AIProcess_GetDeathForce(AIProcess*);
extern void* AIProcess_GetDeathForceDirection(AIProcess*);
extern void Actor_DoWeaponKillForce_Actor_float_float_NiPoint3_NiPoint3_bool_HitData(Actor*, Actor*, float, float, void*, NiPoint3*, bool, void*);
namespace bhkUtilFunctions {
    void AddVelocity(NiAVObject* object, const hkVector4f& velocity, bool update);
    void AddVelocity(NiAVObject* object, const NiPoint3& velocity, bool update);
}
extern hkVector4f MinDynamicMotionLinVel;
extern float fDeathForceCleared_uValue_str, fDeathForceSpellImpactMult_uValue_str, fHk2BSScaleSC_Actor, fDeathForceForceMin_uValue_str;
extern NiPoint3 NiPoint3_ZERO_2, NiPoint3_UNIT_Y;

void NiMatrix3::MakeZRotation(float fAngle)
{
    DirectX::XMMATRIX kRotation = DirectX::XMMatrixRotationZ(-fAngle);
    _mm_store_ps(m_pEntry[0].m_pt, kRotation.r[0]);
    _mm_store_ps(m_pEntry[1].m_pt, kRotation.r[1]);
    _mm_store_ps(m_pEntry[2].m_pt, DirectX::g_XMIdentityR2);
}


extern void BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_SetPhysicsWorldFunctor(Counted*, GraphWorld*), IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_SetPhysicsWorldFunctor(void*, GraphWorld*), Actor_DetachCharController(Actor*), AIProcess_SetSitSleepState(AIProcess*, Actor*, bool);

inline void ConvertVel(const hkVector4f& v, NiPoint3& d) {
    float vx = v.getComponent(0).getReal(); d.x = fHk2BSScaleSC_Actor * vx;
    float vy = v.getComponent(1).getReal(); d.y = fHk2BSScaleSC_Actor * vy;
    float vz = v.getComponent(2).getReal(); d.z = fHk2BSScaleSC_Actor * vz;
}
inline void NotifyProcessTarget(Actor* actor) {
    unsigned handle;
    const unsigned* furnitureHandle = AIProcess_GetCurrentFurniture(actor->CurrentProcess(), &handle);
    Actor* target = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(furnitureHandle, &target);
    Actor* furniture = target;
    if (furniture) {
        TESObjectREFR_SetMarkerUsed(furniture, AIProcess_GetFurnitureIndex(actor->CurrentProcess()), actor, 0, true);
        furniture->ReleaseHandle();
    }
}

// src: PC_PDB_2019 0x140db27b0
void Actor::KillImpl(Actor* apAttacker, float, bool abSendEvent, bool abRagdollInstant) {
    if (CurrentProcess()) CurrentProcess()->SetKillQueued(false);
    if (IsDeferredKill()) {
        unsigned state = (State() >> 14) & 7;
        void* combat = Member<void*>(this, 0x418);
        if (state && state != 5 && combat && HasBit(Member<unsigned>(combat, 0x1d8), 0x8000u))
            InitiateProceduralFlightCrashLanding();
        Actor_AddDeferredKill(this);
        unsigned handle;
        const ActorHandle& sourceHandle = apAttacker ? ActorHandle(*TESObjectREFR_GetHandle(apAttacker, &handle)) : ActorHandle(BSUntypedPointerHandle_21_5_hNull);
        unsigned source = sourceHandle.value;
        NiPointer<Actor> sourceRef;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&source, &sourceRef);
        unsigned victimHandle;
        unsigned* victimId = TESObjectREFR_GetHandle(this, &victimHandle);
        NiPointer<Actor> victimRef;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(victimId, &victimRef);
        TESObjectREFR_Events_SendDeferredKill(&victimRef, &sourceRef);
        return;
    }
    if (IsDead(false)) return;
    if (CheckActor() && this != pPlayer_2) return;
    if (TESObjectREFR_GetWorldSpace(this) && Member<void*>(this, 0xb8) &&
        HasBit(Member<unsigned>(Member<void*>(this, 0xb8), 0x10), 0x2000u)) {
        TESWorldSpace_RemoveFromSky(TESObjectREFR_GetWorldSpace(this), this);
    }
    CalculateEssentialProtected();
    uiFlags &= ~0x4000u;
    ActorState* pState = GetActorState();
    pState->uiStateFlags2 &= ~0x3a00u;
    Actor* originalAttacker = apAttacker;
    bool proxy = apAttacker && apAttacker == Member<Actor*>(BSTSingletonSDMBase_pinstanceS_57, 0xa0);
    if (apAttacker && (HasBit(apAttacker->Flags(), 1u << 26) || proxy)) apAttacker = pPlayer_2;
    SetCommandState(false, false);
    if (CurrentProcess()) {
        AIProcess_ForEachEquippedItem_lambda_db9b5a7e(CurrentProcess(), 0x2b, EquippedItemVisitor(UnequipFunctor()));
    }
    ActorSounds::ReleaseLivingSounds(*this);
    Flags() &= ~4u;
    Actor* eventActor = this;
    CombatManager_ForEachCombatant_lambda_c1df2447(BSTSingletonSDMBase_pinstanceS_75, &eventActor);
    bool active = false;
    if (CurrentProcess() && AIProcess_GetIsAggressor(CurrentProcess())) active = true;
    SetState(false);
    Actor_EndInterruptPackage(this, false);
    if (CurrentProcess()) {
        AIProcess_ClearQueueofGreetings(CurrentProcess());
        AIProcess_SetCrimeReaction(CurrentProcess(), false);
        AIProcess_ClearMuzzleFlashes(CurrentProcess());
        AIProcess_RemoveAllQueuedItems(CurrentProcess());
        AIProcess_ClearDetection(CurrentProcess());
    }
    if (HasBit(Flags(), 0x80000000u)) {
        bool enabled = false;
        Counted* graph = 0;
        if (GraphHolder()->GetAnimationGraphManagerImpl(&graph)) BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_UpdateRagdollConstraints(graph, &enabled);
        Counted::Release(graph);
        void* cell = Member<void*>(this, 0xb8);
        void* world = cell ? TESObjectCELL_GetbhkWorld(cell) : 0;
        WorldLock worldLock(world);
        bhkUtilFunctions_DetachCollisionObjects(Get3D(), false);
        worldLock.Release();
    }
    unsigned killerHandle = 0;
    CountedOwner interaction;
    if (TESObjectREFR_HasInteraction(this) && TESObjectREFR_GetInteraction(this, interaction.Receive())) {
        if (RefrInteraction_IsInteractionTarget_TESObjectREFR(interaction, this)) {
            ActorVisitor visitor;
            BSTObjectArenaScrapAllocBase_ctor(&visitor);
            visitor.first = 0;
            visitor.cursor = &visitor.first;
            visitor.count = 0;
            visitor.elements01 = _mm_setzero_si128();
            visitor.element2 = 0;
            visitor.capacity = 0;
            TESObjectREFR_ForEachInteraction_lambda_0b4ea719(this, &visitor);
            struct CanRagdollFunctor {} canRagdollAtCurrentLocation;
            CanRagdollFunctor* output = &canRagdollAtCurrentLocation;
            BSTObjectArena_ForEach_lambda_32101041(&visitor, &output);
            killerHandle = Member<unsigned>(interaction, 0x10);
            BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_dtor(&visitor);
        } else {
            if (!KeywordBase()->HasKeyword(InteractionUtils_GetStayInFurnitureOnDeathKeyword(), false)) {
                NiPoint3* position = &Member<NiPoint3>(this, 0xd0);
                void* world = TESObjectREFR_GetWorldSpace(this);
                void* cell = world ? TESWorldSpace_GetCellFromWorldCoord(world, position) : 0;
                if (cell && Member<unsigned char>(cell, 0x44) == 8)
                    AIProcess_KnockExplosion(CurrentProcess(), this, position, 0);
                else Actor_StopInteractingQuick(this, true, true, true);
            }
            killerHandle = Member<unsigned>(interaction, 0x14);
        }
    }
    if (apAttacker) {
        unsigned handle;
        killerHandle = *TESObjectREFR_GetHandle(apAttacker, &handle);
    }
    CountedOwner controller;
    if (CurrentProcess() && AIProcess_GetRagdollPenetrationUtil(CurrentProcess(), controller.Receive())) {
        const bhkCharacterController* body = CurrentProcess() ? CurrentProcess()->GetCharController() : 0;
        bhkRagdollPenetrationUtil_Initialize(controller, Get3D(), (body
            ? reinterpret_cast<const bhkNPCollisionObject*>(body)->GetCollisionFilterInfo()
            : CFilter()).group);
    }
    Actor_InterruptCast(this, false);
    for (unsigned channel = 0; channel < 4; ++channel) Actor_SetSelectedSpell(this, channel, false);
    Actor_SetSelectedPower(this, false);
    bool playerVictim = this == TESObjectREFR_pPlayerRefr;
    bool playerAttacker = apAttacker && apAttacker == TESObjectREFR_pPlayerRefr;
    if (bEssentialTakeNoDamage_uValue_str && !Actor_CanKillMe(this, originalAttacker)) {
        if (!(HasBit(Flags(), 1u << 26) && ActorState_DoGetMoveModeBits(pState, 0x400))) {
            unsigned life = (State() >> 17) & 15;
            if ((life == 3 || life == 6) && !HasBit(Member<unsigned>(this, 0x440), 0x100u)) {
                void* stat = Member<void*>(BSTSingletonImplicit_ActorValue_QInstance(), 0xd8);
                float perm = AVOwner()->GetPermanentValue(stat);
                float pct = fEssentialHealthPercentReGain.Float();
                float desired = pct * perm;
                void* stat2 = Member<void*>(BSTSingletonImplicit_ActorValue_QInstance(), 0xd8);
                float actual = AVOwner()->GetValue(stat2);
                void* stat3 = Member<void*>(BSTSingletonImplicit_ActorValue_QInstance(), 0xd8);
                AVOwner()->ModValue(2, stat3, desired - actual);
                return;
            }
            void* package = Actor_GetCurrentEditorPackage(this);
            ExtraDataList_RemovePlayerCrimeListExtra(Member<void*>(this, 0x100), this);
            if (package && Member<unsigned char>(package, 0x24) != 15) Actor_EndInterruptPackage(this, false);
            if (CurrentProcess()) {
                AIProcess_SetBreathTimer(CurrentProcess(), real_41a00000);
                unsigned handle;
                const unsigned* furnitureHandle = AIProcess_GetCurrentFurniture(CurrentProcess(), &handle);
                Actor* target = 0;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(furnitureHandle, &target);
                Actor* furniture = target;
                if (furniture) TESObjectREFR_SetMarkerUsed(furniture, AIProcess_GetFurnitureIndex(CurrentProcess()), this, 0, true);
                if (pState->ReadState()) {
                    life = (State() >> 17) & 15;
                    if (life != 6 && life != 3 && !playerVictim) Actor_StopInteractingQuick(this, false, false, true);
                }
                if (furniture) furniture->ReleaseHandle();
            }
            Actor_SetEssentialDown(this, true);
        }
    } else {
        if (CurrentProcess()) {
            ActionObject* action = AIProcess_GetPoseBound(CurrentProcess());
            if (action) action->Stop();
        }
        if (playerAttacker) TESNPC_MakeFriendIntoEnemyofPlayer(Member<void*>(this, 0xe0));
        void* attached = GetObject();
        if (attached) {
            TESObjectREFR_SetSceneDialogueActionsComplete(this);
            BGSScene_EvaluateOutsideActorAction(attached, this, 0, 0);
        }
        if (playerAttacker && !playerVictim) {
            Item victim;
            BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&victim, this, 0);
            BGSEntryPoint_HandleEntryPoint(9, pPlayer_2, &victim, this);
            if (Member<unsigned>(BSTSingletonSDMBase_pinstanceS_57, 0x40) == 1) ++Member<unsigned>(BSTSingletonSDMBase_pinstanceS_57, 0x80);
            Counted::Release(victim.instance);
        }
        if (apAttacker && (!Member<void*>(this, 0x328) || CombatController_IsActoraCombatTarget(Member<void*>(this, 0x328), apAttacker))) {
            if (active || Actor_ShouldAttackWithoutCrime(this, apAttacker)) Flags() &= ~4u;
            else if (Actor_GetCrimeTrackingFaction(this)) Flags() |= 4;
            if (playerAttacker) {
                unsigned rel = Actor_GetFactionFightReaction_Actor(this, pPlayer_2);
                if ((rel == 2 || rel == 3) && HasBit(Member<unsigned>(this, 0x10), 0x100000u)) Flags() &= ~4u;
            }
        }
        unsigned handle;
        if (!(Member<unsigned>(this, 0x28) & 0x3ff)) handle = BSUntypedPointerHandle_21_5_hNull;
        else BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&handle, this);
        ProcessLists_RemoveAliveActor(BSTSingletonSDMBase_pinstanceS_15, &handle);
        if (CurrentProcess()) AIProcess_SetGreetingFlag(CurrentProcess(), false);
        if (apAttacker && apAttacker->CurrentProcess()) {
            unsigned ownerHandle;
            unsigned* pOwnerHandle = AIProcess_GetCommandingActor(apAttacker->CurrentProcess(), &ownerHandle);
            NiPointer<Actor> owner;
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(pOwnerHandle, &owner);
            if (owner) {
                apAttacker = owner;
            }
        }
        if ((State() & 0x1e0000) != 0x20000) {
            ActorPair event = { apAttacker, this };
            BSTEventSource_ActorKill_Event_Notify(ActorKill_QEventSource(), &event);
            if (playerAttacker && HasBit(Flags(), 4u)) PlayerCharacter_SetIsAMurderer(pPlayer_2);
            if (!playerVictim && (!HasBit(Flags(), 1u << 26) || playerAttacker)) {
                float damage = CurrentProcess() ? Member<float>(CurrentProcess(), 0xa0) : 0;
                void* syncMgr = BSTSingletonSDMBase_pinstanceS_73;
                unsigned victimHandle, sourceHandle;
                unsigned* source = TESObjectREFR_GetHandle(originalAttacker, &sourceHandle);
                if (BGSSynchronizedAnimationManager_AreReferencesInSameScene(syncMgr, TESObjectREFR_GetHandle(this, &victimHandle), source)) {
                    void* stat = Member<void*>(BSTSingletonImplicit_ActorValue_QInstance(), 0xd8);
                    damage += AVOwner()->GetValue(stat);
                }
                if (proxy || (damage > 0 && GamePlayFormulas_ShouldRewardExperienceForKill(damage, AVOwner()->GetPermanentValue(Member<void*>(BSTSingletonImplicit_ActorValue_QInstance(), 0xd8))))) {
                    short level = TESNPC_GetXPValue(Member<void*>(this, 0xe0), ExtraDataList_GetInstanceData(Member<void*>(this, 0x100)));
                    float reward = GamePlayFormulas_GetExperienceReward(0, PlayerCharacter_GetDifficultyLevel(pPlayer_2), static_cast<float>(level));
                    if (originalAttacker == TESObjectREFR_pPlayerRefr) {
                        Item victim;
                        BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&victim, this, 0);
                        BGSEntryPoint_HandleEntryPoint(0x52, pPlayer_2, &victim, &reward);
                        Counted::Release(victim.instance);
                    }
                    Item weapon;
                    Actor_GetCurrentWeapon(pPlayer_2, &weapon, BGSEquipIndex_DEFAULT);
                    Actor_RewardExperience(pPlayer_2, reward, 0, this, weapon.base);
                    Counted::Release(weapon.instance);
                }
            }
        }
        if (CurrentProcess()) NotifyProcessTarget(this);
        unsigned sourceHandle;
        Member<unsigned>(this, 0x384) = (apAttacker ? ActorHandle(*TESObjectREFR_GetHandle(apAttacker, &sourceHandle)) : ActorHandle(BSUntypedPointerHandle_21_5_hNull)).value;
        bool skipAnimation = false;
        Counted* graph = 0;
        if (GraphHolder()->GetAnimationGraphManagerImpl(&graph)) BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_HasRagdollFunctor(graph, &skipAnimation);
        Counted::Release(graph);
        bool played = false;
        float animationTime = 0;
        if (!skipAnimation) {
            unsigned targetHandle = 0;
            Counted* pair = 0;
            void* extras = Member<void*>(this, 0x100);
            bool hasPair;
            {
                BSAutoReadLock locker(&Member<BSReadWriteLock>(extras, 0x20));
                hasPair = BaseExtraList_HasExtra(&Member<void*>(extras, 8), 0xa9);
            }
            if (hasPair && TESObjectREFR_GetInteraction(this, &pair)) {
                unsigned partner = Member<unsigned>(pair, 0x14);
                targetHandle = partner;
                unsigned self;
                if (!(Member<unsigned>(this, 0x28) & 0x3ff)) self = BSUntypedPointerHandle_21_5_hNull;
                else BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&self, this);
                if (partner == self) targetHandle = Member<unsigned>(pair, 0x10);
            }
            Actor* target = 0;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&targetHandle, &target);
            Actor* pTarget;
            if (abRagdollInstant) {
                pTarget = target;
                ActionTarget choice = { pTarget, false, false, true };
                Actor_RagdollInstant(this, &choice);
            } else {
                void* def = Member<void*>(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(), 0x300);
                pTarget = target;
                TESActionData primary(this, def, pTarget);
                if (BGSAnimationSystemUtils_RunActionOnActor_Actor_TESActionData_bool(this, &primary, false)) {
                    played = true;
                    animationTime = AnimationSystemUtils::GetAnimationMaxDuration(*primary.actorRef);
                } else {
                    void* fallbackDef = Member<void*>(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(), 0x2f8);
                    TESActionData fallback(this, fallbackDef, pTarget);
                    if (TESActionData_DoIt(&fallback))
                        animationTime = AnimationSystemUtils::GetAnimationMaxDuration(*fallback.actorRef);
                }
            }
            if (pTarget) pTarget->ReleaseHandle();
            Counted::Release(pair);
        }
        if (CurrentProcess()) {
            AIProcess_ClearAllHeadTrackTargets(CurrentProcess(), this);
            if (GetProcessLevel() == 0) {
                bool bQueue = true;
                if (!playerVictim && Main_iSceneIsComplex) {
                    float fDist = fDeathSoundMaxDistance_uValue_str;
                    if (TESObjectREFR_GetDistanceSqFromReference(this, pPlayer_2, false, false, true) > fDist * fDist)
                        bQueue = false;
                }
                if (bQueue)
                    AIProcess_QueueDeathDialogue(CurrentProcess(), this);
            }
            AIProcess_SetEyeTrackingState(CurrentProcess(), false, false);
        }
        {
            unsigned killer = Member<unsigned>(this, 0x384);
            NiPointer<Actor> sourceRef;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&killer, &sourceRef);
            unsigned self;
            unsigned* victimId = TESObjectREFR_GetHandle(this, &self);
            NiPointer<Actor> victimRef;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(victimId, &victimRef);
            TESObjectREFR_Events_SendDying(&victimRef, &sourceRef);
        }

        bool wasDown = (State() & 0x1e0000) == 0x80000;
        NiAVObject* character = TESObjectREFR_Get3D_void(this);
        if (playerVictim) {
            UI_CloseAllMenus(BSTSingletonSDMBase_pinstanceS_26);
            if (bVATSPlayerDeath_uValue_str) {
                bool change = !pPlayer_2->CheckPlayer();
                if (change) bhkNPCollisionObject_ResetSim(TESObjectREFR_Get3D_void(this), true);
                void* command = 0;
                if (Member<unsigned>(BSTSingletonSDMBase_pinstanceS_57, 0x40) != 1 || !VATS_GetCurrentAction(BSTSingletonSDMBase_pinstanceS_57, &command) || Member<unsigned>(command, 4) != 9) {
                    VATS_InitPlayerDeath(BSTSingletonSDMBase_pinstanceS_57);
                    if (change) {
                        void* cell = Member<void*>(this, 0xb8);
                        void* world = cell ? TESObjectCELL_GetbhkWorld(cell) : 0;
                        WorldLock worldLock(world);
                        BSVisit_TraverseScenegraphNPCollision_lambda_71c87d0d(TESObjectREFR_Get3D_void(this), StopCollisionVelocityFunctor());
                        worldLock.Release();
                    }
                }
                BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(command);
            } else PlayerCamera_StartBleedoutMode(BSTSingletonSDMBase_pinstanceS_6);
        }
        SetLife(1);
        const SOUND_LEVEL killVolume = apAttacker && apAttacker->IsSneaking()
            ? SOUND_LEVEL_SNEAK_KILL : SOUND_LEVEL_KILL;
        Member<unsigned>(this, 0x39c) = AiFormulas::GetSoundLevelValue(killVolume, real_3f800000);
        Member<float>(this, 0x3a0) = fActorAlertSoundTimer_uValue_str;
        void* handler = GetHandler();
        if (handler) CombatGroup_NotifyMemberKilled(handler, this, apAttacker);
        Update();
        if (!wasDown) Actor_AddDeathItems(this);
        if (CurrentProcess() && Actor_CanBeDisarmed(this)) {
            unsigned owner;
            if (!skipAnimation || (character &&
                GetProcessLevel() == 0 && !*AIProcess_GetCommandingActor(CurrentProcess(), &owner) &&
                BSRandom_UnsignedInt_u_int(~0u) % 100 < iDeathDropWeaponChance_uValue_str)) Actor_DropAddOnObjects(this);
        }
        ActorState* state = GetActorState();
        state->SetMode(0);
        void* left = Member<void*>(this, 0x3e8);
        void* equipMgr1 = BSTSingletonSDMBase_pinstanceS_71;
        ActorEquipManager_UnequipSpell_Actor_SpellItem_BGSEquipSlot(equipMgr1, this, left, Actor_GetMagicEquipSlot(this, 0));
        void* right = Member<void*>(this, 0x3f0);
        void* equipMgr2 = BSTSingletonSDMBase_pinstanceS_71;
        ActorEquipManager_UnequipSpell_Actor_SpellItem_BGSEquipSlot(equipMgr2, this, right, Actor_GetMagicEquipSlot(this, 1));
        if (HasBit(uiFlags, 0x800u)) Actor_ClearCachedFactionFightReaction_bool(pPlayer_2, true);
        uiFlags &= ~0x800u;
        if (CurrentProcess()) {
            AIProcess_CloseEyes(CurrentProcess(), this);
            AIProcess_ComputeLastTimeProcessed(CurrentProcess());
            float time = Calendar_GetHoursPassedExact(BSTSingletonSDMBase_pinstanceS_34);
            AIProcess_SetDeathTime(CurrentProcess(), time);
        }
        void* base = ExtraDataList_GetLevCreaOriginalBase(Member<void*>(this, 0x100));
        TES_AddDeadCount(tes_2, base ? base : Member<void*>(this, 0xe0), 1);
        if (TESObjectREFR_HasLocationRefType(this, false)) {
            BGSLocation_SetRefMetaDataFlag(Member<unsigned>(this, 0x14), 0, true);
            if (Member<void*>(this, 0x2f8) && !Member<bool>(Member<void*>(this, 0x2f8), 0x134) && BGSLocation_IsBoss(this))
                BGSLocation_CheckLocationCleared(Member<void*>(this, 0x2f8), false, true);
        }
        if (HasBit(uiFlags, 0x1000u)) ExtraDataList_RemoveTrespassPackage(Member<void*>(this, 0x100));
        hkVector4f charVelocity;
        charVelocity.set(0.0f, 0.0f, 0.0f, 0.0f);
        if (CurrentProcess() && CurrentProcess()->GetCharController()) {
            bhkCharacterController* body = CurrentProcess() ? CurrentProcess()->GetCharController() : 0;
            body->GetLinearVelocityImpl(charVelocity);
        }
        if (playerVictim && CurrentProcess()) {
            bhkCharacterController* body = CurrentProcess()->GetCharController();
            if (body) Member<unsigned>(body, 0x300) |= 0x800;
        }
        if ((GetProcessLevel() == 1 || GetProcessLevel() == 0) && character) {
            float delay;
            if (abRagdollInstant) {
                delay = 0;
            } else {
                delay = fDyingTimer_uValue_str;
                if (animationTime > delay && !skipAnimation) delay = animationTime;
            }
            AIProcess_SetDyingTimer(CurrentProcess(), delay);
            if (state->ReadState()) {
                void* cell = Member<void*>(this, 0xb8);
                GraphWorld world(cell ? TESObjectCELL_GetbhkWorld(cell) : 0, false);
                Counted* graphManager = 0;
                if (GraphHolder()->GetAnimationGraphManagerImpl(&graphManager)) BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_SetPhysicsWorldFunctor(graphManager, &world);
                Counted::Release(graphManager);
            }
            struct LoadedRefData { char pad[0x20]; unsigned char bHas3D : 1; };
            LoadedRefData* attachment = Member<LoadedRefData*>(this, 0xf0);
            bool bHas3D = attachment ? (attachment->bHas3D != 0) : false;
            if (bHas3D) {
                void* cell = Member<void*>(this, 0xb8);
                void* world = cell ? TESObjectCELL_GetbhkWorld(cell) : 0;
                WorldLock worldLock(world);
                bhkUtilFunctions_SetLayer(character, 32);
                unsigned movement = (State() >> 21) & 15;
                bool inTransition = movement - 5 <= 1;
                if (!played && (movement == 0 || movement == 7 || inTransition)) {
                    if (skipAnimation) {
                        {
                            bool enabled = false;
                            Counted* graphManager = 0;
                            if (GraphHolder()->GetAnimationGraphManagerImpl(&graphManager)) BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_AddRagdollToWorldFunctor(graphManager, &enabled);
                            Counted::Release(graphManager);
                        }
                        {
                            GraphMode mode = { 1, false };
                            Counted* graphManager = 0;
                            if (GraphHolder()->GetAnimationGraphManagerImpl(&graphManager)) BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_ChangeMotionOnAttachments(graphManager, &mode);
                            Counted::Release(graphManager);
                        }
                        {
                            GraphBlend blend = { false, false };
                            Counted* graphManager = 0;
                            if (GraphHolder()->GetAnimationGraphManagerImpl(&graphManager)) BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_SetUnlockedBoneConstraintsEnabledFunctor(graphManager, &blend);
                            Counted::Release(graphManager);
                        }
                        if (!abRagdollInstant && !inTransition && !HasBit(Member<unsigned>(this, 0x134), 0x200000u)) {
                            uiFlags |= 0x20000000;
                            Actor* target = 0;
                            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&killerHandle, &target);
                            void* def = Member<void*>(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(), 0x300);
                            Actor* pTarget = target;
                            {
                                TESActionData action(this, def, pTarget);
                                if (!BGSAnimationSystemUtils_RunActionOnActor_Actor_TESActionData_bool(this, &action, false))
                                    uiFlags &= ~0x20000000u;
                            }
                            if (pTarget) pTarget->ReleaseHandle();
                        } else {
                            Actor* target = 0;
                            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&killerHandle, &target);
                            Actor* pTarget = target;
                            ActionTarget choice = { pTarget, false, false, true };
                            Actor_RagdollInstant(this, &choice);
                            if (pTarget) pTarget->ReleaseHandle();
                        }
                    } else {
                        uiFlags &= ~0x100u;
                        TESHavokUtilities_NotifyReferenceOfDynamicMovement(this, true);
                        RagdollSetup setup;
                        NiAVObject_Update(character, &setup);
                        bhkWorld_SetMotion(character, 1, true, true, true);
                    }
                    bool applyImpulse = CurrentProcess() ? AIProcess_GetAllowDeathForce(CurrentProcess()) : true;
                    if (GetProcessLevel() == 0 && applyImpulse) {
                        if (abRagdollInstant) {
                            AIProcess_ClearDeathForce(CurrentProcess());
                            hkSimdFloat32 minSq;
                            minSq = MinDynamicMotionLinVel.lengthSquared<3>();
                            hkSimdFloat32 minLen = minSq.sqrt();
                            if (charVelocity.length<3>().isLess(minLen))
                                bhkUtilFunctions::AddVelocity(character, MinDynamicMotionLinVel, false);
                        } else {
                            float magnitude = AIProcess_GetDeathForce(CurrentProcess());
                            if (magnitude != fDeathForceCleared_uValue_str) {
                                float forceMult = fDeathForceSpellImpactMult_uValue_str;
                                Actor_DoWeaponKillForce_Actor_float_float_NiPoint3_NiPoint3_bool_HitData(this, apAttacker, magnitude, forceMult, AIProcess_GetDeathForceDirection(CurrentProcess()),
                                              &Member<NiPoint3>(this, 0xd0), true, 0);
                                AIProcess_ClearDeathForce(CurrentProcess());
                            } else {
                                NiPoint3 direction = NiPoint3_ZERO_2;
                                if (charVelocity.length<3>().getReal() == 0.0f) {
                                    NiMatrix3 rot;
                                    rot.MakeZRotation(GetHeading());
                                    direction = rot * NiPoint3_UNIT_Y;
                                } else {
                                    ConvertVel(charVelocity, direction);
                                    direction.Unitize();
                                }
                                direction.x *= fDeathForceForceMin_uValue_str;
                                direction.y *= fDeathForceForceMin_uValue_str;
                                direction.z *= fDeathForceForceMin_uValue_str;
                                bhkUtilFunctions::AddVelocity(character, direction, false);
                            }
                        }
                    }
                    MarkChanged(4);
                }
                worldLock.Release();
            }
            if (Member<unsigned>(this, 0x134) & 0xc0000) {
                void* stayKw = InteractionUtils_GetStayInFurnitureOnDeathKeyword();
                if (!KeywordBase()->HasKeyword(stayKw, false) && CurrentProcess())
                    AIProcess_SetSitSleepState(CurrentProcess(), this, false);
            }
            bool enabled = false;
            if (GraphHolder()->GetGraphVariableBool(0x21, &enabled) && enabled && skipAnimation) {
                if (CurrentProcess() && CurrentProcess()->GetCharController()) {
                    bhkCharacterController* body = CurrentProcess() ? CurrentProcess()->GetCharController() : 0;
                    body->SetPosition(&Member<NiPoint3>(this, 0x158), true);
                    GraphWorld world(0, false);
                    IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_SetPhysicsWorldFunctor(GraphHolder(), &world);
                }
            } else Actor_DetachCharController(this);
        } else {
            Actor_DoDeathStuff(this);
            Flags() |= 0x800;
        }
        if (!HasBit(Flags(), 4u) && abSendEvent && !HasBit(Member<unsigned>(Member<void*>(this, 0xe0), 0x70), 0x100000u)) {
            unsigned relationship = 0;
            if (apAttacker)
                relationship = BGSRelationship_iNumericValueForRelationShip[BGSRelationship_GetRelationshipLevel_TESNPC_TESNPC(Member<void*>(this, 0xe0), Member<void*>(apAttacker, 0xe0))];
            DeathEvent event;
            BGSKillActorEvent_ctor(&event, this, apAttacker, TESObjectREFR_GetCurrentLocation(this), 0, relationship);
            BGSStoryEventManager_AddEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), BGSKillActorEvent_uiIndex, &event);
        }
        if (CurrentProcess()) {
            AIProcess_SetDyingFromBleedout(CurrentProcess(), false);
            AIProcess_ClearKnockState(CurrentProcess(), this, false);
        }
        if (PowerArmor_QActorInPowerArmor(this)) PowerArmor_HandleKill(this);
        TESObjectREFR_SetLinkedRef(this, 0, PowerArmor_GetLinkedFurnitureKeyword());
    }
    if ((State() & 0x1e0000) != 0xe0000) {
        void* syncMgr = BSTSingletonSDMBase_pinstanceS_73;
        unsigned handle;
        BGSSynchronizedAnimationManager_RemoveScenesContainingReference(syncMgr, TESObjectREFR_GetHandle(this, &handle));
    }
    Actor_ClearFurnitureReservation(this);
    void* slots = Actor_GetBodyPartData(this);
    if (slots) {
        void** entries = &Member<void*>(slots, 0x58);
        for (unsigned i = 0; i < 26; ++i)
            if (entries[i]) BGSBodyPart_RemoveOnCrippleArtObject(entries[i], this);
    }
}
