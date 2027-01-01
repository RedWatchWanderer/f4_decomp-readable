// Functions of game/ai/Actor_ActorValueOwner in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include <stdint.h>
#include "NiPointer.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include "shared/BSTArrayIterator.h"
#include "shared/Collector.h"
#include "shared/EntryManager.h"
#include "shared/EventSourceSpinLock.h"
#include "shared/Form.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/MatchContext.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/PointerList.h"
#include "shared/RefCounted.h"
#include "shared/Scratch.h"
#include "BSTSingletonImplicit.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "AIProcess.h"
#include "ACTOR_VALUE_MODIFIER.h"
#include "shared/BSTArrayConstIterator.h"
#include "ActorValueStorage.h"
#include "ActorState.h"
#include "BSTEventSource.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "Modifiers.h"
#include "types/TESFullName.h"
#include "types/TESDescription.h"
#include "types/LOADED_REF_DATA.h"
#include "types/ExtraDataList.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSTransformDeltaEvent.h"
#include "types/BSSubGraphActivationUpdate.h"
#include "types/MovementMessageUpdateRequestImmediate.h"
#include "types/BGSLocation.h"
#include "types/ActorMover.h"
#include "types/BGSKeyword.h"
#include "types/CombatController.h"
#include "types/TESFaction.h"
#include "types/ActionOutput.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/TESObjectCELL.h"
#include "Actor.h"
#include "ActorValueOwner.h"
#include "types/MiddleHighProcessData.h"
#include "types/CachedValues.h"
#include "types/bhkCharacterMoveFinishEvent.h"
#include "types/bhkCharacterStateChangeEvent.h"
#include "types/TESPackage.h"
#include "types/BGSAction.h"
#include "types/PlayerControls.h"
#include "enums/BSContainer.h"
#include "enums/DEFAULT_OBJECT.h"
#include "enums/MagicSystem.h"
#include "types/ActionInput.h"
#include "types/MagicItem.h"
#include "enums/ActorValue_AVType.h"
#include "layout/ActorValueInfo.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/BSTSmartPointer_ActiveEffect.h"
#include "layout/EffectSetting.h"
#include "layout/EffectSetting_EffectSettingData.h"

template <class L, class R> struct ArrayEqualFunctor;
namespace DragonSoulGained { struct Event; }

// @f4 0x140df6010  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Actor_ActorValueOwner_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool Actor_ActorValueOwner_lambda_3917b636_operator_call(HandleOwner* owner, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
    void* entry = aHandle->pEntry;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_3917b636_operator_call

// @f4 0x140df6060  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Actor_ActorValueOwner_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool Actor_ActorValueOwner_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_4b841932_operator_call

// @f4 0x140df60e0  game/ai/Actor_ActorValueOwner.cpp:76
namespace ns_DragonSoulGained_RegisterSink {
struct Object;
struct Owner;
Owner* DragonSoulGained_QEventSource(Object* object);
void BSTEventSource_DragonSoulGained_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DragonSoulGained_RegisterSink(Object* apSink)
{
    BSTEventSource_DragonSoulGained_Event_RegisterSink(DragonSoulGained_QEventSource(apSink), apSink);
}
}   // namespace ns_DragonSoulGained_RegisterSink

// @f4 0x140df6110  game/ai/Actor_ActorValueOwner.cpp:81
namespace ns_DragonSoulGained_UnregisterSink {
struct Object;
struct Owner;
Owner* DragonSoulGained_QEventSource(Object* object);
void BSTEventSource_DragonSoulGained_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DragonSoulGained_UnregisterSink(Object* apSink)
{
    BSTEventSource_DragonSoulGained_Event_UnregisterSink(DragonSoulGained_QEventSource(apSink), apSink);
}
}   // namespace ns_DragonSoulGained_UnregisterSink

// @f4 0x140df6140  game/ai/Actor_ActorValueOwner.cpp:876
namespace ns_Actor_IsActorValueDamaged {
struct ActorValueInfo;

// Actor values exposed by the actor-value singleton. // src: PDB 1.10.155
struct ActorValue
{
    ActorValueInfo* pABSORB_CHANCE;
    ActorValueInfo* pACTION_POINTS;
    ActorValueInfo* pAGGRESSION;
    ActorValueInfo* pAGILITY;
    ActorValueInfo* pAIM_STABILITY;
    ActorValueInfo* pALCHEMY;
    ActorValueInfo* pANIMATION_MULT;
    ActorValueInfo* pARMOR_PERKS;
    ActorValueInfo* pASSISTANCE;
    ActorValueInfo* pATTACK_DAMAGE_MULT;
    ActorValueInfo* pBLINDNESS;
    ActorValueInfo* pBLOCK;
    ActorValueInfo* pBLOODY_MESS;
    ActorValueInfo* pBOW_SPEED_BONUS;
    ActorValueInfo* pBOW_STAGGER_BONUS;
    ActorValueInfo* pBRAIN_CONDITION;
    ActorValueInfo* pCARRY_WEIGHT;
    ActorValueInfo* pCHARISMA;
    ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;
    ActorValueInfo* pCONFIDENCE;
    ActorValueInfo* pCRITICAL_CHANCE;
    ActorValueInfo* pDAMAGE_RESISTANCE;
    ActorValueInfo* pDEAFNESS;
    ActorValueInfo* pENCHANTING;
    ActorValueInfo* pENDURANCE;
    ActorValueInfo* pENDURANCE_CONDITION;
    ActorValueInfo* pEXPERIENCE;
    ActorValueInfo* pHEALTH;
    ActorValueInfo* pHEAL_RATE_MULT;
    ActorValueInfo* pIDLE_CHATTER_TIME_MIN;
    ActorValueInfo* pIDLE_CHATTER_TIME_MAX;
    ActorValueInfo* pIGNORE_CRIPPLED_LIMBS;
    ActorValueInfo* pINTELLIGENCE;
    ActorValueInfo* pINVISIBILITY;
    ActorValueInfo* pKARMA;
    ActorValueInfo* pLEFT_ATTACK_CONDITION;
    ActorValueInfo* pLEFT_ITEM_CHARGE;
    ActorValueInfo* pLEFT_MOBILITY_CONDITION;
    ActorValueInfo* pLEFT_WEAPON_SPEED_MULT;
    ActorValueInfo* pLOCKPICKING;
    ActorValueInfo* pLUCK;
    ActorValueInfo* pMASS;
    ActorValueInfo* pMELEE_DAMAGE;
    ActorValueInfo* pMORALITY;
    ActorValueInfo* pMOVEMENT_NOISE_MULT;
    ActorValueInfo* pNIGHT_EYE_BONUS;
    ActorValueInfo* pPERCEPTION;
    ActorValueInfo* pPERCEPTION_CONDITION;
    ActorValueInfo* pPICKPOCKET;
    ActorValueInfo* pPOISON_RESISTANCE;
    ActorValueInfo* pPOWER_ARMOR_BATTERY;
    ActorValueInfo* pPOWER_ARMOR_HEAD_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_TORSO_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_LEG_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_LEG_CONDITION;
    ActorValueInfo* pRAD_HEALTH_MAX;
    ActorValueInfo* pRADS;
    ActorValueInfo* pFATIGUE_AP_MAX;
    ActorValueInfo* pFATIGUE;
    ActorValueInfo* pREFLECT_DAMAGE;
    ActorValueInfo* pRESTORE_CONDITION_RATE;
    ActorValueInfo* pRIGHT_ATTACK_CONDITION;
    ActorValueInfo* pRIGHT_ITEM_CHARGE;
    ActorValueInfo* pRIGHT_MOBILITY_CONDITION;
    ActorValueInfo* pROTATION_SPEED_CONDITION;
    ActorValueInfo* pSHIELD_PERKS;
    ActorValueInfo* pSHOUT_RECOVERY_MULT;
    ActorValueInfo* pSNEAK;
    ActorValueInfo* pSPEECHCRAFT;
    ActorValueInfo* pSPEED_MULT;
    ActorValueInfo* pSTAMINA;
};

extern "C" ActorValue* BSTSingletonImplicit_ActorValue_QInstance(); // src: PDB 1.10.155 - QInstance

// Damage flags cached by the current AI process. // src: PDB 1.10.155
struct CachedValues
{
    unsigned char pad0[0x2c];
    union
    {
        unsigned int iFlags; // +0x2c
        unsigned char flagBytes[4];
    };
};

// src: PDB 1.10.155
struct AIProcess
{
    unsigned char pad0[0x58];
    CachedValues* pCachedValues; // +0x58
};

// src: PDB 1.10.155
struct ActorValueOwner
{
    virtual void slot0();
    virtual float GetActorValue(const ActorValueInfo* arInfo); // src: PDB 1.10.155
    virtual float GetPermanentActorValue(const ActorValueInfo* arInfo); // src: PDB 1.10.155
};

// src: PDB 1.10.155
struct Actor
{
    unsigned char pad0[0x58];
    ActorValueOwner actorValueOwner; // +0x58
    unsigned char pad1[0x2a0];
    AIProcess* pCurrentProcess; // +0x300
    bool IsActorValueDamaged(const ActorValueInfo* arInfo);
};

// Actor::IsActorValueDamaged // src: PDB 1.10.155
bool Actor::IsActorValueDamaged(const ActorValueInfo* arInfo)
{
    bool damaged = false;
    if (pCurrentProcess != nullptr)
    {
        if (arInfo == BSTSingletonImplicit_ActorValue_QInstance()->pHEALTH)
        {
            CachedValues* cached = pCurrentProcess->pCachedValues;
            if (cached == nullptr)
                goto noCachedValues;
            return ((cached->iFlags >> 0x15) & 1) ? true : false;
        }
        if (arInfo == BSTSingletonImplicit_ActorValue_QInstance()->pACTION_POINTS)
        {
            CachedValues* cached = pCurrentProcess->pCachedValues;
            if (cached == nullptr)
                goto noCachedValues;
            return ((cached->iFlags >> 0x16) & 1) ? true : false;
        }
        if (arInfo == BSTSingletonImplicit_ActorValue_QInstance()->pSTAMINA)
        {
            CachedValues* cached = pCurrentProcess->pCachedValues;
            if (cached == nullptr)
                goto noCachedValues;
            return ((cached->iFlags >> 0x17) & 1) ? true : false;
        }
        if (arInfo == BSTSingletonImplicit_ActorValue_QInstance()->pRADS)
        {
            CachedValues* cached = pCurrentProcess->pCachedValues;
            if (cached != nullptr)
                return (cached->flagBytes[3] & 1) ? true : false;
        }
        else
        {
            goto floatValues;
        }
    noCachedValues:
        return false;
    floatValues:
        float current = actorValueOwner.GetActorValue(arInfo);
        float permanent = actorValueOwner.GetPermanentActorValue(arInfo);
        damaged = (permanent > current) ? true : false;
    }
    return damaged;
}
}   // namespace ns_Actor_IsActorValueDamaged

// @f4 0x140df6450  game/ai/Actor_ActorValueOwner.cpp:1574
namespace ns_Actor_RestoreStamina {
// src: PC_PDB_2019 0x140df6450 (declaration types; members are read and written at byte offsets)

class ActorValueInfo;

class ActorValue {
public:
    uint8_t unk000[0x240];
    ActorValueInfo* stamina;  // 240
};


class CachedValues {
public:
    uint8_t unk00[0x2c];
    uint32_t unk2c_0 : 22;      // 2C
    uint32_t regenAP : 1;       // 2C bit 22
    uint32_t regenStamina : 1;  // 2C bit 23
    uint32_t regenRads : 1;     // 2C bit 24
    uint32_t unk2c_25 : 7;
};

class AIProcess {
public:
    uint8_t unk00[0x58];
    CachedValues* pCachedValues;  // 58

    bool GetRegenStamina() const { return pCachedValues ? pCachedValues->regenStamina : false; }
};

class ActorState {
public:
    virtual ~ActorState();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();
    virtual void DoMakeDefaultMovementParameters();
    virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState();
    virtual void DoGetUseVelocityObstacles();
    virtual void DoGetCollisionFilter();
    virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest();
    virtual void DoGetFaceTargetSource();
    virtual void DoGetFaceTargetAllowRoll();
    virtual void DoShouldDecelerateToStop();
    virtual void DoGetMaxAngles();
    virtual void DoGetLookingLocation();
    virtual bool DoGetSprinting();  // F8
};

class Settings {
public:
    uint8_t unk000[0x1a5];
    bool unk1a5;  // 1A5
};

class Actor;
extern Actor* TESObjectREFR_pPlayerRefr;
extern Settings* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

class Actor {
public:
    void RestoreStamina(float delta);
    bool UpdateRegenDelay(const ActorValueInfo& info, float delta);
    void HandleRestoreActorValue(const ActorValueInfo& info, float delta);
    bool IsOnMount() const;

    uint8_t unk000[0x128];
    ActorState actorState;  // 128
    uint8_t unk130[0x300 - 0x130];
    AIProcess* pCurrentProcess;  // 300
};

void Actor::RestoreStamina(float afSecondsElapsed)
{
    bool bdelay = UpdateRegenDelay(*BSTSingletonImplicit<ActorValue>::QInstance().stamina, afSecondsElapsed);
    if (pCurrentProcess && pCurrentProcess->GetRegenStamina() && !bdelay) {
        if (!actorState.DoGetSprinting() || IsOnMount()) {
            if (this != TESObjectREFR_pPlayerRefr || !BSTSingletonSDMBase_pinstanceS_PlayerCamera->unk1a5) {
                HandleRestoreActorValue(*BSTSingletonImplicit<ActorValue>::QInstance().stamina, afSecondsElapsed);
            }
        }
    }
}
}   // namespace ns_Actor_RestoreStamina

// @f4 0x140df6500  game/ai/Actor_ActorValueOwner.cpp:1587
namespace ns_Actor_RestoreActionPoints {
// src: PC_PDB_2019 0x140df6500 (declaration types; members are read and written at byte offsets)

class ActorValueInfo;

class ActorValue {
public:
    uint8_t unk000[0x8];
    ActorValueInfo* actionPoints;  // 08
};


class CachedValues {
public:
    uint8_t unk00[0x2c];
    uint32_t unk2c_0 : 22;      // 2C
    uint32_t regenAP : 1;       // 2C bit 22
    uint32_t regenStamina : 1;  // 2C bit 23
    uint32_t regenRads : 1;     // 2C bit 24
    uint32_t unk2c_25 : 7;
};

class AIProcess {
public:
    uint8_t unk00[0x58];
    CachedValues* pCachedValues;  // 58

    bool GetRegenAP() const { return pCachedValues ? pCachedValues->regenAP : false; }
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual void GetActorValue();
    virtual void GetPermanentActorValue();
    virtual void GetBaseActorValue();
    virtual void SetBaseActorValue();
    virtual void ModBaseActorValue();
    virtual void ModActorValue();
    virtual void GetModifier();
    virtual void RestoreActorValue(const ActorValueInfo& info, float amount);  // 40
};

class Actor {
public:
    void RestoreActionPoints(float delta);
    bool UpdateRegenDelay(const ActorValueInfo& info, float delta);
    float GetRestoreActorValueRate(const ActorValueInfo& info);

    uint8_t unk000[0x58];
    ActorValueOwner actorValueOwner;  // 58
    uint8_t unk060[0x300 - 0x60];
    AIProcess* pCurrentProcess;  // 300
};

void Actor::RestoreActionPoints(float afSecondsElapsed)
{
    // Q14: the delay check takes the value through a named reference (keeps the process pointer in rcx)
    const ActorValueInfo& delayInfo = *BSTSingletonImplicit<ActorValue>::QInstance().actionPoints;
    bool bdelay = UpdateRegenDelay(delayInfo, afSecondsElapsed);
    if (pCurrentProcess && pCurrentProcess->GetRegenAP() && !bdelay) {
        const ActorValueInfo& info = *BSTSingletonImplicit<ActorValue>::QInstance().actionPoints;
        float rate = GetRestoreActorValueRate(info);
        if (rate > 0.0f) {
            actorValueOwner.RestoreActorValue(info, rate * afSecondsElapsed);
        }
    }
}
}   // namespace ns_Actor_RestoreActionPoints

// @f4 0x140df65a0  game/ai/Actor_ActorValueOwner.cpp:1599
namespace ns_Actor_RestoreRads {
// src: PC_PDB_2019 0x140df65a0 (declaration types; members are read and written at byte offsets)

class ActorValueInfo;

class ActorValue {
public:
    uint8_t unk000[0x1d0];
    ActorValueInfo* rads;  // 1D0
};


class CachedValues {
public:
    uint8_t unk00[0x2c];
    uint32_t unk2c_0 : 22;      // 2C
    uint32_t regenAP : 1;       // 2C bit 22
    uint32_t regenStamina : 1;  // 2C bit 23
    uint32_t regenRads : 1;     // 2C bit 24
    uint32_t unk2c_25 : 7;
};

class AIProcess {
public:
    uint8_t unk00[0x58];
    CachedValues* pCachedValues;  // 58

    bool GetRegenRads() const { return pCachedValues ? pCachedValues->regenRads : false; }
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual void GetActorValue();
    virtual void GetPermanentActorValue();
    virtual void GetBaseActorValue();
    virtual void SetBaseActorValue();
    virtual void ModBaseActorValue();
    virtual void ModActorValue();
    virtual void GetModifier();
    virtual void RestoreActorValue(const ActorValueInfo& info, float amount);  // 40
};

class Actor {
public:
    void RestoreRads(float delta);
    bool UpdateRegenDelay(const ActorValueInfo& info, float delta);
    float GetRestoreActorValueRate(const ActorValueInfo& info);

    uint8_t unk000[0x58];
    ActorValueOwner actorValueOwner;  // 58
    uint8_t unk060[0x300 - 0x60];
    AIProcess* pCurrentProcess;  // 300
};

void Actor::RestoreRads(float afSecondsElapsed)
{
    // Q14: the delay check takes the value through a named reference (keeps the process pointer in rcx)
    const ActorValueInfo& delayInfo = *BSTSingletonImplicit<ActorValue>::QInstance().rads;
    bool bdelay = UpdateRegenDelay(delayInfo, afSecondsElapsed);
    if (pCurrentProcess && pCurrentProcess->GetRegenRads() && !bdelay) {
        const ActorValueInfo& info = *BSTSingletonImplicit<ActorValue>::QInstance().rads;
        float rate = GetRestoreActorValueRate(info);
        if (rate > 0.0f) {
            actorValueOwner.RestoreActorValue(info, rate * afSecondsElapsed);
        }
    }
}
}   // namespace ns_Actor_RestoreRads

// @f4 0x140df6670  game/ai/Actor_ActorValueOwner.cpp:1755
namespace ns_Actor_HandleRestoreActorValue {
struct Target;

class Effect {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void RestoreActorValue(Target* target, float amount);
};

struct Actor {
    void Actor_HandleRestoreActorValue(Target* target, float scale);
    float Actor_GetRestoreActorValueRate(Target* target, float scale);

    uint8_t unk00[0x58];
    Effect effect;
};

// Applies the scaled strength when positive.
void Actor::Actor_HandleRestoreActorValue(Target* arInfo, float afSecondsElapsed) {
    float frate = Actor_GetRestoreActorValueRate(arInfo, afSecondsElapsed);
    if (frate > 0.0f) {
        effect.RestoreActorValue(arInfo, frate * afSecondsElapsed);
    }
}
}   // namespace ns_Actor_HandleRestoreActorValue

// @f4 0x140df6b20  game/ai/Actor_ActorValueOwner.cpp:1510
class ActorValueInfo;


class TESFileArray;
class TESBoundObject;
class BGSInventoryList;

// src: PC_PDB_2019 0x140df6b20
bool Actor::UpdateRegenDelay(const ActorValueInfo& arInfo, float afSecondsElapsed) {
    if (pCurrentProcess) {
        float fDelay = pCurrentProcess->GetRegenDelay(arInfo);
        if (fDelay > 0.0f) {
            fDelay -= afSecondsElapsed;
            if (!(fDelay >= 0.0f)) {
                fDelay = 0.0f;
            }
            pCurrentProcess->UpdateRegenDelay(arInfo, fDelay);
            const bool bStillDelayed = fDelay > 0.0f;
            return bStillDelayed;
        }
        return false;
    }
    return false;
}

// @f4 0x140df6bc0  game/ai/Actor_ActorValueOwner.cpp:725
namespace ns_Actor_InventoryWeightModified {
class PlayerCharacter
{
public:
    void CheckOverEncumbered(bool abOverEncumbered);
};

class Actor
{
public:
    static void InventoryWeightModified(Actor* apActor, float afOriginalValue, float afNewValue);
    void ForceUpdateCachedMovementType();
    float GetMaxCarryWeight();
};

struct GameSettings
{
    char pad00[0x360];
    uint32_t flags;                     // 0x360
    bool IsMovementTypeCached() const { return ((flags >> 1) & 1) == 1; }
};

extern GameSettings* pSaveLoadGame;
extern Actor* TESObjectREFR_pPlayerRefr;            // player
extern PlayerCharacter* pPlayer;  // player singleton

// src: PC_PDB_2019 0x140df6bc0
void Actor::InventoryWeightModified(Actor* apActor, float afOriginalValue, float afNewValue)
{
    if (!pSaveLoadGame->IsMovementTypeCached())
        apActor->ForceUpdateCachedMovementType();
    if (apActor == TESObjectREFR_pPlayerRefr && afNewValue > afOriginalValue)
    {
        uint32_t carryWeight = (uint32_t)apActor->GetMaxCarryWeight();
        if ((uint32_t)afOriginalValue <= carryWeight && (uint32_t)afNewValue > carryWeight)
            pPlayer->CheckOverEncumbered(true);
    }
}
}   // namespace ns_Actor_InventoryWeightModified

// @f4 0x140df6dd0  game/ai/Actor_ActorValueOwner.cpp:549
namespace ns_Actor_GetPermanentActorValue {
class ActorValueInfo {
public:
    bool CanCache() const { return (uFlags >> 5) & 1; }
    bool IsClamped() const { return (uFlags >> 6) & 1; }
    float ClampActorValue(float value) const;

private:
    char valueInfoData[0x16c];
    unsigned int uFlags;
};

struct Modifiers {
    float permanent;
    float temporary;
    float damage;
};

class ActorValueStorage {
public:
    const Modifiers* GetModifiers(const ActorValueInfo& info) const;

private:
    char storageData[0x38];
};

class CachedValues {
public:
    bool GetCachedPermanentActorValue(const ActorValueInfo& info, float& result);
    void SetCachedPermanentActorValue(const ActorValueInfo& info, float value);
};

class AIProcess {
public:
    char processData[0x58];
    CachedValues* pCachedValues;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& info) const;
    virtual float GetBaseActorValue(const ActorValueInfo& info) const;
};


class TESObjectREFRPrimary : public TESForm {
    char referenceInterfaces[0x38];
};

