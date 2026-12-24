// Functions of game/ai/Actor_ActorValueOwner in the original source (src: PDB 1.10.155).
#include "f4_common.h"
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

// @f4 0x140df6010
namespace ns_Actor_ActorValueOwner_lambda_3917b636_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool Actor_ActorValueOwner_lambda_3917b636_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_3917b636_operator_call

// @f4 0x140df6060
namespace ns_Actor_ActorValueOwner_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool Actor_ActorValueOwner_lambda_4b841932_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_4b841932_operator_call

// @f4 0x140df60e0
namespace ns_DragonSoulGained_RegisterSink {
struct Object;
struct Owner;
Owner* DragonSoulGained_QEventSource(Object* object);
void BSTEventSource_DragonSoulGained_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DragonSoulGained_RegisterSink(Object* object)
{
    BSTEventSource_DragonSoulGained_Event_RegisterSink(DragonSoulGained_QEventSource(object), object);
}
}   // namespace ns_DragonSoulGained_RegisterSink

// @f4 0x140df6110
namespace ns_DragonSoulGained_UnregisterSink {
struct Object;
struct Owner;
Owner* DragonSoulGained_QEventSource(Object* object);
void BSTEventSource_DragonSoulGained_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DragonSoulGained_UnregisterSink(Object* object)
{
    BSTEventSource_DragonSoulGained_Event_UnregisterSink(DragonSoulGained_QEventSource(object), object);
}
}   // namespace ns_DragonSoulGained_UnregisterSink

// @f4 0x140df6140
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
};

// Actor::IsActorValueDamaged // src: PDB 1.10.155
bool Actor_IsActorValueDamaged(Actor* apActor, const ActorValueInfo* arInfo)
{
    bool damaged = false;
    if (apActor->pCurrentProcess != nullptr)
    {
        if (arInfo == BSTSingletonImplicit_ActorValue_QInstance()->pHEALTH)
        {
            CachedValues* cached = apActor->pCurrentProcess->pCachedValues;
            if (cached == nullptr)
                goto noCachedValues;
            return ((cached->iFlags >> 0x15) & 1) ? true : false;
        }
        if (arInfo == BSTSingletonImplicit_ActorValue_QInstance()->pACTION_POINTS)
        {
            CachedValues* cached = apActor->pCurrentProcess->pCachedValues;
            if (cached == nullptr)
                goto noCachedValues;
            return ((cached->iFlags >> 0x16) & 1) ? true : false;
        }
        if (arInfo == BSTSingletonImplicit_ActorValue_QInstance()->pSTAMINA)
        {
            CachedValues* cached = apActor->pCurrentProcess->pCachedValues;
            if (cached == nullptr)
                goto noCachedValues;
            return ((cached->iFlags >> 0x17) & 1) ? true : false;
        }
        if (arInfo == BSTSingletonImplicit_ActorValue_QInstance()->pRADS)
        {
            CachedValues* cached = apActor->pCurrentProcess->pCachedValues;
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
        float current = apActor->actorValueOwner.GetActorValue(arInfo);
        float permanent = apActor->actorValueOwner.GetPermanentActorValue(arInfo);
        damaged = (permanent > current) ? true : false;
    }
    return damaged;
}
}   // namespace ns_Actor_IsActorValueDamaged

// @f4 0x140df6450
namespace ns_Actor_RestoreStamina {
// src: PC_PDB_2019 0x140df6450 (declaration types; members are read and written at byte offsets)

class ActorValueInfo;

class ActorValue {
public:
    uint8_t unk000[0x240];
    ActorValueInfo* stamina;  // 240
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class Data {
public:
    uint8_t unk00[0x2c];
    uint32_t unk2c_0 : 22;      // 2C
    uint32_t regenAP : 1;       // 2C bit 22
    uint32_t regenStamina : 1;  // 2C bit 23
    uint32_t regenRads : 1;     // 2C bit 24
    uint32_t unk2c_25 : 7;
};

class Process {
public:
    uint8_t unk00[0x58];
    Data* data;  // 58

    bool GetRegenStamina() const { return data ? data->regenStamina : false; }
};

class ActorState {
public:
    virtual ~ActorState();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool UnkF8();  // F8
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
    Process* currentProcess;  // 300
};

void Actor::RestoreStamina(float delta)
{
    bool delayed = UpdateRegenDelay(*BSTSingletonImplicit<ActorValue>::QInstance().stamina, delta);
    if (currentProcess && currentProcess->GetRegenStamina() && !delayed) {
        if (!actorState.UnkF8() || IsOnMount()) {
            if (this != TESObjectREFR_pPlayerRefr || !BSTSingletonSDMBase_pinstanceS_PlayerCamera->unk1a5) {
                HandleRestoreActorValue(*BSTSingletonImplicit<ActorValue>::QInstance().stamina, delta);
            }
        }
    }
}
}   // namespace ns_Actor_RestoreStamina

// @f4 0x140df6500
namespace ns_Actor_RestoreActionPoints {
// src: PC_PDB_2019 0x140df6500 (declaration types; members are read and written at byte offsets)

class ActorValueInfo;

class ActorValue {
public:
    uint8_t unk000[0x8];
    ActorValueInfo* actionPoints;  // 08
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class Data {
public:
    uint8_t unk00[0x2c];
    uint32_t unk2c_0 : 22;      // 2C
    uint32_t regenAP : 1;       // 2C bit 22
    uint32_t regenStamina : 1;  // 2C bit 23
    uint32_t regenRads : 1;     // 2C bit 24
    uint32_t unk2c_25 : 7;
};

class Process {
public:
    uint8_t unk00[0x58];
    Data* data;  // 58

    bool GetRegenAP() const { return data ? data->regenAP : false; }
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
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
    Process* currentProcess;  // 300
};

void Actor::RestoreActionPoints(float delta)
{
    // Q14: the delay check takes the value through a named reference (keeps the process pointer in rcx)
    const ActorValueInfo& delayInfo = *BSTSingletonImplicit<ActorValue>::QInstance().actionPoints;
    bool delayed = UpdateRegenDelay(delayInfo, delta);
    if (currentProcess && currentProcess->GetRegenAP() && !delayed) {
        const ActorValueInfo& info = *BSTSingletonImplicit<ActorValue>::QInstance().actionPoints;
        float rate = GetRestoreActorValueRate(info);
        if (rate > 0.0f) {
            actorValueOwner.RestoreActorValue(info, rate * delta);
        }
    }
}
}   // namespace ns_Actor_RestoreActionPoints

// @f4 0x140df65a0
namespace ns_Actor_RestoreRads {
// src: PC_PDB_2019 0x140df65a0 (declaration types; members are read and written at byte offsets)

class ActorValueInfo;

class ActorValue {
public:
    uint8_t unk000[0x1d0];
    ActorValueInfo* rads;  // 1D0
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class Data {
public:
    uint8_t unk00[0x2c];
    uint32_t unk2c_0 : 22;      // 2C
    uint32_t regenAP : 1;       // 2C bit 22
    uint32_t regenStamina : 1;  // 2C bit 23
    uint32_t regenRads : 1;     // 2C bit 24
    uint32_t unk2c_25 : 7;
};

class Process {
public:
    uint8_t unk00[0x58];
    Data* data;  // 58

    bool GetRegenRads() const { return data ? data->regenRads : false; }
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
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
    Process* currentProcess;  // 300
};

void Actor::RestoreRads(float delta)
{
    // Q14: the delay check takes the value through a named reference (keeps the process pointer in rcx)
    const ActorValueInfo& delayInfo = *BSTSingletonImplicit<ActorValue>::QInstance().rads;
    bool delayed = UpdateRegenDelay(delayInfo, delta);
    if (currentProcess && currentProcess->GetRegenRads() && !delayed) {
        const ActorValueInfo& info = *BSTSingletonImplicit<ActorValue>::QInstance().rads;
        float rate = GetRestoreActorValueRate(info);
        if (rate > 0.0f) {
            actorValueOwner.RestoreActorValue(info, rate * delta);
        }
    }
}
}   // namespace ns_Actor_RestoreRads

// @f4 0x140df6670
namespace ns_Actor_HandleRestoreActorValue {
struct Target;

class Effect {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Apply(Target* target, float amount);
};

struct EffectOwner {
    void Actor_HandleRestoreActorValue(Target* target, float scale);
    float Actor_GetRestoreActorValueRate(Target* target, float scale);

    uint8_t unk00[0x58];
    Effect effect;
};

// Applies the scaled strength when positive.
void EffectOwner::Actor_HandleRestoreActorValue(Target* target, float scale) {
    float strength = Actor_GetRestoreActorValueRate(target, scale);
    if (strength > 0.0f) {
        effect.Apply(target, strength * scale);
    }
}
}   // namespace ns_Actor_HandleRestoreActorValue

// @f4 0x140df6b20
namespace ns_Actor_UpdateRegenDelay {
class ActorValueInfo;

class AIProcess {
public:
    float GetRegenDelay(const ActorValueInfo& arInfo) const;
    void UpdateRegenDelay(const ActorValueInfo& arInfo, float afDelay);
};

class Actor {
public:
    virtual ~Actor();

    bool UpdateRegenDelay(const ActorValueInfo& arInfo, float afSecondsElapsed);

    void* pUnknown08;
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
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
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
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    void* pUnknown1A0;
    void* pUnknown1A8;
    void* pUnknown1B0;
    void* pUnknown1B8;
    void* pUnknown1C0;
    void* pUnknown1C8;
    void* pUnknown1D0;
    void* pUnknown1D8;
    void* pUnknown1E0;
    void* pUnknown1E8;
    void* pUnknown1F0;
    void* pUnknown1F8;
    void* pUnknown200;
    void* pUnknown208;
    void* pUnknown210;
    void* pUnknown218;
    void* pUnknown220;
    void* pUnknown228;
    void* pUnknown230;
    void* pUnknown238;
    void* pUnknown240;
    void* pUnknown248;
    void* pUnknown250;
    void* pUnknown258;
    void* pUnknown260;
    void* pUnknown268;
    void* pUnknown270;
    void* pUnknown278;
    void* pUnknown280;
    void* pUnknown288;
    void* pUnknown290;
    void* pUnknown298;
    void* pUnknown2A0;
    void* pUnknown2A8;
    void* pUnknown2B0;
    void* pUnknown2B8;
    void* pUnknown2C0;
    void* pUnknown2C8;
    void* pUnknown2D0;
    void* pUnknown2D8;
    void* pUnknown2E0;
    void* pUnknown2E8;
    void* pUnknown2F0;
    void* pUnknown2F8;
    AIProcess* pCurrentProcess;
};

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
}   // namespace ns_Actor_UpdateRegenDelay

// @f4 0x140df6bc0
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
extern PlayerCharacter* pPlayer_2;  // player singleton

// src: PC_PDB_2019 0x140df6bc0
void Actor::InventoryWeightModified(Actor* apActor, float afOriginalValue, float afNewValue)
{
    if (!pSaveLoadGame->IsMovementTypeCached())
        apActor->ForceUpdateCachedMovementType();
    if (apActor == TESObjectREFR_pPlayerRefr && afNewValue > afOriginalValue)
    {
        uint32_t carryWeight = (uint32_t)apActor->GetMaxCarryWeight();
        if ((uint32_t)afOriginalValue <= carryWeight && (uint32_t)afNewValue > carryWeight)
            pPlayer_2->CheckOverEncumbered(true);
    }
}
}   // namespace ns_Actor_InventoryWeightModified

// @f4 0x140df6dd0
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

class TESForm {
public:
    virtual ~TESForm();

private:
    char formData[0x18];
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
    const bool useCache = info.CanCache() ? pCurrentProcess && pCurrentProcess->pCachedValues : false;
    float value = 0.0f;
    float cachedValue = 0.0f;
    bool foundInCache = false;
    if (useCache) {
        CachedValues* cache = pCurrentProcess->pCachedValues;
        foundInCache = cache->GetCachedPermanentActorValue(info, cachedValue);
    }
    if (!foundInCache) {
        const float baseValue = ReadBaseActorValue(info);
        value = GetPermanentModifier(info, value) + baseValue;
        if (useCache)
            pCurrentProcess->pCachedValues->SetCachedPermanentActorValue(info, value);
    } else {
        value = cachedValue;
    }
    return info.IsClamped() ? info.ClampActorValue(value) : value;
}
}   // namespace ns_Actor_GetPermanentActorValue

// @f4 0x140df6ef0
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

class TESForm {
public:
    virtual ~TESForm();

private:
    char formData[0x18];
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
extern "C" Actor* TESObjectREFR_pPlayerRefr;

// src: PC_PDB_2019 0x140df6ef0
float Actor::GetBaseActorValue(const ActorValueInfo& info) const
{
    float baseValue = 0.0f;
    float initialValue = 0.0f;
    if (!AVStorage.GetBaseValueAt(info, baseValue)) {
        if (GetActorBase())
            initialValue = GetActorBase()->GetActorValue(info);
        float implicitValue = 0.0f;
        if (!info.HasImplicitBaseValue(implicitValue) && (info.AllowsNPCBaseQuery() || this == TESObjectREFR_pPlayerRefr)) {
            EvaluateOptionalQueryCallback(const_cast<ActorValueInfo*>(&info), const_cast<Actor*>(this), &implicitValue);
        }
        baseValue = implicitValue + initialValue;
        if (!pSaveLoadGame->IsLoading())
            AVStorage.SetBaseActorValue(info, baseValue);
    }
    if (info.IsClamped())
        baseValue = info.ClampActorValue(baseValue);
    return baseValue;
}
}   // namespace ns_Actor_GetBaseActorValue

// @f4 0x140df7020
namespace ns_Actor_SetBaseActorValue {
uint64_t Actor_AlterActorValue_SetBaseActorValueFunctor(uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t Actor_SetBaseActorValue(uint64_t arg1, uint64_t arg2, float arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        float value3;
    };
    LocalHelperState1 localState1;
    localState1.value3 = arg3;
    localState1.value2 = arg2;
    localState1.value1 = (arg1 + 0xffffffffffffffa8ULL);
    const uint64_t callResult1 = Actor_AlterActorValue_SetBaseActorValueFunctor((arg1 + 0xffffffffffffffa8ULL), arg2, reinterpret_cast<uintptr_t>(&localState1), 0);
    return callResult1;
}
}   // namespace ns_Actor_SetBaseActorValue

// @f4 0x140df7050
namespace ns_Actor_ModBaseActorValue {
uint64_t Actor_AlterActorValue_ModBaseActorValueFunctor(uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t Actor_ModBaseActorValue(uint64_t arg1, uint64_t arg2, float arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        float value3;
    };
    LocalHelperState1 localState1;
    localState1.value3 = arg3;
    localState1.value2 = arg2;
    localState1.value1 = (arg1 + 0xffffffffffffffa8ULL);
    const uint64_t callResult1 = Actor_AlterActorValue_ModBaseActorValueFunctor((arg1 + 0xffffffffffffffa8ULL), arg2, reinterpret_cast<uintptr_t>(&localState1), 0);
    return callResult1;
}
}   // namespace ns_Actor_ModBaseActorValue

// @f4 0x140df7110
namespace ns_Actor_ModActorValue_Actor_ActorValueOwner {
void Actor_ModActorValue_Actor_ActorValueOwner_2(char*, void*, void*, void*, uint64_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void Actor_ModActorValue_Actor_ActorValueOwner(char* p0, void* p1, void* p2, void* p3)
{
    Actor_ModActorValue_Actor_ActorValueOwner_2((p0 - 0x58), p1, p2, p3, 0x0);
}
}   // namespace ns_Actor_ModActorValue_Actor_ActorValueOwner

// @f4 0x140df72d0
namespace ns_Actor_GetModifier {
extern "C" void* Actor_GetLocalModifiers(void* self, void* arg);
extern "C" void* ActorValueStorage_GetModifiers(void* self, void* arg);

extern "C" float Actor_GetModifier(void* self, int index, void* arg)
{
    void* base = reinterpret_cast<uint8_t*>(self) - 0x58;
    void* rbx = arg;
    void* rcx = Actor_GetLocalModifiers(base, arg);
    if (rcx == nullptr) {
        rcx = ActorValueStorage_GetModifiers(reinterpret_cast<uint8_t*>(base) + 0x338, rbx);
        if (rcx == nullptr) {
            return 0.0f;
        }
    }
    return *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rcx) + static_cast<int64_t>(index) * 4);
}
}   // namespace ns_Actor_GetModifier