class TESObjectREFR : public TESObjectREFRPrimary, public ActorValueOwner {
    char referenceData[0xb0];
};

class Actor : public TESObjectREFR {
public:
    virtual float GetPermanentActorValue(const ActorValueInfo& info) const override;

protected:
    float ReadBaseActorValue(const ActorValueInfo& info) const
    {
        return GetBaseActorValue(info);
    }

    Modifiers* GetLocalModifiers(const ActorValueInfo& info) const;
    float GetPermanentModifier(const ActorValueInfo& info, float defaultValue) const
    {
        const Modifiers* modifiers = GetLocalModifiers(info);
        if (modifiers)
            return modifiers->permanent;
        modifiers = AVStorage.GetModifiers(info);
        if (modifiers)
            return modifiers->permanent;
        return defaultValue;
    }

private:
    char actorState[0x1f0];
    AIProcess* pCurrentProcess;
    char processAndCombatData[0x30];
    ActorValueStorage AVStorage;
};

// src: PC_PDB_2019 0x140df6dd0
float Actor::GetPermanentActorValue(const ActorValueInfo& info) const
{
    const bool buseCache = info.CanCache() ? pCurrentProcess && pCurrentProcess->pCachedValues : false;
    float value = 0.0f;
    float fcachedValue = 0.0f;
    bool foundInCache = false;
    if (buseCache) {
        CachedValues* cache = pCurrentProcess->pCachedValues;
        foundInCache = cache->GetCachedPermanentActorValue(info, fcachedValue);
    }
    if (!foundInCache) {
        const float baseValue = ReadBaseActorValue(info);
        value = GetPermanentModifier(info, value) + baseValue;
        if (buseCache)
            pCurrentProcess->pCachedValues->SetCachedPermanentActorValue(info, value);
    } else {
        value = fcachedValue;
    }
    return info.IsClamped() ? info.ClampActorValue(value) : value;
}
}   // namespace ns_Actor_GetPermanentActorValue

// @f4 0x140df6ef0  game/ai/Actor_ActorValueOwner.cpp:95
namespace ns_Actor_GetBaseActorValue {
class CallbackQueryContext {};
class CallbackQueryArgument {
public:
    virtual ~CallbackQueryArgument();
};

class ActorValueInfo : public CallbackQueryContext {
public:
    bool HasImplicitBaseValue(float& value) const;
    bool AllowsNPCBaseQuery() const { return (uFlags >> 15) & 1; }
    bool IsClamped() const { return (uFlags >> 6) & 1; }
    float ClampActorValue(float value) const;

private:
    char valueInfoData[0x16c];
    unsigned int uFlags;
};

bool EvaluateOptionalQueryCallback(CallbackQueryContext* context, CallbackQueryArgument* argument, float* result);

class ActorValueStorage {
public:
    bool GetBaseValueAt(const ActorValueInfo& info, float& value) const;
    void SetBaseActorValue(const ActorValueInfo& info, float value);

private:
    char storageData[0x38];
};

class ActorValueOwner : public CallbackQueryArgument {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& info) const;
    virtual float GetBaseActorValue(const ActorValueInfo& info) const;
};


class TESObjectREFRPrimary : public TESForm {
    char referenceInterfaces[0x38];
};

class TESObjectREFR : public TESObjectREFRPrimary, public ActorValueOwner {
    char referenceData[0xb0];
};

class TESActorBasePrimary : public TESForm {
    char actorBaseComponents[0x130 - 0x20];
};

class TESActorBase : public TESActorBasePrimary, public ActorValueOwner {};

class Actor : public TESObjectREFR {
public:
    virtual float GetBaseActorValue(const ActorValueInfo& info) const override;
    TESActorBase* GetActorBase() const;

private:
    char actorData[0x338 - 0x110];
    mutable ActorValueStorage AVStorage;
};

class BGSSaveLoadGame {
public:
    bool IsLoading() const { return (flags >> 1) & 1; }

private:
    char precedingFlags[0x360];
    unsigned int flags;
};

extern "C" BGSSaveLoadGame* pSaveLoadGame;
extern "C" TESObjectREFR* TESObjectREFR_pPlayerRefr;

// src: PC_PDB_2019 0x140df6ef0
float Actor::GetBaseActorValue(const ActorValueInfo& info) const
{
    float fresult = 0.0f;
    float factorBaseClassRaceValue = 0.0f;
    if (!AVStorage.GetBaseValueAt(info, fresult)) {
        if (GetActorBase())
            factorBaseClassRaceValue = GetActorBase()->GetActorValue(info);
        float fbaseValue = 0.0f;
        if (!info.HasImplicitBaseValue(fbaseValue) && (info.AllowsNPCBaseQuery() || this == TESObjectREFR_pPlayerRefr)) {
            EvaluateOptionalQueryCallback(const_cast<ActorValueInfo*>(&info), const_cast<Actor*>(this), &fbaseValue);
        }
        fresult = fbaseValue + factorBaseClassRaceValue;
        if (!pSaveLoadGame->IsLoading())
            AVStorage.SetBaseActorValue(info, fresult);
    }
    if (info.IsClamped())
        fresult = info.ClampActorValue(fresult);
    return fresult;
}
}   // namespace ns_Actor_GetBaseActorValue

// @f4 0x140df7020  game/ai/Actor_ActorValueOwner.cpp:273
uint64_t Actor_AlterActorValue_SetBaseActorValueFunctor(uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t Actor_SetBaseActorValue(uint64_t self, uint64_t arInfo, float afValue)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        float value3;
    };
    LocalHelperState1 localState1;
    localState1.value3 = afValue;
    localState1.value2 = arInfo;
    localState1.value1 = (self + 0xffffffffffffffa8ULL);
    const uint64_t callResult1 = Actor_AlterActorValue_SetBaseActorValueFunctor((self + 0xffffffffffffffa8ULL), arInfo, reinterpret_cast<uintptr_t>(&localState1), 0);
    return callResult1;
}

// @f4 0x140df7050  game/ai/Actor_ActorValueOwner.cpp:313
uint64_t Actor_AlterActorValue_ModBaseActorValueFunctor(uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t Actor_ModBaseActorValue(uint64_t self, uint64_t arInfo, float afDelta)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        float value3;
    };
    LocalHelperState1 localState1;
    localState1.value3 = afDelta;
    localState1.value2 = arInfo;
    localState1.value1 = (self + 0xffffffffffffffa8ULL);
    const uint64_t callResult1 = Actor_AlterActorValue_ModBaseActorValueFunctor((self + 0xffffffffffffffa8ULL), arInfo, reinterpret_cast<uintptr_t>(&localState1), 0);
    return callResult1;
}

// @f4 0x140df7110  game/ai/Actor_ActorValueOwner.cpp:492
void Actor_ModActorValue_Actor_ActorValueOwner_2(char*, void*, void*, void*, uint64_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void Actor_ModActorValue_Actor_ActorValueOwner(char* self, void* aeModifier, void* arInfo, void* afDelta)
{
    Actor_ModActorValue_Actor_ActorValueOwner_2((self - 0x58), aeModifier, arInfo, afDelta, 0x0);
}

// @f4 0x140df72d0  game/ai/Actor_ActorValueOwner.cpp:595
namespace ns_Actor_GetModifier {
class Actor;
extern "C" void* Actor_GetLocalModifiers(void* self, void* arg);
extern "C" void* ActorValueStorage_GetModifiers(void* self, void* arg);

extern "C" float Actor_GetModifier(void* self, int aeModifier, void* arInfo)
{
    void* base = reinterpret_cast<uint8_t*>(self) - 0x58;
    void* rbx = arInfo;
    void* rcx = Actor_GetLocalModifiers(base, arInfo);
    if (rcx == nullptr) {
        rcx = ActorValueStorage_GetModifiers(reinterpret_cast<uint8_t*>(base) + 0x338, rbx);
        if (rcx == nullptr) {
            return 0.0f;
        }
    }
    return *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rcx) + static_cast<int64_t>(aeModifier) * 4);
}
}   // namespace ns_Actor_GetModifier

// @f4 0x140df7450  game/ai/Actor_ActorValueOwner.cpp:394
char* Actor_GetLocalModifiers();
void ActorValueStorage_GetModifiers(char*, char*);

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void Actor_GetModifiers(char* self, char* arInfo)
{
    char* result1 = Actor_GetLocalModifiers();
    if (result1 == 0) {
        ActorValueStorage_GetModifiers((self + 0x338), arInfo);
    }
}

// @f4 0x140df7490  game/ai/Actor_ActorValueOwner.cpp:407
namespace ns_Actor_AddModifiers {
char* Actor_GetLocalModifiers();
void ActorValueStorage_AddModifiers(char*, char*);

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void Actor_AddModifiers(char* self, char* arInfo)
{
    char* result1 = Actor_GetLocalModifiers();
    if (result1 == 0) {
        ActorValueStorage_AddModifiers((self + 0x338), arInfo);
    }
}
}   // namespace ns_Actor_AddModifiers

// @f4 0x140df74d0  game/ai/Actor_ActorValueOwner.cpp:419
namespace ns_Actor_DeleteModifiers {
char* Actor_GetLocalModifiers();
void ActorValueStorage_DeleteModifiers(char*, char*);

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void Actor_DeleteModifiers(char* self, char* arInfo)
{
    char* result1 = Actor_GetLocalModifiers();
    if (result1 == 0) {
        ActorValueStorage_DeleteModifiers((self + 0x338), arInfo);
    }
}
}   // namespace ns_Actor_DeleteModifiers

// @f4 0x140df7510  game/ai/Actor_ActorValueOwner.cpp:2014
void AIProcess_ClearCachedActorValues(AIProcess*);
void ActorValueStorage_ClearBaseValues(char*);

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void Actor_ClearCachedActorValues(Actor* self, uint8_t abResetBaseValues)
{
    AIProcess* value1 = self->pCurrentProcess;
    if (value1 != 0) {
        AIProcess_ClearCachedActorValues(value1);
    }
    if (abResetBaseValues != 0) {
        ActorValueStorage_ClearBaseValues((reinterpret_cast<char*>(&self->AVStorage)));
    }
}

// @f4 0x140df7560  game/ai/Actor_ActorValueOwner.cpp:1987
class ActorValueInfo;




struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }





class ActorValue {
public:
    unsigned char beforeLeftAttackCondition[0x118];
    ActorValueInfo* leftAttackCondition;
    unsigned char beforeLeftMobilityCondition[8];
    ActorValueInfo* leftMobilityCondition;
    unsigned char beforeRightAttackCondition[0xc8];
    ActorValueInfo* rightAttackCondition;
    unsigned char beforeRightMobilityCondition[8];
    ActorValueInfo* rightMobilityCondition;
    unsigned char beforeAlternateAttackConditions[0x118];
    ActorValueInfo* attackConditionAlt1;
    ActorValueInfo* attackConditionAlt2;
};


extern "C" {
extern BGSKeyword* AttackInjuredRight_pForm;
extern BGSKeyword* AttackInjuredLeft_pForm;
extern BGSKeyword* AttackInjuredAlt1_pForm;
extern BGSKeyword* AttackInjuredAlt2_pForm;
extern BGSKeyword* MobilityInjuredRight_pForm;
extern BGSKeyword* MobilityInjuredLeft_pForm;
}

// src: PC_PDB_2019 0x140df7560
void Actor::PreDeleteCachedActorValues()
{
    const ActorValueInfo& rightAttack = *BSTSingletonImplicit<ActorValue>::QInstance().rightAttackCondition;
    if (!(GetActorValue(rightAttack) > 0.0f))
        RemoveKeyword(AttackInjuredRight_pForm);
    const ActorValueInfo& leftAttack = *BSTSingletonImplicit<ActorValue>::QInstance().leftAttackCondition;
    if (!(GetActorValue(leftAttack) > 0.0f))
        RemoveKeyword(AttackInjuredLeft_pForm);
    const ActorValueInfo& alternateAttack1 = *BSTSingletonImplicit<ActorValue>::QInstance().attackConditionAlt1;
    if (!(GetActorValue(alternateAttack1) > 0.0f))
        RemoveKeyword(AttackInjuredAlt1_pForm);
    const ActorValueInfo& alternateAttack2 = *BSTSingletonImplicit<ActorValue>::QInstance().attackConditionAlt2;
    if (!(GetActorValue(alternateAttack2) > 0.0f))
        RemoveKeyword(AttackInjuredAlt2_pForm);
    const ActorValueInfo& rightMobility = *BSTSingletonImplicit<ActorValue>::QInstance().rightMobilityCondition;
    if (!(GetActorValue(rightMobility) > 0.0f))
        RemoveKeyword(MobilityInjuredRight_pForm);
    const ActorValueInfo& leftMobility = *BSTSingletonImplicit<ActorValue>::QInstance().leftMobilityCondition;
    if (!(GetActorValue(leftMobility) > 0.0f))
        RemoveKeyword(MobilityInjuredLeft_pForm);
}

// @f4 0x140df76a0  game/ai/Actor_ActorValueOwner.cpp:2078
namespace ns_Actor_HandleUpdatePlayerLevel {
struct Actor;
extern Actor* TESObjectREFR_pPlayerRefr; // the current object

// Reasoned: runs the update unless this is the current object.
struct Actor
{
    void Actor_ClearBaseSkillsAndAttributes();
    void Actor_HandleUpdatePlayerLevel();
};

void Actor::Actor_HandleUpdatePlayerLevel()
{
    if (this != TESObjectREFR_pPlayerRefr)
        Actor_ClearBaseSkillsAndAttributes();
}
}   // namespace ns_Actor_HandleUpdatePlayerLevel

// @f4 0x140df7770  game/ai/Actor_ActorValueOwner.cpp:2110
namespace ns_Actor_GetActionCostActorValue {
struct Ret {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
void* Actor_GetActionCostActorValue() { return *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x8); }
}   // namespace ns_Actor_GetActionCostActorValue

// @f4 0x140df7790  game/ai/Actor_ActorValueOwner.cpp:2119
namespace ns_Actor_IsCrippled_Actor_ActorValueOwner {
class ActorValueInfo;


class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    char precedingValues[0xf8];
    const ActorValueInfo* ignoreCrippledLimbs;  // src: STRING "IgnoreCrippledLimbs"
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
};

class BGSBodyPart {
public:
    char precedingFields[0x100];
    const ActorValueInfo* Data_pActorValue;
};

class CrippledLimbVisitor {
public:
    CrippledLimbVisitor(const ActorValueOwner& owner, bool& result) : values(owner), crippled(result) {}
    bool operator()(const BGSBodyPart& limb) const
    {
        const ActorValueInfo* conditionValue = limb.Data_pActorValue;
        crippled = conditionValue && !(values.GetActorValue(*conditionValue) > 0.0f);
        return !crippled;
    }

private:
    const ActorValueOwner& values;
    bool& crippled;
};

class BGSBodyPartData {
public:
    enum { kLimbCount = 26 };

    template<class Visitor> void ForEachBodyPart(const Visitor& visit) const
    {
        bool keepGoing = true;
        for (unsigned int limb = 0; limb < kLimbCount && keepGoing; ++limb) {
            if (const BGSBodyPart* bodyPart = pPartArray[limb])
                keepGoing = visit(*bodyPart);
        }
    }

    char precedingFields[0x58];
    BGSBodyPart* pPartArray[kLimbCount];
};

class Actor {
public:
    bool IsCrippled() const;
    BGSBodyPartData* GetBodyPartData() const;

private:
    char beforeActorValues[0x58];
    ActorValueOwner actorValues;
};

// src: PC_PDB_2019 0x140df7790
bool Actor::IsCrippled() const
{
    bool bresult = false;
    const BGSBodyPartData* pbodyPartData = GetBodyPartData();
    if (pbodyPartData) {
        const ActorValueInfo& ignoreConditions = *ActorValue::QInstance().ignoreCrippledLimbs;
        const ActorValueOwner& values = actorValues;
        if (!(values.GetActorValue(ignoreConditions) > 0.0f)) {
            const CrippledLimbVisitor visitor(values, bresult);
            pbodyPartData->ForEachBodyPart(visitor);
        }
    }
    return bresult;
}
}   // namespace ns_Actor_IsCrippled_Actor_ActorValueOwner

// @f4 0x140df79a0  game/ai/Actor_ActorValueOwner.cpp:775
namespace ns_Actor_SpeedMultModifiedCallback {
struct MovementTypeOwner
{
    bool UpdatesDisabled() const { return (flags >> 1) & 1; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298;
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358;
    unsigned int flags;         // 0x360
};
extern MovementTypeOwner* pSaveLoadGame;

// Actor value callback: a changed value changes the movement type of the actor, unless a global flag holds it back.
void Actor_SpeedMultModifiedCallback(Actor* apActor)
{
    if (!pSaveLoadGame->UpdatesDisabled())
        apActor->ForceUpdateCachedMovementType();
}
}   // namespace ns_Actor_SpeedMultModifiedCallback

// @f4 0x140df7ac0  game/ai/Actor_ActorValueOwner.cpp:909
namespace ns_Actor_HealthModifiedCallback {
class ActorValueInfo;

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
};

class TESObjectREFRPrimary {
public:
    virtual ~TESObjectREFRPrimary();

private:
    char referenceInterfaces[0x50];
};

class TESObjectREFR : public TESObjectREFRPrimary, public ActorValueOwner {
protected:
    char referenceFields[0xd0];
};

class TESRace {
public:
    char beforeInjuredHealthThreshold[0x1bc];
    float Data_fInjuredHealthPercent;
};


class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    char beforeHealth[0xd8];
    const ActorValueInfo* health;
};

class Actor : public TESObjectREFR {
public:
    static void HealthModifiedCallback(Actor*, const ActorValueInfo&, float, float, Actor*);
    void SetInjured(bool);
    void NotifyOfActorValueChanged(const ActorValueInfo&);

protected:
    static void CheckActorValueDamaged(Actor*, const ActorValueInfo&, float, float);
    void HandleBleedoutHealthModification(float, float);

private:
    enum LIFE_STATE { kEssentialDown = 7, kBleedout = 8 };
    struct State {
        unsigned preceding : 17;
        unsigned life : 4;
        unsigned remaining : 11;
    } state;
    char beforeActorFlags[0x2d0 - 0x134];
    uint32_t m_uFlags;
    bool IsEssential() const { return (m_uFlags >> 26) & 1; }
    char beforeCurrentProcess[0x300 - 0x2d4];
    AIProcess* pCurrentProcess;
    char beforeRace[0x418 - 0x308];
    TESRace* pRace;
};

class PlayerCharacter : public Actor {
public:
    void UpdateLowHealthIMod(float);
};

namespace TESAudio {
void UpdatePlayerHeartbeatSound(float);
}

extern "C" TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern "C" PlayerCharacter* pPlayer;
extern "C" const float fEssentialCompanionDeathTime_uValue_str;
extern "C" float AIProcess_GetEssentialDownTimer(const AIProcess*);
extern "C" void AIProcess_SetEssentialDownTimer(AIProcess*, float);

// src: PC_PDB_2019 0x140df7ac0
void Actor::HealthModifiedCallback(Actor* apActor, const ActorValueInfo& arInfo, float afOriginalValue, float afDelta, Actor*)
{
    CheckActorValueDamaged(apActor, arInfo, afOriginalValue, afDelta);
    if (apActor->state.life == kBleedout) {
        apActor->HandleBleedoutHealthModification(afOriginalValue, afDelta);
    } else if (apActor->state.life == kEssentialDown && afDelta > 0.0f && afOriginalValue + afDelta >= 1.0f &&
               apActor->IsEssential() && !(AIProcess_GetEssentialDownTimer(apActor->pCurrentProcess) > 0.0f)) {
        AIProcess_SetEssentialDownTimer(apActor->pCurrentProcess, fEssentialCompanionDeathTime_uValue_str);
    }

    const float finjuredHealthPercent = apActor->pRace->Data_fInjuredHealthPercent;
    const ActorValueInfo& health = *ActorValue::QInstance().health;
    const float fpermanentHealth = apActor->GetPermanentActorValue(health);
    if (finjuredHealthPercent > 0.0f) {
        const float finjuredHealth = fpermanentHealth * finjuredHealthPercent;
        if (finjuredHealth >= afOriginalValue && !(finjuredHealth >= afOriginalValue + afDelta))
            apActor->SetInjured(false);
        else if (!(afOriginalValue <= finjuredHealth) && finjuredHealth >= afOriginalValue + afDelta)
            apActor->SetInjured(true);
    }
    if (apActor == TESObjectREFR_pPlayerRefr && fpermanentHealth > 0.0f) {
        const float healthRatio = (afOriginalValue + afDelta) / fpermanentHealth;
        TESAudio::UpdatePlayerHeartbeatSound(healthRatio);
        pPlayer->UpdateLowHealthIMod(healthRatio);
    }
    apActor->NotifyOfActorValueChanged(arInfo);
}
}   // namespace ns_Actor_HealthModifiedCallback

// @f4 0x140df7c40  game/ai/Actor_ActorValueOwner.cpp:1354
namespace ns_Actor_APModifiedCallback {
void Actor_CheckActorValueDamaged_float();
unsigned __int64 Actor_NotifyOfActorValueChanged(unsigned __int64, unsigned __int64);
unsigned char PowerArmor_QActorInPowerArmor(unsigned __int64);
void PowerArmor_HandleActionPointsModified(unsigned __int64, float, float);

void Actor_APModifiedCallback(unsigned __int64 apActor, unsigned __int64 arInfo, float afOriginalValue, float afDelta, Actor*)
{
	Actor_CheckActorValueDamaged_float();
	unsigned __int64 notifyOfActorValueChanged = Actor_NotifyOfActorValueChanged(apActor, arInfo);
	unsigned __int64 v0 = notifyOfActorValueChanged;
	unsigned char actorInPowerArmor = PowerArmor_QActorInPowerArmor(apActor);
	if ((unsigned char)actorInPowerArmor)
	{
	unsigned __int64 v1 = actorInPowerArmor;
	PowerArmor_HandleActionPointsModified(apActor, afOriginalValue, afDelta);
	}
}
}   // namespace ns_Actor_APModifiedCallback