// @f4 0x140df7450
namespace ns_Actor_GetModifiers {
char* Actor_GetLocalModifiers();
void ActorValueStorage_GetModifiers(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_GetModifiers(char* arg0, char* arg1)
{
    char* result1 = Actor_GetLocalModifiers();
    if (result1 == 0) {
        ActorValueStorage_GetModifiers((arg0 + 0x338), arg1);
    }
}
}   // namespace ns_Actor_GetModifiers

// @f4 0x140df7490
namespace ns_Actor_AddModifiers {
char* Actor_GetLocalModifiers();
void ActorValueStorage_AddModifiers(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_AddModifiers(char* arg0, char* arg1)
{
    char* result1 = Actor_GetLocalModifiers();
    if (result1 == 0) {
        ActorValueStorage_AddModifiers((arg0 + 0x338), arg1);
    }
}
}   // namespace ns_Actor_AddModifiers

// @f4 0x140df74d0
namespace ns_Actor_DeleteModifiers {
char* Actor_GetLocalModifiers();
void ActorValueStorage_DeleteModifiers(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_DeleteModifiers(char* arg0, char* arg1)
{
    char* result1 = Actor_GetLocalModifiers();
    if (result1 == 0) {
        ActorValueStorage_DeleteModifiers((arg0 + 0x338), arg1);
    }
}
}   // namespace ns_Actor_DeleteModifiers

// @f4 0x140df7510
namespace ns_Actor_ClearCachedActorValues {
void AIProcess_ClearCachedActorValues(char*);
void ActorValueStorage_ClearBaseValues(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_ClearCachedActorValues(char* arg0, uint8_t arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value1 != 0) {
        AIProcess_ClearCachedActorValues(value1);
    }
    if (arg1 != 0) {
        ActorValueStorage_ClearBaseValues((arg0 + 0x338));
    }
}
}   // namespace ns_Actor_ClearCachedActorValues

// @f4 0x140df7560
namespace ns_Actor_PreDeleteCachedActorValues {
class BGSKeyword;
class ActorValueInfo;

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
};

class TESForm {
public:
    virtual ~TESForm();

private:
    unsigned char formData[0x18];
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

private:
    uint32_t refCount;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner {
public:
    void RemoveKeyword(const BGSKeyword* keyword);
};

class Actor : public TESObjectREFR {
public:
    void PreDeleteCachedActorValues();
};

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

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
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
}   // namespace ns_Actor_PreDeleteCachedActorValues

// @f4 0x140df76a0
namespace ns_Actor_HandleUpdatePlayerLevel {
struct Actor_HandleUpdatePlayerLevel_Object;
extern Actor_HandleUpdatePlayerLevel_Object* TESObjectREFR_pPlayerRefr; // the current object

// Reasoned: runs the update unless this is the current object.
struct Actor_HandleUpdatePlayerLevel_Object
{
    void Actor_ClearBaseSkillsAndAttributes();
    void Actor_HandleUpdatePlayerLevel();
};

void Actor_HandleUpdatePlayerLevel_Object::Actor_HandleUpdatePlayerLevel()
{
    if (this != TESObjectREFR_pPlayerRefr)
        Actor_ClearBaseSkillsAndAttributes();
}
}   // namespace ns_Actor_HandleUpdatePlayerLevel

// @f4 0x140df7770
namespace ns_Actor_GetActionCostActorValue {
struct Ret {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
void* Actor_GetActionCostActorValue() { return *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x8); }
}   // namespace ns_Actor_GetActionCostActorValue

// @f4 0x140df7790
namespace ns_Actor_IsCrippled_Actor_ActorValueOwner {
class ActorValueInfo;

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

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
    const ActorValueInfo* conditionValue;
};

class CrippledLimbVisitor {
public:
    CrippledLimbVisitor(const ActorValueOwner& owner, bool& result) : values(owner), crippled(result) {}
    bool operator()(const BGSBodyPart& limb) const
    {
        const ActorValueInfo* conditionValue = limb.conditionValue;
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
            if (const BGSBodyPart* bodyPart = bodyParts[limb])
                keepGoing = visit(*bodyPart);
        }
    }

    char precedingFields[0x58];
    BGSBodyPart* bodyParts[kLimbCount];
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
    bool crippled = false;
    const BGSBodyPartData* bodyPartData = GetBodyPartData();
    if (bodyPartData) {
        const ActorValueInfo& ignoreConditions = *ActorValue::QInstance().ignoreCrippledLimbs;
        const ActorValueOwner& values = actorValues;
        if (!(values.GetActorValue(ignoreConditions) > 0.0f)) {
            const CrippledLimbVisitor visitor(values, crippled);
            bodyPartData->ForEachBodyPart(visitor);
        }
    }
    return crippled;
}
}   // namespace ns_Actor_IsCrippled_Actor_ActorValueOwner

// @f4 0x140df79a0
namespace ns_Actor_SpeedMultModifiedCallback {
class Actor
{
public:
    void ForceUpdateCachedMovementType();
};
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
void Actor_SpeedMultModifiedCallback(Actor* actor)
{
    if (!pSaveLoadGame->UpdatesDisabled())
        actor->ForceUpdateCachedMovementType();
}
}   // namespace ns_Actor_SpeedMultModifiedCallback

// @f4 0x140df7ac0
namespace ns_Actor_HealthModifiedCallback {
class ActorValueInfo;
class AIProcess;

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
    float injuredHealthThreshold;
};

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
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
    uint32_t flags;
    bool IsEssential() const { return (flags >> 26) & 1; }
    char beforeCurrentProcess[0x300 - 0x2d4];
    AIProcess* currentProcess;
    char beforeRace[0x418 - 0x308];
    TESRace* race;
};

class PlayerCharacter : public Actor {
public:
    void UpdateLowHealthIMod(float);
};

namespace TESAudio {
void UpdatePlayerHeartbeatSound(float);
}

extern "C" Actor* TESObjectREFR_pPlayerRefr;
extern "C" PlayerCharacter* pPlayer_2;
extern "C" const float real_3f800000;
extern "C" const float fEssentialCompanionDeathTime_uValue_str;
extern "C" float AIProcess_GetEssentialDownTimer(const AIProcess*);
extern "C" void AIProcess_SetEssentialDownTimer(AIProcess*, float);

// src: PC_PDB_2019 0x140df7ac0
void Actor::HealthModifiedCallback(Actor* actor, const ActorValueInfo& info, float oldHealth, float delta, Actor*)
{
    CheckActorValueDamaged(actor, info, oldHealth, delta);
    if (actor->state.life == kBleedout) {
        actor->HandleBleedoutHealthModification(oldHealth, delta);
    } else if (actor->state.life == kEssentialDown && delta > 0.0f && oldHealth + delta >= real_3f800000 &&
               actor->IsEssential() && !(AIProcess_GetEssentialDownTimer(actor->currentProcess) > 0.0f)) {
        AIProcess_SetEssentialDownTimer(actor->currentProcess, fEssentialCompanionDeathTime_uValue_str);
    }

    const float thresholdRatio = actor->race->injuredHealthThreshold;
    const ActorValueInfo& health = *ActorValue::QInstance().health;
    const float maxHealth = actor->GetPermanentActorValue(health);
    if (thresholdRatio > 0.0f) {
        const float threshold = maxHealth * thresholdRatio;
        if (threshold >= oldHealth && !(threshold >= oldHealth + delta))
            actor->SetInjured(false);
        else if (!(oldHealth <= threshold) && threshold >= oldHealth + delta)
            actor->SetInjured(true);
    }
    if (actor == TESObjectREFR_pPlayerRefr && maxHealth > 0.0f) {
        const float healthRatio = (oldHealth + delta) / maxHealth;
        TESAudio::UpdatePlayerHeartbeatSound(healthRatio);
        pPlayer_2->UpdateLowHealthIMod(healthRatio);
    }
    actor->NotifyOfActorValueChanged(info);
}
}   // namespace ns_Actor_HealthModifiedCallback

// @f4 0x140df7c40
namespace ns_Actor_APModifiedCallback {
void Actor_CheckActorValueDamaged_float();
unsigned __int64 Actor_NotifyOfActorValueChanged(unsigned __int64, unsigned __int64);
unsigned char PowerArmor_QActorInPowerArmor(unsigned __int64);
void PowerArmor_HandleActionPointsModified(unsigned __int64, float, float);

void Actor_APModifiedCallback(unsigned __int64 auiArg0, unsigned __int64 auiArg1, float afArg2, float afArg3)
{
	Actor_CheckActorValueDamaged_float();
	unsigned __int64 r1 = Actor_NotifyOfActorValueChanged(auiArg0, auiArg1);
	unsigned __int64 v0 = r1;
	unsigned char r2 = PowerArmor_QActorInPowerArmor(auiArg0);
	if ((unsigned char)r2)
	{
	unsigned __int64 v1 = r2;
	PowerArmor_HandleActionPointsModified(auiArg0, afArg2, afArg3);
	}
}
}   // namespace ns_Actor_APModifiedCallback

// @f4 0x140df7cb0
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

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class MagicItem
{
public:
    virtual void Unk000(); virtual void Unk001(); virtual void Unk002(); virtual void Unk003(); virtual void Unk004();
    virtual void Unk005(); virtual void Unk006(); virtual void Unk007(); virtual void Unk008(); virtual void Unk009();
    virtual void Unk010(); virtual void Unk011(); virtual void Unk012(); virtual void Unk013(); virtual void Unk014();
    virtual void Unk015(); virtual void Unk016(); virtual void Unk017(); virtual void Unk018(); virtual void Unk019();
    virtual void Unk020(); virtual void Unk021(); virtual void Unk022(); virtual void Unk023(); virtual void Unk024();
    virtual void Unk025(); virtual void Unk026(); virtual void Unk027(); virtual void Unk028(); virtual void Unk029();
    virtual void Unk030(); virtual void Unk031(); virtual void Unk032(); virtual void Unk033(); virtual void Unk034();
    virtual void Unk035(); virtual void Unk036(); virtual void Unk037(); virtual void Unk038(); virtual void Unk039();
    virtual void Unk040(); virtual void Unk041(); virtual void Unk042(); virtual void Unk043(); virtual void Unk044();
    virtual void Unk045(); virtual void Unk046(); virtual void Unk047(); virtual void Unk048(); virtual void Unk049();
    virtual void Unk050(); virtual void Unk051(); virtual void Unk052(); virtual void Unk053(); virtual void Unk054();
    virtual void Unk055(); virtual void Unk056(); virtual void Unk057(); virtual void Unk058(); virtual void Unk059();
    virtual void Unk060(); virtual void Unk061(); virtual void Unk062(); virtual void Unk063(); virtual void Unk064();
    virtual void Unk065(); virtual void Unk066(); virtual void Unk067(); virtual void Unk068(); virtual void Unk069();
    virtual void Unk070(); virtual void Unk071(); virtual void Unk072(); virtual void Unk073(); virtual void Unk074();
    virtual void Unk075(); virtual void Unk076(); virtual void Unk077(); virtual void Unk078(); virtual void Unk079();
    virtual void Unk080(); virtual void Unk081(); virtual void Unk082(); virtual void Unk083(); virtual void Unk084();
    virtual void Unk085(); virtual void Unk086(); virtual void Unk087(); virtual void Unk088(); virtual void Unk089();
    virtual void Unk090(); virtual void Unk091(); virtual void Unk092(); virtual void Unk093(); virtual void Unk094();
    virtual void Unk095(); virtual void Unk096(); virtual void Unk097(); virtual void Unk098(); virtual void Unk099();
    virtual void Unk100(); virtual void Unk101(); virtual void Unk102(); virtual void Unk103(); virtual void Unk104();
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
    virtual void Unk000(); virtual void Unk001(); virtual void Unk002(); virtual void Unk003(); virtual void Unk004();
    virtual void Unk005(); virtual void Unk006(); virtual void Unk007(); virtual void Unk008(); virtual void Unk009();
    virtual void Unk010(); virtual void Unk011(); virtual void Unk012(); virtual void Unk013(); virtual void Unk014();
    virtual void Unk015(); virtual void Unk016(); virtual void Unk017(); virtual void Unk018(); virtual void Unk019();
    virtual void Unk020(); virtual void Unk021(); virtual void Unk022(); virtual void Unk023(); virtual void Unk024();
    virtual void Unk025(); virtual void Unk026(); virtual void Unk027(); virtual void Unk028(); virtual void Unk029();
    virtual void Unk030(); virtual void Unk031(); virtual void Unk032(); virtual void Unk033(); virtual void Unk034();
    virtual void Unk035(); virtual void Unk036(); virtual void Unk037(); virtual void Unk038(); virtual void Unk039();
    virtual void Unk040(); virtual void Unk041(); virtual void Unk042(); virtual void Unk043(); virtual void Unk044();
    virtual void Unk045(); virtual void Unk046(); virtual void Unk047(); virtual void Unk048(); virtual void Unk049();
    virtual void Unk050(); virtual void Unk051(); virtual void Unk052(); virtual void Unk053(); virtual void Unk054();
    virtual void Unk055(); virtual void Unk056(); virtual void Unk057(); virtual void Unk058(); virtual void Unk059();
    virtual void Unk060(); virtual void Unk061(); virtual void Unk062(); virtual void Unk063(); virtual void Unk064();
    virtual void Unk065(); virtual void Unk066(); virtual void Unk067(); virtual void Unk068(); virtual void Unk069();
    virtual void Unk070(); virtual void Unk071(); virtual void Unk072(); virtual void Unk073(); virtual void Unk074();
    virtual void Unk075(); virtual void Unk076(); virtual void Unk077(); virtual void Unk078(); virtual void Unk079();
    virtual void Unk080(); virtual void Unk081(); virtual void Unk082(); virtual void Unk083(); virtual void Unk084();
    virtual void Unk085(); virtual void Unk086(); virtual void Unk087(); virtual void Unk088(); virtual void Unk089();
    virtual void Unk090(); virtual void Unk091(); virtual void Unk092(); virtual void Unk093(); virtual void Unk094();
    virtual void Unk095(); virtual void Unk096(); virtual void Unk097(); virtual void Unk098(); virtual void Unk099();
    virtual void Unk100(); virtual void Unk101(); virtual void Unk102(); virtual void Unk103(); virtual void Unk104();
    virtual void Unk105(); virtual void Unk106(); virtual void Unk107(); virtual void Unk108(); virtual void Unk109();
    virtual void Unk110(); virtual void Unk111(); virtual void Unk112(); virtual void Unk113(); virtual void Unk114();
    virtual void Unk115(); virtual void Unk116(); virtual void Unk117(); virtual void Unk118(); virtual void Unk119();
    virtual void Unk120(); virtual void Unk121(); virtual void Unk122(); virtual void Unk123();
    virtual MagicCaster* GetMagicCaster(int aeSource);   // slot 124 (+0x3e0)

    static void ItemChargeModifiedCallback(Actor* apActor, ActorValueInfo const& arInfo, float afOriginalValue, float afDelta, Actor*);
};

void Actor::ItemChargeModifiedCallback(Actor* apActor, ActorValueInfo const& arInfo, float afOriginalValue, float afDelta, Actor*)
{
    if (apActor)
    {
        if (afOriginalValue > 0.0f && !(afOriginalValue + afDelta > 0.0f))
        {
            MagicCaster* pCaster = 0;
            if (&arInfo == BSTSingletonImplicit<ActorValue>::QInstance().pRightItemCharge)
                pCaster = apActor->GetMagicCaster(0);
            else if (&arInfo == BSTSingletonImplicit<ActorValue>::QInstance().pLeftItemCharge)
                pCaster = apActor->GetMagicCaster(1);
            if (pCaster && pCaster->pCurrentSpell && pCaster->pCurrentSpell->GetCastingType() == 2)
                pCaster->InterruptCast(false);
        }
    }
}
}   // namespace ns_Actor_ItemChargeModifiedCallback

// @f4 0x140df7d50
namespace ns_Actor_StaminaModifiedCallback {
void Actor_NotifyOfActorValueChanged(void*, void*);
void Actor_CheckActorValueDamaged_float(void*, void*);

void Actor_StaminaModifiedCallback(void* apArg1, void* apArg2)
{
    Actor_CheckActorValueDamaged_float(apArg1, apArg2);
    Actor_NotifyOfActorValueChanged(apArg1, apArg2);
}
}   // namespace ns_Actor_StaminaModifiedCallback

// @f4 0x140df7fc0
namespace ns_Actor_ExperienceModifiedCallback {
void PlayerCharacter_OnExperienceModified(char*, float, float);
void Actor_NotifyOfActorValueChanged(char*, char*);
extern char* TESObjectREFR_pPlayerRefr;
extern char* pPlayer_2;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_ExperienceModifiedCallback(char* arg0, char* arg1, float arg2, float arg3)
{
    char* value1 = TESObjectREFR_pPlayerRefr;
    if (arg0 == value1) {
        char* value2 = pPlayer_2;
        PlayerCharacter_OnExperienceModified(value2, arg2, arg3);
    }
    Actor_NotifyOfActorValueChanged(arg0, arg1);
}
}   // namespace ns_Actor_ExperienceModifiedCallback

// @f4 0x140df8010
namespace ns_Actor_WardPowerModifiedCallback {
uint8_t * BSTSingletonImplicit_ActorValue_QInstance();
bool MagicItem_HasActorValueEffect(uint8_t *, uint8_t *);
void AccumulatingValueModifierEffect_BeginHold(uint8_t *);
uint8_t * ActiveEffect_QEffectSetting(uint8_t *);
void MagicCaster_InterruptCast(uint8_t *, bool);
void Actor_SetWardState(uint8_t *, uint64_t);

struct EffectList {
    uint8_t **items;
    uint64_t unk08;
    uint32_t count;
    uint32_t pad;
    uint8_t busy;