// @f4 0x140df7cb0  game/ai/Actor_ActorValueOwner.cpp:1372
namespace ns_Actor_ItemChargeModifiedCallback {
// src: PC_PDB_2019 0x140df7cb0 (Game/AI/Actor_ActorValueOwner.cpp)

class ActorValueInfo;

class ActorValue
{
public:
    char pad000[0x120];
    ActorValueInfo* pRightItemCharge;       // 120
    char pad128[0x200 - 0x128];
    ActorValueInfo* pLeftItemCharge;        // 200
};


class MagicItem
{
public:
    virtual void Unk000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void Unk005(); virtual void Unk006(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange();
    virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle();
    virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void Unk050(); virtual void Unk051(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy();
    virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void IsBoundAnimObject();
    virtual void GetWaterType(); virtual void IsAutoCalc(); virtual void SetAutoCalc(); virtual void Unk078(); virtual void UnClone3D();
    virtual void IsMarker(); virtual void IsOcclusionMarker(); virtual void Unk082(); virtual void IncRef(); virtual void DecRef();
    virtual void LoadGraphics(); virtual void CreateInstanceData(); virtual void GetBaseInstanceData(); virtual void GetAttachedMarkersVisible(); virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance(); virtual void SetObjectVoiceType(); virtual void GetObjectVoiceType(); virtual void GetSoundForTag(); virtual void Unk094();
    virtual void Unk095(); virtual void GetActivateText(); virtual void CalculateDoFavor(); virtual void HandleRemoveItemFromContainer(); virtual void OnRemove3D();
    virtual void OnCheckModels(); virtual void OnCopyReference(); virtual void OnFinishScale(); virtual void GetSpellType(); virtual void SetCastingType();
    virtual int GetCastingType() const;     // slot 105 (+0x348)
};

class MagicCaster
{
public:
    virtual ~MagicCaster();

    char pad008[0x28 - 0x8];
    MagicItem* pCurrentSpell;               // 28

    void InterruptCast(bool abRefund);
};

class Actor
{
public:
    virtual void Unk000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void Unk005(); virtual void Unk006(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange();
    virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle();
    virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void Unk050(); virtual void Unk051(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy();
    virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy();
    virtual void PreModelLoaderQueueing(); virtual void Unk076(); virtual void Unk077(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch(); virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight(); virtual void RemoveItem();
    virtual void AddWornOutfitImpl(); virtual void AddWornItem(); virtual void Unk112(); virtual void Unk113(); virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent(); virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation();
    virtual MagicCaster* GetMagicCaster(int aeSource);   // slot 124 (+0x3e0)

    static void ItemChargeModifiedCallback(Actor* apActor, ActorValueInfo const& arInfo, float afOriginalValue, float afDelta, Actor*);
};

void Actor::ItemChargeModifiedCallback(Actor* apActor, ActorValueInfo const& arInfo, float afOriginalValue, float afDelta, Actor*)
{
    if (apActor)
    {
        if (afOriginalValue > 0.0f && !(afOriginalValue + afDelta > 0.0f))
        {
            MagicCaster* pcaster = 0;
            if (&arInfo == BSTSingletonImplicit<ActorValue>::QInstance().pRightItemCharge)
                pcaster = apActor->GetMagicCaster(0);
            else if (&arInfo == BSTSingletonImplicit<ActorValue>::QInstance().pLeftItemCharge)
                pcaster = apActor->GetMagicCaster(1);
            if (pcaster && pcaster->pCurrentSpell && pcaster->pCurrentSpell->GetCastingType() == 2)
                pcaster->InterruptCast(false);
        }
    }
}
}   // namespace ns_Actor_ItemChargeModifiedCallback

// @f4 0x140df7d50  game/ai/Actor_ActorValueOwner.cpp:1399
namespace ns_Actor_StaminaModifiedCallback {
void Actor_NotifyOfActorValueChanged(void*, void*);
void Actor_CheckActorValueDamaged_float(void*, void*);

void Actor_StaminaModifiedCallback(void* apActor, void* arInfo)
{
    Actor_CheckActorValueDamaged_float(apActor, arInfo);
    Actor_NotifyOfActorValueChanged(apActor, arInfo);
}
}   // namespace ns_Actor_StaminaModifiedCallback

// @f4 0x140df7fc0  game/ai/Actor_ActorValueOwner.cpp:1482
namespace ns_Actor_ExperienceModifiedCallback {
void PlayerCharacter_OnExperienceModified(char*, float, float);
void Actor_NotifyOfActorValueChanged(char*, char*);
extern char* TESObjectREFR_pPlayerRefr;
extern char* pPlayer;

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void Actor_ExperienceModifiedCallback(char* apActor, char* arInfo, float afOriginalValue, float afDelta, Actor*)
{
    char* value1 = TESObjectREFR_pPlayerRefr;
    if (apActor == value1) {
        char* value2 = pPlayer;
        PlayerCharacter_OnExperienceModified(value2, afOriginalValue, afDelta);
    }
    Actor_NotifyOfActorValueChanged(apActor, arInfo);
}
}   // namespace ns_Actor_ExperienceModifiedCallback

// @f4 0x140df8010  game/ai/Actor_ActorValueOwner.cpp:1835
namespace ns_Actor_WardPowerModifiedCallback {
uint8_t * BSTSingletonImplicit_ActorValue_QInstance();
bool MagicItem_HasActorValueEffect(uint8_t *, uint8_t *);
void AccumulatingValueModifierEffect_BeginHold(uint8_t *);
layout::EffectSetting* ActiveEffect_QEffectSetting(uint8_t *);
void MagicCaster_InterruptCast(uint8_t *, bool);
void Actor_SetWardState(uint8_t *, uint64_t);

struct MagicItem {
    uint8_t **items;
    uint64_t SourceFiles;
    uint32_t iFormFlags;
    uint32_t pad;
    uint8_t busy;

    uint8_t **begin() const { return iFormFlags == 0 ? 0 : items; }
    uint8_t **end() const { return iFormFlags == 0 ? 0 : items + iFormFlags; }
};

// src: PC_PDB_2019 0x140df8010
void Actor_WardPowerModifiedCallback(uint8_t *apActor,uint8_t *arInfo,float afOriginalValue,float afDelta,uint8_t *a5)
{
    if (afOriginalValue > 0.0f && !(afOriginalValue + afDelta > 0.0f)) {
        uint8_t **v9 = (uint8_t **)(apActor + 0x3c8);
        int64_t index = 4;
        do {
            uint8_t *self = *v9;
            MagicItem *v4;
            uint64_t v2;
            if (((self != (uint8_t *)0x0) && (v4 = *(MagicItem **)(self + 0x28), v4 != (MagicItem *)0x0)) && (v2 = (*(uint64_t (**)(MagicItem *))(*(int64_t *)v4 + 0x348))(v4), (int)v2 == 2)) {
                uint8_t *instance = BSTSingletonImplicit_ActorValue_QInstance();
                if (MagicItem_HasActorValueEffect(*(uint8_t **)(self + 0x28), *(uint8_t **)(instance + 0x270))) {
                    MagicCaster_InterruptCast(self, false);
                }
            }
            v9 = v9 + 1;
            index = index - 1;
        } while (index != 0);
        int64_t *vt = *(int64_t **)(apActor + 0x58);
        float v10 = (*(float (**)(uint8_t *, uint32_t, uint8_t *))((uint8_t *)vt + 0x38))(apActor + 0x58, 2, arInfo);
        (*(void (**)(uint8_t *, uint32_t, uint8_t *, float))((uint8_t *)vt + 0x30))(apActor + 0x58, 2, arInfo, -v10);
        Actor_SetWardState(apActor, MagicSystem::WS_NONE);
    }
    else {
        if (!(afDelta >= 0.0f)) {
            MagicItem *v4 = (MagicItem *)(*(uint64_t (**)(uint8_t *))(*(int64_t *)(apActor + 0x110) + 0x38))(apActor + 0x110);
            if (v4 != (MagicItem *)0x0) {
                v4->busy = v4->busy + 1;
                uint8_t **it = v4->begin();
                uint8_t **end = v4->end();
                if (it != end) {
                    do {
                        if (((uint8_t *)*it != (uint8_t *)0x0)) {
                            layout::EffectSetting* effectSetting = ActiveEffect_QEffectSetting((uint8_t *)*it);
                            if (effectSetting->data.eArchetype == 0x20) {
                                uint8_t *this_00 = (uint8_t *)*it;
                                uint8_t *instance = BSTSingletonImplicit_ActorValue_QInstance();
                                if (*(int64_t *)(this_00 + 0x98) == *(int64_t *)(instance + 0x270)) {
                                    AccumulatingValueModifierEffect_BeginHold(this_00);
                                }
                            }
                        }
                        it = it + 1;
                    } while (it != end);
                }
                v4->busy = v4->busy - 1;
            }
        }
    }
}
}   // namespace ns_Actor_WardPowerModifiedCallback

// @f4 0x140df82b0  game/ai/Actor_ActorValueOwner.cpp:1980
namespace ns_Actor_TelekinesisModifiedCallback {
class ActorValueInfo;
class Actor;
class TESObjectREFR
{
private:
    friend void Actor_TelekinesisModifiedCallback(Actor* actor, const ActorValueInfo& info, float oldValue, float change, Actor*);
    static TESObjectREFR* pPlayerRefr;      // the player reference
};
class Actor : public TESObjectREFR
{
};
class PlayerCharacter : public Actor
{
public:
    void IncRefCount();
    void DecRefCount();
};
extern NiPointer<PlayerCharacter> pPlayer;
void PlayerCharacter_SetTelekinesis(PlayerCharacter* player, float newValue);

// Actor value callback: gives the new value to the player character, for the player only.
void Actor_TelekinesisModifiedCallback(Actor* apActor, const ActorValueInfo&, float afOriginalValue, float afDelta, Actor*)
{
    if (apActor && apActor == TESObjectREFR::pPlayerRefr)
        PlayerCharacter_SetTelekinesis(pPlayer, afOriginalValue + afDelta);
}
}   // namespace ns_Actor_TelekinesisModifiedCallback

// @f4 0x140df82e0  game/ai/Actor_ActorValueOwner.cpp:1936
namespace ns_Actor_CombatHealthRegenMultModifiedCallback {
struct Object;
struct Result0;

struct Object
{
	char pad00[0x300];
	unsigned __int64 pCurrentProcess;
};

struct Result0
{
	char pad00[0xd8];
	unsigned __int64 pHEALTH;
};

Result0* BSTSingletonImplicit_ActorValue_QInstance();
void AIProcess_SetRegenDelay(unsigned __int64, unsigned __int64, float);

void Actor_CombatHealthRegenMultModifiedCallback(Object* apActor, void*, void*, float afDelta)
{
	if (apActor->pCurrentProcess)
	{
	if (afDelta > 0.0f)
	{
	Result0* instance = BSTSingletonImplicit_ActorValue_QInstance();
	AIProcess_SetRegenDelay(apActor->pCurrentProcess, instance->pHEALTH, 0.0f);
	}
	}
}
}   // namespace ns_Actor_CombatHealthRegenMultModifiedCallback

// @f4 0x140df8330  game/ai/Actor_ActorValueOwner.cpp:1949
namespace ns_Actor_DragonSoulsModifiedCallback {
struct WeightEntry;
struct Actor;

WeightEntry* DragonSoulGained_QEventSource(Actor* table, void* first, void* second, float weight);
void BSTEventSource_DragonSoulGained_Event_Notify(WeightEntry* entry, float* result);

// A table of weights for pairs of objects.
struct Actor {
    void Actor_DragonSoulsModifiedCallback(void* first, void* second, float weight);
};

// Adds a positive weight to the entry for the pair.
void Actor::Actor_DragonSoulsModifiedCallback(void* first, void* second, float weight)
{
    if (weight > 0.0f) {
        WeightEntry* entry = DragonSoulGained_QEventSource(this, first, second, weight);
        float result;
        BSTEventSource_DragonSoulGained_Event_Notify(entry, &result);
    }
}
}   // namespace ns_Actor_DragonSoulsModifiedCallback

// @f4 0x140df8900  game/ai/Actor_ActorValueOwner.cpp:964
namespace ns_Actor_SPECIALModifiedCallback {
class ActorValueInfo
{
public:
    uint8_t pad000[0x78];
    ActorValueInfo* pDependentActorValues[15];
    uint8_t pad0F0[0x84];
    uint32_t uiNumDependentActorValues;
};


class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
    virtual float GetBaseActorValue(const ActorValueInfo&) const;
    virtual void SetBaseActorValue(const ActorValueInfo&, float);
    virtual void ModBaseActorValue(const ActorValueInfo&, float);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER, const ActorValueInfo&, float);
    virtual float GetActorValueModifier(ACTOR_VALUE_MODIFIER, const ActorValueInfo&) const;
    virtual void RestoreActorValue(const ActorValueInfo&, float);
};


struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent
{
struct Event;
}




class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner
{};

class Actor : public TESObjectREFR
{
public:
    static void SPECIALModifiedCallback(Actor* actor, const ActorValueInfo& actorValue, float oldValue, float delta, Actor* source);
    void NotifyOfActorValueChanged(const ActorValueInfo& actorValue);
};

class PlayerCharacter : public Actor
{};

extern "C" TESObjectREFR* TESObjectREFR_pPlayerRefr;


class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    uint8_t pad000[0xD8];
    ActorValueInfo* health;
};


enum UI_MESSAGE_TYPE
{
    kUpdate
};

namespace InterfaceStrings
{
const BSFixedString& QPipboyMenu();
const BSFixedString& QLevelUpMenu();
const BSFixedString& QRefreshMenu();
}

class BSUIMessageData
{
public:
    static void SendUIStringMessage(const BSFixedString&, UI_MESSAGE_TYPE, const BSFixedString&);
};

// src: PC_PDB_2019 0x140df8900
void Actor::SPECIALModifiedCallback(Actor* apActor, const ActorValueInfo& arInfo, float, float afDelta, Actor*)
{
    if (apActor == TESObjectREFR_pPlayerRefr) {
        BSUIMessageData::SendUIStringMessage(InterfaceStrings::QPipboyMenu(), kUpdate, InterfaceStrings::QRefreshMenu());
        BSUIMessageData::SendUIStringMessage(InterfaceStrings::QLevelUpMenu(), kUpdate, InterfaceStrings::QRefreshMenu());
    }

    apActor->NotifyOfActorValueChanged(arInfo);
    if (afDelta >= 0.0f)
        return;

    for (uint32_t i = 0; i < arInfo.uiNumDependentActorValues; ++i) {
        const ActorValueInfo* dependent = i < arInfo.uiNumDependentActorValues ? arInfo.pDependentActorValues[i] : nullptr;
        if (dependent == ActorValue::QInstance().health) {
            const ActorValueInfo& healthValue = *ActorValue::QInstance().health;
            afDelta = apActor->GetActorValue(healthValue);
            if (afDelta > 0.0f)
                continue;
            const ActorValueInfo& healthToRestore = *ActorValue::QInstance().health;
            apActor->RestoreActorValue(healthToRestore, 1.0f - afDelta);
        }
    }
}
}   // namespace ns_Actor_SPECIALModifiedCallback

// @f4 0x140df8a30  game/ai/Actor_ActorValueOwner.cpp:1494
namespace ns_Actor_NotifyOfActorValueChanged {
class Actor;
class ActorValueInfo;

namespace ActorValueEvents {
struct ActorValueChangedEvent {
    const ActorValueInfo* rActorValue;
    Actor* pOwnerOfValue;
};
}

template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& arEvent);
};

class TESFileArray;
class ActorValueInfo {
public:
    const ActorValueInfo* GetDependentActorValue(unsigned int auiIndex) const {
        return auiIndex < uiNumDependentActorValues ? pDependentActorValues[auiIndex] : nullptr;
    }

    void* pUnknown00;
    TESFileArray* SourceFiles;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* strFullName;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pModifiedCallback__Impl;
    void* cFormEditorID_pString;
    void* pUnknown70;
    const ActorValueInfo* pDependentActorValues[15];
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pDerivationFunction__Impl;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* strAbbreviation;
    int iOldActorValue;
    unsigned int uFlags;
    int eAVType;
    unsigned int uiNumDependentActorValues;
};

class Actor {
public:
    void NotifyOfActorValueChanged(const ActorValueInfo& arValueInfo);

    void* pUnknown00;
    TESFileArray* SourceFiles;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    BSTEventSource<ActorValueEvents::ActorValueChangedEvent> ActorValueChangedSource;
};

// src: PC_PDB_2019 0x140df8a30
void Actor::NotifyOfActorValueChanged(const ActorValueInfo& arValueInfo) {
    ActorValueEvents::ActorValueChangedEvent kEvent = { &arValueInfo, this };
    ActorValueChangedSource.Notify(kEvent);
    for (unsigned int deriveIdx = 0; deriveIdx < arValueInfo.uiNumDependentActorValues; ++deriveIdx) {
        const ActorValueInfo* pDependent = arValueInfo.GetDependentActorValue(deriveIdx);
        if (pDependent) {
            kEvent.rActorValue = pDependent;
            kEvent.pOwnerOfValue = this;
            ActorValueChangedSource.Notify(kEvent);
        }
    }
}
}   // namespace ns_Actor_NotifyOfActorValueChanged

// @f4 0x140df8ac0  game/ai/Actor_ActorValueOwner.cpp:2025
namespace ns_Actor_ResetDerivedActorValues {
class ActorValueInfo {
public:
    char formData[0x16c];
    uint32_t uFlags;

    bool HasFixedBase() const { return (uFlags >> 1) & 1; }
    bool IsDerived() const { return (uFlags >> 15) & 1; }
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& value) const;
};

class TESObjectREFRPrimary {
public:
    virtual ~TESObjectREFRPrimary();
    char referenceBases[0x50];
};

class TESObjectREFR : public TESObjectREFRPrimary, public ActorValueOwner {};

class ActorValueStorage {
public:
    void RemoveBaseActorValue(const ActorValueInfo& value);
};

void CachedValues_SetActorValueDirty(MiddleHighProcessData* process, const ActorValueInfo& value);
void CachedValues_SetPermanentActorValueDirty(MiddleHighProcessData* process, const ActorValueInfo& value);

class AIProcess {
public:
    char processData[0x58];
    MiddleHighProcessData* middleHigh;
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(this->data);
        }
        return BSTArrayConstIterator<T>(first);
    }
    BSTArrayConstIterator<T> end() const
    {
        const T* last = nullptr;
        if (size) {
            last = static_cast<const T*>(this->data) + size;
        }
        return BSTArrayConstIterator<T>(last);
    }
};

class TESDataHandler {
public:
    char formArrays[0x998];
    BSTArray<ActorValueInfo*> actorValues;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;


class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    char singletonData[8];
    ActorValueInfo* actionPoints;
    char otherValues[0xc8];
    ActorValueInfo* health;
    char additionalValues[0x160];
    ActorValueInfo* carryWeight;
};

class Actor : public TESObjectREFR {
protected:
    void ResetDerivedActorValues();
    static void CheckActorValueDamaged(Actor* actor, const ActorValueInfo& value, float previous, float delta);

    char actorData[0x2a0];
    AIProcess* pCurrentProcess;
    char combatData[0x30];
    ActorValueStorage actorValues;
};

// src: PC_PDB_2019 0x140df8ac0
void Actor::ResetDerivedActorValues()
{
    const BSTArray<ActorValueInfo*>& values = BSTSingletonSDMBase_pinstanceS_TESDataHandler->actorValues;
    for (auto first = values.begin(), last = values.end(); first != last; ++first) {
        ActorValueInfo* value = *first;
        if (value && !value->HasFixedBase() && value->IsDerived()) {
            if (pCurrentProcess && pCurrentProcess->middleHigh) {
                CachedValues_SetActorValueDirty(pCurrentProcess->middleHigh, *value);
                CachedValues_SetPermanentActorValueDirty(pCurrentProcess->middleHigh, *value);
            }
            actorValues.RemoveBaseActorValue(*value);
        }
    }

    const ActorValueInfo& health = *ActorValue::QInstance().health;
    const float permanentHealth = GetPermanentActorValue(health);
    const float currentHealth = GetActorValue(health);
    CheckActorValueDamaged(this, health, permanentHealth, currentHealth - permanentHealth);

    const ActorValueInfo& actionPoints = *ActorValue::QInstance().actionPoints;
    const float permanentActionPoints = GetPermanentActorValue(actionPoints);
    const float currentActionPoints = GetActorValue(actionPoints);
    CheckActorValueDamaged(this, actionPoints, permanentActionPoints, currentActionPoints - permanentActionPoints);

    const ActorValueInfo& carryWeight = *ActorValue::QInstance().carryWeight;
    const float permanentCarryWeight = GetPermanentActorValue(carryWeight);
    const float currentCarryWeight = GetActorValue(carryWeight);
    CheckActorValueDamaged(this, carryWeight, permanentCarryWeight, currentCarryWeight - permanentCarryWeight);
}
}   // namespace ns_Actor_ResetDerivedActorValues

// @f4 0x140df8c50  game/ai/Actor_ActorValueOwner.cpp:2050
namespace ns_Actor_ClearBaseSkillsAndAttributes {
class ActorValueInfo {
public:
    char formData[0x16c];
    unsigned uFlags;
    unsigned eAVType;
    bool HasFlag(unsigned bit) const { return ((uFlags >> bit) & 1) != 0; }
};

class ActorValue {
public:
    ActorValueInfo* firstValue;
    ActorValueInfo* pACTION_POINTS;
    ActorValueInfo* precedingHealth[25];
    ActorValueInfo* pHEALTH;
    ActorValueInfo* precedingStamina[44];
    ActorValueInfo* pSTAMINA;
};

struct ActorValueArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    ActorValueInfo** begin() const { return empty() ? 0 : static_cast<ActorValueInfo**>(data); }
    ActorValueInfo** end() const { return empty() ? 0 : static_cast<ActorValueInfo**>(data) + size; }
};
struct TESDataHandler {
    char precedingForms[0x998];
    ActorValueArray actorValues;
};

class Actor;
struct ClearBaseSkill { Actor* __this; };
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern int Actor_ActorValueOwner_lambda_2af2606a_operator_call(ClearBaseSkill*, ActorValueInfo*);
extern ActorValue& BSTSingletonImplicit_ActorValue_QInstance();
extern void ActorValueStorage_RemoveBaseActorValue(ActorValueStorage*, const ActorValueInfo&);
extern void CachedValues_SetActorValueDirty(CachedValues*, const ActorValueInfo&);
extern void CachedValues_SetPermanentActorValueDirty(CachedValues*, const ActorValueInfo&);
extern void Actor_CheckActorValueDamaged_float(Actor*, const ActorValueInfo&, float, float);

class Actor {
    char referenceData[0x58];
    ActorValueOwner valueOwner;
    char referenceAndActorState[0x2a0];
    AIProcess* pCurrentProcess;
    char processState[0x30];
    ActorValueStorage AVStorage;

    void DirtyActorValue(const ActorValueInfo& info) {
        if (pCurrentProcess && pCurrentProcess->pCachedValues) {
            if (info.HasFlag(4)) CachedValues_SetActorValueDirty(pCurrentProcess->pCachedValues, info);
            if (info.HasFlag(5)) CachedValues_SetPermanentActorValueDirty(pCurrentProcess->pCachedValues, info);
        }
    }
    void CheckActorValueChange(const ActorValueInfo& info) {
        float permanent = valueOwner.GetPermanentActorValue(info);
        float current = valueOwner.GetActorValue(info);
        Actor_CheckActorValueDamaged_float(this, info, permanent, current - permanent);
    }
protected:
    void ClearBaseSkillsAndAttributes();
};

// src: PC_PDB_2019 0x140df8c50
void Actor::ClearBaseSkillsAndAttributes() {
    {
        ClearBaseSkill visitor = { this };
        ActorValueArray& values = BSTSingletonSDMBase_pinstanceS_TESDataHandler->actorValues;
        for (auto it = values.begin(), end = values.end(); it != end; ++it) {
            ActorValueInfo* info = *it;
            if (info && info->eAVType == ActorValue_AVType::SKILL && !info->HasFlag(1) && !Actor_ActorValueOwner_lambda_2af2606a_operator_call(&visitor, info))
                break;
        }
    }
    ActorValueStorage_RemoveBaseActorValue(&AVStorage, *BSTSingletonImplicit_ActorValue_QInstance().pHEALTH);
    ActorValueStorage_RemoveBaseActorValue(&AVStorage, *BSTSingletonImplicit_ActorValue_QInstance().pACTION_POINTS);
    ActorValueStorage_RemoveBaseActorValue(&AVStorage, *BSTSingletonImplicit_ActorValue_QInstance().pSTAMINA);
    DirtyActorValue(*BSTSingletonImplicit_ActorValue_QInstance().pHEALTH);
    DirtyActorValue(*BSTSingletonImplicit_ActorValue_QInstance().pACTION_POINTS);
    DirtyActorValue(*BSTSingletonImplicit_ActorValue_QInstance().pSTAMINA);
    CheckActorValueChange(*BSTSingletonImplicit_ActorValue_QInstance().pHEALTH);
    CheckActorValueChange(*BSTSingletonImplicit_ActorValue_QInstance().pACTION_POINTS);
    CheckActorValueChange(*BSTSingletonImplicit_ActorValue_QInstance().pSTAMINA);
}
}   // namespace ns_Actor_ClearBaseSkillsAndAttributes

// @f4 0x140df8ef0  game/ai/Actor_ActorValueOwner.cpp:371
namespace ns_Actor_GetLocalModifiers {
uint64_t BSTSingletonImplicit_ActorValue_QInstance();

uint64_t Actor_GetLocalModifiers(uint64_t self, uint64_t arInfo)
{
    const uint64_t callResult1 = BSTSingletonImplicit_ActorValue_QInstance();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(callResult1 + 0xd8);
    if (!(arInfo != value2)) {
        return self + 0x444;
    }
    const uint64_t callResult2 = BSTSingletonImplicit_ActorValue_QInstance();
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(callResult2 + 0x8);
    if (!(arInfo != value4)) {
        return self + 0x450;
    }
    const uint64_t callResult3 = BSTSingletonImplicit_ActorValue_QInstance();
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(callResult3 + 0x240);
    if (!(arInfo != value6)) {
        return self + 0x45c;
    }
    const uint64_t callResult4 = BSTSingletonImplicit_ActorValue_QInstance();
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(callResult4 + 0x1d0);
    if (!(arInfo != value8)) {
        return self + 0x468;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace ns_Actor_GetLocalModifiers

// @f4 0x140df8f90  game/ai/Actor_ActorValueOwner.cpp:501
namespace ns_Actor_GetActorValueUncached {
class ActorValueInfo;
class Actor;


// src: PC_PDB_2019 (ActorValueStorage, Actor::AVStorage at 0x338)
class ActorValueStorage
{
public:
    const Modifiers* GetModifiers(const ActorValueInfo& arInfo) const;
};

// src: RTTI (ActorValueOwner interface; slot 3 returns the base value)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
};

// src: PC_PDB_2019 (Actor: ActorValueOwner base at 0x58, AVStorage at 0x338)
class Actor
{
public:
    float GetActorValueUncached(const ActorValueInfo& arInfo) const;

protected:
    Modifiers* GetLocalModifiers(const ActorValueInfo& arInfo) const;

    const ActorValueOwner* AsActorValueOwner() const
    {
        return reinterpret_cast<const ActorValueOwner*>(reinterpret_cast<const char*>(this) + 0x58);
    }
    const ActorValueStorage& GetAVStorage() const
    {
        return *reinterpret_cast<const ActorValueStorage*>(reinterpret_cast<const char*>(this) + 0x338);
    }
};

// src: PC_PDB_2019 0x140df8f90
float Actor::GetActorValueUncached(const ActorValueInfo& arInfo) const
{
    float fbaseValue = AsActorValueOwner()->GetBaseActorValue(arInfo);
    const Modifiers* pModifiers = GetLocalModifiers(arInfo);
    if (!pModifiers)
        pModifiers = GetAVStorage().GetModifiers(arInfo);
    return fbaseValue + (pModifiers ? pModifiers->GetSum() : 0.0f);
}
}   // namespace ns_Actor_GetActorValueUncached

// @f4 0x140df9000  game/ai/Actor_ActorValueOwner.cpp:199
uint64_t CachedValues_SetPermanentActorValueDirty(CachedValues*, layout::ActorValueInfo*);
uint64_t CachedValues_SetActorValueDirty(uint64_t);

void Actor_SetCachedActorValueDirty(Actor* self, layout::ActorValueInfo* arInfo)
{
    AIProcess* value131 = self->pCurrentProcess;
    if (!(value131 == 0)) {
        CachedValues* value281 = value131->pCachedValues;
        if (!(value281 == 0)) {
            const uint32_t value371 = arInfo->uFlags;
            if (!((static_cast<uint8_t>((value371 >> 4)) & 1) == 0)) {
                CachedValues_SetActorValueDirty(reinterpret_cast<uint64_t>(value281));
            }
            const uint32_t value551 = arInfo->uFlags;
            if (!((static_cast<uint8_t>((value551 >> 5)) & 1) == 0)) {
                AIProcess* value681 = self->pCurrentProcess;
                CachedValues* value781 = value681->pCachedValues;
                CachedValues_SetPermanentActorValueDirty(value781, arInfo);
            }
        }
    }
}

// @f4 0x140df9070  game/ai/Actor_ActorValueOwner.cpp:583
namespace ns_Actor_GetUncachedPermanentActorValue {
// src: PC_PDB_2019 0x140df9070

// Types this unit uses that the shared headers do not declare yet (standards Q5 debt).

// The form-state bits of TESForm::flags, read one at a time.
struct TESFormFlagBits {
    unsigned int bit0 : 5;
    unsigned int bit5 : 1;
    unsigned int bit6 : 1;
    unsigned int bit7 : 25;
};

// TESForm: the base of every plugin form.
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    TESFileArray* pStatic;
    union {
        unsigned int flags;
        TESFormFlagBits flagBits;
    };
    unsigned char formFlags;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned int formID;
    unsigned int referenceID;
};

// An actor value and its metadata.  src: PC_PDB_2019 0x140df9070
class ActorValueInfo : public TESForm {
public:
    void* fullName_a;
    void* strFullName;
    void* description_a;
    void* description_b;
    void* pModifiedCallback_a;
    void* pModifiedCallback_b;
    void* cFormEditorID_a;
    void* cFormEditorID_b;
    void* pModifiedCallback__Impl;
    void* cFormEditorID_pString;
    void* pDerivationFunction_a;
    void* pDerivationFunction_b;
    void* sEnumNames_a;
    void* sEnumNames_b;
    void* strAbbreviation;
    int iOldActorValue;
    unsigned int uFlags;
    int eAVType;
    unsigned int uiNumDependentActorValues;
    unsigned int uiEnumCount;
    int iFullCacheIndex;
    int iPermanentCacheIndex;
    float fDefaultValue;
    unsigned int uiSortIndex;
};

// One accumulated modifier on an actor value; the running total is the first member.
struct Modifiers {
    float fValue;
};

// ActorValueOwner: the interface an object implements so actors can read and write actor values
// through it.  src: PC_PDB_2019 0x140df9070
class ActorValueOwner {
public:
    virtual float GetFloat(const ActorValueInfo& arInfo) const;
    virtual int GetInt(const ActorValueInfo& arInfo) const;
    virtual bool GetBool(const ActorValueInfo& arInfo) const;
    virtual float GetCacheValue(const ActorValueInfo& arInfo) const;
};

// BSPointerHandleOwner: the handle a reference owns in the reference table.
class BSPointerHandleOwner {
public:
    virtual ~BSPointerHandleOwner();
    unsigned int hHandle;
    unsigned int unk0C;
};

// TESObjectREFR: a placed, movable form in the world. Only the bases this unit reaches through
// are modelled; the members past offset 96 are not touched here.
class TESReferenceOwner {
public:
    virtual ~TESReferenceOwner();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

class TESBoundObject;
class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSPointerHandleOwner, public TESReferenceOwner, public ActorValueOwner {
public:
    void* hReference_a;
    void* hReference_b;
    void* pPersistable;
    void* pParentCell;
    void* position_a;
    void* position_b;
    void* position_c;
    void* angle_a;
    void* angle_b;
    void* angle_c;
    void* matrix_a;
    TESObjectCELL* matrix_b;
    void* matrix_c;
    void* matrix_d;
    void* matrix_e;
    void* matrix_f;
    TESBoundObject* matrix_g;
    void* matrix_h;
    LOADED_REF_DATA* matrix_i;
    BGSInventoryList* pWorldSpace;
    ExtraDataList* nodeName_a;
    void* nodeName_b;
};






struct bhkNonSupportContactEvent {
    void* unk00;
};
struct ActorCPMEvent {
    void* unk00;
};
namespace PerkValueEvents {
struct PerkValueChangedEvent {
    void* unk00;
};
struct PerkEntryUpdatedEvent {
    void* unk00;
};
}  // namespace PerkValueEvents

// ActorValueStorage: the per-actor cache of actor values and their modifiers.
class ActorValueStorage {
public:
    void* BaseValuesA_pBuffer;
    void* unk008;
    void* unk010;
    void* ModifiersA_pBuffer;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;

    const Modifiers* GetModifiers(const ActorValueInfo& arInfo) const;
};

// Actor: a living form that fights, talks and casts.  src: PC_PDB_2019 0x140df9070
class MovementControllerNPC;
class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent> {
public:
    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    float EditorLocCoord_x;
    float EditorLocCoord_y;
    float EditorLocCoord_z;
    float EditorLocRot_x;
    float EditorLocRot_y;
    float EditorLocRot_z;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    MovementControllerNPC* spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
    TESFaction* pVendorFaction;
    ActorValueStorage AVStorage;

private:
    float GetUncachedPermanentActorValue(const ActorValueInfo& arInfo) const;
};

// Actor::GetLocalModifiers is bound in the symbol map at 0x140df8ef0 under a decorated name
// (private, old mangling form) that this toolchain does not emit, so it is called through its
// placeholder name; the call passes 'this' in the first argument as a member call would.
extern Modifiers* Actor_GetLocalModifiers(const Actor* pActor, const ActorValueInfo& arInfo);

float Actor::GetUncachedPermanentActorValue(const ActorValueInfo& arInfo) const {
    float fbaseValue = GetCacheValue(arInfo);
    const Modifiers* pModifiers = Actor_GetLocalModifiers(this, arInfo);
    if (pModifiers == NULL) {
        pModifiers = AVStorage.GetModifiers(arInfo);
    }
    float fModifier = (pModifiers != NULL) ? pModifiers->fValue : 0.0f;
    return fModifier + fbaseValue;
}
}   // namespace ns_Actor_GetUncachedPermanentActorValue

// @f4 0x140df9490  game/ai/Actor_ActorValueOwner.cpp:827
namespace ns_Actor_CheckActorValueDamaged_Actor_ActorValueOwner {
extern "C" void Actor_CheckActorValueDamaged_float(void* self, void* a, float b, float c);

struct Actor {
    uint8_t unk00[0x58];
    void* vtable58;
};

extern "C" void Actor_CheckActorValueDamaged_Actor_ActorValueOwner(Actor* self, void* arInfo)
{
    void* vt = self->vtable58;
    float fpermanent = reinterpret_cast<float(__fastcall*)(void*)>(reinterpret_cast<void**>(vt)[2])(reinterpret_cast<char*>(self) + 0x58);
    void* vt2 = self->vtable58;
    float f1 = reinterpret_cast<float(__fastcall*)(void*, void*)>(reinterpret_cast<void**>(vt2)[1])(reinterpret_cast<char*>(self) + 0x58, arInfo);
    Actor_CheckActorValueDamaged_float(self, arInfo, fpermanent, f1 - fpermanent);
}
}   // namespace ns_Actor_CheckActorValueDamaged_Actor_ActorValueOwner

// @f4 0x140df9650  game/ai/AIProcess.h:1380
namespace ns_Actor_ActorValueOwner_lambda_ab90c027_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int Actor_ActorValueOwner_lambda_ab90c027_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_ab90c027_operator_call

// @f4 0x140df9680  game/ai/AIProcess.h:1395
namespace ns_Actor_ActorValueOwner_lambda_1f78c9bf_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int Actor_ActorValueOwner_lambda_1f78c9bf_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_1f78c9bf_operator_call

// @f4 0x140df96a0  game/ai/Actor_ActorValueOwner.cpp:69
namespace ns_DragonSoulGained_QEventSource {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource() : cNotifying(false) {}
    EventSourceSpinLock mLock;
    EventSinkArray pSinksA;
    EventSinkArray pPendingRegistersA;
    EventSinkArray pPendingUnregistersA;
    bool cNotifying;
};

extern uint32_t S6_Actor_ActorValueOwner;
extern LocalBSTEventSource evtSource_Actor_ActorValueOwner;
void atexit_DragonSoulGained_anonymous_namespace_QEventSource_evtSource();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
LocalBSTEventSource* GetEventSource()
{
    if (!(S6_Actor_ActorValueOwner & 1)) {
        S6_Actor_ActorValueOwner |= 1;
        evtSource_Actor_ActorValueOwner.LocalBSTEventSource::LocalBSTEventSource();
        atexit_atonexit(atexit_DragonSoulGained_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_Actor_ActorValueOwner;
}
}   // namespace ns_DragonSoulGained_QEventSource

// @f4 0x140df9740  game/ai/Actor_ActorValueOwner.cpp:86
namespace ns_DragonSoulGained_NotifyOfDragonSoulGained {
struct Manager;

Manager* DragonSoulGained_QEventSource();
void BSTEventSource_DragonSoulGained_Event_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void DragonSoulGained_NotifyOfDragonSoulGained()
{
    Scratch scratch;
    BSTEventSource_DragonSoulGained_Event_Notify(DragonSoulGained_QEventSource(), &scratch);
}
}   // namespace ns_DragonSoulGained_NotifyOfDragonSoulGained

// @f4 0x140df9770  game/ai/Actor_ActorValueOwner.cpp:348
namespace ns_SetCachedValueFlag {
uint64_t BSTSingletonImplicit_ActorValue_QInstance();

void SetCachedValueFlag(Actor* arActor,int64_t arInfo,char abSet)

{

  int64_t value1;

  int64_t instance;

  value1 = reinterpret_cast<int64_t>(arActor->pCurrentProcess);

  if (value1 != 0) {

    instance = BSTSingletonImplicit_ActorValue_QInstance();

    if (arInfo == *(int64_t *)(instance + 0xd8)) {

      value1 = *(int64_t *)(value1 + 0x58);

      if (value1 != 0) {

        if (abSet != '\0') {

          *(uint32_t *)(value1 + 0x2c) = *(uint32_t *)(value1 + 0x2c) | 0x200000;

          return;

        }

        *(uint32_t *)(value1 + 0x2c) = *(uint32_t *)(value1 + 0x2c) & 0xffdfffff;

        return;

      }

    }

    else {

      instance = BSTSingletonImplicit_ActorValue_QInstance();

      if (arInfo == *(int64_t *)(instance + 8)) {

        value1 = *(int64_t *)(value1 + 0x58);

        if (value1 != 0) {

          if (abSet != '\0') {

            *(uint32_t *)(value1 + 0x2c) = *(uint32_t *)(value1 + 0x2c) | 0x400000;

            return;

          }

          *(uint32_t *)(value1 + 0x2c) = *(uint32_t *)(value1 + 0x2c) & 0xffbfffff;

          return;

        }

      }

      else {

        instance = BSTSingletonImplicit_ActorValue_QInstance();

        if (arInfo == *(int64_t *)(instance + 0x240)) {

          value1 = *(int64_t *)(value1 + 0x58);

          if (value1 != 0) {

            if (abSet != '\0') {

              *(uint32_t *)(value1 + 0x2c) = *(uint32_t *)(value1 + 0x2c) | 0x800000;

              return;

            }

            *(uint32_t *)(value1 + 0x2c) = *(uint32_t *)(value1 + 0x2c) & 0xff7fffff;

            return;

          }

        }

        else {

          instance = BSTSingletonImplicit_ActorValue_QInstance();

          if ((arInfo == *(int64_t *)(instance + 0x1d0)) &&

             (value1 = *(int64_t *)(value1 + 0x58), value1 != 0)) {

            if (abSet != '\0') {

              *(uint32_t *)(value1 + 0x2c) = *(uint32_t *)(value1 + 0x2c) | 0x1000000;

              return;

            }

            *(uint32_t *)(value1 + 0x2c) = *(uint32_t *)(value1 + 0x2c) & 0xfeffffff;

          }

        }

      }

    }

  }

  return;

}
}   // namespace ns_SetCachedValueFlag

// @f4 0x140df98e0  game/ai/Actor_ActorValueOwner.cpp:799
void BShkbAnimationGraph_SetVariableImpl_float(char*, char*, float);
extern char FixedStrings_strReloadSpeedMult[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_ActorValueOwner_lambda_c2498440_operator_call(char* self, char* aspGraph)
{
    char* value1 = *reinterpret_cast<char**>(aspGraph);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(self);
        float value3 = *reinterpret_cast<float*>(value2);
        BShkbAnimationGraph_SetVariableImpl_float(value1, FixedStrings_strReloadSpeedMult, value3);
    }
    return 1;
}

// @f4 0x140df9920  game/ai/Actor_ActorValueOwner.cpp:1006
namespace ns_AttackConditionModified {
class Unknown_Value;

// The value holder at 0x58 of the actor; the class is not identified yet.
class Unknown_Values {
public:
    virtual void Unk00();
    virtual float GetActorValue(Unknown_Value* value);
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk28();
    virtual void ModActorValue(int kind, Unknown_Value* value, float amount);
};

// The block at 0x418 of the actor; the class is not identified yet.
class TESRace {
public:
    bool IsFlag19Set() const { return (Data_uiFlags2 >> 19) & 1; }

    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t pSpellData;
    uint64_t unk58;
    uint64_t pFormSkin;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t pKeywordsA;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t spAttackDataMap;
    uint64_t unka8;
    uint64_t pProperties;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t Data_fHeight;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint32_t Data_uiFlags2;
};

// The actor; the class is not identified yet.
class Actor {
public:
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Unknown_Values unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t pParentCell;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t data_pObjectReference;
    uint64_t unke8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t pPostUpdateDispelList;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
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
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    uint64_t pCurrentProcess;
    uint64_t pActorMover;
    uint64_t pSpeakingAnimArchType;
    uint64_t spMovementController;
    uint64_t pInitialPackage;
    uint64_t pCombatController;
    uint64_t pVendorFaction;
    uint64_t AVStorage_BaseValuesA_pBuffer;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t AVStorage_ModifiersA_pBuffer;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t AVStorage_AVLock;
    uint64_t pExclusiveBranch;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t AddedSpellsA_ExtendedBuffer_Core_Buffer;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t pCastPowerItems;
    uint64_t pSelectedPower;
    TESRace* pRace;
};

// The table of values returned by BSTSingletonImplicit_ActorValue_QInstance; the class is not identified yet.
class ActorValue {
public:
    uint64_t pABSORB_CHANCE;
    uint64_t pACTION_POINTS;
    uint64_t pAGGRESSION;
    uint64_t pAGILITY;
    Unknown_Value* pAIM_STABILITY;
    uint64_t pALCHEMY;
    uint64_t pANIMATION_MULT;
    uint64_t pARMOR_PERKS;
    uint64_t pASSISTANCE;
    uint64_t pATTACK_DAMAGE_MULT;
    uint64_t pBLINDNESS;
    uint64_t pBLOCK;
    uint64_t pBLOODY_MESS;
    uint64_t pBOW_SPEED_BONUS;
    uint64_t pBOW_STAGGER_BONUS;
    uint64_t pBRAIN_CONDITION;
    uint64_t pCARRY_WEIGHT;
    uint64_t pCHARISMA;
    uint64_t pCOMBAT_HEALTH_REGEN_MULT;
    uint64_t pCONFIDENCE;
    uint64_t pCRITICAL_CHANCE;
    uint64_t pDAMAGE_RESISTANCE;
    uint64_t pDEAFNESS;
    uint64_t pENCHANTING;
    uint64_t pENDURANCE;
    uint64_t pENDURANCE_CONDITION;
    uint64_t pEXPERIENCE;
    uint64_t pHEALTH;
    uint64_t pHEAL_RATE_MULT;
    uint64_t pIDLE_CHATTER_TIME_MIN;
    uint64_t pIDLE_CHATTER_TIME_MAX;
    uint64_t pIGNORE_CRIPPLED_LIMBS;
    uint64_t pINTELLIGENCE;
    uint64_t pINVISIBILITY;
    uint64_t pKARMA;
    Unknown_Value* pLEFT_ATTACK_CONDITION;
    uint64_t pLEFT_ITEM_CHARGE;
    uint64_t pLEFT_MOBILITY_CONDITION;
    uint64_t pLEFT_WEAPON_SPEED_MULT;
    uint64_t pLOCKPICKING;
    uint64_t pLUCK;
    uint64_t pMASS;
    uint64_t pMELEE_DAMAGE;
    uint64_t pMORALITY;
    uint64_t pMOVEMENT_NOISE_MULT;
    uint64_t pNIGHT_EYE_BONUS;
    uint64_t pPERCEPTION;
    uint64_t pPERCEPTION_CONDITION;
    uint64_t pPICKPOCKET;
    uint64_t pPOISON_RESISTANCE;
    uint64_t pPOWER_ARMOR_BATTERY;
    uint64_t pPOWER_ARMOR_HEAD_CONDITION;
    uint64_t pPOWER_ARMOR_TORSO_CONDITION;
    uint64_t pPOWER_ARMOR_LEFT_ARM_CONDITION;
    uint64_t pPOWER_ARMOR_RIGHT_ARM_CONDITION;
    uint64_t pPOWER_ARMOR_LEFT_LEG_CONDITION;
    uint64_t pPOWER_ARMOR_RIGHT_LEG_CONDITION;
    uint64_t pRAD_HEALTH_MAX;
    uint64_t pRADS;
    uint64_t pFATIGUE_AP_MAX;
    uint64_t pFATIGUE;
    uint64_t pREFLECT_DAMAGE;
    uint64_t pRESTORE_CONDITION_RATE;
    Unknown_Value* pRIGHT_ATTACK_CONDITION;
    uint64_t pRIGHT_ITEM_CHARGE;
    uint64_t pRIGHT_MOBILITY_CONDITION;
    uint64_t pROTATION_SPEED_CONDITION;
    uint64_t pSHIELD_PERKS;
    uint64_t pSHOUT_RECOVERY_MULT;
    uint64_t pSNEAK;
    uint64_t pSPEECHCRAFT;
    uint64_t pSPEED_MULT;
    uint64_t pSTAMINA;
    uint64_t pSTRENGTH;
    uint64_t pSUSPICIOUS;
    uint64_t pTELEKINESIS;
    uint64_t pUNARMED_DAMAGE;
    uint64_t pVANS_PERK;
    uint64_t pWARD_POWER;
    uint64_t pWAITING_FOR_PLAYER;
    uint64_t pWATER_BREATHING;
    uint64_t pWATER_WALKING;
    uint64_t pWEAPON_SPEED_MULT;
    uint64_t pWEAP_RELOAD_SPEED_MULT;
    uint64_t pRESTORE_HEALTH_RATE;
    uint64_t pRESTORE_AP_RATE;
    uint64_t pAP_RATE_MULT;
    uint64_t pRESTORE_RADS_RATE;
    uint64_t pRADS_RATE_MULT;
    uint64_t pRESTORE_FATIGUE_RATE;
    uint64_t pFATIGUE_RATE_MULT;
    uint64_t pCONDITION_RATE_MULT;
    uint64_t pFIRE_RESISTANCE;
    uint64_t pELECTRICAL_RESISTANCE;
    uint64_t pFROST_RESISTANCE;
    uint64_t pMAGIC_RESISTANCE;
    uint64_t pRAD_INGESTION_RESISTANCE;
    uint64_t pRAD_EXPOSURE_RESISTANCE;
    uint64_t pENERGY;
    uint64_t pENERGY_RESISTANCE;
    uint64_t pPARALYSIS;
    Unknown_Value* pATTACK_CONDITION_ALT1;
    Unknown_Value* pATTACK_CONDITION_ALT2;
};

class UnknownCopy;

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();
float CombatFormulas_CalculateActorAimStability(Actor* actor);
void Actor_DropAddOnObjects(Actor* actor);
void ActorUtils_UnequipItems(Actor* actor, Unknown_Value* value);
void TESObjectREFR_AddKeyword(Actor* actor, UnknownCopy* sound);
void TESObjectREFR_RemoveKeyword(Actor* actor, UnknownCopy* sound);
void Actor_HandleDefaultAnimationsSwitch(Actor* actor);
void Actor_HandleItemEquip(Actor* actor, bool flag);

extern Actor* TESObjectREFR_pPlayerRefr;
extern bool bPlayerUnequipAttackCondition_uValue_str;
extern UnknownCopy* AttackInjuredRight_pForm;
extern UnknownCopy* AttackInjuredLeft_pForm;
extern UnknownCopy* AttackInjuredAlt1_pForm;
extern UnknownCopy* AttackInjuredAlt2_pForm;

// Reacts to a change of one of the actor's values.
void AttackConditionModified(Actor* apActor, Unknown_Value* arInfo, bool abCrippleStatusChanged)
{
    if (abCrippleStatusChanged && apActor) {
        bool bcrippled = !(apActor->unk58.GetActorValue(arInfo) > 0.0f);
        if (apActor == TESObjectREFR_pPlayerRefr) {
            Unknown_Value* current = BSTSingletonImplicit_ActorValue_QInstance()->pAIM_STABILITY;
            Unknown_Value* target = BSTSingletonImplicit_ActorValue_QInstance()->pAIM_STABILITY;
            apActor->unk58.ModActorValue(1, target, CombatFormulas_CalculateActorAimStability(apActor) - apActor->unk58.GetActorValue(current));
            if (bcrippled && bPlayerUnequipAttackCondition_uValue_str && !apActor->pRace->IsFlag19Set()) {
                ActorUtils_UnequipItems(apActor, arInfo);
            }
        } else if (bcrippled && !apActor->pRace->IsFlag19Set()) {
            if (arInfo == BSTSingletonImplicit_ActorValue_QInstance()->pRIGHT_ATTACK_CONDITION) {
                Actor_DropAddOnObjects(apActor);
            }
            ActorUtils_UnequipItems(apActor, arInfo);
        }
        UnknownCopy* pkeywordToChange = nullptr;
        if (arInfo == BSTSingletonImplicit_ActorValue_QInstance()->pRIGHT_ATTACK_CONDITION) {
            pkeywordToChange = AttackInjuredRight_pForm;
        } else if (arInfo == BSTSingletonImplicit_ActorValue_QInstance()->pLEFT_ATTACK_CONDITION) {
            pkeywordToChange = AttackInjuredLeft_pForm;
        } else if (arInfo == BSTSingletonImplicit_ActorValue_QInstance()->pATTACK_CONDITION_ALT1) {
            pkeywordToChange = AttackInjuredAlt1_pForm;
        } else if (arInfo == BSTSingletonImplicit_ActorValue_QInstance()->pATTACK_CONDITION_ALT2) {
            pkeywordToChange = AttackInjuredAlt2_pForm;
        }
        if (pkeywordToChange) {
            if (bcrippled) {
                TESObjectREFR_AddKeyword(apActor, pkeywordToChange);
            } else {
                TESObjectREFR_RemoveKeyword(apActor, pkeywordToChange);
            }
        }
        Actor_HandleDefaultAnimationsSwitch(apActor);
        Actor_HandleItemEquip(apActor, false);
    }
}
}   // namespace ns_AttackConditionModified

// @f4 0x140df9ae0  game/ai/Actor_ActorValueOwner.cpp:1072
namespace ns_MobilityConditionModified {
struct Actor;


struct ActorValueInfo;

struct Data { // ActionInput::Data  // src: PDB 1.10.155
    union {
        float fData;
        int iData;
        unsigned int uiData;
    };
};

struct ActionInput { // src: PDB 1.10.155
    void** vftable;
    TESObjectREFR* spRef;
    TESObjectREFR* spTargetRef;
    BGSAction* pAction;
    int ePriority;
    Data ActionData;
};

class TESIdleForm;

struct BGSActionData : ActionInput, ActionOutput { // src: PDB 1.10.155
    unsigned int uiFlags;
};

struct TESActionData : BGSActionData { // src: PDB 1.10.155
};

struct ActorState { // src: PDB 1.10.155
    union {
        struct {
            unsigned int nMoveMode : 14;
            unsigned int nFlyState : 3;
            unsigned int nLifeState : 4;
            unsigned int nKnockState : 4;
            unsigned int nMeleeAttackState : 3;
            unsigned int bTalkingToPlayer : 1;
            unsigned int bForceRun : 1;
            unsigned int bForceSneak : 1;
            unsigned int bHeadTracking : 1;
        };
        volatile unsigned int uFlags;
    };
};

struct IKeywordFormBaseVtbl {
    void* dtr;
    bool (*HasKeyword)(void* apSelf, const BGSKeyword* apKeyword, const void* apInstance);
};

struct ActorValueOwnerVtbl {
    void* dtr;
    float (*GetActorValue)(void* apSelf, const ActorValueInfo* apInfo);
};

struct ActorVtbl { // src: reasoned
    char pad0[0x600];
    bool (*IsDead)(Actor* apSelf, bool abIncludeDead);
};

struct Actor
{
    ActorVtbl* vtable;                      // 0x00
    char pad08[0x40];                       // 0x08
    void* pAnimationGraphManagerHolder;     // 0x48
    IKeywordFormBaseVtbl* pKeywordFormVtbl; // 0x50
    ActorValueOwnerVtbl* pValueOwnerVtbl;   // 0x58
    char pad60[0xd0];                       // 0x60
    ActorState State;                       // 0x130
};

struct ActorValue { // src: PDB 1.10.155
    char pad000[0x128];
    ActorValueInfo* pLEFT_MOBILITY_CONDITION;
    char pad130[0xd8];
    ActorValueInfo* pRIGHT_MOBILITY_CONDITION;
};


extern "C" {
extern const unsigned char BGSActionData_vftable[];
extern const unsigned char TESActionData_vftable[];
extern const unsigned char FixedStrings_ActorMobilityNotFullyCrippled[];
extern Actor* TESObjectREFR_pPlayerRefr;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern BGSKeyword* MobilityInjuredRight_pForm;
extern BGSKeyword* MobilityInjuredLeft_pForm;
extern BGSKeyword* ActionLegsHeal_pForm;
extern Actor* pPlayer;

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();                             // ActorValue::QInstance  // src: PDB 1.10.155
void ActionInput_dtor(ActionInput* pInput);                 // ActionInput::~ActionInput  // src: PDB 1.10.155
void ActionInput_ctor(ActionInput* pInput, int ePriority, Actor* arRef, BGSAction* pAction, void* pTargetRef,
                   Data actionData);          // ActionInput::ActionInput  // src: PDB 1.10.155
void TESObjectREFR_AddKeyword(Actor* apActor, const BGSKeyword* apKeyword); // TESObjectREFR::AddKeyword  // src: PDB 1.10.155
void TESObjectREFR_RemoveKeyword(Actor* apActor, const BGSKeyword* apKeyword); // TESObjectREFR::RemoveKeyword  // src: PDB 1.10.155
void IAnimationGraphManagerHolder_SetGraphVariable_bool(void* pManager, const BSFixedString* apName, bool abValue); // IAnimationGraphManagerHolder::SetGraphVariable  // src: PDB 1.10.155
void Actor_HandleDefaultAnimationsSwitch(Actor* apActor);                      // Actor::HandleDefaultAnimationsSwitch  // src: PDB 1.10.155
void Actor_HandleItemEquip(Actor* apActor, bool abEquip);        // Actor::HandleItemEquip  // src: PDB 1.10.155
bool Actor_IsKnockedOut(Actor* apActor);                      // Actor::IsKnockedOut  // src: PDB 1.10.155
bool Actor_IsKnockedDown(Actor* apActor);                      // Actor::IsKnockedDown  // src: PDB 1.10.155
void Actor_ClearPath(Actor* apActor);                      // Actor::ClearPath  // src: PDB 1.10.155
void Actor_ForceUpdateCachedMovementType(Actor* apActor);                      // Actor::ForceUpdateCachedMovementType  // src: PDB 1.10.155
bool Actor_GetWantSprinting(Actor* apActor);                      // Actor::GetWantSprinting  // src: PDB 1.10.155
bool Actor_GetMobilityCrippled(Actor* apActor);                      // Actor::GetMobilityCrippled  // src: PDB 1.10.155
void PlayerCharacter_ToggleControllerSprint(Actor* apActor);                      // PlayerCharacter::ToggleControllerSprint  // src: PDB 1.10.155
void PlayerControls_DoAction(void* pControls, int aeAction, int aePriority); // PlayerControls::DoAction  // src: PDB 1.10.155
bool BGSAnimationSystemUtils_RunActionOnActor_bool(Actor* apActor, TESActionData* pData, bool abForce); // BGSAnimationSystemUtils::RunActionOnActor  // src: PDB 1.10.155
void BSFixedString_ctor(BSFixedString* pString);              // BSFixedString::BSFixedString  // src: PDB 1.10.155
void BSFixedString_dtor(BSFixedString* pString);              // BSFixedString::~BSFixedString  // src: PDB 1.10.155
}

// MobilityConditionModified  // src: PDB 1.10.155
void MobilityConditionModified(Actor* apActor, const ActorValueInfo* arInfo, bool abCrippleStatusChanged)
{
    if (apActor == nullptr)
        return;

    if (!abCrippleStatusChanged)
        return;

    if (apActor->vtable->IsDead(apActor, true))
        return;

    if (apActor == TESObjectREFR_pPlayerRefr
        && Actor_GetMobilityCrippled(pPlayer)
        && Actor_GetWantSprinting(pPlayer))
    {
        PlayerControls_DoAction(BSTSingletonSDMBase_pinstanceS_PlayerControls, DO_ACTION_SPRINT_STOP, ::ActionInput::AP_TRY);
        PlayerCharacter_ToggleControllerSprint(pPlayer);
    }

    const BGSKeyword* injuredKeywords[2];
    injuredKeywords[0] = MobilityInjuredRight_pForm;
    injuredKeywords[1] = MobilityInjuredLeft_pForm;

    unsigned int uiprevNumInjured = 0;
    const BGSKeyword** ppKeyword = injuredKeywords;
    for (unsigned __int64 remaining = 2; remaining != 0; --remaining)
    {
        if (apActor->pKeywordFormVtbl->HasKeyword(&apActor->pKeywordFormVtbl, *ppKeyword, nullptr))
            ++uiprevNumInjured;
        ++ppKeyword;
    }

    const BGSKeyword* pkeywordToChange = injuredKeywords[0];
    ActorValue* pValues = BSTSingletonImplicit_ActorValue_QInstance();
    if (arInfo != pValues->pRIGHT_MOBILITY_CONDITION)
    {
        pValues = BSTSingletonImplicit_ActorValue_QInstance();
        if (arInfo != pValues->pLEFT_MOBILITY_CONDITION)
            goto SetMovementState;
        pkeywordToChange = injuredKeywords[1];
    }

    float fMobilityValue = 0.0f;
    if (pkeywordToChange != nullptr)
    {
        if (!(apActor->pValueOwnerVtbl->GetActorValue(&apActor->pValueOwnerVtbl, arInfo) > fMobilityValue))
            TESObjectREFR_AddKeyword(apActor, pkeywordToChange);
        else
            TESObjectREFR_RemoveKeyword(apActor, pkeywordToChange);
    }

SetMovementState:
    unsigned int uicurrentNumInjured = 0;
    ppKeyword = injuredKeywords;
    for (unsigned __int64 remaining = 2; remaining != 0; --remaining)
    {
        if (apActor->pKeywordFormVtbl->HasKeyword(&apActor->pKeywordFormVtbl, *ppKeyword, nullptr))
            ++uicurrentNumInjured;
        ++ppKeyword;
    }

    if (uiprevNumInjured < 2)
    {
        if (uicurrentNumInjured == 2)
        {
            if (apActor != TESObjectREFR_pPlayerRefr
                && !Actor_IsKnockedOut(apActor)
                && apActor->State.nLifeState != 7)
            {
                Actor_ClearPath(apActor);
                apActor->State.uFlags &= 0xFEFFFFFF;
                apActor->State.uFlags |= 0xE00000;
            }
            IAnimationGraphManagerHolder_SetGraphVariable_bool(&apActor->pAnimationGraphManagerHolder,
                          (const BSFixedString*)FixedStrings_ActorMobilityNotFullyCrippled, false);
            goto UpdateAnimations;
        }
    }

    if (uiprevNumInjured == 2 && uicurrentNumInjured < 2)
    {
        if (apActor != TESObjectREFR_pPlayerRefr && Actor_IsKnockedDown(apActor))
            apActor->State.nKnockState = 0;
        IAnimationGraphManagerHolder_SetGraphVariable_bool(&apActor->pAnimationGraphManagerHolder,
                      (const BSFixedString*)FixedStrings_ActorMobilityNotFullyCrippled, true);

        Data actionData;
        actionData.fData = 0.0f;
        TESActionData action;
        ActionInput_ctor(&action, ::ActionInput::AP_TRY, apActor, (BGSAction*)ActionLegsHeal_pForm, nullptr, actionData);
        BSFixedString_ctor(&action.AnimEvent);
        BSFixedString_ctor(&action.TargetAnimEvent);
        action.pSequence = nullptr;
        action.pAnimObjIdle = nullptr;
        action.vftable = (void**)TESActionData_vftable;
        action.iResult = 0;
        action.uiSequenceIndex = 0;
        action.uiFlags = 0;
        BGSAnimationSystemUtils_RunActionOnActor_bool(apActor, &action, false);
        action.vftable = (void**)BGSActionData_vftable;
        BSFixedString_dtor(&action.TargetAnimEvent);
        BSFixedString_dtor(&action.AnimEvent);
        ActionInput_dtor(&action);
    }

UpdateAnimations:
    Actor_HandleDefaultAnimationsSwitch(apActor);
    Actor_HandleItemEquip(apActor, false);
    Actor_ForceUpdateCachedMovementType(apActor);
}
}   // namespace ns_MobilityConditionModified

// @f4 0x140df9e20  game/ai/Actor_ActorValueOwner.cpp:1163
namespace ns_PerceptionConditionModified {
class ActorValueInfo;
class PlayerCharacter;

// src: PC_PDB_2019 (ACTOR_VALUE_MODIFIER)
enum ACTOR_VALUE_MODIFIER
{
    ACTOR_VALUE_MODIFIER_PERMANENT = 0,
    ACTOR_VALUE_MODIFIER_TEMPORARY = 1,
    ACTOR_VALUE_MODIFIER_DAMAGE = 2
};


// src: PC_PDB_2019 (ActorValue, reduced: the actor value used here)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    char unk00[0x170];
    ActorValueInfo* Perception;             // 170
};

// src: PC_PDB_2019 (ActorValueOwner)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo);
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo);
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo& arInfo, float afValue);
    virtual float GetModifier(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo& arInfo);
    virtual void RestoreActorValue(const ActorValueInfo& arInfo, float afValue);
};