    uint8_t **begin() const { return count == 0 ? 0 : items; }
    uint8_t **end() const { return count == 0 ? 0 : items + count; }
};

// src: PC_PDB_2019 0x140df8010
void Actor_WardPowerModifiedCallback(uint8_t *a1,uint8_t *a2,float a3,float a4,uint8_t *a5)
{
    if (a3 > 0.0f && !(a3 + a4 > 0.0f)) {
        uint8_t **v9 = (uint8_t **)(a1 + 0x3c8);
        int64_t v8 = 4;
        do {
            uint8_t *self = *v9;
            EffectList *v4;
            uint64_t v2;
            if (((self != (uint8_t *)0x0) && (v4 = *(EffectList **)(self + 0x28), v4 != (EffectList *)0x0)) && (v2 = (*(uint64_t (**)(EffectList *))(*(int64_t *)v4 + 0x348))(v4), (int)v2 == 2)) {
                uint8_t *v3 = BSTSingletonImplicit_ActorValue_QInstance();
                if (MagicItem_HasActorValueEffect(*(uint8_t **)(self + 0x28), *(uint8_t **)(v3 + 0x270))) {
                    MagicCaster_InterruptCast(self, false);
                }
            }
            v9 = v9 + 1;
            v8 = v8 - 1;
        } while (v8 != 0);
        int64_t *vt = *(int64_t **)(a1 + 0x58);
        float v10 = (*(float (**)(uint8_t *, uint32_t, uint8_t *))((uint8_t *)vt + 0x38))(a1 + 0x58, 2, a2);
        (*(void (**)(uint8_t *, uint32_t, uint8_t *, float))((uint8_t *)vt + 0x30))(a1 + 0x58, 2, a2, -v10);
        Actor_SetWardState(a1, 0);
    }
    else {
        if (!(a4 >= 0.0f)) {
            EffectList *v4 = (EffectList *)(*(uint64_t (**)(uint8_t *))(*(int64_t *)(a1 + 0x110) + 0x38))(a1 + 0x110);
            if (v4 != (EffectList *)0x0) {
                v4->busy = v4->busy + 1;
                uint8_t **it = v4->begin();
                uint8_t **end = v4->end();
                if (it != end) {
                    do {
                        if (((uint8_t *)*it != (uint8_t *)0x0)) {
                            uint8_t *v5 = ActiveEffect_QEffectSetting((uint8_t *)*it);
                            if (*(int *)(v5 + 0xd0) == 0x20) {
                                uint8_t *this_00 = (uint8_t *)*it;
                                uint8_t *v3 = BSTSingletonImplicit_ActorValue_QInstance();
                                if (*(int64_t *)(this_00 + 0x98) == *(int64_t *)(v3 + 0x270)) {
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

// @f4 0x140df82b0
namespace ns_Actor_TelekinesisModifiedCallback {
class ActorValueInfo;
class Actor;
class TESObjectREFR
{
private:
    friend void Actor_TelekinesisModifiedCallback(Actor* actor, const ActorValueInfo& info, float oldValue, float change);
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
void Actor_TelekinesisModifiedCallback(Actor* actor, const ActorValueInfo&, float oldValue, float change)
{
    if (actor && actor == TESObjectREFR::pPlayerRefr)
        PlayerCharacter_SetTelekinesis(pPlayer, oldValue + change);
}
}   // namespace ns_Actor_TelekinesisModifiedCallback

// @f4 0x140df82e0
namespace ns_Actor_CombatHealthRegenMultModifiedCallback {
struct Object;
struct Result0;

struct Object
{
	char pad00[0x300];
	unsigned __int64 u300;
};

struct Result0
{
	char pad00[0xd8];
	unsigned __int64 ud8;
};

Result0* BSTSingletonImplicit_ActorValue_QInstance();
void AIProcess_SetRegenDelay(unsigned __int64, unsigned __int64, float);

void Actor_CombatHealthRegenMultModifiedCallback(Object* apThis, void*, void*, float afArg3)
{
	if (apThis->u300)
	{
	if (afArg3 > 0.0f)
	{
	Result0* r0 = BSTSingletonImplicit_ActorValue_QInstance();
	AIProcess_SetRegenDelay(apThis->u300, r0->ud8, 0.0f);
	}
	}
}
}   // namespace ns_Actor_CombatHealthRegenMultModifiedCallback

// @f4 0x140df8330
namespace ns_Actor_DragonSoulsModifiedCallback {
struct WeightEntry;
struct WeightTable;

WeightEntry* DragonSoulGained_QEventSource(WeightTable* table, void* first, void* second, float weight);
void BSTEventSource_DragonSoulGained_Event_Notify(WeightEntry* entry, float* result);

// A table of weights for pairs of objects.
struct WeightTable {
    void Actor_DragonSoulsModifiedCallback(void* first, void* second, float weight);
};

// Adds a positive weight to the entry for the pair.
void WeightTable::Actor_DragonSoulsModifiedCallback(void* first, void* second, float weight)
{
    if (weight > 0.0f) {
        WeightEntry* entry = DragonSoulGained_QEventSource(this, first, second, weight);
        float result;
        BSTEventSource_DragonSoulGained_Event_Notify(entry, &result);
    }
}
}   // namespace ns_Actor_DragonSoulsModifiedCallback

// @f4 0x140df8900
namespace ns_Actor_SPECIALModifiedCallback {
class ActorValueInfo
{
public:
    uint8_t pad000[0x78];
    ActorValueInfo* dependentActorValues[15];
    uint8_t pad0F0[0x84];
    uint32_t numDependentActorValues;
};

enum class ACTOR_VALUE_MODIFIER : int32_t;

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

class BSHandleRefObject : public NiRefObject
{};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
struct Event;
}

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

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

extern "C" PlayerCharacter* TESObjectREFR_pPlayerRefr;

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    uint8_t pad000[0xD8];
    ActorValueInfo* health;
};

class BSFixedString;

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
void Actor::SPECIALModifiedCallback(Actor* actor, const ActorValueInfo& actorValue, float, float delta, Actor*)
{
    if (actor == TESObjectREFR_pPlayerRefr) {
        BSUIMessageData::SendUIStringMessage(InterfaceStrings::QPipboyMenu(), kUpdate, InterfaceStrings::QRefreshMenu());
        BSUIMessageData::SendUIStringMessage(InterfaceStrings::QLevelUpMenu(), kUpdate, InterfaceStrings::QRefreshMenu());
    }

    actor->NotifyOfActorValueChanged(actorValue);
    if (delta >= 0.0f)
        return;

    for (uint32_t index = 0; index < actorValue.numDependentActorValues; ++index) {
        const ActorValueInfo* dependent = index < actorValue.numDependentActorValues ? actorValue.dependentActorValues[index] : nullptr;
        if (dependent == ActorValue::QInstance().health) {
            const ActorValueInfo& healthValue = *ActorValue::QInstance().health;
            delta = actor->GetActorValue(healthValue);
            if (delta > 0.0f)
                continue;
            const ActorValueInfo& healthToRestore = *ActorValue::QInstance().health;
            actor->RestoreActorValue(healthToRestore, 1.0f - delta);
        }
    }
}
}   // namespace ns_Actor_SPECIALModifiedCallback

// @f4 0x140df8a30
namespace ns_Actor_NotifyOfActorValueChanged {
class Actor;
class ActorValueInfo;

namespace ActorValueEvents {
struct ActorValueChangedEvent {
    const ActorValueInfo* pActorValue;
    Actor* pOwner;
};
}

template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& arEvent);
};

class ActorValueInfo {
public:
    const ActorValueInfo* GetDependentActorValue(unsigned int auiIndex) const {
        return auiIndex < uiNumDependentActorValues ? pDependentActorValues[auiIndex] : nullptr;
    }

    void* pUnknown00;
    void* pUnknown08;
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
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    const ActorValueInfo* pDependentActorValues[15];
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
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
    void* pUnknown160;
    int iOldActorValue;
    unsigned int uFlags;
    int eAVType;
    unsigned int uiNumDependentActorValues;
};

class Actor {
public:
    void NotifyOfActorValueChanged(const ActorValueInfo& arValueInfo);

    void* pUnknown00;
    void* pUnknown08;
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
    for (unsigned int i = 0; i < arValueInfo.uiNumDependentActorValues; ++i) {
        const ActorValueInfo* pDependent = arValueInfo.GetDependentActorValue(i);
        if (pDependent) {
            kEvent.pActorValue = pDependent;
            kEvent.pOwner = this;
            ActorValueChangedSource.Notify(kEvent);
        }
    }
}
}   // namespace ns_Actor_NotifyOfActorValueChanged

// @f4 0x140df8ac0
namespace ns_Actor_ResetDerivedActorValues {
class ActorValueInfo {
public:
    char formData[0x16c];
    uint32_t flags;

    bool HasFixedBase() const { return (flags >> 1) & 1; }
    bool IsDerived() const { return (flags >> 15) & 1; }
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

class MiddleHighProcessData;
void CachedValues_SetActorValueDirty(MiddleHighProcessData* process, const ActorValueInfo& value);
void CachedValues_SetPermanentActorValueDirty(MiddleHighProcessData* process, const ActorValueInfo& value);

class AIProcess {
public:
    char processData[0x58];
    MiddleHighProcessData* middleHigh;
};

template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* element = nullptr) : element(element) {}
    const T& operator*() const { return *element; }
    BSTArrayConstIterator& operator++()
    {
        ++element;
        return *this;
    }
    bool operator!=(const BSTArrayConstIterator& other) const { return element != other.element; }

private:
    const T* element;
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

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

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
    AIProcess* currentProcess;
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
            if (currentProcess && currentProcess->middleHigh) {
                CachedValues_SetActorValueDirty(currentProcess->middleHigh, *value);
                CachedValues_SetPermanentActorValueDirty(currentProcess->middleHigh, *value);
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

// @f4 0x140df8c50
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
struct ClearBaseSkill { Actor* actor; };
class CachedValues;
struct AIProcess {
    char processState[0x58];
    CachedValues* pCachedValues;
};
class ActorValueStorage;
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

class ActorValueStorage {};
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
            if (info && info->eAVType == 2 && !info->HasFlag(1) && !Actor_ActorValueOwner_lambda_2af2606a_operator_call(&visitor, info))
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

// @f4 0x140df8ef0
namespace ns_Actor_GetLocalModifiers {
uint64_t BSTSingletonImplicit_ActorValue_QInstance();

uint64_t Actor_GetLocalModifiers(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTSingletonImplicit_ActorValue_QInstance();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(callResult1 + 0xd8);
    if (!(arg2 != value2)) {
        return arg1 + 0x444;
    }
    const uint64_t callResult2 = BSTSingletonImplicit_ActorValue_QInstance();
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(callResult2 + 0x8);
    if (!(arg2 != value4)) {
        return arg1 + 0x450;
    }
    const uint64_t callResult3 = BSTSingletonImplicit_ActorValue_QInstance();
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(callResult3 + 0x240);
    if (!(arg2 != value6)) {
        return arg1 + 0x45c;
    }
    const uint64_t callResult4 = BSTSingletonImplicit_ActorValue_QInstance();
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(callResult4 + 0x1d0);
    if (!(arg2 != value8)) {
        return arg1 + 0x468;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace ns_Actor_GetLocalModifiers

// @f4 0x140df8f90
namespace ns_Actor_GetActorValueUncached {
class ActorValueInfo;
class Actor;

// src: PC_PDB_2019 (Modifiers: the temporary, permanent and damage modifiers of an actor value)
struct Modifiers
{
    float GetSum() const;

    float fTemporary;  // 00
    float fPermanent;  // 04
    float fDamage;     // 08
};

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
    float fBase = AsActorValueOwner()->GetBaseActorValue(arInfo);
    const Modifiers* pModifiers = GetLocalModifiers(arInfo);
    if (!pModifiers)
        pModifiers = GetAVStorage().GetModifiers(arInfo);
    return fBase + (pModifiers ? pModifiers->GetSum() : 0.0f);
}
}   // namespace ns_Actor_GetActorValueUncached

// @f4 0x140df9000
namespace ns_Actor_SetCachedActorValueDirty {
uint64_t CachedValues_SetPermanentActorValueDirty(uint64_t, uint64_t);
uint64_t CachedValues_SetActorValueDirty(uint64_t);

void Actor_SetCachedActorValueDirty(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x300);
    if (!(value131 == 0)) {
        const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value131 + 0x58);
        if (!(value281 == 0)) {
            const uint32_t value371 = *reinterpret_cast<const uint32_t*>(arg2 + 0x16c);
            if (!((static_cast<uint8_t>((value371 >> 4)) & 1) == 0)) {
                CachedValues_SetActorValueDirty(value281);
            }
            const uint32_t value551 = *reinterpret_cast<const uint32_t*>(arg2 + 0x16c);
            if (!((static_cast<uint8_t>((value551 >> 5)) & 1) == 0)) {
                const uint64_t value681 = *reinterpret_cast<const uint64_t*>(arg1 + 0x300);
                const uint64_t value781 = *reinterpret_cast<const uint64_t*>(value681 + 0x58);
                CachedValues_SetPermanentActorValueDirty(value781, arg2);
            }
        }
    }
}
}   // namespace ns_Actor_SetCachedActorValueDirty

// @f4 0x140df9070
namespace ns_Actor_GetUncachedPermanentActorValue {
// src: PC_PDB_2019 0x140df9070

// Types this unit uses that the shared headers do not declare yet (standards Q5 debt).
struct TESFullName;
struct TESDescription;

// The form-state bits of TESForm::flags, read one at a time.
struct TESFormFlagBits {
    unsigned int bit0 : 5;
    unsigned int bit5 : 1;
    unsigned int bit6 : 1;
    unsigned int bit7 : 25;
};

// TESForm: the base of every plugin form.
class TESForm {
public:
    virtual ~TESForm();
    void* pStatic;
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
    void* fullName_b;
    void* description_a;
    void* description_b;
    void* pModifiedCallback_a;
    void* pModifiedCallback_b;
    void* cFormEditorID_a;
    void* cFormEditorID_b;
    void* pDependentActorValues_a;
    void* pDependentActorValues_b;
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
    void* matrix_b;
    void* matrix_c;
    void* matrix_d;
    void* matrix_e;
    void* matrix_f;
    void* matrix_g;
    void* matrix_h;
    void* matrix_i;
    void* pWorldSpace;
    void* nodeName_a;
    void* nodeName_b;
};

// MagicTarget: the caster-facing half of an actor's magic.
class MagicTarget {
public:
    void* vtbl;
    void* unk08;
    void* unk10;
};

// ActorState: the shared state an actor and its reference share.
class ActorState {
public:
    void* vtbl;
    void* unk08;
};

// BSTEventSink: one link in a source's sink list.
template <class TEvent>
class BSTEventSink {
public:
    void* vtbl;
};

// BSTEventSource: the sink list an object fires events into.
template <class TEvent>
class BSTEventSource {
public:
    void* vtbl;
    void* pHead;
    void* pTail;
    void* pLock_a;
    void* pLock_b;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
};

// IPostAnimationChannelUpdateFunctor: callback into animation channel updates.
class IPostAnimationChannelUpdateFunctor {
public:
    void* vtbl;
};

// The events Actor subscribes to and fires.
struct BSMovementDataChangedEvent {
    void* unk00;
};
struct BSTransformDeltaEvent {
    void* unk00;
};
struct BSSubGraphActivationUpdate {
    void* unk00;
};
struct bhkCharacterMoveFinishEvent {
    void* unk00;
};
struct bhkNonSupportContactEvent {
    void* unk00;
};
struct bhkCharacterStateChangeEvent {
    void* unk00;
};
struct MovementMessageUpdateRequestImmediate {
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
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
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
    void* pEditorLocation;
    void* pCurrentProcess;
    void* pActorMover;
    void* pSpeakingAnimArchType;
    void* spMovementController;
    void* pInitialPackage;
    void* pCombatController;
    void* pVendorFaction;
    ActorValueStorage AVStorage;

private:
    float GetUncachedPermanentActorValue(const ActorValueInfo& arInfo) const;
};

// Actor::GetLocalModifiers is bound in the symbol map at 0x140df8ef0 under a decorated name
// (private, old mangling form) that this toolchain does not emit, so it is called through its
// placeholder name; the call passes 'this' in the first argument as a member call would.
extern Modifiers* Actor_GetLocalModifiers(const Actor* pActor, const ActorValueInfo& arInfo);

float Actor::GetUncachedPermanentActorValue(const ActorValueInfo& arInfo) const {
    float fCacheValue = GetCacheValue(arInfo);
    const Modifiers* pModifiers = Actor_GetLocalModifiers(this, arInfo);
    if (pModifiers == NULL) {
        pModifiers = AVStorage.GetModifiers(arInfo);
    }
    float fModifier = (pModifiers != NULL) ? pModifiers->fValue : 0.0f;
    return fModifier + fCacheValue;
}
}   // namespace ns_Actor_GetUncachedPermanentActorValue

// @f4 0x140df9490
namespace ns_Actor_CheckActorValueDamaged_Actor_ActorValueOwner {
extern "C" void Actor_CheckActorValueDamaged_float(void* self, void* a, float b, float c);

struct Cls {
    uint8_t unk00[0x58];
    void* vtable58;
};

extern "C" void Actor_CheckActorValueDamaged_Actor_ActorValueOwner(Cls* self, void* a)
{
    void* vt = self->vtable58;
    float f0 = reinterpret_cast<float(__fastcall*)(void*)>(reinterpret_cast<void**>(vt)[2])(reinterpret_cast<char*>(self) + 0x58);
    void* vt2 = self->vtable58;
    float f1 = reinterpret_cast<float(__fastcall*)(void*, void*)>(reinterpret_cast<void**>(vt2)[1])(reinterpret_cast<char*>(self) + 0x58, a);
    Actor_CheckActorValueDamaged_float(self, a, f0, f1 - f0);
}
}   // namespace ns_Actor_CheckActorValueDamaged_Actor_ActorValueOwner

// @f4 0x140df9650
namespace ns_Actor_ActorValueOwner_lambda_ab90c027_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int Actor_ActorValueOwner_lambda_ab90c027_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_ab90c027_operator_call

// @f4 0x140df9680
namespace ns_Actor_ActorValueOwner_lambda_1f78c9bf_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int Actor_ActorValueOwner_lambda_1f78c9bf_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_1f78c9bf_operator_call

// @f4 0x140df96a0
namespace ns_DragonSoulGained_QEventSource {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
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

// @f4 0x140df9740
namespace ns_DragonSoulGained_NotifyOfDragonSoulGained {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* DragonSoulGained_QEventSource();
void BSTEventSource_DragonSoulGained_Event_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void DragonSoulGained_NotifyOfDragonSoulGained()
{
    Scratch scratch;
    BSTEventSource_DragonSoulGained_Event_Notify(DragonSoulGained_QEventSource(), &scratch);
}
}   // namespace ns_DragonSoulGained_NotifyOfDragonSoulGained

// @f4 0x140df9770
namespace ns_SetCachedValueFlag {
uint64_t BSTSingletonImplicit_ActorValue_QInstance();

void SetCachedValueFlag(int64_t argument1,int64_t argument2,char argument3)

{

  int64_t value1;

  int64_t value2;

  value1 = *(int64_t *)(argument1 + 0x300);

  if (value1 != 0) {

    value2 = BSTSingletonImplicit_ActorValue_QInstance();

    if (argument2 == *(int64_t *)(value2 + 0xd8)) {

      value1 = *(int64_t *)(value1 + 0x58);

      if (value1 != 0) {

        if (argument3 != '\0') {

          *(uint32_t *)(value1 + 0x2c) = *(uint32_t *)(value1 + 0x2c) | 0x200000;

          return;

        }

        *(uint32_t *)(value1 + 0x2c) = *(uint32_t *)(value1 + 0x2c) & 0xffdfffff;

        return;

      }

    }

    else {

      value2 = BSTSingletonImplicit_ActorValue_QInstance();

      if (argument2 == *(int64_t *)(value2 + 8)) {

        value1 = *(int64_t *)(value1 + 0x58);

        if (value1 != 0) {

          if (argument3 != '\0') {

            *(uint32_t *)(value1 + 0x2c) = *(uint32_t *)(value1 + 0x2c) | 0x400000;

            return;

          }

          *(uint32_t *)(value1 + 0x2c) = *(uint32_t *)(value1 + 0x2c) & 0xffbfffff;

          return;

        }

      }

      else {

        value2 = BSTSingletonImplicit_ActorValue_QInstance();

        if (argument2 == *(int64_t *)(value2 + 0x240)) {

          value1 = *(int64_t *)(value1 + 0x58);

          if (value1 != 0) {

            if (argument3 != '\0') {

              *(uint32_t *)(value1 + 0x2c) = *(uint32_t *)(value1 + 0x2c) | 0x800000;

              return;

            }

            *(uint32_t *)(value1 + 0x2c) = *(uint32_t *)(value1 + 0x2c) & 0xff7fffff;

            return;

          }

        }

        else {

          value2 = BSTSingletonImplicit_ActorValue_QInstance();

          if ((argument2 == *(int64_t *)(value2 + 0x1d0)) &&

             (value1 = *(int64_t *)(value1 + 0x58), value1 != 0)) {

            if (argument3 != '\0') {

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

// @f4 0x140df98e0
namespace ns_Actor_ActorValueOwner_lambda_c2498440_operator_call {
void BShkbAnimationGraph_SetVariableImpl_float(char*, char*, float);
extern char FixedStrings_strReloadSpeedMult[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_ActorValueOwner_lambda_c2498440_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        float value3 = *reinterpret_cast<float*>(value2);
        BShkbAnimationGraph_SetVariableImpl_float(value1, FixedStrings_strReloadSpeedMult, value3);
    }
    return 1;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_c2498440_operator_call

// @f4 0x140df9920
namespace ns_AttackConditionModified {
class Unknown_Value;

// The value holder at 0x58 of the actor; the class is not identified yet.
class Unknown_Values {
public:
    virtual void Unk00();
    virtual float Unk08(Unknown_Value* value);
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30(int kind, Unknown_Value* value, float amount);
};

// The block at 0x418 of the actor; the class is not identified yet.
class Unknown_Data {
public:
    bool IsFlag19Set() const { return (unk1d8 >> 19) & 1; }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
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
    uint32_t unk1d8;
};

// The actor; the class is not identified yet.
class LocalUnknown {
public:
    uint64_t unk00;
    uint64_t unk08;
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
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    Unknown_Data* unk418;
};

// The table of values returned by BSTSingletonImplicit_ActorValue_QInstance; the class is not identified yet.
class Unknown {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Unknown_Value* unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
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
    Unknown_Value* unk118;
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
    Unknown_Value* unk1f8;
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
    Unknown_Value* unk328;
    Unknown_Value* unk330;
};

class UnknownCopy;

Unknown* BSTSingletonImplicit_ActorValue_QInstance();
float CombatFormulas_CalculateActorAimStability(LocalUnknown* actor);
void Actor_DropAddOnObjects(LocalUnknown* actor);
void ActorUtils_UnequipItems(LocalUnknown* actor, Unknown_Value* value);
void TESObjectREFR_AddKeyword(LocalUnknown* actor, UnknownCopy* sound);
void TESObjectREFR_RemoveKeyword(LocalUnknown* actor, UnknownCopy* sound);
void Actor_HandleDefaultAnimationsSwitch(LocalUnknown* actor);
void Actor_HandleItemEquip(LocalUnknown* actor, bool flag);

extern LocalUnknown* TESObjectREFR_pPlayerRefr;
extern bool bPlayerUnequipAttackCondition_uValue_str;
extern UnknownCopy* AttackInjuredRight_pForm;
extern UnknownCopy* AttackInjuredLeft_pForm;
extern UnknownCopy* AttackInjuredAlt1_pForm;
extern UnknownCopy* AttackInjuredAlt2_pForm;

// Reacts to a change of one of the actor's values.
void AttackConditionModified(LocalUnknown* actor, Unknown_Value* value, bool changed)
{
    if (changed && actor) {
        bool depleted = !(actor->unk58.Unk08(value) > 0.0f);
        if (actor == TESObjectREFR_pPlayerRefr) {
            Unknown_Value* current = BSTSingletonImplicit_ActorValue_QInstance()->unk20;
            Unknown_Value* target = BSTSingletonImplicit_ActorValue_QInstance()->unk20;
            actor->unk58.Unk30(1, target, CombatFormulas_CalculateActorAimStability(actor) - actor->unk58.Unk08(current));
            if (depleted && bPlayerUnequipAttackCondition_uValue_str && !actor->unk418->IsFlag19Set()) {
                ActorUtils_UnequipItems(actor, value);
            }
        } else if (depleted && !actor->unk418->IsFlag19Set()) {
            if (value == BSTSingletonImplicit_ActorValue_QInstance()->unk1f8) {
                Actor_DropAddOnObjects(actor);
            }
            ActorUtils_UnequipItems(actor, value);
        }
        UnknownCopy* sound = nullptr;
        if (value == BSTSingletonImplicit_ActorValue_QInstance()->unk1f8) {
            sound = AttackInjuredRight_pForm;
        } else if (value == BSTSingletonImplicit_ActorValue_QInstance()->unk118) {
            sound = AttackInjuredLeft_pForm;
        } else if (value == BSTSingletonImplicit_ActorValue_QInstance()->unk328) {
            sound = AttackInjuredAlt1_pForm;
        } else if (value == BSTSingletonImplicit_ActorValue_QInstance()->unk330) {
            sound = AttackInjuredAlt2_pForm;
        }
        if (sound) {
            if (depleted) {
                TESObjectREFR_AddKeyword(actor, sound);
            } else {
                TESObjectREFR_RemoveKeyword(actor, sound);
            }
        }
        Actor_HandleDefaultAnimationsSwitch(actor);
        Actor_HandleItemEquip(actor, false);
    }
}
}   // namespace ns_AttackConditionModified

// @f4 0x140df9ae0
namespace ns_MobilityConditionModified {
struct Actor;
struct BGSAction;

struct BGSKeyword;

struct ActorValueInfo;

struct ActionInputData { // ActionInput::Data  // src: PDB 1.10.155
    union {
        float fData;
        int iData;
        unsigned int uiData;
    };
};

struct ActionInput { // src: PDB 1.10.155
    void** vftable;
    void* spRef;
    void* spTargetRef;
    BGSAction* pAction;
    int ePriority;
    ActionInputData ActionData;
};

struct ActionOutput { // src: PDB 1.10.155
    BSFixedString AnimEvent;
    BSFixedString TargetAnimEvent;
    int iResult;
    void* pSequence;
    void* pAnimObjIdle;
    unsigned int uiSequenceIndex;
};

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

struct PlayerControls;

extern "C" {
extern const unsigned char BGSActionData_vftable[];
extern const unsigned char TESActionData_vftable[];
extern const unsigned char FixedStrings_ActorMobilityNotFullyCrippled[];
extern Actor* TESObjectREFR_pPlayerRefr;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern BGSKeyword* MobilityInjuredRight_pForm;
extern BGSKeyword* MobilityInjuredLeft_pForm;
extern BGSKeyword* ActionLegsHeal_pForm;
extern Actor* pPlayer_2;

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();                             // ActorValue::QInstance  // src: PDB 1.10.155
void ActionInput_dtor(ActionInput* pInput);                 // ActionInput::~ActionInput  // src: PDB 1.10.155
void ActionInput_ctor(ActionInput* pInput, int ePriority, Actor* arRef, BGSAction* pAction, void* pTargetRef,
                   ActionInputData actionData);          // ActionInput::ActionInput  // src: PDB 1.10.155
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
        && Actor_GetMobilityCrippled(pPlayer_2)
        && Actor_GetWantSprinting(pPlayer_2))
    {
        PlayerControls_DoAction(BSTSingletonSDMBase_pinstanceS_PlayerControls, 0x37, 2);
        PlayerCharacter_ToggleControllerSprint(pPlayer_2);
    }

    const BGSKeyword* injuredKeywords[2];
    injuredKeywords[0] = MobilityInjuredRight_pForm;
    injuredKeywords[1] = MobilityInjuredLeft_pForm;

    unsigned int injuredCount = 0;
    const BGSKeyword** ppKeyword = injuredKeywords;
    for (unsigned __int64 remaining = 2; remaining != 0; --remaining)
    {
        if (apActor->pKeywordFormVtbl->HasKeyword(&apActor->pKeywordFormVtbl, *ppKeyword, nullptr))
            ++injuredCount;
        ++ppKeyword;
    }

    const BGSKeyword* pMobilityKeyword = injuredKeywords[0];
    ActorValue* pValues = BSTSingletonImplicit_ActorValue_QInstance();
    if (arInfo != pValues->pRIGHT_MOBILITY_CONDITION)
    {
        pValues = BSTSingletonImplicit_ActorValue_QInstance();
        if (arInfo != pValues->pLEFT_MOBILITY_CONDITION)
            goto SetMovementState;
        pMobilityKeyword = injuredKeywords[1];
    }

    float fMobilityValue = 0.0f;
    if (pMobilityKeyword != nullptr)
    {
        if (!(apActor->pValueOwnerVtbl->GetActorValue(&apActor->pValueOwnerVtbl, arInfo) > fMobilityValue))
            TESObjectREFR_AddKeyword(apActor, pMobilityKeyword);
        else
            TESObjectREFR_RemoveKeyword(apActor, pMobilityKeyword);
    }

SetMovementState:
    unsigned int healedCount = 0;
    ppKeyword = injuredKeywords;
    for (unsigned __int64 remaining = 2; remaining != 0; --remaining)
    {
        if (apActor->pKeywordFormVtbl->HasKeyword(&apActor->pKeywordFormVtbl, *ppKeyword, nullptr))
            ++healedCount;
        ++ppKeyword;
    }

    if (injuredCount < 2)
    {
        if (healedCount == 2)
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

    if (injuredCount == 2 && healedCount < 2)
    {
        if (apActor != TESObjectREFR_pPlayerRefr && Actor_IsKnockedDown(apActor))
            apActor->State.nKnockState = 0;
        IAnimationGraphManagerHolder_SetGraphVariable_bool(&apActor->pAnimationGraphManagerHolder,
                      (const BSFixedString*)FixedStrings_ActorMobilityNotFullyCrippled, true);

        ActionInputData actionData;
        actionData.fData = 0.0f;
        TESActionData action;
        ActionInput_ctor(&action, 2, apActor, (BGSAction*)ActionLegsHeal_pForm, nullptr, actionData);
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

// @f4 0x140df9e20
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

// src: PC_PDB_2019 (BSTSingletonImplicit<T>)
template <class T>
struct BSTSingletonImplicit
{
    static T& QInstance();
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

// @f4 0x140df9f30
namespace ns_BrainConditionModified {
extern const float real_40400000;

struct Manager
{
    uint8_t unk00[0x10];
    void* unk10;
};

Manager* BSTSingletonImplicit_ActorValue_QInstance();

struct ValueSink
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void SetValue(void* owner, float value);
};

struct SinkOwner
{
    uint8_t unk00[0x58];
    ValueSink sink;

    int Actor_GetActorBaseAggression();
    void BrainConditionModified(bool enabled, float amount);
};

void SinkOwner::BrainConditionModified(bool enabled, float amount)
{
    if (enabled)
    {
        if (amount > 0.0f)
        {
            void* owner = BSTSingletonImplicit_ActorValue_QInstance()->unk10;
            sink.SetValue(owner, static_cast<float>(Actor_GetActorBaseAggression()));
        }
        else
        {
            void* owner = BSTSingletonImplicit_ActorValue_QInstance()->unk10;
            sink.SetValue(owner, real_40400000);
        }
    }
}
}   // namespace ns_BrainConditionModified

// @f4 0x140df9fe0
namespace ns_Actor_ActorValueOwner_lambda_8e475e2e_operator_call {
// Lambda body from Game/AI/Actor_ActorValueOwner.cpp (src: PC_PDB_2019 source file): restores one actor value by its
// restore rate times the elapsed time, skipping values flagged as not restored (ActorValueInfo::uFlags bit 28).
// The lambda's own name is not in the symbol map.

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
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

    Actor* pActor;          // 00
    float* pfTimeDelta;     // 08
};

BSContainer::ForEachResult RestoreActorValuesFunctor::Actor_ActorValueOwner_lambda_8e475e2e_operator_call(const ActorValueInfo& arInfo)
{
    if (!arInfo.GetNoRestore())
    {
        Actor* pOwner = pActor;
        float fTimeDelta = *pfTimeDelta;
        float fRate = pOwner->GetRestoreActorValueRate(arInfo);
        if (fRate > 0.0f)
            pOwner->kActorValueOwner.RestoreActorValue(arInfo, fRate * fTimeDelta);
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_8e475e2e_operator_call

// @f4 0x140dfa070
namespace ns_Actor_ActorValueOwner_lambda_41b1ae8c_operator_call {
struct Node
{
    Node* unknown000;
};

void Actor_ResetDamagePerSecond(void* object, void* target);

int Actor_ActorValueOwner_lambda_41b1ae8c_operator_call(Node* object, void* target)
{
    Actor_ResetDamagePerSecond(target, object->unknown000->unknown000);
    return 1;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_41b1ae8c_operator_call

// @f4 0x140dfa0b0
namespace ns_Actor_ActorValueOwner_lambda_14b1c3db_operator_call {
uint64_t ActorValueStorage_RemoveBaseActorValue(uint64_t, uint64_t);
uint64_t CachedValues_SetActorValueDirty(uint64_t, uint64_t);
uint64_t CachedValues_SetPermanentActorValueDirty(uint64_t, uint64_t);

uint32_t Actor_ActorValueOwner_lambda_14b1c3db_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(arg2 + 0x16c);
    if (!((static_cast<uint8_t>((value101 >> 15)) & 1) == 0)) {
        const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(value291 + 0x300);
        if (!(value321 == 0)) {
            const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value321 + 0x58);
            if (!(value441 == 0)) {
                CachedValues_SetActorValueDirty(value441, arg2);
                const uint64_t value611 = *reinterpret_cast<const uint64_t*>(arg1);
                const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value611 + 0x300);
                const uint64_t value741 = *reinterpret_cast<const uint64_t*>(value671 + 0x58);
                CachedValues_SetPermanentActorValueDirty(value741, arg2);
            }
        }
        const uint64_t value831 = *reinterpret_cast<const uint64_t*>(arg1);
        ActorValueStorage_RemoveBaseActorValue((value831 + 0x338), arg2);
    }
    return 1;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_14b1c3db_operator_call

// @f4 0x140dfa140
namespace ns_Actor_ActorValueOwner_lambda_2af2606a_operator_call {
uint64_t ActorValueStorage_RemoveBaseActorValue(uint64_t);
uint64_t CachedValues_SetPermanentActorValueDirty(uint64_t, uint64_t);
uint64_t CachedValues_SetActorValueDirty(uint64_t, uint64_t);

uint32_t Actor_ActorValueOwner_lambda_2af2606a_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
    ActorValueStorage_RemoveBaseActorValue((value131 + 0x338));
    const uint64_t value311 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value341 = *reinterpret_cast<const uint64_t*>(value311 + 0x300);
    if (!(value341 == 0)) {
        const uint64_t value461 = *reinterpret_cast<const uint64_t*>(value341 + 0x58);
        if (!(value461 == 0)) {
            const uint32_t value551 = *reinterpret_cast<const uint32_t*>(arg2 + 0x16c);
            if (!((static_cast<uint8_t>((value551 >> 4)) & 1) == 0)) {
                CachedValues_SetActorValueDirty(value461, arg2);
            }
            const uint32_t value761 = *reinterpret_cast<const uint32_t*>(arg2 + 0x16c);
            if (!((static_cast<uint8_t>((value761 >> 5)) & 1) == 0)) {
                const uint64_t value891 = *reinterpret_cast<const uint64_t*>(value311 + 0x300);
                const uint64_t value991 = *reinterpret_cast<const uint64_t*>(value891 + 0x58);
                CachedValues_SetPermanentActorValueDirty(value991, arg2);
            }
        }
    }
    return 1;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_2af2606a_operator_call

// @f4 0x140dfa260
namespace ns_Actor_ActorValueOwner_lambda_af428bcd_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool Actor_ActorValueOwner_lambda_af428bcd_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_af428bcd_operator_call

// @f4 0x140dfa2e0
namespace ns_Actor_ActorValueOwner_lambda_22a3eb46_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool Actor_ActorValueOwner_lambda_22a3eb46_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_22a3eb46_operator_call

// @f4 0x140dfa360
namespace ns_Actor_ActorValueOwner_lambda_789c3fc2_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool Actor_ActorValueOwner_lambda_789c3fc2_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_789c3fc2_operator_call

// @f4 0x140dfa3f0
namespace ns_Actor_ActorValueOwner_lambda_33fb3024_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Actor_ActorValueOwner_lambda_33fb3024_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_33fb3024_operator_call

// @f4 0x140dfa440
namespace ns_Actor_ActorValueOwner_lambda_33fb3024_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Actor_ActorValueOwner_lambda_33fb3024_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_33fb3024_helper_func_cdecl

// @f4 0x140dfa4c0
namespace ns_Actor_ActorValueOwner_lambda_297fc744_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool Actor_ActorValueOwner_lambda_297fc744_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_297fc744_operator_call

// @f4 0x140dfa4e0
namespace ns_Actor_ActorValueOwner_lambda_297fc744_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool Actor_ActorValueOwner_lambda_297fc744_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_297fc744_helper_func_cdecl

// @f4 0x140dfa530
namespace ns_Actor_ActorValueOwner_lambda_3d4dee58_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Actor_ActorValueOwner_lambda_3d4dee58_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_Actor_ActorValueOwner_lambda_3d4dee58_operator_call

// @f4 0x140dfa580
namespace ns_Actor_ActorValueOwner_lambda_3d4dee58_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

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
}   // namespace ns_Actor_ActorValueOwner_lambda_3d4dee58_helper_func_cdecl

// @f4 0x140dfa650
namespace ns_Actor_ActorValueOwner_lambda_178637ea_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int Actor_ActorValueOwner_lambda_178637ea_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_178637ea_operator_call

// @f4 0x140dfa690
namespace ns_Actor_ActorValueOwner_lambda_e63b9c32_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int Actor_ActorValueOwner_lambda_e63b9c32_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_e63b9c32_operator_call

// @f4 0x140dfa6d0
namespace ns_Actor_ActorValueOwner_lambda_3523f550_operator_call {
struct Target
{
    uint8_t unk00[0x16c];
    uint32_t flags;
    uint32_t type;
    bool Bit1() const { return ((flags >> 1) & 1) != 0; }
    bool Bit28() const { return ((flags >> 0x1c) & 1) != 0; }
};

struct Dispatcher
{
    virtual void unk00() {}
    virtual void unk08() {}
    virtual void unk10() {}
    virtual void unk18() {}
    virtual void unk20() {}
    virtual void unk28() {}
    virtual void unk30() {}
    virtual void unk38() {}
    virtual void unk40(Target* target, float amount) {}
};

struct Object
{
    uint8_t unk00[0x58];
    Dispatcher dispatcher;
};

struct FloatValue
{
    float value;
};

struct Node
{
    Object* object;
    FloatValue* scale;
};

struct TypeInfo
{
    uint32_t typeId;
};

struct Context
{
    TypeInfo* unk00;
    Node* unk08;
};

extern float Actor_GetRestoreActorValueRate(Object* object, Target* target);

// src: PC_PDB_2019 0x140dfa6d0
int Actor_ActorValueOwner_lambda_3523f550_operator_call(Context* context, Target* target)
{
    Context* savedContext = context;
    if (target != 0) {
        uint32_t typeId = context->unk00->typeId;
        if (typeId == 10 || target->type == typeId) {
            if (!target->Bit1()) {
                Node* node = savedContext->unk08;
                if (!target->Bit28()) {
                    float factor = node->scale->value;
                    Object* object = node->object;
                    float amount = Actor_GetRestoreActorValueRate(object, target);
                    if (amount > 0.0f) {
                        Dispatcher* dispatcher = &object->dispatcher;
                        dispatcher->unk40(target, amount * factor);
                    }
                }
            }
        }
    }
    return 1;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_3523f550_operator_call

// @f4 0x140dfa780
namespace ns_Actor_ActorValueOwner_lambda_9e2b9b08_operator_call {
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void* self, void** out);
extern "C" void Actor_ResetDamagePerSecond(void* self, void* arg);

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls {
    void*** vtblSlot;
};

extern "C" uint32_t Actor_ActorValueOwner_lambda_9e2b9b08_operator_call(Cls* self, void* arg)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(arg, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void** vtbl = *self->vtblSlot;
        void* method = *vtbl;
        Actor_ResetDamagePerSecond(ptr, method);
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** v = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(v[1])(rc);
        }
    }
    return true;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_9e2b9b08_operator_call

// @f4 0x140dfa820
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

struct Middle {
    uint8_t unk00[0x58];
    void* target;
};

void CachedValues_SetActorValueDirty(void* target, Actor* actor);
void CachedValues_SetPermanentActorValueDirty(void* target, Actor* actor);

struct Tracker {
    void ActorValueStorage_RemoveBaseActorValue(Actor* actor);
};

struct Manager {
    uint8_t unk000[0x300];
    Middle* middle;
    uint8_t unk308[0x30];
    Tracker tracker;
};

struct ManagerRef {
    Manager* manager;
};

struct Handler {
    uint32_t Actor_ActorValueOwner_lambda_2a9eff19_operator_call(Actor* actor);

    uint32_t* type;
    ManagerRef* ref;
};

// Registers actor with the manager when it matches.
uint32_t Handler::Actor_ActorValueOwner_lambda_2a9eff19_operator_call(Actor* actor) {
    if (actor) {
        uint32_t wanted = *type;
        if (wanted == 10 || actor->type == wanted) {
            if (!actor->IsDead()) {
                ManagerRef* owner = ref;
                if (actor->IsTracked()) {
                Middle* middle = owner->manager->middle;
                if (middle && middle->target) {
                    CachedValues_SetActorValueDirty(middle->target, actor);
                    CachedValues_SetPermanentActorValueDirty(owner->manager->middle->target, actor);
                }
                owner->manager->tracker.ActorValueStorage_RemoveBaseActorValue(actor);
                }
            }
        }
    }
    return 1;
}
}   // namespace ns_Actor_ActorValueOwner_lambda_2a9eff19_operator_call

// @f4 0x140dfa980
namespace ns_Actor_ActorValueOwner_lambda_98bcd23a_operator_call {
struct Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector
{
    void* unk00;
};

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

uint32_t Actor_ActorValueOwner_lambda_98bcd23a_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_Actor_ActorValueOwner_lambda_98bcd23a_operator_call

// @f4 0x140dfae90
namespace ns_Find_DragonSoulGained_Event_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_DragonSoulGained_Event_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_DragonSoulGained_Event_ArrayEqualFunctor

// @f4 0x140dfaee0
namespace ns_Find_BSTEventSink_DragonSoulGained_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_DragonSoulGained_Event(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_DragonSoulGained_Event

// @f4 0x140dfaf30
namespace ns_BSTArray_ForEach_lambda_9e2b9b08 {
class TESForm
{
public:
    virtual ~TESForm();

    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : object(0) {}

    T* object;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t& handle, NiPointer<TESObjectREFR>& out);
void Actor_ResetDamagePerSecond(TESObjectREFR* ref, void* target);

struct TargetHolder
{
    void* target;
};

struct ResetFunctor
{
    TargetHolder** holder;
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
        TESObjectREFR* refr = ref.object;
        if (refr)
        {
            Actor_ResetDamagePerSecond(refr, (*functor.holder)->target);
            refr->DecRefCount();
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_9e2b9b08

// @f4 0x140dfaff0
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_f6fdfcdd {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_eaa6391d_lambda_ebdcf8e3(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_f6fdfcdd(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_eaa6391d_lambda_ebdcf8e3(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_f6fdfcdd

// @f4 0x140dfb070
namespace ns_BSTArray_ForEach_HoldWardSpellsActiveEffectVisitor {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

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

// src: PC_PDB_2019 (class and member names)
template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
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

// @f4 0x140dfb100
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

// @f4 0x140dfb120
namespace ns_MagicTarget_ForEachActiveEffect_HoldWardSpellsActiveEffectVisitor {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_HoldWardSpellsActiveEffectVisitor(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_HoldWardSpellsActiveEffectVisitor(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_HoldWardSpellsActiveEffectVisitor(node, arg);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_HoldWardSpellsActiveEffectVisitor

// @f4 0x140dfb160
namespace ns_ActorValue_ForEachActorValue_lambda_14b1c3db {
struct ActorValueInfo {
    uint8_t unk000[0x16c];
    uint32_t flags;
    int32_t kind;
};
typedef ActorValueInfo AVI;

struct ArrayIter {
    AVI** ptr;
    AVI* operator*() const { return *ptr; }
    void operator++() { ++ptr; }
    bool operator!=(const ArrayIter& o) const { return ptr != o.ptr; }
};

struct AVArray {
    AVI** data;
    uint64_t capacity;
    uint32_t size;
    ArrayIter begin() { AVI** first = 0; if (size) first = data; ArrayIter r = { first }; return r; }
    ArrayIter end() { AVI** last; if (!size) last = 0; else last = data + size; ArrayIter r = { last }; return r; }
};

struct Bridge { uint8_t unk000[0x58]; void* sink; };
struct Storage { uint32_t unk; };
struct OwnerLink {
    uint8_t unk000[0x300];
    Bridge* bridge;
    uint8_t unk308[0x30];
    uint32_t unk338;
};
struct Owner { OwnerLink* link; };

struct ActorValue {
    uint8_t unk000[0x438];
    AVArray mode5;
};
struct GlobalConfig {
    uint8_t unk000[0x998];
    AVArray all;
};

extern GlobalConfig* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();
int Actor_ActorValueOwner_lambda_14b1c3db_operator_call(Owner* owner, AVI* item);
void CachedValues_SetActorValueDirty(void* sink, AVI* item);
void CachedValues_SetPermanentActorValueDirty(void* sink, AVI* item);
void ActorValueStorage_RemoveBaseActorValue(uint32_t* field, AVI* item);

void ActorValue_ForEachActorValue_lambda_14b1c3db(Owner* owner, int type)
{
    if (type == 5) {
        ActorValue* av = BSTSingletonImplicit_ActorValue_QInstance();
        for (AVI* info : av->mode5) {
            if (!info)
                continue;
            if (!Actor_ActorValueOwner_lambda_14b1c3db_operator_call(owner, info))
                return;
        }
        return;
    }
    GlobalConfig* cfg = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    for (AVI* info : cfg->all) {
        if (!info)
            continue;
        if (type == 10 || info->kind == type) {
            uint32_t flags = info->flags;
            if (!((uint8_t)(flags >> 1) & 1) && ((uint8_t)(flags >> 15) & 1)) {
                if (owner->link->bridge && owner->link->bridge->sink) {
                    CachedValues_SetActorValueDirty(owner->link->bridge->sink, info);
                    CachedValues_SetPermanentActorValueDirty(owner->link->bridge->sink, info);
                }
                ActorValueStorage_RemoveBaseActorValue(&owner->link->unk338, info);
            }
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_14b1c3db

// @f4 0x140dfb2a0
namespace ns_ActorValue_ForEachActorValue_lambda_2af2606a {
// addr: 0x140bb2c10
// src: public symbol name, PC_PDB_2019 0x140bb2c10
// ActorValue::ForEachActorValue<lambda>(arFunctor, aeType)

struct ActorValueInfo
{
    char pad000[0x16c];
    unsigned int flags;
    int type;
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
            if (info && (aeType == 10 || info->type == aeType) && !(bool)((info->flags >> 1) & 1))
            {
                if (!Actor_ActorValueOwner_lambda_2af2606a_operator_call(&arFunctor, info))
                    return;
            }
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_2af2606a

// @f4 0x140dfb380
namespace ns_ActorValue_ForEachActorValue_lambda_8e475e2e {
class ActorValueInfo;

// src: PC_PDB_2019 (singleton accessor)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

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
        kCondition = 5,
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
    FormArray<ActorValueInfo*> conditionValues;
};

// src: RTTI (base classes) and reasoned member layout
class TESFullName : public BaseFormComponent
{
    BSFixedString fullName;
};

class TESDescription : public BaseFormComponent
{
    uint64_t unk08;
    uint64_t unk10;
};

class ActorValueInfo : public TESForm, public TESFullName, public TESDescription
{
    BSFixedString editorID;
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
    uint32_t unk168;

public:
    enum FlagBit { kSkipTypeScanBit = 1, kNoRestoreBit = 28 };

    uint32_t flags;
    ActorValue::AVType type;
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

// src: RTTI (base subobjects)
class BSHandleRefObject : public NiRefObject {};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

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
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;

public:
    enum { kActorValueInfo = 0x62, kFormTypeCount = 0xA2 };
    FormArray<TESForm*> forms[kFormTypeCount];
};

extern "C" TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// src: PC_PDB_2019 0x140dfb380
class lambda_8e475e2eb9a25bc1d065771c1bee637f
{
public:
    Actor* actor;
    const float* elapsedTime;
};

// src: PC_PDB_2019 0x140dfb380
template <>
void ActorValue::ForEachActorValue(const lambda_8e475e2eb9a25bc1d065771c1bee637f& arFunctor,
                                  ActorValue::AVType aeType)
{
    if (aeType == kCondition) {
        const auto& values = QInstance().conditionValues;
        for (const ActorValueInfo* info : values) {
            if (info) {
                const auto flags = info->flags;
                const auto restoreFlag = static_cast<uint8_t>(flags >> ActorValueInfo::kNoRestoreBit);
                if (!(restoreFlag & 1)) {
                    Actor* actor = arFunctor.actor;
                    const __m128 elapsed = _mm_load_ss(arFunctor.elapsedTime);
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
        if (info && (aeType == kAll || info->type == aeType)) {
            const auto flags = info->flags;
            const auto typeFlag = static_cast<uint8_t>(flags >> ActorValueInfo::kSkipTypeScanBit);
            if (!(typeFlag & 1)) {
                const auto restoreFlag = static_cast<uint8_t>(flags >> ActorValueInfo::kNoRestoreBit);
                if (!(restoreFlag & 1)) {
                    Actor* actor = arFunctor.actor;
                    const float elapsed = _mm_cvtss_f32(_mm_load_ss(arFunctor.elapsedTime));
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

// @f4 0x140dfb5f0
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_c2498440 {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_c2498440: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2498440, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result {
public:
    virtual ~Result();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2498440(Result* a_result, void* a_arg);

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_c2498440(void* a_arg);
};

void Object::IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_c2498440(void* a_arg)
{
    Result* result = 0;
    if (Unk04(&result)) {
        BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2498440(result, a_arg);
    }
    Result* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_c2498440

// @f4 0x140dfb640
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_eaa6391d_lambda_ebdcf8e3 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_eaa6391d_lambda_ebdcf8e3(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_eaa6391d_lambda_ebdcf8e3(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_eaa6391d_lambda_ebdcf8e3

// @f4 0x140dfb710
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

struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    ItemList lists[1];
};

struct Query {
    const int* wanted;
    void* target;
};

int Actor_ActorValueOwner_lambda_2af2606a_operator_call(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void TESDataHandler_ForEachFormOfType_lambda_0a1bb529(Owner* owner, int index, Query* query) {
    for (Item* item : owner->lists[index]) {
        if (item) {
            int kind = *query->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (Actor_ActorValueOwner_lambda_2af2606a_operator_call(query->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_0a1bb529

// @f4 0x140dfb7a0
namespace ns_TESDataHandler_ForEachFormOfType_lambda_2a9eff19 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int Actor_ActorValueOwner_lambda_2a9eff19_operator_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_lambda_2a9eff19(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && Actor_ActorValueOwner_lambda_2a9eff19_operator_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_2a9eff19

// @f4 0x140dfb810
namespace ns_TESDataHandler_ForEachFormOfType_lambda_3523f550 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int Actor_ActorValueOwner_lambda_3523f550_operator_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_lambda_3523f550(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && Actor_ActorValueOwner_lambda_3523f550_operator_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_3523f550

// @f4 0x140dfb880
namespace ns_ProcessLists_ForEachHighActor_lambda_41b1ae8c {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x40.  src: reasoned name
struct Owner {
    char unknown000[0x40];
    Member member;

    void ProcessLists_ForEachHighActor_lambda_41b1ae8c(Arg* arg);
};

void BSTArray_ForEach_lambda_9e2b9b08(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void Owner::ProcessLists_ForEachHighActor_lambda_41b1ae8c(Arg* arg)
{
    Arg* copy = arg;
    BSTArray_ForEach_lambda_9e2b9b08(&member, &copy);
}
}   // namespace ns_ProcessLists_ForEachHighActor_lambda_41b1ae8c

// @f4 0x140dfb8a0
namespace ns_Actor_ForEachMagicCaster_InterruptWardSpellsMagicCasterVisitor {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" bool MagicItem_HasActorValueEffect(void* a, void* b);
extern "C" void MagicCaster_InterruptCast(void* self, int flag);

struct Cls {
    uint8_t unk00[0x3c8];
    void* slots[4];
};

extern "C" void Actor_ForEachMagicCaster_InterruptWardSpellsMagicCasterVisitor(Cls* self)
{
    void** slot = self->slots;
    uint64_t count = 4;
    do {
        void* rbx = *slot;
        if (rbx != nullptr) {
            void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x28);
            if (rcx != nullptr) {
                void** vtbl = *reinterpret_cast<void***>(rcx);
                int result = reinterpret_cast<int(*)(void*)>(vtbl[0x348 / 8])(rcx);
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

// @f4 0x140dfb920
namespace ns_BGSBodyPartData_ForEachPart_lambda_2ce5df49 {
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
    BodyPart* parts[26];       // 0x58 pPartArray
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
    uint8_t* result;       // 0x00 bresult
    ActorValueHolder* actor; // 0x08 __this
};

// Visits each body part until the visitor asks to stop.
// BGSBodyPartData::ForEachPart<Actor::IsCrippled::lambda>  src: PDB 1.10.155
void BGSBodyPartData_ForEachPart_lambda_2ce5df49(BodyPartData* self, CrippledVisitor* visitor)
{
    bool keepGoing = true;
    unsigned int index = 0;
    BodyPart** part = self->parts;
    do
    {
        if (!keepGoing)
            break;
        if (*part != nullptr)
        {
            void* actorValue = (*part)->actorValue;
            int crippled = actorValue != nullptr &&
                !(((float (*)(ValueOwner*, void*))visitor->actor->valueOwner.vtable[1])(
                    &visitor->actor->valueOwner, actorValue) > 0.0f);
            *visitor->result = static_cast<uint8_t>(crippled);
            keepGoing = !*visitor->result;
        }
        ++index;
        ++part;
    } while (index < 26);
}
}   // namespace ns_BGSBodyPartData_ForEachPart_lambda_2ce5df49

// @f4 0x140dfb9b0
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
bool IsInArray(BSTEventSinkDragonSoulGained_EventPtrArray& array, BSTEventSinkDragonSoulGained_Event*& key, BSTEventSinkDragonSoulGained_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkDragonSoulGained_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_DragonSoulGained_Event_ArrayEqualFunctor

// @f4 0x140dfba10
namespace ns_IsInArray_BSTEventSink_DragonSoulGained_Event {
struct BSTEventSinkDragonSoulGained_Event;  // BSTEventSink<DragonSoulGained::Event>

// BSTArray<BSTEventSink<DragonSoulGained::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDragonSoulGained_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkDragonSoulGained_EventPtrArray& array, BSTEventSinkDragonSoulGained_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDragonSoulGained_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_DragonSoulGained_Event

// @f4 0x140dfba70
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

// @f4 0x140dfbab0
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
struct LockedLists140DFBAB0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DFBAB0();
};

// Starts unlocked with empty lists.
LockedLists140DFBAB0::LockedLists140DFBAB0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_DragonSoulGained_Event_ctor

// @f4 0x140dfbb60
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

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_DragonSoulGained_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_DragonSoulGained_Event_dtor

// @f4 0x140dfbcb0
namespace ns_HoldWardSpellsActiveEffectVisitor_operator_call {
extern "C" void* ActiveEffect_QEffectSetting(void* self);
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" void AccumulatingValueModifierEffect_BeginHold(void* self);

extern "C" int HoldWardSpellsActiveEffectVisitor_operator_call(void* a1, void** a2)
{
    void* p = *a2;
    if (p != nullptr) {
        void* r = ActiveEffect_QEffectSetting(p);
        if (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(r) + 0xd0) == 0x20) {
            void* q = *a2;
            void* s = BSTSingletonImplicit_ActorValue_QInstance();
            void* t = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(s) + 0x270);
            if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(q) + 0x98) == t) {
                AccumulatingValueModifierEffect_BeginHold(q);
            }
        }
    }
    return 1;
}
}   // namespace ns_HoldWardSpellsActiveEffectVisitor_operator_call

// @f4 0x140dfbd00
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
struct ProcessTable {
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
    void* key;
};

// The caller's argument holds the target object at offset 0x28.
struct CallerArg {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    GameObj* obj;
};

extern "C" ProcessTable* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" bool MagicItem_HasActorValueEffect(GameObj* object, void* key);
extern "C" void MagicCaster_InterruptCast(CallerArg* arg, int mode);

// Returns true on every path; the checks gate the side effects only.
bool InterruptWardSpellsMagicCasterVisitor_operator_call(void* owner, CallerArg* arg) {
    if (!arg)
        return true;

    GameObj* obj = arg->obj;
    if (!obj)
        return true;

    GameObjVTable* vt = obj->vtable;
    if (vt->slot348(obj) != 2)
        return true;

    ProcessTable* table = BSTSingletonImplicit_ActorValue_QInstance();
    if (!MagicItem_HasActorValueEffect(arg->obj, table->key))
        return true;

    MagicCaster_InterruptCast(arg, 0);
    return true;
}
}   // namespace ns_InterruptWardSpellsMagicCasterVisitor_operator_call

// @f4 0x140dfbd70
namespace ns_ModBaseActorValueFunctor_operator_call {
extern "C" void ActorValueStorage_GetBaseValueAt(void* self, void* a, float* out);
extern "C" void ActorValueStorage_SetBaseActorValue(void* self, void* a, float value);

struct Cls {
    void* unk00;
    void* unk08;
    float unk10;
};

extern "C" float ModBaseActorValueFunctor_operator_call(Cls* self)
{
    float local = 0.0f;
    ActorValueStorage_GetBaseValueAt(static_cast<uint8_t*>(self->unk00) + 0x338, self->unk08, &local);
    float value = local + self->unk10;
    ActorValueStorage_SetBaseActorValue(static_cast<uint8_t*>(self->unk00) + 0x338, self->unk08, value);
    return value - local;
}
}   // namespace ns_ModBaseActorValueFunctor_operator_call

// @f4 0x140dfbde0
namespace ns_SetBaseActorValueFunctor_operator_call {
extern "C" void ActorValueStorage_GetBaseValueAt(void* self, void* a, float* out);
extern "C" void ActorValueStorage_SetBaseActorValue(void* self, void* a, float b);

struct Cls {
    void* ptr00;
    void* ptr08;
    float f10;
};

extern "C" float SetBaseActorValueFunctor_operator_call(Cls* self)
{
    float local = 0.0f;
    ActorValueStorage_GetBaseValueAt(reinterpret_cast<uint8_t*>(self->ptr00) + 0x338, self->ptr08, &local);
    ActorValueStorage_SetBaseActorValue(reinterpret_cast<uint8_t*>(self->ptr00) + 0x338, self->ptr08, self->f10);
    return self->f10 - local;
}
}   // namespace ns_SetBaseActorValueFunctor_operator_call

// @f4 0x140dfbe40
namespace ns_BSTArray_BSTEventSink_DragonSoulGained_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_DragonSoulGained_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_DragonSoulGained_Event_BSTArrayHeapAllocator_Add

// @f4 0x140dfbea0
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

// @f4 0x140dfbee0
namespace ns_BSTArray_BSTEventSink_DragonSoulGained_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkDragonSoulGained_Event;  // BSTEventSink<DragonSoulGained::Event>

// BSTArray<BSTEventSink<DragonSoulGained::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDragonSoulGained_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkDragonSoulGained_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_DragonSoulGained_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140dfbf10
namespace ns_BSTArray_DestructItems_DragonSoulGained {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_DragonSoulGained()
{
}
}   // namespace ns_BSTArray_DestructItems_DragonSoulGained

// @f4 0x140dfbf20
namespace ns_Actor_GetBaseActorValueDirect {
struct Object;

struct Object
{
    uint8_t pad0[0x338];
    unsigned char m8; // +0x8
};

void ActorValueStorage_GetBaseValueAt(void*);

void Actor_GetBaseActorValueDirect(Object* apArg1)
{
    ActorValueStorage_GetBaseValueAt(&apArg1->m8);
}
}   // namespace ns_Actor_GetBaseActorValueDirect

// @f4 0x140dfbf30
namespace ns_BSTArray_MoveItems_DragonSoulGained {
struct BSTEventSinkDragonSoulGained_Event;  // BSTEventSink<DragonSoulGained::Event>

// BSTArray<BSTEventSink<DragonSoulGained::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDragonSoulGained_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkDragonSoulGained_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkDragonSoulGained_Event*));
}
}   // namespace ns_BSTArray_MoveItems_DragonSoulGained

// @f4 0x140dfbf60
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

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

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
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_DragonSoulGained_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_DragonSoulGained_Event_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_DragonSoulGained_Event_Notify

// @f4 0x140dfc260
namespace ns_ActorValue_QBRAIN_CONDITION {
struct Ret {
    char m_pad_0x0[0x78];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
void* ActorValue_QBRAIN_CONDITION() { return *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x78); }
}   // namespace ns_ActorValue_QBRAIN_CONDITION

// @f4 0x140dfc290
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

// @f4 0x140dfc2b0
namespace ns_ActorValue_QCONDITION_RATE_MULT {
struct ActorValueInfo;
// The actor value singletons.
struct ActorValues {
    char pad000[0x2d8];
    ActorValueInfo* value2d8;  // 2D8
};
ActorValues* BSTSingletonImplicit_ActorValue_QInstance();

// The actor value at slot 0x2d8 of the actor value list.
ActorValueInfo* ActorValue_QCONDITION_RATE_MULT()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value2d8;
}
}   // namespace ns_ActorValue_QCONDITION_RATE_MULT

// @f4 0x140dfc310
namespace ns_ActorValue_QFATIGUE_AP_MAX {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot1D8() {
    return BSTSingletonImplicit_ActorValue_QInstance()[59];
}
}   // namespace ns_ActorValue_QFATIGUE_AP_MAX

// @f4 0x140dfc330
namespace ns_ActorValue_QFATIGUE_RATE_MULT {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot2D0() {
    return BSTSingletonImplicit_ActorValue_QInstance()[90];
}
}   // namespace ns_ActorValue_QFATIGUE_RATE_MULT

// @f4 0x140dfc350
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

// @f4 0x140dfc380
namespace ns_ActorValue_QRADS_RATE_MULT {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot2C0() {
    return BSTSingletonImplicit_ActorValue_QInstance()[88];
}
}   // namespace ns_ActorValue_QRADS_RATE_MULT

// @f4 0x140dfc3a0
namespace ns_ActorValue_QRAD_HEALTH_MAX {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot1C8() {
    return BSTSingletonImplicit_ActorValue_QInstance()[57];
}
}   // namespace ns_ActorValue_QRAD_HEALTH_MAX

// @f4 0x140dfc3c0
namespace ns_ActorValue_QRESTORE_FATIGUE_RATE {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot2C8() {
    return BSTSingletonImplicit_ActorValue_QInstance()[89];
}
}   // namespace ns_ActorValue_QRESTORE_FATIGUE_RATE

// @f4 0x140dfc3e0
namespace ns_ActorValue_QRESTORE_RADS_RATE {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot2B8() {
    return BSTSingletonImplicit_ActorValue_QInstance()[87];
}
}   // namespace ns_ActorValue_QRESTORE_RADS_RATE

// @f4 0x140dfc410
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
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_DragonSoulGained_Event_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_DragonSoulGained_Event_RegisterSink

// @f4 0x140dfc5c0
namespace ns_BSTArray_RemoveFast_DragonSoulGained {
void BSTArray_RemoveFast_DragonSoulGained(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_DragonSoulGained

// @f4 0x140dfc6a0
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
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_DragonSoulGained(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_DragonSoulGained_Event_UnregisterSink

// @f4 0x142aa69d0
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

// @f4 0x142aa6a00
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Actor_ActorValueOwner {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Actor_ActorValueOwner()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Actor_ActorValueOwner

// @f4 0x142aa6a10
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Actor_ActorValueOwner {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Actor_ActorValueOwner

// @f4 0x142aa6a60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_ActorValueOwner {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_ActorValueOwner();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_ActorValueOwner()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_ActorValueOwner);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_ActorValueOwner

// @f4 0x142aa6a70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_ActorValueOwner {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_ActorValueOwner();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_ActorValueOwner()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_ActorValueOwner);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_ActorValueOwner

// @f4 0x142aa6a80
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_ActorValueOwner {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_ActorValueOwner();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_ActorValueOwner()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_ActorValueOwner);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_ActorValueOwner

// @f4 0x142aa6a90
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_ActorValueOwner {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_ActorValueOwner();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_ActorValueOwner()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_ActorValueOwner);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_ActorValueOwner

// @f4 0x142aa6aa0
namespace ns_init_BSAttachTechniques_AttachTechniqueM_Actor_ActorValueOwner {
void atexit_BSAttachTechniques_AttachTechniqueM_Actor_ActorValueOwner();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSAttachTechniques_AttachTechniqueM_Actor_ActorValueOwner()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_Actor_ActorValueOwner);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_Actor_ActorValueOwner

// @f4 0x142aa6ab0
namespace ns_init_DEG_15_Actor_ActorValueOwner {
extern float DEG_1_Actor_ActorValueOwner;
extern float real_41700000;
extern float DEG_15_Actor_ActorValueOwner;

void init_DEG_15_Actor_ActorValueOwner()
{
	DEG_15_Actor_ActorValueOwner = real_41700000 * DEG_1_Actor_ActorValueOwner;
}
}   // namespace ns_init_DEG_15_Actor_ActorValueOwner

// @f4 0x142aa6ad0
namespace ns_init_DEG_1_Actor_ActorValueOwner {
extern float DEG_TO_RAD_Actor_ActorValueOwner;
extern float DEG_1_Actor_ActorValueOwner;

void init_DEG_1_Actor_ActorValueOwner()
{
    DEG_1_Actor_ActorValueOwner = DEG_TO_RAD_Actor_ActorValueOwner;
}
}   // namespace ns_init_DEG_1_Actor_ActorValueOwner

// @f4 0x142aa6af0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_Actor_ActorValueOwner {
extern unsigned char EmptyIdentifierSC_Actor_ActorValueOwner[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Actor_ActorValueOwner()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Actor_ActorValueOwner, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_Actor_ActorValueOwner

// @f4 0x142aa6b60
namespace ns_init_bhkConvert_fBS2HkScaleSC_Actor_ActorValueOwner {
extern float fHk2BSScaleSC_Actor_ActorValueOwner;
extern float fBS2HkScaleSC_Actor_ActorValueOwner;

float init_bhkConvert_fBS2HkScaleSC_Actor_ActorValueOwner()
{
    fBS2HkScaleSC_Actor_ActorValueOwner = 1.0f / fHk2BSScaleSC_Actor_ActorValueOwner;
    return 1.0f / fHk2BSScaleSC_Actor_ActorValueOwner;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_Actor_ActorValueOwner

// @f4 0x142aa6b80
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Actor_ActorValueOwner {
extern float DEG_15_Actor_ActorValueOwner;
extern float fMaxAngleToConsiderForwardC_Actor_ActorValueOwner;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_Actor_ActorValueOwner()
{
    fMaxAngleToConsiderForwardC_Actor_ActorValueOwner = DEG_15_Actor_ActorValueOwner;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Actor_ActorValueOwner

// @f4 0x142aa6ba0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor_ActorValueOwner {
extern float DEG_15_Actor_ActorValueOwner;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor_ActorValueOwner;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor_ActorValueOwner()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor_ActorValueOwner = DEG_15_Actor_ActorValueOwner;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor_ActorValueOwner

// @f4 0x142aa6bc0
namespace ns_init_Movement_Constants_fSmallAngleS_Actor_ActorValueOwner {
extern float DEG_1_Actor_ActorValueOwner;
extern float fSmallAngleS_Actor_ActorValueOwner;

void init_Movement_Constants_fSmallAngleS_Actor_ActorValueOwner()
{
    fSmallAngleS_Actor_ActorValueOwner = DEG_1_Actor_ActorValueOwner;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_Actor_ActorValueOwner

// @f4 0x142aa6be0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Actor_ActorValueOwner {
extern float DEG_1_Actor_ActorValueOwner;
extern float fSmallAngleSpeedS_Actor_ActorValueOwner;

void init_Movement_Constants_fSmallAngleSpeedS_Actor_ActorValueOwner()
{
    fSmallAngleSpeedS_Actor_ActorValueOwner = DEG_1_Actor_ActorValueOwner;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Actor_ActorValueOwner

// @f4 0x142aa6c00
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

// @f4 0x142aa6c30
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
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_ActorValueOwner {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_ActorValueOwner

// @f4 0x142bde820
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_ActorValueOwner {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_ActorValueOwner()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_ActorValueOwner

// @f4 0x142bde830
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_ActorValueOwner {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_ActorValueOwner()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_ActorValueOwner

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