// src: PC_PDB_2019 (Actor, reduced: the ActorValueOwner base at 0x58)
class Actor
{
public:
    char unk00[0x58];
    ActorValueOwner kAVOwner;               // 58
};

// src: PC_PDB_2019 (PlayerCharacter, reduced)
class PlayerCharacter : public Actor
{
public:
    void UpdateConcussionIMod(bool abEnable);
};

// The player character singleton.
extern PlayerCharacter* TESObjectREFR_pPlayerRefr;

namespace
{
    // src: PC_PDB_2019 0x140df9e20 (Game/AI/Actor_ActorValueOwner.cpp)
    // When the head is crippled or healed, damages perception down to nothing or restores what was taken, and updates
    // the player's concussion image space.
    void PerceptionConditionModified(Actor* apActor, bool abCrippleStatusChanged, float afNewValue)
    {
        if (abCrippleStatusChanged && apActor)
        {
            if (afNewValue > 0.0f)
            {
                const ActorValueInfo& kDamaged = *ActorValue::QInstance().Perception;
                const ActorValueInfo& kRestored = *ActorValue::QInstance().Perception;
                apActor->kAVOwner.RestoreActorValue(kRestored,
                    apActor->kAVOwner.GetModifier(ACTOR_VALUE_MODIFIER_DAMAGE, kDamaged) * -1.0f);
                if (apActor == TESObjectREFR_pPlayerRefr)
                    static_cast<PlayerCharacter*>(apActor)->UpdateConcussionIMod(false);
            }
            else
            {
                const ActorValueInfo& kPermanent = *ActorValue::QInstance().Perception;
                const ActorValueInfo& kDamaged = *ActorValue::QInstance().Perception;
                apActor->kAVOwner.ModActorValue(ACTOR_VALUE_MODIFIER_DAMAGE, kDamaged,
                    -apActor->kAVOwner.GetPermanentActorValue(kPermanent));
                if (apActor == TESObjectREFR_pPlayerRefr)
                    static_cast<PlayerCharacter*>(apActor)->UpdateConcussionIMod(true);
            }
        }
    }
}
}   // namespace ns_PerceptionConditionModified

// @f4 0x140df9f30  game/ai/Actor_ActorValueOwner.cpp:1207
namespace ns_BrainConditionModified {

struct ActorValue
{
    uint8_t unk00[0x10];
    void* pAGGRESSION;
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

struct Actor
{
    virtual void Slot00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void SetBaseActorValue(void* owner, float value);
};

struct SinkOwner
{
    uint8_t unk00[0x58];
    Actor sink;

    int Actor_GetActorBaseAggression();
    void BrainConditionModified(bool enabled, float amount);
};

void SinkOwner::BrainConditionModified(bool abCrippleStatusChanged, float afNewValue)
{
    if (abCrippleStatusChanged)
    {
        if (afNewValue > 0.0f)
        {
            void* owner = BSTSingletonImplicit_ActorValue_QInstance()->pAGGRESSION;
            sink.SetBaseActorValue(owner, static_cast<float>(Actor_GetActorBaseAggression()));
        }
        else
        {
            void* owner = BSTSingletonImplicit_ActorValue_QInstance()->pAGGRESSION;
            sink.SetBaseActorValue(owner, 3.0f);
        }
    }
}
}   // namespace ns_BrainConditionModified

// @f4 0x140df9fe0  game/ai/Actor_ActorValueOwner.cpp:1563
namespace ns_Actor_ActorValueOwner_lambda_8e475e2e_operator_call {
// Lambda body from Game/AI/Actor_ActorValueOwner.cpp (src: PC_PDB_2019 source file): restores one actor value by its
// restore rate times the elapsed time, skipping values flagged as not restored (ActorValueInfo::uFlags bit 28).
// The lambda's own name is not in the symbol map.

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

class ActorValueInfo
{
public:
    bool GetNoRestore() const { return (uFlags >> 28) & 1; }

    char pad000[0x16c];
    unsigned int uFlags;    // 16c
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo);
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo);
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arInfo, float afDelta);
    virtual void ModActorValue(int aeModifier, const ActorValueInfo& arInfo, float afDelta);
    virtual float GetModifier(int aeModifier, const ActorValueInfo& arInfo);
    virtual void RestoreActorValue(const ActorValueInfo& arInfo, float afAmount);   // 40
};

class Actor
{
public:
    float GetRestoreActorValueRate(const ActorValueInfo& arInfo);

    char pad000[0x58];
    ActorValueOwner kActorValueOwner;   // 58
};

struct RestoreActorValuesFunctor
{
    BSContainer::ForEachResult Actor_ActorValueOwner_lambda_8e475e2e_operator_call(const ActorValueInfo& arInfo);

    Actor* __this;          // 00
    float* afSecondsElapsed;     // 08
};

BSContainer::ForEachResult RestoreActorValuesFunctor::Actor_ActorValueOwner_lambda_8e475e2e_operator_call(const ActorValueInfo& arInfo)
{
    if (!arInfo.GetNoRestore())
    {
        Actor* pOwner = __this;
        float fTimeDelta = *afSecondsElapsed;
        float fRate = pOwner->GetRestoreActorValueRate(arInfo);
        if (fRate > 0.0f)
            pOwner->kActorValueOwner.RestoreActorValue(arInfo, fRate * fTimeDelta);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_8e475e2e_operator_call

// @f4 0x140dfa070  game/ai/Actor_ActorValueOwner.cpp:1925
namespace ns_Actor_ActorValueOwner_lambda_41b1ae8c_operator_call {
struct Node
{
    Node* unknown000;
};

void Actor_ResetDamagePerSecond(void* object, void* target);

int Actor_ActorValueOwner_lambda_41b1ae8c_operator_call(Node* object, void* arActor)
{
    Actor_ResetDamagePerSecond(arActor, object->unknown000->unknown000);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_41b1ae8c_operator_call

// @f4 0x140dfa0b0  game/ai/Actor_ActorValueOwner.cpp:2027
namespace ns_Actor_ActorValueOwner_lambda_14b1c3db_operator_call {
struct ActorValueInfo { char pad00[0x16c]; unsigned int uFlags; };   // the members used here
struct lambda_14b1c3db { Actor* __this; };   // the members used here

uint64_t ActorValueStorage_RemoveBaseActorValue(uint64_t, ActorValueInfo*);
uint64_t CachedValues_SetActorValueDirty(CachedValues*, ActorValueInfo*);
uint64_t CachedValues_SetPermanentActorValueDirty(CachedValues*, ActorValueInfo*);

uint32_t Actor_ActorValueOwner_lambda_14b1c3db_operator_call(lambda_14b1c3db* self, ActorValueInfo* arInfo)
{
    const uint32_t value101 = arInfo->uFlags;
    if (!((static_cast<uint8_t>((value101 >> 15)) & 1) == 0)) {
        Actor* value291 = self->__this;
        AIProcess* value321 = value291->pCurrentProcess;
        if (!(value321 == 0)) {
            CachedValues* value441 = value321->pCachedValues;
            if (!(value441 == 0)) {
                CachedValues_SetActorValueDirty(value441, arInfo);
                Actor* value611 = self->__this;
                AIProcess* value671 = value611->pCurrentProcess;
                CachedValues* value741 = value671->pCachedValues;
                CachedValues_SetPermanentActorValueDirty(value741, arInfo);
            }
        }
        Actor* value831 = self->__this;
        ActorValueStorage_RemoveBaseActorValue((reinterpret_cast<uint64_t>(&value831->AVStorage)), arInfo);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_14b1c3db_operator_call

// @f4 0x140dfa140  game/ai/Actor_ActorValueOwner.cpp:2055
namespace ns_Actor_ActorValueOwner_lambda_2af2606a_operator_call {
struct ActorValueInfo { char pad00[0x16c]; unsigned int uFlags; };   // the members used here
struct lambda_2af2606a { Actor* __this; };   // the members used here

uint64_t ActorValueStorage_RemoveBaseActorValue(uint64_t);
uint64_t CachedValues_SetPermanentActorValueDirty(CachedValues*, ActorValueInfo*);
uint64_t CachedValues_SetActorValueDirty(CachedValues*, ActorValueInfo*);

uint32_t Actor_ActorValueOwner_lambda_2af2606a_operator_call(lambda_2af2606a* self, ActorValueInfo* arInfo)
{
    Actor* value131 = self->__this;
    ActorValueStorage_RemoveBaseActorValue((reinterpret_cast<uint64_t>(value131) + 0x338));
    Actor* value311 = self->__this;
    AIProcess* value341 = value311->pCurrentProcess;
    if (!(value341 == 0)) {
        CachedValues* value461 = value341->pCachedValues;
        if (!(value461 == 0)) {
            const uint32_t value551 = arInfo->uFlags;
            if (!((static_cast<uint8_t>((value551 >> 4)) & 1) == 0)) {
                CachedValues_SetActorValueDirty(value461, arInfo);
            }
            const uint32_t value761 = arInfo->uFlags;
            if (!((static_cast<uint8_t>((value761 >> 5)) & 1) == 0)) {
                AIProcess* value891 = value311->pCurrentProcess;
                CachedValues* value991 = value891->pCachedValues;
                CachedValues_SetPermanentActorValueDirty(value991, arInfo);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_2af2606a_operator_call

// @f4 0x140dfa260  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool Actor_ActorValueOwner_lambda_af428bcd_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* appObject)
{
	if (appObject->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, appObject->pEntry, *apValue);
	return false;
}

// @f4 0x140dfa2e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Actor_ActorValueOwner_lambda_22a3eb46_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool Actor_ActorValueOwner_lambda_22a3eb46_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_22a3eb46_operator_call

// @f4 0x140dfa360  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Actor_ActorValueOwner_lambda_789c3fc2_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool Actor_ActorValueOwner_lambda_789c3fc2_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_789c3fc2_operator_call

// @f4 0x140dfa3f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Actor_ActorValueOwner_lambda_33fb3024_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Actor_ActorValueOwner_lambda_33fb3024_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_33fb3024_operator_call

// @f4 0x140dfa440  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Actor_ActorValueOwner_lambda_33fb3024_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Actor_ActorValueOwner_lambda_33fb3024_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_33fb3024_helper_func_cdecl

// @f4 0x140dfa4c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Actor_ActorValueOwner_lambda_297fc744_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool Actor_ActorValueOwner_lambda_297fc744_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_297fc744_operator_call

// @f4 0x140dfa4e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Actor_ActorValueOwner_lambda_297fc744_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool Actor_ActorValueOwner_lambda_297fc744_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_297fc744_helper_func_cdecl

// @f4 0x140dfa530  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Actor_ActorValueOwner_lambda_3d4dee58_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Actor_ActorValueOwner_lambda_3d4dee58_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_3d4dee58_operator_call

// @f4 0x140dfa580  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Actor_ActorValueOwner_lambda_3d4dee58_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140dfa650  game/ai/AIProcess.h:1441
namespace ns_Actor_ActorValueOwner_lambda_178637ea_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int Actor_ActorValueOwner_lambda_178637ea_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_178637ea_operator_call

// @f4 0x140dfa690  game/ai/AIProcess.h:1453
namespace ns_Actor_ActorValueOwner_lambda_e63b9c32_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int Actor_ActorValueOwner_lambda_e63b9c32_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_e63b9c32_operator_call

// @f4 0x140dfa6d0  shared/ai/ActorValue.h:345
namespace ns_Actor_ActorValueOwner_lambda_3523f550_operator_call {
struct Target
{
    uint8_t unk00[0x16c];
    uint32_t flags;
    uint32_t type;
    bool Bit1() const { return ((flags >> 1) & 1) != 0; }
    bool Bit28() const { return ((flags >> 0x1c) & 1) != 0; }
};

struct Actor
{
    virtual void unk00() {}
    virtual void GetFormComponentType() {}
    virtual void InitializeDataComponent() {}
    virtual void ClearDataComponent() {}
    virtual void InitComponent() {}
    virtual void unk28() {}
    virtual void unk30() {}
    virtual void InitializeData() {}
    virtual void ClearData(Target* target, float amount) {}
};

struct Object
{
    uint8_t unk00[0x58];
    Actor dispatcher;
};

struct FloatValue
{
    float value;
};

struct Node
{
    Object* __this;
    FloatValue* afSecondsElapsed;
};

struct TypeInfo
{
    uint32_t typeId;
};

struct Context
{
    TypeInfo* aeType;
    Node* arFunctor;
};

extern float Actor_GetRestoreActorValueRate(Object* object, Target* target);

// src: PC_PDB_2019 0x140dfa6d0
int Actor_ActorValueOwner_lambda_3523f550_operator_call(Context* context, Target* apForm)
{
    Context* savedContext = context;
    if (apForm != 0) {
        uint32_t typeId = context->aeType->typeId;
        if (typeId == 10 || apForm->type == typeId) {
            if (!apForm->Bit1()) {
                Node* node = savedContext->arFunctor;
                if (!apForm->Bit28()) {
                    float factor = node->afSecondsElapsed->value;
                    Object* object = node->__this;
                    float amount = Actor_GetRestoreActorValueRate(object, apForm);
                    if (amount > 0.0f) {
                        Actor* dispatcher = &object->dispatcher;
                        dispatcher->ClearData(apForm, amount * factor);
                    }
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_3523f550_operator_call

// @f4 0x140dfa780  game/ai/ProcessLists.h:437
namespace ns_Actor_ActorValueOwner_lambda_9e2b9b08_operator_call {
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void* self, void** out);
extern "C" void Actor_ResetDamagePerSecond(void* self, void* arg);

struct Cls {
    void*** arFunctor;
};

extern "C" uint32_t Actor_ActorValueOwner_lambda_9e2b9b08_operator_call(Cls* self, void* ahActor)
{
    void* spactor = nullptr;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ahActor, &spactor);
    void* ptr = spactor;
    if (ptr != nullptr) {
        void** vtbl = *self->arFunctor;
        void* method = *vtbl;
        Actor_ResetDamagePerSecond(ptr, method);
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        reinterpret_cast<BSHandleRefObject*>(rc)->DecRefCount();
    }
    return true;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_9e2b9b08_operator_call

// @f4 0x140dfa820  shared/ai/ActorValue.h:345
namespace ns_Actor_ActorValueOwner_lambda_2a9eff19_operator_call {
struct Actor {
    __forceinline bool IsDead() const {
        return ((flags >> 1) & 1) != 0;
    }
    __forceinline bool IsTracked() const {
        return ((flags >> 15) & 1) != 0;
    }
    uint8_t unk000[0x16c];
    uint32_t flags;
    uint32_t type;
};

struct AIProcess {
    uint8_t unk00[0x58];
    void* pCachedValues;
};

void CachedValues_SetActorValueDirty(void* target, Actor* actor);
void CachedValues_SetPermanentActorValueDirty(void* target, Actor* actor);

struct Tracker {
    void ActorValueStorage_RemoveBaseActorValue(Actor* actor);
};

struct Manager {
    uint8_t unk000[0x300];
    AIProcess* pCurrentProcess;
    uint8_t unk308[0x30];
    Tracker tracker;
};

struct ManagerRef {
    Manager* __this;
};

struct Handler {
    uint32_t Actor_ActorValueOwner_lambda_2a9eff19_operator_call(Actor* actor);

    uint32_t* aeType;
    ManagerRef* arFunctor;
};

// Registers actor with the manager when it matches.
uint32_t Handler::Actor_ActorValueOwner_lambda_2a9eff19_operator_call(Actor* apForm) {
    if (apForm) {
        uint32_t wanted = *aeType;
        if (wanted == 10 || apForm->type == wanted) {
            if (!apForm->IsDead()) {
                ManagerRef* owner = arFunctor;
                if (apForm->IsTracked()) {
                AIProcess* middle = owner->__this->pCurrentProcess;
                if (middle && middle->pCachedValues) {
                    CachedValues_SetActorValueDirty(middle->pCachedValues, apForm);
                    CachedValues_SetPermanentActorValueDirty(owner->__this->pCurrentProcess->pCachedValues, apForm);
                }
                owner->__this->tracker.ActorValueStorage_RemoveBaseActorValue(apForm);
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_2a9eff19_operator_call

// @f4 0x140dfa980  game/ai/AIProcess.h:1441
namespace ns_Actor_ActorValueOwner_lambda_98bcd23a_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t Actor_ActorValueOwner_lambda_98bcd23a_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_Actor_ActorValueOwner_lambda_98bcd23a_operator_call

// @f4 0x140dfae90  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_DragonSoulGained_Event_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex,
    const ArrayEqualFunctor<BSTEventSink<DragonSoulGained::Event>*,BSTEventSink<DragonSoulGained::Event>*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x140dfaee0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_DragonSoulGained_Event {
struct BSTArray_BSTEventSink_DragonSoulGained_Event__ptr {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_DragonSoulGained_Event(BSTArray_BSTEventSink_DragonSoulGained_Event__ptr* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_DragonSoulGained_Event

// @f4 0x140dfaf30  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_9e2b9b08 {

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t& handle, NiPointer<TESObjectREFR>& out);
void Actor_ResetDamagePerSecond(TESObjectREFR* ref, void* target);

struct TargetHolder
{
    void* target;
};

struct ResetFunctor
{
    TargetHolder** arFunctor;
};

struct HandleArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t* begin()
    {
        uint32_t* first = 0;
        if (size)
            first = static_cast<uint32_t*>(data);
        return first;
    }

    uint32_t* end()
    {
        return size == 0 ? 0 : static_cast<uint32_t*>(data) + size;
    }

    int BSTArray_ForEach_lambda_9e2b9b08(ResetFunctor& functor);
};

int HandleArray::BSTArray_ForEach_lambda_9e2b9b08(ResetFunctor& functor)
{
    for (uint32_t handle : *this)
    {
        NiPointer<TESObjectREFR> ref;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, ref);
        TESObjectREFR* refr = ref.m_pObject;
        if (refr)
        {
            Actor_ResetDamagePerSecond(refr, (*functor.arFunctor)->target);
            refr->DecRefCount();
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_9e2b9b08

// @f4 0x140dfaff0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_f6fdfcdd {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_eaa6391d_lambda_ebdcf8e3(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_f6fdfcdd(PointerList* list, MatchContext* functor) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_eaa6391d_lambda_ebdcf8e3(element, functor->first, functor->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_f6fdfcdd

// @f4 0x140dfb070  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_HoldWardSpellsActiveEffectVisitor {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}


// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

class ActorValueInfo;

// src: PC_PDB_2019 (class name).  Reasoned field: the effect archetype.
class EffectSetting {
public:
    enum EffectArchetype {
        kArchetype_AccumulateMagnitude = 0x20
    };

    uint8_t unk00[0xd0];
    EffectArchetype eArchetype;
};

// src: PC_PDB_2019 (class and member names).  Reasoned field.
class ActiveEffect {
public:
    EffectSetting* QEffectSetting() const;

    uint8_t unk00[0x98];
    ActorValueInfo* pModifiedActorValue;
};

// src: PC_PDB_2019 (class and member names)
class AccumulatingValueModifierEffect : public ActiveEffect {
public:
    void BeginHold();
};

// src: PC_PDB_2019 (class name).  Reasoned field.
class ActorValue {
public:
    uint8_t unk00[0x270];
    ActorValueInfo* pWardPower;
};


// src: PC_PDB_2019 (class names)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != nullptr; }

    T* pPtr;
};

// Starts holding every ward spell.  src: PC_PDB_2019 (class name)
class HoldWardSpellsActiveEffectVisitor {
public:
    BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect)
    {
        if (arspEffect && arspEffect->QEffectSetting()->eArchetype == EffectSetting::kArchetype_AccumulateMagnitude) {
            AccumulatingValueModifierEffect* pEffect = static_cast<AccumulatingValueModifierEffect*>(arspEffect.get());
            if (pEffect->pModifiedActorValue == BSTSingletonImplicit<ActorValue>::QInstance().pWardPower) {
                pEffect->BeginHold();
            }
        }
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x140dfb070
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach(HoldWardSpellsActiveEffectVisitor&);
}   // namespace ns_BSTArray_ForEach_HoldWardSpellsActiveEffectVisitor

// @f4 0x140dfb100  game/magic/MagicTarget.h:62
namespace ns_ActiveEffectList_ForEach_HoldWardSpellsActiveEffectVisitor {
class TESObjectREFR;

void BSTArray_ForEach_HoldWardSpellsActiveEffectVisitor(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_HoldWardSpellsActiveEffectVisitor();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_HoldWardSpellsActiveEffectVisitor()
{
    unk18++;
    BSTArray_ForEach_HoldWardSpellsActiveEffectVisitor(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_HoldWardSpellsActiveEffectVisitor

// @f4 0x140dfb120  game/magic/MagicTarget.h:258
namespace ns_MagicTarget_ForEachActiveEffect_HoldWardSpellsActiveEffectVisitor {
// A node with a nesting counter at +0x18.  src: reasoned name
struct ActiveEffectList {
    char unknown000[0x18];
    uint8_t ucIterating;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual ActiveEffectList* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_HoldWardSpellsActiveEffectVisitor(ActiveEffectList* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (ActiveEffectList* plist = Get()) {
        ++plist->ucIterating;
        BSTArray_ForEach_HoldWardSpellsActiveEffectVisitor(plist, arFunc);
        --plist->ucIterating;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_HoldWardSpellsActiveEffectVisitor

// @f4 0x140dfb160  shared/ai/ActorValue.h:330
namespace ns_ActorValue_ForEachActorValue_lambda_14b1c3db {
struct ActorValueInfo {
    uint8_t unk000[0x16c];
    uint32_t uFlags;
    int32_t eAVType;
};
typedef ActorValueInfo AVI;

struct ArrayIter {
    AVI** ptr;
    AVI* operator*() const { return *ptr; }
    void operator++() { ++ptr; }
    bool operator!=(const ArrayIter& o) const { return ptr != o.ptr; }
};

struct BSTArray_ActorValueInfo_ptr {
    AVI** pBuffer;
    uint64_t capacity;
    uint32_t iSize;
    ArrayIter begin() { AVI** first = 0; if (iSize) first = pBuffer; ArrayIter r = { first }; return r; }
    ArrayIter end() { AVI** last; if (!iSize) last = 0; else last = pBuffer + iSize; ArrayIter r = { last }; return r; }
};

struct AIProcess { uint8_t unk000[0x58]; void* pCachedValues; };
struct Storage { uint32_t unk; };
struct Actor {
    uint8_t unk000[0x300];
    AIProcess* pCurrentProcess;
    uint8_t unk308[0x30];
    uint32_t unk338;
};
struct Owner { Actor* __this; };

struct ActorValue {
    uint8_t unk000[0x438];
    BSTArray_ActorValueInfo_ptr ConditionActorValuesA;
};
struct GlobalConfig {
    uint8_t unk000[0x998];
    BSTArray_ActorValueInfo_ptr all;
};

extern GlobalConfig* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();
int Actor_ActorValueOwner_lambda_14b1c3db_operator_call(Owner* owner, AVI* item);
void CachedValues_SetActorValueDirty(void* sink, AVI* item);
void CachedValues_SetPermanentActorValueDirty(void* sink, AVI* item);
void ActorValueStorage_RemoveBaseActorValue(uint32_t* field, AVI* item);

void ActorValue_ForEachActorValue_lambda_14b1c3db(Owner* arFunctor, int aeType)
{
    if (aeType == 5) {
        ActorValue* av = BSTSingletonImplicit_ActorValue_QInstance();
        for (AVI* info : av->ConditionActorValuesA) {
            if (!info)
                continue;
            if (!Actor_ActorValueOwner_lambda_14b1c3db_operator_call(arFunctor, info))
                return;
        }
        return;
    }
    GlobalConfig* cfg = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    for (AVI* info : cfg->all) {
        if (!info)
            continue;
        if (aeType == 10 || info->eAVType == aeType) {
            uint32_t flags = info->uFlags;
            if (!((uint8_t)(flags >> 1) & 1) && ((uint8_t)(flags >> 15) & 1)) {
                if (arFunctor->__this->pCurrentProcess && arFunctor->__this->pCurrentProcess->pCachedValues) {
                    CachedValues_SetActorValueDirty(arFunctor->__this->pCurrentProcess->pCachedValues, info);
                    CachedValues_SetPermanentActorValueDirty(arFunctor->__this->pCurrentProcess->pCachedValues, info);
                }
                ActorValueStorage_RemoveBaseActorValue(&arFunctor->__this->unk338, info);
            }
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_14b1c3db

// @f4 0x140dfb2a0  shared/ai/ActorValue.h:330
namespace ns_ActorValue_ForEachActorValue_lambda_2af2606a {
// addr: 0x140bb2c10
// src: public symbol name, PC_PDB_2019 0x140bb2c10
// ActorValue::ForEachActorValue<lambda>(arFunctor, aeType)

struct ActorValueInfo
{
    char pad000[0x16c];
    unsigned int uFlags;
    int eAVType;
};

struct AVInfoArray
{
    ActorValueInfo** data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;
};

struct LocalActorValue
{
    char pad000[0x438];
    AVInfoArray avList;
};

struct ActorValueOwnerList
{
    char pad000[0x998];
    AVInfoArray avList;
};

struct Lambda;

// BSTSingletonImplicit<ActorValue>::QInstance
LocalActorValue& BSTSingletonImplicit_ActorValue_QInstance();
// lambda operator()
int Actor_ActorValueOwner_lambda_2af2606a_operator_call(const Lambda* functor, ActorValueInfo* info);
extern ActorValueOwnerList* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

void ActorValue_ForEachActorValue_lambda_2af2606a(const Lambda& arFunctor, int aeType)
{
    if (aeType == 5)
    {
        AVInfoArray& arr = BSTSingletonImplicit_ActorValue_QInstance().avList;
        ActorValueInfo** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo* info = *it;
            if (info)
            {
                if (!Actor_ActorValueOwner_lambda_2af2606a_operator_call(&arFunctor, info))
                    return;
            }
        }
    }
    else
    {
        AVInfoArray& arr = BSTSingletonSDMBase_pinstanceS_TESDataHandler->avList;
        ActorValueInfo** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo* info = *it;
            if (info && (aeType == 10 || info->eAVType == aeType) && !(bool)((info->uFlags >> 1) & 1))
            {
                if (!Actor_ActorValueOwner_lambda_2af2606a_operator_call(&arFunctor, info))
                    return;
            }
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_2af2606a

// @f4 0x140dfb380  shared/ai/ActorValue.h:330
namespace ns_ActorValue_ForEachActorValue_lambda_8e475e2e {
class ActorValueInfo;


// src: reasoned from the actor-value and form array layouts
template <class T>
struct FormArray : BSTArrayHeapAllocator, BSTArrayBase
{
    const T* begin() const { return size == 0 ? 0 : static_cast<const T*>(data); }
    const T* end() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }
};

// src: PC_PDB_2019 (class and singleton fields)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    enum AVType
    {
        CONDITION = 5,
        kAll = 10
    };

    template <class Functor>
    static void ForEachActorValue(const Functor& arFunctor, AVType aeType);

    ActorValueInfo* pABSORB_CHANCE;
    ActorValueInfo* pACTION_POINTS;
    ActorValueInfo* pAGGRESSION;
    ActorValueInfo* pAGILITY;
    ActorValueInfo* pAIM_STABILITY;
    ActorValueInfo* pALCHEMY;
    ActorValueInfo* pANIMATION_MULT;
    ActorValueInfo* pARMOR_PERKS;
    ActorValueInfo* pASSISTANCE;
    ActorValueInfo* pATTACK_DAMAGE_MULT;
    ActorValueInfo* pBLINDNESS;
    ActorValueInfo* pBLOCK;
    ActorValueInfo* pBLOODY_MESS;
    ActorValueInfo* pBOW_SPEED_BONUS;
    ActorValueInfo* pBOW_STAGGER_BONUS;
    ActorValueInfo* pBRAIN_CONDITION;
    ActorValueInfo* pCARRY_WEIGHT;
    ActorValueInfo* pCHARISMA;
    ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;
    ActorValueInfo* pCONFIDENCE;
    ActorValueInfo* pCRITICAL_CHANCE;
    ActorValueInfo* pDAMAGE_RESISTANCE;
    ActorValueInfo* pDEAFNESS;
    ActorValueInfo* pENCHANTING;
    ActorValueInfo* pENDURANCE;
    ActorValueInfo* pENDURANCE_CONDITION;
    ActorValueInfo* pEXPERIENCE;
    ActorValueInfo* pHEALTH;
    ActorValueInfo* pHEAL_RATE_MULT;
    ActorValueInfo* pIDLE_CHATTER_TIME_MIN;
    ActorValueInfo* pIDLE_CHATTER_TIME_MAX;
    ActorValueInfo* pIGNORE_CRIPPLED_LIMBS;
    ActorValueInfo* pINTELLIGENCE;
    ActorValueInfo* pINVISIBILITY;
    ActorValueInfo* pKARMA;
    ActorValueInfo* pLEFT_ATTACK_CONDITION;
    ActorValueInfo* pLEFT_ITEM_CHARGE;
    ActorValueInfo* pLEFT_MOBILITY_CONDITION;
    ActorValueInfo* pLEFT_WEAPON_SPEED_MULT;
    ActorValueInfo* pLOCKPICKING;
    ActorValueInfo* pLUCK;
    ActorValueInfo* pMASS;
    ActorValueInfo* pMELEE_DAMAGE;
    ActorValueInfo* pMORALITY;
    ActorValueInfo* pMOVEMENT_NOISE_MULT;
    ActorValueInfo* pNIGHT_EYE_BONUS;
    ActorValueInfo* pPERCEPTION;
    ActorValueInfo* pPERCEPTION_CONDITION;
    ActorValueInfo* pPICKPOCKET;
    ActorValueInfo* pPOISON_RESISTANCE;
    ActorValueInfo* pPOWER_ARMOR_BATTERY;
    ActorValueInfo* pPOWER_ARMOR_HEAD_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_TORSO_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_LEG_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_LEG_CONDITION;
    ActorValueInfo* pRAD_HEALTH_MAX;
    ActorValueInfo* pRADS;
    ActorValueInfo* pFATIGUE_AP_MAX;
    ActorValueInfo* pFATIGUE;
    ActorValueInfo* pREFLECT_DAMAGE;
    ActorValueInfo* pRESTORE_CONDITION_RATE;
    ActorValueInfo* pRIGHT_ATTACK_CONDITION;
    ActorValueInfo* pRIGHT_ITEM_CHARGE;
    ActorValueInfo* pRIGHT_MOBILITY_CONDITION;
    ActorValueInfo* pROTATION_SPEED_CONDITION;
    ActorValueInfo* pSHIELD_PERKS;
    ActorValueInfo* pSHOUT_RECOVERY_MULT;
    ActorValueInfo* pSNEAK;
    ActorValueInfo* pSPEECHCRAFT;
    ActorValueInfo* pSPEED_MULT;
    ActorValueInfo* pSTAMINA;
    ActorValueInfo* pSTRENGTH;
    ActorValueInfo* pSUSPICIOUS;
    ActorValueInfo* pTELEKINESIS;
    ActorValueInfo* pUNARMED_DAMAGE;
    ActorValueInfo* pVANS_PERK;
    ActorValueInfo* pWARD_POWER;
    ActorValueInfo* pWAITING_FOR_PLAYER;
    ActorValueInfo* pWATER_BREATHING;
    ActorValueInfo* pWATER_WALKING;
    ActorValueInfo* pWEAPON_SPEED_MULT;
    ActorValueInfo* pWEAP_RELOAD_SPEED_MULT;
    ActorValueInfo* pRESTORE_HEALTH_RATE;
    ActorValueInfo* pRESTORE_AP_RATE;
    ActorValueInfo* pAP_RATE_MULT;
    ActorValueInfo* pRESTORE_RADS_RATE;
    ActorValueInfo* pRADS_RATE_MULT;
    ActorValueInfo* pRESTORE_FATIGUE_RATE;
    ActorValueInfo* pFATIGUE_RATE_MULT;
    ActorValueInfo* pCONDITION_RATE_MULT;
    ActorValueInfo* pFIRE_RESISTANCE;
    ActorValueInfo* pELECTRICAL_RESISTANCE;
    ActorValueInfo* pFROST_RESISTANCE;
    ActorValueInfo* pMAGIC_RESISTANCE;
    ActorValueInfo* pRAD_INGESTION_RESISTANCE;
    ActorValueInfo* pRAD_EXPOSURE_RESISTANCE;
    ActorValueInfo* pENERGY;
    ActorValueInfo* pENERGY_RESISTANCE;
    ActorValueInfo* pPARALYSIS;
    ActorValueInfo* pATTACK_CONDITION_ALT1;
    ActorValueInfo* pATTACK_CONDITION_ALT2;
    ActorValueInfo* pATTACK_CONDITION_ALT3;
    ActorValueInfo* pPOWER_GENERATED;
    ActorValueInfo* pPOWER_RADIATION;
    ActorValueInfo* pPOWER_REQUIRED;
    ActorValueInfo* pRESOURCE_FOOD;
    ActorValueInfo* pRESOURCE_WATER;
    ActorValueInfo* pRESOURCE_SAFETY;
    ActorValueInfo* pRESOURCE_BED;
    ActorValueInfo* pRESOURCE_HAPPINESS;
    ActorValueInfo* pRESOURCE_ARTILLERY;
    ActorValueInfo* pWORKSHOP_ITEM_OVERLAP;
    ActorValueInfo* pWORKSHOP_ITEM_CLAMP_DIRECTION;
    ActorValueInfo* pWORKSHOP_ITEM_Z_OFFSET;
    ActorValueInfo* pWORKSHOP_PLAYER_OWNED;
    ActorValueInfo* pWORKSHOP_ACTOR_WOUNDED;
    ActorValueInfo* pWORKSHOP_STACKABLE_ITEM;
    ActorValueInfo* pWORKSHOP_SNAP_POINT_RADIUS;
    uint64_t pWORKSHOP_ANYTHING_IS_GROUND;
    uint64_t pWORKSHOP_MAX_TRIANGLES;
    uint64_t pWORKSHOP_MAX_DRAWS;
    uint64_t pWORKSHOP_CURRENT_TRIANGLES;
    uint64_t pWORKSHOP_CURRENT_DRAWS;
    uint64_t pWORKSHOP_IGNORE_SIMPLE_INTERSECTIONS;
    uint64_t pWORKSHOP_ALLOW_UNSUPPORTED_STACKING;
    uint64_t pWORKSHOP_SNAP_TRANSMITS_POWER;
    uint64_t pWORKSHOP_POWER_CONNECTION;
    uint64_t pLOGIC_OPERATION;
    uint64_t pLOGIC_OUTPUT;
    uint64_t pIGNORE_PLAYER_WHILE_FRENZIED;
    uint64_t kHardcodedActorValuesA_pBuffer;
    uint64_t unk428;
    uint64_t unk430;
    FormArray<ActorValueInfo*> conditionValues;
};



class ActorValueInfo : public TESForm, public TESFullName, public TESDescription
{
    BSFixedString editorID;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t pModifiedCallback__Impl;
    uint64_t cFormEditorID_pString;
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
    uint64_t pDerivationFunction__Impl;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t strAbbreviation_StringData_pData;
    uint32_t iOldActorValue;

public:
    enum FlagBit { kSkipTypeScanBit = 1, kNoRestoreBit = 28 };

    uint32_t uFlags;
    ActorValue::AVType eAVType;
};

// src: RTTI (owner interface) and PC_PDB_2019 (RestoreActorValue)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
    virtual float GetBaseActorValue(const ActorValueInfo&) const;
    virtual void SetBaseActorValue(const ActorValueInfo&, float);
    virtual void SetActorValue(const ActorValueInfo&, float);
    virtual void ActorValueOperation6();
    virtual void ActorValueOperation7();
    virtual void RestoreActorValue(const ActorValueInfo&, float);
};



struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }



class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner
{};

// src: PC_PDB_2019 (restore rate accessor)
class Actor : public TESObjectREFR
{
public:
    float GetRestoreActorValueRate(const ActorValueInfo&);
};

// src: reasoned from TESDataHandler's form arrays and the actor-value form ID
class TESDataHandler
{
    uint64_t unk00;
    uint64_t pSinksA_pBuffer;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t pObjectList;

public:
    enum { kActorValueInfo = 0x62, kFormTypeCount = 0xA2 };
    FormArray<TESForm*> forms[kFormTypeCount];
};

extern "C" TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// src: PC_PDB_2019 0x140dfb380
class lambda_8e475e2eb9a25bc1d065771c1bee637f
{
public:
    Actor* __this;
    const float* afSecondsElapsed;
};

// src: PC_PDB_2019 0x140dfb380
template <>
void ActorValue::ForEachActorValue(const lambda_8e475e2eb9a25bc1d065771c1bee637f& arFunctor,
                                  ActorValue::AVType aeType)
{
    if (aeType == CONDITION) {
        const auto& values = QInstance().conditionValues;
        for (const ActorValueInfo* info : values) {
            if (info) {
                const auto flags = info->uFlags;
                const auto restoreFlag = static_cast<uint8_t>(flags >> ActorValueInfo::kNoRestoreBit);
                if (!(restoreFlag & 1)) {
                    Actor* actor = arFunctor.__this;
                    const __m128 elapsed = _mm_load_ss(arFunctor.afSecondsElapsed);
                    const __m128 rate = _mm_set1_ps(actor->GetRestoreActorValueRate(*info));
                    if (_mm_cvtss_f32(rate) > 0.0f) {
                        const float amount = _mm_cvtss_f32(_mm_mul_ss(elapsed, rate));
                        actor->RestoreActorValue(*info, amount);
                    }
                }
            }
        }
        return;
    }

    const auto& forms = BSTSingletonSDMBase_pinstanceS_TESDataHandler->forms[TESDataHandler::kActorValueInfo];
    for (const TESForm* form : forms) {
        const auto* info = static_cast<const ActorValueInfo*>(form);
        if (info && (aeType == kAll || info->eAVType == aeType)) {
            const auto flags = info->uFlags;
            const auto typeFlag = static_cast<uint8_t>(flags >> ActorValueInfo::kSkipTypeScanBit);
            if (!(typeFlag & 1)) {
                const auto restoreFlag = static_cast<uint8_t>(flags >> ActorValueInfo::kNoRestoreBit);
                if (!(restoreFlag & 1)) {
                    Actor* actor = arFunctor.__this;
                    const float elapsed = _mm_cvtss_f32(_mm_load_ss(arFunctor.afSecondsElapsed));
                    float rate = actor->GetRestoreActorValueRate(*info);
                    if (rate > 0.0f) {
                        rate *= elapsed;
                        actor->RestoreActorValue(*info, rate);
                    }
                }
            }
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_8e475e2e

// @f4 0x140dfb5f0  shared/animation/IAnimationGraphManagerHolder.h:110
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_c2498440 {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_c2498440: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2498440, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    volatile long uiRefCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2498440(BSAnimationGraphManager* a_result, void* a_arg);

class IAnimationGraphManagerHolder {
public:
    virtual void Unk00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(BSAnimationGraphManager** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_c2498440(void* a_arg);
};

void IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_c2498440(void* arFunctor)
{
    BSAnimationGraphManager* spmanager = 0;
    if (GetAnimationGraphManagerImpl(&spmanager)) {
        BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2498440(spmanager, arFunctor);
    }
    BSAnimationGraphManager* held = spmanager;
    if (held && _InterlockedDecrement(&held->uiRefCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_c2498440

// @f4 0x140dfb640  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_eaa6391d_lambda_ebdcf8e3 {
struct BGSEquipSlot;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BGSEquipSlot** begin() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data); }
    BGSEquipSlot** end() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data) + base.size; }
};

struct BGSEquipSlot {
    void* field_00[4];
    ItemArray ParentSlotA;
    uint32_t uiFlags;
    uint32_t field_3c;
    Key* pConditionActorValue;

    bool IsNotFlagged() const { return ((~(uiFlags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_eaa6391d_lambda_ebdcf8e3(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_eaa6391d_lambda_ebdcf8e3(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_eaa6391d_lambda_ebdcf8e3

// @f4 0x140dfb710  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_0a1bb529 {
struct Item {
    uint8_t field_000[0x16c];
    uint32_t flags;
    uint32_t kind;
};

struct ItemList {
    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TESDataHandler {
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t pObjectList;
    ItemList lists[1];
};

struct Query {
    const int* aeType;
    void* arFunctor;
};

int Actor_ActorValueOwner_lambda_2af2606a_operator_call(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void TESDataHandler_ForEachFormOfType_lambda_0a1bb529(TESDataHandler* owner, int aeType, Query* arFunc) {
    for (Item* pform : owner->lists[aeType]) {
        if (pform) {
            int kind = *arFunc->aeType;
            if (kind == 10 || pform->kind == kind) {
                bool disabled = ((pform->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (Actor_ActorValueOwner_lambda_2af2606a_operator_call(arFunc->arFunctor, pform) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_0a1bb529

// @f4 0x140dfb7a0  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_2a9eff19 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int Actor_ActorValueOwner_lambda_2a9eff19_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* pform : list) {
        if (pform != nullptr && Actor_ActorValueOwner_lambda_2a9eff19_operator_call(arFunc, pform) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_2a9eff19

// @f4 0x140dfb810  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_3523f550 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int Actor_ActorValueOwner_lambda_3523f550_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* pform : list) {
        if (pform != nullptr && Actor_ActorValueOwner_lambda_3523f550_operator_call(arFunc, pform) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_3523f550

// @f4 0x140dfb880  game/ai/ProcessLists.h:436
namespace ns_ProcessLists_ForEachHighActor_lambda_41b1ae8c {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x40.  src: reasoned name
struct ProcessLists {
    char unknown000[0x40];
    Member HighActorHandleArray;

    void ProcessLists_ForEachHighActor_lambda_41b1ae8c(Arg* arg);
};

void BSTArray_ForEach_lambda_9e2b9b08(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void ProcessLists::ProcessLists_ForEachHighActor_lambda_41b1ae8c(Arg* arFunctor)
{
    Arg* copy = arFunctor;
    BSTArray_ForEach_lambda_9e2b9b08(&HighActorHandleArray, &copy);
}
}   // namespace ns_ProcessLists_ForEachHighActor_lambda_41b1ae8c

// @f4 0x140dfb8a0  game/ai/Actor.h:2283
namespace ns_Actor_ForEachMagicCaster_InterruptWardSpellsMagicCasterVisitor {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" bool MagicItem_HasActorValueEffect(void* a, void* b);
extern "C" void MagicCaster_InterruptCast(void* self, int flag);

struct Actor {
    uint8_t unk00[0x3c8];
    void* slots[4];
};

extern "C" void Actor_ForEachMagicCaster_InterruptWardSpellsMagicCasterVisitor(Actor* self)
{
    void** slot = self->slots;
    uint64_t count = 4;
    do {
        void* rbx = *slot;
        if (rbx != nullptr) {
            void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x28);
            if (rcx != nullptr) {
                int result = reinterpret_cast<MagicItem*>(rcx)->GetCastingType();
                if (result == 2) {
                    void* rax = BSTSingletonImplicit_ActorValue_QInstance();
                    void* rcx2 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x28);
                    void* rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x270);
                    if (MagicItem_HasActorValueEffect(rcx2, rdx)) {
                        MagicCaster_InterruptCast(rbx, 0);
                    }
                }
            }
        }
        ++slot;
        --count;
    } while (count != 0);
}
}   // namespace ns_Actor_ForEachMagicCaster_InterruptWardSpellsMagicCasterVisitor

// @f4 0x140dfb920  shared/tesforms/character/BGSBodyPartData.h:75
// A body part carries the actor value owner used by the crippling test.
// src: PDB 1.10.155
struct BodyPart
{
    uint8_t pad00[0x100]; // 0x00
    void* actorValue;     // 0x100 Data.pActorValue
};

// The body part data holds the array of parts scanned by the visitor.
// src: PDB 1.10.155
struct BodyPartData
{
    uint8_t pad00[0x58];       // 0x00
    BodyPart* pPartArray[26];       // 0x58 pPartArray
};

// The owner exposes an actor value subobject with a virtual table.
struct ValueOwner
{
    void** vtable; // 0x00
};

// The actor value subobject lives at +0x58 on the captured actor.
struct ActorValueHolder
{
    uint8_t pad00[0x58];   // 0x00
    ValueOwner valueOwner; // 0x58
};

// The visitor keeps a result byte and the actor whose values it reads.
struct CrippledVisitor
{
    uint8_t* bresult;       // 0x00 bresult
    ActorValueHolder* __this; // 0x08 __this
};

// Visits each body part until the visitor asks to stop.
// BGSBodyPartData::ForEachPart<Actor::IsCrippled::lambda>  src: PDB 1.10.155
void BGSBodyPartData_ForEachPart_lambda_2ce5df49(BodyPartData* self, CrippledVisitor* visitor)
{
    bool bcontinue = true;
    unsigned int i = 0;
    BodyPart** part = self->pPartArray;
    do
    {
        if (!bcontinue)
            break;
        if (*part != nullptr)
        {
            void* actorValue = (*part)->actorValue;
            int crippled = actorValue != nullptr &&
                !(((float (*)(ValueOwner*, void*))visitor->__this->valueOwner.vtable[1])(
                    &visitor->__this->valueOwner, actorValue) > 0.0f);
            *visitor->bresult = static_cast<uint8_t>(crippled);
            bcontinue = !*visitor->bresult;
        }
        ++i;
        ++part;
    } while (i < 26);
}

// @f4 0x140dfb9b0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_DragonSoulGained_Event_ArrayEqualFunctor {
struct BSTEventSinkDragonSoulGained_Event;  // BSTEventSink<DragonSoulGained::Event>

// BSTArray<BSTEventSink<DragonSoulGained::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDragonSoulGained_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DragonSoulGained::Event>*, BSTEventSink<DragonSoulGained::Event>*>: tells whether two items are the same.
struct BSTEventSinkDragonSoulGained_EventEqualFunctor {
    bool operator()(const BSTEventSinkDragonSoulGained_Event* a, const BSTEventSinkDragonSoulGained_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkDragonSoulGained_EventPtrArray& arArray, BSTEventSinkDragonSoulGained_Event*& arValue, BSTEventSinkDragonSoulGained_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkDragonSoulGained_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_DragonSoulGained_Event_ArrayEqualFunctor

// @f4 0x140dfba10  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_DragonSoulGained_Event {
struct BSTEventSinkDragonSoulGained_Event;  // BSTEventSink<DragonSoulGained::Event>

// BSTArray<BSTEventSink<DragonSoulGained::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDragonSoulGained_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkDragonSoulGained_EventPtrArray& arArray, BSTEventSinkDragonSoulGained_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDragonSoulGained_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_DragonSoulGained_Event

// @f4 0x140dfba70  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_DragonSoulGained_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_DragonSoulGained_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_DragonSoulGained_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140dfbab0  bscore/bstevent.h:126
namespace ns_BSTEventSource_DragonSoulGained_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_DragonSoulGained_Event {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_DragonSoulGained_Event();
};

// Starts unlocked with empty lists.
BSTEventSource_DragonSoulGained_Event::BSTEventSource_DragonSoulGained_Event() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_DragonSoulGained_Event_ctor

// @f4 0x140dfbb60  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_DragonSoulGained_Event_BSTArrayHeapAllocator_dtor {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTArray_BSTEventSink_DragonSoulGained_Event_BSTArrayHeapAllocator_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_BSTEventSink_DragonSoulGained_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140dfbbc0
namespace ns_BSTEventSource_DragonSoulGained_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTEventSource_DragonSoulGained_Event {
    void* vtable;
    ArrayStorage pSinksA;
    ArrayStorage pPendingRegistersA;
    ArrayStorage pPendingUnregistersA;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_DragonSoulGained_Event_dtor(BSTEventSource_DragonSoulGained_Event* object) {
    {
        ArrayStorage& array = object->pPendingUnregistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pPendingRegistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pSinksA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_DragonSoulGained_Event_dtor

// @f4 0x140dfbcb0  game/ai/Actor_ActorValueOwner.cpp:1806
namespace ns_HoldWardSpellsActiveEffectVisitor_operator_call {
extern "C" layout::EffectSetting* ActiveEffect_QEffectSetting(void* self);
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" void AccumulatingValueModifierEffect_BeginHold(void* self);

extern "C" int HoldWardSpellsActiveEffectVisitor_operator_call(void* a1, layout::BSTSmartPointer_ActiveEffect* arspEffect)
{
    void* p = arspEffect->pPtr;
    if (p != nullptr) {
        layout::EffectSetting* r = ActiveEffect_QEffectSetting(p);
        if (r->data.eArchetype == 0x20) {
            void* peffect = arspEffect->pPtr;
            void* s = BSTSingletonImplicit_ActorValue_QInstance();
            void* t = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(s) + 0x270);
            if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(peffect) + 0x98) == t) {
                AccumulatingValueModifierEffect_BeginHold(peffect);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_HoldWardSpellsActiveEffectVisitor_operator_call

// @f4 0x140dfbd00  game/ai/Actor_ActorValueOwner.cpp:1783
namespace ns_InterruptWardSpellsMagicCasterVisitor_operator_call {
// Dispatch table of the renderable object; the state query occupies slot 0x348.
struct GameObj;

struct GameObjVTable {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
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
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    int (*slot348)(GameObj* self);
};

// The object carries its dispatch table at offset 0.
struct GameObj {
    GameObjVTable* vtable;
};

// Process-wide table returned by the initializer; the lookup key sits at 0x270.
struct ActorValue {
    uint64_t pABSORB_CHANCE;
    uint64_t pACTION_POINTS;
    uint64_t pAGGRESSION;
    uint64_t pAGILITY;
    uint64_t pAIM_STABILITY;
    uint64_t pALCHEMY;
    uint64_t pANIMATION_MULT;
    uint64_t pARMOR_PERKS;
    uint64_t pASSISTANCE;
    uint64_t pATTACK_DAMAGE_MULT;
    uint64_t pBLINDNESS;
    uint64_t pBLOCK;
    uint64_t pBLOODY_MESS;
    uint64_t pBOW_SPEED_BONUS;
    uint64_t pBOW_STAGGER_BONUS;
    uint64_t pBRAIN_CONDITION;
    uint64_t pCARRY_WEIGHT;
    uint64_t pCHARISMA;
    uint64_t pCOMBAT_HEALTH_REGEN_MULT;
    uint64_t pCONFIDENCE;
    uint64_t pCRITICAL_CHANCE;
    uint64_t pDAMAGE_RESISTANCE;
    uint64_t pDEAFNESS;
    uint64_t pENCHANTING;
    uint64_t pENDURANCE;
    uint64_t pENDURANCE_CONDITION;
    uint64_t pEXPERIENCE;
    uint64_t pHEALTH;
    uint64_t pHEAL_RATE_MULT;
    uint64_t pIDLE_CHATTER_TIME_MIN;
    uint64_t pIDLE_CHATTER_TIME_MAX;
    uint64_t pIGNORE_CRIPPLED_LIMBS;
    uint64_t pINTELLIGENCE;
    uint64_t pINVISIBILITY;
    uint64_t pKARMA;
    uint64_t pLEFT_ATTACK_CONDITION;
    uint64_t pLEFT_ITEM_CHARGE;
    uint64_t pLEFT_MOBILITY_CONDITION;
    uint64_t pLEFT_WEAPON_SPEED_MULT;
    uint64_t pLOCKPICKING;
    uint64_t pLUCK;
    uint64_t pMASS;
    uint64_t pMELEE_DAMAGE;
    uint64_t pMORALITY;
    uint64_t pMOVEMENT_NOISE_MULT;
    uint64_t pNIGHT_EYE_BONUS;
    uint64_t pPERCEPTION;
    uint64_t pPERCEPTION_CONDITION;
    uint64_t pPICKPOCKET;
    uint64_t pPOISON_RESISTANCE;
    uint64_t pPOWER_ARMOR_BATTERY;
    uint64_t pPOWER_ARMOR_HEAD_CONDITION;
    uint64_t pPOWER_ARMOR_TORSO_CONDITION;
    uint64_t pPOWER_ARMOR_LEFT_ARM_CONDITION;
    uint64_t pPOWER_ARMOR_RIGHT_ARM_CONDITION;
    uint64_t pPOWER_ARMOR_LEFT_LEG_CONDITION;
    uint64_t pPOWER_ARMOR_RIGHT_LEG_CONDITION;
    uint64_t pRAD_HEALTH_MAX;
    uint64_t pRADS;
    uint64_t pFATIGUE_AP_MAX;
    uint64_t pFATIGUE;
    uint64_t pREFLECT_DAMAGE;
    uint64_t pRESTORE_CONDITION_RATE;
    uint64_t pRIGHT_ATTACK_CONDITION;
    uint64_t pRIGHT_ITEM_CHARGE;
    uint64_t pRIGHT_MOBILITY_CONDITION;
    uint64_t pROTATION_SPEED_CONDITION;
    uint64_t pSHIELD_PERKS;
    uint64_t pSHOUT_RECOVERY_MULT;
    uint64_t pSNEAK;
    uint64_t pSPEECHCRAFT;
    uint64_t pSPEED_MULT;
    uint64_t pSTAMINA;
    uint64_t pSTRENGTH;
    uint64_t pSUSPICIOUS;
    uint64_t pTELEKINESIS;
    uint64_t pUNARMED_DAMAGE;
    uint64_t pVANS_PERK;
    void* pWARD_POWER;
};

// The caller's argument holds the target object at offset 0x28.
struct ActorMagicCaster {
    uint64_t unk000;
    uint64_t hSounds_pBuffer;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    GameObj* pCurrentSpell;
};

extern "C" ActorValue* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" bool MagicItem_HasActorValueEffect(GameObj* object, void* key);
extern "C" void MagicCaster_InterruptCast(ActorMagicCaster* arg, int mode);

// Returns true on every path; the checks gate the side effects only.
bool InterruptWardSpellsMagicCasterVisitor_operator_call(void* owner, ActorMagicCaster* apCaster) {
    if (!apCaster)
        return true;

    GameObj* obj = apCaster->pCurrentSpell;
    if (!obj)
        return true;

    GameObjVTable* vt = obj->vtable;
    if (vt->slot348(obj) != 2)
        return true;

    ActorValue* table = BSTSingletonImplicit_ActorValue_QInstance();
    if (!MagicItem_HasActorValueEffect(apCaster->pCurrentSpell, table->pWARD_POWER))
        return true;

    MagicCaster_InterruptCast(apCaster, 0);
    return true;
}
}   // namespace ns_InterruptWardSpellsMagicCasterVisitor_operator_call

// @f4 0x140dfbd70  game/ai/Actor_ActorValueOwner.cpp:289
namespace ns_ModBaseActorValueFunctor_operator_call {
extern "C" void ActorValueStorage_GetBaseValueAt(void* self, void* a, float* out);
extern "C" void ActorValueStorage_SetBaseActorValue(void* self, void* a, float value);

struct ModBaseActorValueFunctor {
    void* pOwner;
    void* pInfo;
    float fDelta;
};

extern "C" float ModBaseActorValueFunctor_operator_call(ModBaseActorValueFunctor* self)
{
    float foldBase = 0.0f;
    ActorValueStorage_GetBaseValueAt(static_cast<uint8_t*>(self->pOwner) + 0x338, self->pInfo, &foldBase);
    float fnewBase = foldBase + self->fDelta;
    ActorValueStorage_SetBaseActorValue(static_cast<uint8_t*>(self->pOwner) + 0x338, self->pInfo, fnewBase);
    return fnewBase - foldBase;
}
}   // namespace ns_ModBaseActorValueFunctor_operator_call

// @f4 0x140dfbde0  game/ai/Actor_ActorValueOwner.cpp:254
namespace ns_SetBaseActorValueFunctor_operator_call {
extern "C" void ActorValueStorage_GetBaseValueAt(void* self, void* a, float* out);
extern "C" void ActorValueStorage_SetBaseActorValue(void* self, void* a, float b);

struct SetBaseActorValueFunctor {
    void* pOwner;
    void* pInfo;
    float fNewValue;
};

extern "C" float SetBaseActorValueFunctor_operator_call(SetBaseActorValueFunctor* self)
{
    float foldValue = 0.0f;
    ActorValueStorage_GetBaseValueAt(reinterpret_cast<uint8_t*>(self->pOwner) + 0x338, self->pInfo, &foldValue);
    ActorValueStorage_SetBaseActorValue(reinterpret_cast<uint8_t*>(self->pOwner) + 0x338, self->pInfo, self->fNewValue);
    return self->fNewValue - foldValue;
}
}   // namespace ns_SetBaseActorValueFunctor_operator_call

// @f4 0x140dfbe40  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_DragonSoulGained_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_DragonSoulGained_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[iindex];
        if (slot) {
            *slot = aValue;
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_DragonSoulGained_Event_BSTArrayHeapAllocator_Add

// @f4 0x140dfbea0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_DragonSoulGained {
struct BSTEventSinkDragonSoulGained_Event;  // BSTEventSink<DragonSoulGained::Event>

// BSTArray<BSTEventSink<DragonSoulGained::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDragonSoulGained_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkDragonSoulGained_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkDragonSoulGained_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_DragonSoulGained

// @f4 0x140dfbee0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_DragonSoulGained_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkDragonSoulGained_Event;  // BSTEventSink<DragonSoulGained::Event>

// BSTArray<BSTEventSink<DragonSoulGained::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDragonSoulGained_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkDragonSoulGained_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_DragonSoulGained_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140dfbf10  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_DragonSoulGained {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_DragonSoulGained()
{
}
}   // namespace ns_BSTArray_DestructItems_DragonSoulGained

// @f4 0x140dfbf20  game/ai/Actor.h:2373
namespace ns_Actor_GetBaseActorValueDirect {
struct Actor;

struct Actor
{
    uint8_t pad0[0x338];
    unsigned char m8; // +0x8
    void GetBaseActorValueDirect();
};

void ActorValueStorage_GetBaseValueAt(void*);

void Actor::GetBaseActorValueDirect()
{
    ActorValueStorage_GetBaseValueAt(&m8);
}
}   // namespace ns_Actor_GetBaseActorValueDirect

// @f4 0x140dfbf30  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_DragonSoulGained {
struct BSTEventSinkDragonSoulGained_Event;  // BSTEventSink<DragonSoulGained::Event>

// BSTArray<BSTEventSink<DragonSoulGained::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDragonSoulGained_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkDragonSoulGained_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkDragonSoulGained_Event*));
}
}   // namespace ns_BSTArray_MoveItems_DragonSoulGained

// @f4 0x140dfbf60  bscore/bstevent.h:207
namespace ns_BSTEventSource_DragonSoulGained_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class BSTEventSource_DragonSoulGained_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, BSTEventSource_DragonSoulGained_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_DragonSoulGained_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_DragonSoulGained_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_DragonSoulGained_Event::BSTEventSource_DragonSoulGained_Event_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_DragonSoulGained_Event_Notify

// @f4 0x140dfc260  shared/ai/ActorValue.h:206
namespace ns_ActorValue_QBRAIN_CONDITION {
struct Ret {
    char m_pad_0x0[0x78];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
void* ActorValue_QBRAIN_CONDITION() { return *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x78); }
}   // namespace ns_ActorValue_QBRAIN_CONDITION

// @f4 0x140dfc290  shared/ai/ActorValue.h:209
namespace ns_ActorValue_QCOMBAT_HEALTH_REGEN_MULT {
struct ActorValueInfo;

// ActorValue  // src: PDB 1.10.155
struct ActorValue
{
    ActorValueInfo* pABSORB_CHANCE;
    ActorValueInfo* pACTION_POINTS;
    ActorValueInfo* pAGGRESSION;
    ActorValueInfo* pAGILITY;
    ActorValueInfo* pAIM_STABILITY;
    ActorValueInfo* pALCHEMY;
    ActorValueInfo* pANIMATION_MULT;
    ActorValueInfo* pARMOR_PERKS;
    ActorValueInfo* pASSISTANCE;
    ActorValueInfo* pATTACK_DAMAGE_MULT;
    ActorValueInfo* pBLINDNESS;
    ActorValueInfo* pBLOCK;
    ActorValueInfo* pBLOODY_MESS;
    ActorValueInfo* pBOW_SPEED_BONUS;
    ActorValueInfo* pBOW_STAGGER_BONUS;
    ActorValueInfo* pBRAIN_CONDITION;
    ActorValueInfo* pCARRY_WEIGHT;
    ActorValueInfo* pCHARISMA;
    ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();  // BSTSingletonImplicit<ActorValue>::QInstance

// ActorValue::QCOMBAT_HEALTH_REGEN_MULT  // src: PDB 1.10.155
const ActorValueInfo* ActorValue_QCOMBAT_HEALTH_REGEN_MULT()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->pCOMBAT_HEALTH_REGEN_MULT;
}
}   // namespace ns_ActorValue_QCOMBAT_HEALTH_REGEN_MULT

// @f4 0x140dfc2b0  shared/ai/ActorValue.h:283
namespace ns_ActorValue_QCONDITION_RATE_MULT {
struct ActorValueInfo;
// The actor value singletons.
struct ActorValue {
    char pad000[0x2d8];
    ActorValueInfo* pCONDITION_RATE_MULT;  // 2D8
};
ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

// The actor value at slot 0x2d8 of the actor value list.
ActorValueInfo* ActorValue_QCONDITION_RATE_MULT()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->pCONDITION_RATE_MULT;
}
}   // namespace ns_ActorValue_QCONDITION_RATE_MULT

// @f4 0x140dfc310  shared/ai/ActorValue.h:250
namespace ns_ActorValue_QFATIGUE_AP_MAX {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot1D8() {
    return BSTSingletonImplicit_ActorValue_QInstance()[59];
}
}   // namespace ns_ActorValue_QFATIGUE_AP_MAX

// @f4 0x140dfc330  shared/ai/ActorValue.h:282
namespace ns_ActorValue_QFATIGUE_RATE_MULT {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot2D0() {
    return BSTSingletonImplicit_ActorValue_QInstance()[90];
}
}   // namespace ns_ActorValue_QFATIGUE_RATE_MULT

// @f4 0x140dfc350  shared/ai/ActorValue.h:219
namespace ns_ActorValue_QHEAL_RATE_MULT {
struct ActorValueInfo;

// ActorValue  // src: PDB 1.10.155
struct ActorValue
{
    ActorValueInfo* pABSORB_CHANCE;
    ActorValueInfo* pACTION_POINTS;
    ActorValueInfo* pAGGRESSION;
    ActorValueInfo* pAGILITY;
    ActorValueInfo* pAIM_STABILITY;
    ActorValueInfo* pALCHEMY;
    ActorValueInfo* pANIMATION_MULT;
    ActorValueInfo* pARMOR_PERKS;
    ActorValueInfo* pASSISTANCE;
    ActorValueInfo* pATTACK_DAMAGE_MULT;
    ActorValueInfo* pBLINDNESS;
    ActorValueInfo* pBLOCK;
    ActorValueInfo* pBLOODY_MESS;
    ActorValueInfo* pBOW_SPEED_BONUS;
    ActorValueInfo* pBOW_STAGGER_BONUS;
    ActorValueInfo* pBRAIN_CONDITION;
    ActorValueInfo* pCARRY_WEIGHT;
    ActorValueInfo* pCHARISMA;
    ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;
    ActorValueInfo* pCONFIDENCE;
    ActorValueInfo* pCRITICAL_CHANCE;
    ActorValueInfo* pDAMAGE_RESISTANCE;
    ActorValueInfo* pDEAFNESS;
    ActorValueInfo* pENCHANTING;
    ActorValueInfo* pENDURANCE;
    ActorValueInfo* pENDURANCE_CONDITION;
    ActorValueInfo* pEXPERIENCE;
    ActorValueInfo* pHEALTH;
    ActorValueInfo* pHEAL_RATE_MULT;
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();  // BSTSingletonImplicit<ActorValue>::QInstance

// ActorValue::QHEAL_RATE_MULT  // src: PDB 1.10.155
const ActorValueInfo* ActorValue_QHEAL_RATE_MULT()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->pHEAL_RATE_MULT;
}
}   // namespace ns_ActorValue_QHEAL_RATE_MULT

// @f4 0x140dfc380  shared/ai/ActorValue.h:280
namespace ns_ActorValue_QRADS_RATE_MULT {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot2C0() {
    return BSTSingletonImplicit_ActorValue_QInstance()[88];
}
}   // namespace ns_ActorValue_QRADS_RATE_MULT

// @f4 0x140dfc3a0  shared/ai/ActorValue.h:248
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot1C8() {
    return BSTSingletonImplicit_ActorValue_QInstance()[57];
}

// @f4 0x140dfc3c0  shared/ai/ActorValue.h:281
namespace ns_ActorValue_QRESTORE_FATIGUE_RATE {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot2C8() {
    return BSTSingletonImplicit_ActorValue_QInstance()[89];
}
}   // namespace ns_ActorValue_QRESTORE_FATIGUE_RATE

// @f4 0x140dfc3e0  shared/ai/ActorValue.h:279
namespace ns_ActorValue_QRESTORE_RADS_RATE {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot2B8() {
    return BSTSingletonImplicit_ActorValue_QInstance()[87];
}
}   // namespace ns_ActorValue_QRESTORE_RADS_RATE

// @f4 0x140dfc410  bscore/bstevent.h:131
namespace ns_BSTEventSource_DragonSoulGained_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_DragonSoulGained_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_DragonSoulGained_Event_RegisterSink(BSTEventSource_DragonSoulGained_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_DragonSoulGained_Event_RegisterSink

// @f4 0x140dfc5c0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_DragonSoulGained {
void BSTArray_RemoveFast_DragonSoulGained(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_DragonSoulGained

// @f4 0x140dfc6a0  bscore/bstevent.h:166
namespace ns_BSTEventSource_DragonSoulGained_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_DragonSoulGained(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t                 cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_DragonSoulGained(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_DragonSoulGained_Event_UnregisterSink

// @f4 0x142aa69d0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_ActorValueOwner {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_ActorValueOwner();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_ActorValueOwner() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_ActorValueOwner);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_ActorValueOwner

// @f4 0x142aa6a00  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Actor_ActorValueOwner()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142aa6a10  bscore/BSTScatterTable.h:163
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142aa6a60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_ActorValueOwner {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_ActorValueOwner();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_ActorValueOwner()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_ActorValueOwner);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_ActorValueOwner

// @f4 0x142aa6a70  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_ActorValueOwner();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_ActorValueOwner()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_ActorValueOwner);
}

// @f4 0x142aa6a80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_ActorValueOwner {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_ActorValueOwner();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_ActorValueOwner()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_ActorValueOwner);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_ActorValueOwner

// @f4 0x142aa6a90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_ActorValueOwner {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_ActorValueOwner();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_ActorValueOwner()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_ActorValueOwner);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_ActorValueOwner

// @f4 0x142aa6aa0  bsmain/BSAttachTechniques.h:86
namespace ns_init_BSAttachTechniques_AttachTechniqueM_Actor_ActorValueOwner {
void atexit_BSAttachTechniques_AttachTechniqueM_Actor_ActorValueOwner();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSAttachTechniques_AttachTechniqueM_Actor_ActorValueOwner()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_Actor_ActorValueOwner);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_Actor_ActorValueOwner

// @f4 0x142aa6ab0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_Actor_ActorValueOwner {
extern float DEG_1_Actor_ActorValueOwner;
extern float DEG_15_Actor_ActorValueOwner;

void init_DEG_15_Actor_ActorValueOwner()
{
	DEG_15_Actor_ActorValueOwner = 15.0f * DEG_1_Actor_ActorValueOwner;
}
}   // namespace ns_init_DEG_15_Actor_ActorValueOwner

// @f4 0x142aa6ad0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_Actor_ActorValueOwner {
extern float DEG_TO_RAD_Actor_ActorValueOwner;
extern float DEG_1_Actor_ActorValueOwner;

void init_DEG_1_Actor_ActorValueOwner()
{
    DEG_1_Actor_ActorValueOwner = DEG_TO_RAD_Actor_ActorValueOwner;
}
}   // namespace ns_init_DEG_1_Actor_ActorValueOwner

// @f4 0x142aa6af0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_Actor_ActorValueOwner[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Actor_ActorValueOwner()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Actor_ActorValueOwner, 0);
}

// @f4 0x142aa6b60  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_Actor_ActorValueOwner {
extern float fHk2BSScaleSC_Actor_ActorValueOwner;
extern float fBS2HkScaleSC_Actor_ActorValueOwner;

float init_bhkConvert_fBS2HkScaleSC_Actor_ActorValueOwner()
{
    fBS2HkScaleSC_Actor_ActorValueOwner = 1.0f / fHk2BSScaleSC_Actor_ActorValueOwner;
    return 1.0f / fHk2BSScaleSC_Actor_ActorValueOwner;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_Actor_ActorValueOwner

// @f4 0x142aa6b80  bspathfinding/MovementDefines.h:247
extern float DEG_15_Actor_ActorValueOwner;
extern float fMaxAngleToConsiderForwardC_Actor_ActorValueOwner;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_Actor_ActorValueOwner()
{
    fMaxAngleToConsiderForwardC_Actor_ActorValueOwner = DEG_15_Actor_ActorValueOwner;
}

// @f4 0x142aa6ba0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor_ActorValueOwner {
extern float DEG_15_Actor_ActorValueOwner;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor_ActorValueOwner;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor_ActorValueOwner()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor_ActorValueOwner = DEG_15_Actor_ActorValueOwner;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor_ActorValueOwner

// @f4 0x142aa6bc0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_Actor_ActorValueOwner {
extern float DEG_1_Actor_ActorValueOwner;
extern float fSmallAngleS_Actor_ActorValueOwner;

void init_Movement_Constants_fSmallAngleS_Actor_ActorValueOwner()
{
    fSmallAngleS_Actor_ActorValueOwner = DEG_1_Actor_ActorValueOwner;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_Actor_ActorValueOwner

// @f4 0x142aa6be0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Actor_ActorValueOwner {
extern float DEG_1_Actor_ActorValueOwner;
extern float fSmallAngleSpeedS_Actor_ActorValueOwner;

void init_Movement_Constants_fSmallAngleSpeedS_Actor_ActorValueOwner()
{
    fSmallAngleSpeedS_Actor_ActorValueOwner = DEG_1_Actor_ActorValueOwner;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Actor_ActorValueOwner

// @f4 0x142aa6c00  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_Actor_ActorValueOwner {
extern float fBS2HkScaleSC_Actor_ActorValueOwner;
extern float vBS2HkScaleSC_Actor_ActorValueOwner;
extern float vBS2HkScaleSC_m128_f32_1_Actor_ActorValueOwner;
extern float vBS2HkScaleSC_m128_f32_2_Actor_ActorValueOwner;

void init_bhkConvert_vBS2HkScaleSC_Actor_ActorValueOwner()
{
	vBS2HkScaleSC_Actor_ActorValueOwner = fBS2HkScaleSC_Actor_ActorValueOwner;
	vBS2HkScaleSC_m128_f32_1_Actor_ActorValueOwner = fBS2HkScaleSC_Actor_ActorValueOwner;
	vBS2HkScaleSC_m128_f32_2_Actor_ActorValueOwner = fBS2HkScaleSC_Actor_ActorValueOwner;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_Actor_ActorValueOwner

// @f4 0x142aa6c30  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_Actor_ActorValueOwner {
extern float fHk2BSScaleSC_Actor_ActorValueOwner;
extern float vHk2BSScaleSC_Actor_ActorValueOwner;
extern float vHk2BSScaleSC_m128_f32_1_Actor_ActorValueOwner;
extern float vHk2BSScaleSC_m128_f32_2_Actor_ActorValueOwner;

void init_bhkConvert_vHk2BSScaleSC_Actor_ActorValueOwner()
{
	vHk2BSScaleSC_Actor_ActorValueOwner = fHk2BSScaleSC_Actor_ActorValueOwner;
	vHk2BSScaleSC_m128_f32_1_Actor_ActorValueOwner = fHk2BSScaleSC_Actor_ActorValueOwner;
	vHk2BSScaleSC_m128_f32_2_Actor_ActorValueOwner = fHk2BSScaleSC_Actor_ActorValueOwner;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_Actor_ActorValueOwner

// @f4 0x142bde7c0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bde820
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_ActorValueOwner {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_ActorValueOwner()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_ActorValueOwner

// @f4 0x142bde830
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_ActorValueOwner()
{
}

// @f4 0x142bde840
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_ActorValueOwner {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_ActorValueOwner()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_ActorValueOwner

// @f4 0x142bde850
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_ActorValueOwner {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_ActorValueOwner()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_ActorValueOwner

// @f4 0x142bde860
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_Actor_ActorValueOwner {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_Actor_ActorValueOwner;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_Actor_ActorValueOwner() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_Actor_ActorValueOwner); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_Actor_ActorValueOwner

// @f4 0x142bde8b0
namespace ns_atexit_DragonSoulGained_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_DragonSoulGained(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_Actor_ActorValueOwner;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_Actor_ActorValueOwner;
extern ElementArray evtSource_pSinksA_pBuffer_Actor_ActorValueOwner;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_DragonSoulGained(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_DragonSoulGained_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_Actor_ActorValueOwner);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_Actor_ActorValueOwner);
    DestroyArray(&evtSource_pSinksA_pBuffer_Actor_ActorValueOwner);
}
}   // namespace ns_atexit_DragonSoulGained_anonymous_namespace_QEventSource_evtSource
