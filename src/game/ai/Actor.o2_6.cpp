// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include <type_traits>
#include <atomic>
#include "NiObject.h"
#include "BSTArray.h"

// @f4 0x140da4260
namespace ns_Actor_AddBackCrime {
struct Crime;
struct Actor;

struct Crime
{
    uint8_t unknown000[0xc];
    int unknown00c;
    uint8_t unknown010[0x50];
    void* unknown060;
};

struct Actor
{
    void AddBackCrime(Crime*);

    uint8_t unknown000[0x100];
    void* unknown100;
};

extern uint64_t BSTSingletonSDMBase_pinstanceS_15;
extern uint64_t BSTSingletonSDMBase_pinstanceS_34;
extern uint32_t hPlayer_2;
void ExtraDataList_AddToPlayerCrimeList(void*, Crime*, float);  // ExtraDataList::AddToPlayerCrimeList (src: PDB 1.10.155)
void TESFaction_SetPCAnEnemy(void*, bool, bool);  // TESFaction::SetPCAnEnemy (src: PDB 1.10.155)
float Calendar_GetHour(uint64_t);  // Calendar::GetHour (src: PDB 1.10.155)
void ProcessLists_AddtoGlobalCrimeList(uint64_t, Crime*);  // ProcessLists::AddtoGlobalCrimeList (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names)
void Actor::AddBackCrime(Crime* crime)
{
    void* object;
    float amount;

    if (crime->unknown060 != NULL)
    {
        TESFaction_SetPCAnEnemy(crime->unknown060, true, true);
    }
    ProcessLists_AddtoGlobalCrimeList(BSTSingletonSDMBase_pinstanceS_15, crime);
    if (crime->unknown00c == hPlayer_2)
    {
        object = this->unknown100;
        amount = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_34);
        ExtraDataList_AddToPlayerCrimeList(object, crime, amount);
    }
}
}   // namespace ns_Actor_AddBackCrime

// @f4 0x140da42e0
namespace ns_Actor_HasFactionThatCaresAboutCrime {
extern "C" void* Actor_GetCrimeTrackingFaction(void* self);
extern "C" bool TESFaction_IsFactionInCrimeGroup(void* a, void* b);

extern "C" bool Actor_HasFactionThatCaresAboutCrime(void* self, void* other)
{
    void* result = Actor_GetCrimeTrackingFaction(self);
    if (result != nullptr) {
        if (result == other) {
            return true;
        }
        return TESFaction_IsFactionInCrimeGroup(result, other);
    }
    return false;
}
}   // namespace ns_Actor_HasFactionThatCaresAboutCrime

// @f4 0x140da4320
namespace ns_Actor_GetNPC {
struct Obj {
    char m_pad_0x0[0xe0];
    void* m_value;
};

void* Actor_GetNPC(Obj* self) { return self->m_value; }
}   // namespace ns_Actor_GetNPC

// @f4 0x140da4330
namespace ns_Actor_IsUnique {
struct Result0;

struct Result0
{
	char pad00[0x70];
	unsigned int u70;
};

Result0* TESObjectREFR_GetOriginalObjectReference();

unsigned char Actor_IsUnique()
{
	Result0* r0 = TESObjectREFR_GetOriginalObjectReference();
	Result0* v0 = r0;
	if (v0)
	{
	unsigned int v1 = v0->u70 >> 5;
	if (((unsigned char)(v1) & 1))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_Actor_IsUnique

// @f4 0x140da4360
namespace ns_Actor_ShouldQueueEquipObject {
// addr: 0x140da4360
// src: PC_PDB_2019 0x140da4360
// src: public symbol name, PC_PDB_2019 0x140da4360

// ExtraDataList
struct ExtraDataList_140da4360;

// AIProcess
struct AIProcess_140da4360
{
    char pad000[0xdf];
    unsigned char ucProcessLevel;   // 0xdf
};

// save/load game state
struct SaveLoadGame_140da4360
{
    char pad000[0x360];
    unsigned int iGlobalFlags;      // 0x360
};

// TESBoundObject
struct TESBoundObject_140da4360
{
    char pad000[0x1a];
    unsigned char cFormType;        // 0x1a
};

// Actor
struct Actor_140da4360
{
    char pad000[0x100];
    ExtraDataList_140da4360* spExtraList;     // 0x100
    char pad108[0x1f8];
    AIProcess_140da4360* pCurrentProcess;     // 0x300

    // ShouldQueueEquipObject
    bool Actor_ShouldQueueEquipObject(TESBoundObject_140da4360* apObject) const;
};

extern "C" {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_26;              // UI singleton instance
extern SaveLoadGame_140da4360* pSaveLoadGame_2;       // save/load game state
// ExtraDataList::HasExtra
bool ExtraDataList_HasExtra(ExtraDataList_140da4360* apList, unsigned char aType);
// ExtraDataList::GetPowerArmorState
unsigned char ExtraDataList_GetPowerArmorState(ExtraDataList_140da4360* apList);
}

bool Actor_140da4360::Actor_ShouldQueueEquipObject(TESBoundObject_140da4360* apObject) const
{
    bool shouldQueue = true;

    switch (apObject->cFormType)
    {
    case 0x1a:
    case 0x1d:
    case 0x22:
    case 0x2b:
    case 0x2c:
    case 0x33:
        if (pCurrentProcess == nullptr
            || pCurrentProcess->ucProcessLevel > 1
            || *(unsigned int*)((unsigned __int64)BSTSingletonSDMBase_pinstanceS_26 + 0x1e0) > 0
            || ((unsigned char)(pSaveLoadGame_2->iGlobalFlags >> 1) & 1) != 0
            || (ExtraDataList_HasExtra(spExtraList, 0xbb)
                && ExtraDataList_GetPowerArmorState(spExtraList) != 2))
        {
            shouldQueue = false;
        }
        break;
    case 0x1e:
    case 0x21:
    case 0x30:
        shouldQueue = false;
        break;
    default:
        break;
    }

    return shouldQueue;
}
}   // namespace ns_Actor_ShouldQueueEquipObject

// @f4 0x140da4430
namespace ns_Actor_QueueEquipObject {
struct Actor;
struct TESBoundObject;
struct ObjectEquipParams;
struct BGSAction;
struct AnimInfo;
struct RefObj;
struct BGSObjectInstance;

struct Actor
{
    uint8_t pad0[0x134];
    uint32_t flags;
    uint8_t pad138[0x1c8];
    void* aiProcess;

    void Actor_QueueEquipObject(TESBoundObject* object, ObjectEquipParams& params) throw();
};

struct TESBoundObject
{
    uint8_t pad0[0x1a];
    uint8_t formType;
};

struct BGSAction
{
    uint8_t pad0[0x1a];
    uint8_t formType;
};

struct AnimInfo
{
    uint8_t pad0[0x38];
    uint32_t flags;
};

struct ObjectEquipParams
{
    void* pad0;
    AnimInfo* anim;
};

struct RefObj
{
    virtual void DeleteThis(int) throw();
    volatile long refCount;
};

struct BGSObjectInstance
{
    void* pad0;
    RefObj* ref;
};

extern Actor* TESObjectREFR_pPlayerRefr;
extern BGSAction* ActionGunChange_pForm;

bool Actor_ShouldQueueEquipObject(Actor* actor, TESBoundObject* object) throw();
void AIProcess_AddQueuedItem(void* aiProcess, Actor* actor, bool queue, TESBoundObject* object, ObjectEquipParams& params) throw();
bool Actor_PerformAction_BGSAction_TESObjectREFR(Actor* actor, BGSAction* action, void* target) throw();
void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(BGSObjectInstance* instance, TESBoundObject* object, void* data) throw();
void Actor_EquipObject(Actor* actor, const BGSObjectInstance* instance, ObjectEquipParams& params) throw();

void Actor::Actor_QueueEquipObject(TESBoundObject* object, ObjectEquipParams& params) throw()
{
    if (aiProcess != nullptr && Actor_ShouldQueueEquipObject(this, object))
    {
        AIProcess_AddQueuedItem(aiProcess, this, true, object, params);
        if (this == TESObjectREFR_pPlayerRefr && object->formType == 0x2b)
        {
            int32_t keyType = (flags >> 1) & 7u;
            if (keyType >= 3)
            {
                AnimInfo* anim = params.anim;
                if (anim != nullptr)
                {
                    uint8_t shifted = (uint8_t)(anim->flags >> 2);
                    if ((shifted & 1) != 0)
                    {
                        BGSAction* action = ActionGunChange_pForm;
                        if (action == nullptr || action->formType != 6)
                            action = nullptr;
                        (void)Actor_PerformAction_BGSAction_TESObjectREFR(this, action, nullptr);
                    }
                }
            }
        }
    }
    else
    {
        BGSObjectInstance instance;
        BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&instance, object, nullptr);
        Actor_EquipObject(this, &instance, params);
        RefObj* ref = instance.ref;
        if (ref != nullptr && _InterlockedDecrement(&ref->refCount) == 0)
            ref->DeleteThis(1);
    }
}
}   // namespace ns_Actor_QueueEquipObject

// @f4 0x140da4540
namespace ns_Actor_QueueUnequipObject {
class Actor;
class TESBoundObject;

struct ObjectEquipParams
{
    uint32_t uiStackID;
    uint32_t uiNumber;
    void* pEquipSlot;
    void* pSlotBeingReplaced;
    bool bQueueEquip;
    uint8_t pad19[7];
    uint64_t field20;
};

class AIProcess
{
public:
    void AddQueuedItem(Actor* apActor, bool aQueueEquip, TESBoundObject* apObject, ObjectEquipParams& arParams);
};

class Actor
{
public:
    bool ShouldQueueEquipObject(TESBoundObject* apObject) const;
    void QueueUnequipObject(TESBoundObject* apObject, ObjectEquipParams& arParams);
private:
    void UnequipObject(TESBoundObject* apObject, ObjectEquipParams& arParams);
    uint8_t pad0[0x300];
    AIProcess* pCurrentProcess;
};

bool Actor_ShouldQueueEquipObject(const Actor* apActor, TESBoundObject* apObject);
void AIProcess_AddQueuedItem(AIProcess* apProcess, Actor* apActor, bool aQueueEquip, TESBoundObject* apObject, ObjectEquipParams& arParams);
void Actor_UnequipObject(Actor* apActor, TESBoundObject* apObject, ObjectEquipParams& arParams);

// src: PC_PDB_2019 0x140da4540
void Actor::QueueUnequipObject(TESBoundObject* apObject, ObjectEquipParams& arParams)
{
    if (pCurrentProcess != 0 && Actor_ShouldQueueEquipObject(this, apObject))
    {
        AIProcess_AddQueuedItem(pCurrentProcess, this, false, apObject, arParams);
    }
    else
    {
        Actor_UnequipObject(this, apObject, arParams);
    }
}
}   // namespace ns_Actor_QueueUnequipObject

// @f4 0x140da45c0
namespace ns_Actor_SetEquipStateLocked {
// Locks or unlocks an object's equip state through the reference's version, then tells the actor's combat controller (CombatController_SetInventoryDirty with true).
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

class TESBoundObject;

// src: RTTI (CombatController)
class CombatController
{
public:
    void CombatController_SetInventoryDirty(bool value);
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    void TESObjectREFR_SetEquipStateLocked(TESBoundObject* object, bool lock);   // TESObjectREFR::SetEquipStateLocked (src: CommonLibF4 TESObjectREFRs.h, slot 72)
};

// src: RTTI (Actor; TESObjectREFR first), combatController after CommonLibF4 Actor.h
class Actor : public TESObjectREFR
{
public:
    void SetEquipStateLocked(TESBoundObject* object, bool lock);   // src: CommonLibF4 TESObjectREFRs.h (TESObjectREFR slot 72; vtable from the f4decomp symbol map)

    unsigned char unknown008[0x320];
    CombatController* combatController;   // 328
};

void Actor::SetEquipStateLocked(TESBoundObject* object, bool lock)
{
    TESObjectREFR_SetEquipStateLocked(object, lock);
    if (combatController)
        combatController->CombatController_SetInventoryDirty(true);
}
}   // namespace ns_Actor_SetEquipStateLocked

// @f4 0x140da4600
namespace ns_Actor_AddFaction {
struct ExtraDataList;
struct ExtraInventory;
struct InventoryItem;

struct BaseInventory
{
    void* entries;
    uint32_t flags;

    bool UsesBaseStorage() const
    {
        return (static_cast<uint8_t>(flags >> 5) & 1) ? true : false;
    }
};

struct InventoryOwner
{
    static const size_t InventoryOffset = 0x68;

    BaseInventory* GetInventory()
    {
        char* storage = reinterpret_cast<char*>(this);
        return reinterpret_cast<BaseInventory*>(storage + InventoryOffset);
    }
};

struct InventoryReference
{
    typedef void (*MarkChanged)(InventoryReference*, uint32_t);
    static const size_t MarkChangedSlot = 0x68 / sizeof(MarkChanged);
    static const size_t OwnerOffset = 0xe0;
    static const size_t ExtraListOffset = 0x100;
    const MarkChanged* vtable;

    InventoryOwner* GetOwner()
    {
        char* storage = reinterpret_cast<char*>(this);
        return *reinterpret_cast<InventoryOwner**>(storage + OwnerOffset);
    }

    ExtraDataList* GetExtraList()
    {
        char* storage = reinterpret_cast<char*>(this);
        return *reinterpret_cast<ExtraDataList**>(storage + ExtraListOffset);
    }

    void Actor_AddFaction(InventoryItem* item, uint32_t flags);
};

bool TESActorBaseData_GetUsesLeveledTemplate(BaseInventory* inventory, int32_t index);
void TESActorBaseData_SetFactionRank(BaseInventory* inventory, InventoryItem* item, uint8_t option);
ExtraInventory* ExtraDataList_GetFactionChangesExtra(ExtraDataList* list);
void ExtraDataList_AddFactionChangesExtra_void(ExtraDataList* list);
void ExtraFactionChanges_AddToFaction(ExtraInventory* inventory, InventoryItem* item, uint32_t flags);
void Actor_UpdateCachedFactionData(InventoryReference* reference);

void InventoryReference::Actor_AddFaction(InventoryItem* item, uint32_t flags)
{
    InventoryOwner* owner = GetOwner();
    if (owner->GetInventory()->UsesBaseStorage() &&
        !TESActorBaseData_GetUsesLeveledTemplate(owner->GetInventory(), -1))
    {
        TESActorBaseData_SetFactionRank(owner->GetInventory(), item, static_cast<uint8_t>(flags));
    }
    else
    {
        vtable[MarkChangedSlot](this, 0x80000000u);
        ExtraInventory* extra = ExtraDataList_GetFactionChangesExtra(GetExtraList());
        if (!extra)
        {
            ExtraDataList_AddFactionChangesExtra_void(GetExtraList());
            extra = ExtraDataList_GetFactionChangesExtra(GetExtraList());
        }
        if (extra)
            ExtraFactionChanges_AddToFaction(extra, item, flags);
    }
    return Actor_UpdateCachedFactionData(this);
}
}   // namespace ns_Actor_AddFaction

// @f4 0x140da46c0
namespace ns_Actor_IsInFaction {
struct Actor;
struct Entry;

struct Actor
{
    bool IsInFaction(void*);

    uint8_t unknown000[0xe0];
    Entry* unknown0e0;
    uint8_t unknown0e8[0x18];
    void* unknown100;
};

struct Entry
{
    uint8_t unknown000[0x68];
    uint8_t unknown068[0x8];
};

void* ExtraDataList_GetFactionChangesExtra(void*);  // GetFactionChangesExtraData (src: f4decomp symbol map)
bool ExtraFactionChanges_GetIsInFaction(void*, void*);  // ExtraFactionChanges::GetIsInFaction (src: PDB 1.10.155)
bool ExtraFactionChanges_GetIsExpelled(void*, void*);  // ExtraFactionChanges::GetIsExpelled (src: PDB 1.10.155)
bool TESActorBaseData_IsInFaction(uint8_t*, void*);  // TESActorBaseData::IsInFaction (src: PDB 1.10.155)
void* Actor_GetCrimeTrackingFaction(Actor*);  // Actor::GetCrimeTrackingFaction (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names)
bool Actor::IsInFaction(void* faction)
{
    bool flag;
    bool found;
    void* object;

    object = ExtraDataList_GetFactionChangesExtra(this->unknown100);
    flag = TESActorBaseData_IsInFaction(this->unknown0e0->unknown068, faction);
    if (object != NULL)
    {
        found = ExtraFactionChanges_GetIsExpelled(object, faction);
        if (found)
        {
            flag = false;
        }
        else if (!flag)
        {
            found = ExtraFactionChanges_GetIsInFaction(object, faction);
            if (found)
            {
                flag = true;
            }
        }
    }
    object = Actor_GetCrimeTrackingFaction(this);
    if (object == faction)
    {
        flag = true;
    }
    return flag;
}
}   // namespace ns_Actor_IsInFaction

// @f4 0x140da4780
namespace ns_Actor_RemoveFaction {
// src: PC_PDB_2019 0x140da4780

class BaseFormComponent;
class TESFile;
class TESForm;
class TESFaction;
class TESLevItem;
class TESGlobal;
class BGSVoiceType;
class TESBoundObject;
class ExtraDataList;
class ExtraFactionChanges;

// The actor-base flags of a TESNPC, as the form component stores them.
struct ACTOR_BASE_DATA
{
    int iActorBaseFlags;                 // 0x00
    short sXPValueOffset;                // 0x04
    unsigned short sLevel;               // 0x06
    unsigned short usCalcLevelMin;       // 0x08
    unsigned short usCalcLevelMax;       // 0x0a
    unsigned short usBaseDisposition;    // 0x0c
    unsigned short sTemplateUseFlags;    // 0x0e
    short sBleedoutOverride;             // 0x10
};

// The faction/level component of an actor base (TESActorBaseData).
class TESActorBaseData
{
public:
    uint8_t pad00[8];                    // 0x00  BaseFormComponent
    ACTOR_BASE_DATA actorData;           // 0x08
    int iChangeFlags;                    // 0x1c
    TESLevItem* pDeathItem;              // 0x20
    BGSVoiceType* pVoiceType;            // 0x28
    TESForm* pBaseTemplateForm;          // 0x30
    TESForm** ppTemplateFormA;           // 0x38
    TESGlobal* pLegendChance;            // 0x40
    TESForm* pLegendTemplate;            // 0x48
    uint8_t FactionsA[0x18];             // 0x50

    bool GetUsesLeveledTemplate(unsigned int aCheckFlags) const;
    void SetFactionRank(TESFaction* apFaction, char acRank);
};

// The actor base of a placed actor (TESNPC), trimmed to what this function reads.
class TESNPC
{
public:
    uint8_t pad00[0x68];                 // 0x00  TESBoundAnimObject
    TESActorBaseData actorBaseData;      // 0x68
    uint8_t padD0[0x1f8];                // 0xd0
    TESFaction* pCrimeFaction;           // 0x2c8
};

// The reference data of a placed object (OBJ_REFR).
struct OBJ_REFR
{
    float Angle[4];                      // 0x00
    float Location[4];                   // 0x10
    TESBoundObject* pObjectReference;    // 0x20
    uint8_t pad28[8];                    // 0x28
};

class ExtraDataList
{
public:
    void AddFactionChangesExtra();
    ExtraFactionChanges* GetFactionChangesExtra() const;
    void AddCrimeFaction(TESFaction* apFaction);
};

class ExtraFactionChanges
{
public:
    uint8_t pad00[0x38];                 // 0x00  BSExtraData and the faction array
    TESFaction* pCrimeFaction;           // 0x38

    void ExpelFromFaction(TESFaction* apFaction);
};

// An Actor's interface as the image lays out its vtable.
class Actor
{
public:
    virtual void Unused00();                                             // 0
    virtual void Unused01();                                             // 1
    virtual void Unused02();                                             // 2
    virtual void Unused03();                                             // 3
    virtual void Unused04();                                             // 4
    virtual void Unused05();                                             // 5
    virtual void CopyComponent(BaseFormComponent* apComponent);          // 6
    virtual void InitializeData();                                       // 7
    virtual void ClearData();                                            // 8
    virtual bool Load(TESFile* apFile);                                  // 9
    virtual void Unused10();                                             // 10
    virtual bool LoadEdit(TESFile* apFile);                              // 11
    virtual void Unused12();                                             // 12
    virtual bool AddChange(int aiChangeFlags);                           // 13

    uint8_t pad00[0xb8];                 // 0x08  TESForm, BSHandleRefObject, the sinks
    OBJ_REFR data;                       // 0xc0
    uint8_t padF0[0x10];                 // 0xf0
    ExtraDataList* pExtraList;           // 0x100

    void RemoveFaction(TESFaction* apFaction);
    TESFaction* GetCrimeTrackingFaction() const;
    void UpdateCachedFactionData();
};

void Actor::RemoveFaction(TESFaction* apFaction)
{
    TESNPC* pBase = (TESNPC*)data.pObjectReference;

    bool bOwnFactionRanks = (((unsigned int)pBase->actorBaseData.actorData.iActorBaseFlags >> 5) & 1) != 0;
    if (bOwnFactionRanks &&
        !pBase->actorBaseData.GetUsesLeveledTemplate(0xFFFFFFFF))
    {
        pBase->actorBaseData.SetFactionRank(apFaction, -1);
        if (pBase->pCrimeFaction == apFaction)
            pBase->pCrimeFaction = 0;
    }
    else
    {
        AddChange((int)0x80000000);

        ExtraFactionChanges* pChanges = pExtraList->GetFactionChangesExtra();
        if (!pChanges)
        {
            pExtraList->AddFactionChangesExtra();
            pChanges = pExtraList->GetFactionChangesExtra();
        }

        if (pChanges)
        {
            pChanges->ExpelFromFaction(apFaction);
            if (pChanges->pCrimeFaction == apFaction)
                pChanges->pCrimeFaction = 0;
        }
    }

    if (apFaction == GetCrimeTrackingFaction())
        pExtraList->AddCrimeFaction(0);

    UpdateCachedFactionData();
}
}   // namespace ns_Actor_RemoveFaction

// @f4 0x140da4880
namespace ns_Actor_IsRagdollAtRest {
class NiAVObject;
class TESRace;
class bhkNPCollisionObject;
class BGSBodyPart;
class BGSBodyPartData;

namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        LIMB_NONE = 0,
        LIMB_HEAD = 1
    };
}

class BGSBodyPart
{
public:
    BSFixedString NodeName;   // 0x0
};

class BGSBodyPartData
{
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
};

class TESRace
{
public:
    BGSBodyPartData* GetBodyPartData() const;
};

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apNode, const BSFixedString& arName, bool abCaseSensitive, bool abLookInChildren);
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
    bool GetLinearVelocity(hkVector4f& arVelocity) const;
};

namespace bhkUtilFunctions
{
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

namespace
{
    float GetVelocitySqr(bhkNPCollisionObject* apCollisionObject);
}

extern BGSBodyPartData* BGSBodyPartData_pPlayerBodyPartData;
extern BGSBodyPartData* BGSBodyPartData_pDefaultBodyPartData;

class TESObjectREFR
{
public:
    virtual void vfunc_000(); virtual void vfunc_008(); virtual void vfunc_010(); virtual void vfunc_018();
    virtual void vfunc_020(); virtual void vfunc_028(); virtual void vfunc_030(); virtual void vfunc_038();
    virtual void vfunc_040(); virtual void vfunc_048(); virtual void vfunc_050(); virtual void vfunc_058();
    virtual void vfunc_060(); virtual void vfunc_068(); virtual void vfunc_070(); virtual void vfunc_078();
    virtual void vfunc_080(); virtual void vfunc_088(); virtual void vfunc_090(); virtual void vfunc_098();
    virtual void vfunc_0a0(); virtual void vfunc_0a8(); virtual void vfunc_0b0(); virtual void vfunc_0b8();
    virtual void vfunc_0c0(); virtual void vfunc_0c8(); virtual void vfunc_0d0(); virtual void vfunc_0d8();
    virtual void vfunc_0e0(); virtual void vfunc_0e8(); virtual void vfunc_0f0(); virtual void vfunc_0f8();
    virtual void vfunc_100(); virtual void vfunc_108(); virtual void vfunc_110(); virtual void vfunc_118();
    virtual void vfunc_120(); virtual void vfunc_128(); virtual void vfunc_130(); virtual void vfunc_138();
    virtual void vfunc_140(); virtual void vfunc_148(); virtual void vfunc_150(); virtual void vfunc_158();
    virtual void vfunc_160(); virtual void vfunc_168(); virtual void vfunc_170(); virtual void vfunc_178();
    virtual void vfunc_180(); virtual void vfunc_188(); virtual void vfunc_190(); virtual void vfunc_198();
    virtual void vfunc_1a0(); virtual void vfunc_1a8(); virtual void vfunc_1b0(); virtual void vfunc_1b8();
    virtual void vfunc_1c0(); virtual void vfunc_1c8(); virtual void vfunc_1d0(); virtual void vfunc_1d8();
    virtual void vfunc_1e0(); virtual void vfunc_1e8(); virtual void vfunc_1f0(); virtual void vfunc_1f8();
    virtual void vfunc_200(); virtual void vfunc_208(); virtual void vfunc_210(); virtual void vfunc_218();
    virtual void vfunc_220(); virtual void vfunc_228(); virtual void vfunc_230(); virtual void vfunc_238();
    virtual void vfunc_240(); virtual void vfunc_248(); virtual void vfunc_250(); virtual void vfunc_258();
    virtual void vfunc_260(); virtual void vfunc_268(); virtual void vfunc_270(); virtual void vfunc_278();
    virtual void vfunc_280(); virtual void vfunc_288(); virtual void vfunc_290(); virtual void vfunc_298();
    virtual void vfunc_2a0(); virtual void vfunc_2a8(); virtual void vfunc_2b0(); virtual void vfunc_2b8();
    virtual void vfunc_2c0(); virtual void vfunc_2c8(); virtual void vfunc_2d0(); virtual void vfunc_2d8();
    virtual void vfunc_2e0(); virtual void vfunc_2e8(); virtual void vfunc_2f0(); virtual void vfunc_2f8();
    virtual void vfunc_300(); virtual void vfunc_308(); virtual void vfunc_310(); virtual void vfunc_318();
    virtual void vfunc_320(); virtual void vfunc_328(); virtual void vfunc_330(); virtual void vfunc_338();
    virtual void vfunc_340(); virtual void vfunc_348(); virtual void vfunc_350(); virtual void vfunc_358();
    virtual void vfunc_360(); virtual void vfunc_368(); virtual void vfunc_370(); virtual void vfunc_378();
    virtual void vfunc_380(); virtual void vfunc_388(); virtual void vfunc_390(); virtual void vfunc_398();
    virtual void vfunc_3a0(); virtual void vfunc_3a8(); virtual void vfunc_3b0(); virtual void vfunc_3b8();
    virtual void vfunc_3c0(); virtual void vfunc_3c8(); virtual void vfunc_3d0(); virtual void vfunc_3d8();
    virtual void vfunc_3e0(); virtual void vfunc_3e8(); virtual void vfunc_3f0(); virtual void vfunc_3f8();
    virtual void vfunc_400(); virtual void vfunc_408(); virtual void vfunc_410(); virtual void vfunc_418();
    virtual void vfunc_420(); virtual void vfunc_428(); virtual void vfunc_430(); virtual void vfunc_438();
    virtual void vfunc_440(); virtual void vfunc_448(); virtual void vfunc_450(); virtual void vfunc_458();
    virtual NiAVObject* Get3D() const;   // +0x460
    virtual void vfunc_468(); virtual void vfunc_470(); virtual void vfunc_478(); virtual void vfunc_480();
    virtual TESRace* GetVisualsRace() const;   // +0x488

private:
    static TESObjectREFR* pPlayerRefr;
    friend class Actor;
};

class Actor : public TESObjectREFR
{
public:
    unsigned char unk08[0x2c8];
    unsigned int m_uFlags;   // 0x2d0

    bool IsRagdollAtRest();
};

// src: PC_PDB_2019 0x140da4880
bool Actor::IsRagdollAtRest()
{
    NiAVObject* pNode3D = Get3D();
    if (pNode3D != nullptr)
    {
        float fRootVelocitySqr = 0.0f;
        float fHeadVelocitySqr = 0.0f;
        BGSBodyPartData* pBodyPartData = nullptr;
        if (BGSBodyPartData_pPlayerBodyPartData != nullptr && this == TESObjectREFR::pPlayerRefr)
            pBodyPartData = BGSBodyPartData_pPlayerBodyPartData;
        TESRace* pRace = GetVisualsRace();
        if (pBodyPartData == nullptr)
        {
            if (pRace != nullptr)
                pBodyPartData = pRace->GetBodyPartData();
            if (pBodyPartData == nullptr)
                pBodyPartData = BGSBodyPartData_pDefaultBodyPartData;
        }
        if (pBodyPartData != nullptr)
        {
            BGSBodyPart* pBodyPart = pBodyPartData->GetBodyPart(BGSBodyPartDefs::LIMB_HEAD);
            if (pBodyPart != nullptr && pBodyPart->NodeName.QString() != nullptr)
            {
                NiAVObject* pNode = BSUtilities::GetObjectByName(pNode3D, pBodyPart->NodeName, false, true);
                if (pNode != nullptr)
                {
                    bhkNPCollisionObject* pCollisionObject = bhkNPCollisionObject::GetbhkNPCollisionObject(pNode);
                    fHeadVelocitySqr = GetVelocitySqr(pCollisionObject);
                }
            }
        }
        bhkNPCollisionObject* pFirstCollisionObject = bhkUtilFunctions::FindFirstCollisionObject(pNode3D);
        hkVector4f linearVelocity;
        if (pFirstCollisionObject != nullptr)
        {
            if (pFirstCollisionObject->GetLinearVelocity(linearVelocity))
                fRootVelocitySqr = linearVelocity.lengthSquared3().getReal();
            else
                fRootVelocitySqr = 0.0f;   // Q14: mirrors inlined GetVelocitySqr and weights fRootVelocitySqr into xmm6
        }
        if (!(fHeadVelocitySqr > fRootVelocitySqr))
            fHeadVelocitySqr = fRootVelocitySqr;
        bool bAtRest;
        bool bInWater = (((m_uFlags & 0x40000) >> 18) != 0);   // Q14: bool temp keeps shr/test al,1 and separate epilogues
        if (bInWater)
            bAtRest = fHeadVelocitySqr < 0.15f;
        else
            bAtRest = fHeadVelocitySqr < 0.025f;
        return bAtRest;
    }
    return true;
}
}   // namespace ns_Actor_IsRagdollAtRest

// @f4 0x140dab110
namespace ns_Actor_CalculateLOS_NiPoint3_float {
struct Vec3
{
    float x;
    float y;
    float z;
};

extern const float real_41c80000;

class Finder
{
public:
    bool Actor_CalculateLOS_NiPoint3_float(const Vec3* point, float radius);
    void* Actor_CalculateLOS_NiPoint3_NiPoint3_float(const Vec3* point, Vec3* found, float radius);
};

bool Finder::Actor_CalculateLOS_NiPoint3_float(const Vec3* point, float radius)
{
    Vec3 found;
    bool result = true;
    if (Actor_CalculateLOS_NiPoint3_NiPoint3_float(point, &found, radius))
    {
        float dx = found.x - point->x;
        float dy = found.y - point->y;
        float dz = found.z - point->z;
        result = !(dx * dx + dy * dy + dz * dz >= real_41c80000);
    }
    return result;
}
}   // namespace ns_Actor_CalculateLOS_NiPoint3_float

// @f4 0x140dab180
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_Actor_CalculateLOS_NiPoint3_NiPoint3_float {
#define HK_DISABLE_MATH_CONSTRUCTORS


class Actor;
class NiAVObject;
class TESForm;
class BGSLocation;

// src: PC_PDB_2019 0x140e72d50
class bhkCharacterController;

// src: PC_PDB_2019 0x140e72d50
class AIProcess
{
public:
    bhkCharacterController* GetCharController();
};

// src: reasoned name for the collision filter's layer and system group.
class CFilter
{
public:
    enum Layer { kLineOfSight = 41 };

    CFilter() : bits(0) {}
    CFilter(Layer layer, uint16_t group) : bits((uint32_t(group) << 16) | layer) {}

    union
    {
        uint32_t bits;
        struct
        {
            uint16_t layerAndFlags;
            uint16_t systemGroup;
        };
    };
};

// src: PC_PDB_2019 0x141d80640
class bhkNPCollisionObject
{
public:
    CFilter GetCollisionFilterInfo() const throw(); // Q14: Preserve the conditional filter temporary.
};

class bhkCharacterController : public bhkNPCollisionObject {};

// src: reasoned names for the cell attachment state read by the LOS query.
class TESObjectCELL
{
public:
    enum State : uint8_t { kAttached = 8 };

    std::aligned_storage<0x44, 4>::type cellFormData;
    State cellState;
};

// src: PC_PDB_2019 0x140dab330
enum ACTOR_LOS_LOCATION { kLOSEye = 1 };

// src: reasoned name for the dispatch table containing CalculateLOSLocation.
struct ActorVirtualFunctions
{
    typedef void (*VirtualFunction)();

    VirtualFunction inheritedAndEarlierMethods[275];
    // The returned point is constructed in caller-provided storage.
    NiPoint3* (*CalculateLOSLocation)(const Actor*, NiPoint3*, ACTOR_LOS_LOCATION);
};

// src: reasoned names for the reference data and the cell it belongs to.
class TESObjectREFR
{
protected:
    const ActorVirtualFunctions* virtualFunctions;
    std::aligned_storage<0xB0, 8>::type referenceData;
    TESObjectCELL* parentCell;
    std::aligned_storage<0x50, 8>::type referenceRuntimeData;
};

// src: PC_PDB_2019 0x140dab180
class Actor : public TESObjectREFR
{
public:
    NiAVObject* CalculateLOS(const NiPoint3& arTargetLocation, NiPoint3& arHitLocation, float afFOV);
    float CalculateViewDelta(const NiPoint3& arTargetLocation) const;

private:
    // The secondary base subobjects precede the Actor fields.
    std::aligned_storage<0x1C0, 8>::type secondaryBases;
    uint32_t m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
};

// src: reasoned names for the query data and the returned hit.
struct hknpRayCastQueryResult
{
    hkVector4f hitPosition;
    hkVector4f hitNormal;
    std::aligned_storage<0x40, 8>::type hitBodyData;
};

class SpecificItemCollector;

// src: PC_PDB_2019 0x140105f20
class bhkPickData
{
public:
    bhkPickData(CFilter filter, const NiPoint3& start, const NiPoint3& end);

    hkVector4f rayStart;
    hkVector4f rayEnd;
    std::aligned_storage<0x40, 16>::type rayQuery;
    hknpRayCastQueryResult rayResult;
    hkRefPtr<hkReferencedObject> collisionObject;
    void* world;
    SpecificItemCollector* hitCollector;
    unsigned int collectorMode;
};

// src: PC_PDB_2019 0x14063b2c0
class __declspec(align(16)) SpecificItemCollector : public hkBaseObject
{
public:
    SpecificItemCollector(Actor* actor) throw(); // Q14: The query has no unwind cleanup.
    ~SpecificItemCollector() {}

private:
    float earlyOutThreshold;
    unsigned int hints;
    hknpRayCastQueryResult closestHit;
    Actor* ignoredActor;
    std::aligned_storage<0x20, 16>::type filterData;
};

// src: PC_PDB_2019 0x1400fbe70
class TES
{
public:
    NiAVObject* Pick(bhkPickData& pickData) throw(); // Q14: The query has no unwind cleanup.
};

extern TES* tes_2;
extern float fDetectionViewCone_uValue_str;
extern const float DEG_1_Actor;
extern const float DEG_360_Actor;
void HK2NI_NiPoint3_hkVector4f(NiPoint3& hitLocation, const hkVector4f& position) throw(); // Q14: The query has no unwind cleanup.

// src: PC_PDB_2019 0x140dab180
NiAVObject* Actor::CalculateLOS(const NiPoint3& arTargetLocation, NiPoint3& arHitLocation, float afFOV)
{
    if (!(afFOV >= 0.0f))
        afFOV = DEG_1_Actor * fDetectionViewCone_uValue_str; // Q14: Preserve the operand order.

    if (!parentCell || parentCell->cellState != TESObjectCELL::kAttached)
        return 0;

    if (!(afFOV >= DEG_360_Actor))
    {
        float viewDelta = CalculateViewDelta(arTargetLocation);
        afFOV *= 0.5f;
        if (viewDelta >= afFOV)
            return 0;
    }

    NiPoint3 origin;
    virtualFunctions->CalculateLOSLocation(this, &origin, kLOSEye);

    bhkCharacterController* controller = pCurrentProcess ? pCurrentProcess->GetCharController() : 0;
    // Q14: Bind directly to the selected filter temporary.
    const CFilter& filter = controller ? static_cast<const CFilter&>(controller->GetCollisionFilterInfo())
                                       : static_cast<const CFilter&>(CFilter());
    bhkPickData pickRes(CFilter(CFilter::kLineOfSight, filter.systemGroup), origin, arTargetLocation);
    SpecificItemCollector collector(this);
    TES* tes = tes_2; // Q14: Read the singleton before setting the collector.
    pickRes.hitCollector = &collector;
    pickRes.collectorMode = 1;

    NiAVObject* hit = tes->Pick(pickRes);
    if (hit)
        HK2NI_NiPoint3_hkVector4f(arHitLocation, pickRes.rayResult.hitPosition);

    return hit;
}
}   // namespace ns_Actor_CalculateLOS_NiPoint3_NiPoint3_float
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x140dab330
namespace ns_Actor_CalculateLOSLocation {
struct NiAVObject {
    char precedingWorldTranslation[0xa0];
    NiPoint3 worldTranslation;

    void GetWorldTranslation(NiPoint3& result) const
    {
        result.x = worldTranslation.x;
        const float y = worldTranslation.y;
        const float z = worldTranslation.z;
        result.y = y;
        result.z = z;
    }
};

class Actor;
class AIProcess {
public:
    bool GetActorEyeLocation(const Actor*, NiPoint3&) const;
};

extern "C" const NiAVObject* AIProcess_GetHeadNode(const AIProcess*);
extern "C" const NiAVObject* AIProcess_GetTorsoNode(const AIProcess*);
extern "C" const float real_3e19999a, real_3f000000, real_3f59999a;

enum ACTOR_LOS_LOCATION { kOrigin, kEyes, kHead, kTorso, kLowerBody };

class Actor {
public:
    virtual NiPoint3 CalculateLOSLocation(ACTOR_LOS_LOCATION) const;
    float GetCurrentHeight() const;

private:
    float GetCurrentEyeLevel() const
    {
        typedef float (*EyeHeightMethod)(const Actor*);
        const EyeHeightMethod* methods = *reinterpret_cast<const EyeHeightMethod* const*>(this);
        return methods[0x6e8 / sizeof(void*)](this);
    }

    char precedingLocation[0xd0 - sizeof(void*)];
    NiPoint3 location;
    char precedingCurrentProcess[0x300 - 0xdc];
    AIProcess* currentProcess;
};

// src: PC_PDB_2019 0x140dab330
NiPoint3 Actor::CalculateLOSLocation(ACTOR_LOS_LOCATION locationType) const
{
    NiPoint3 result = location;
    const NiAVObject* node;
    switch (locationType) {
    case kEyes: {
        NiPoint3 eyeLocation;
        if (currentProcess && currentProcess->GetActorEyeLocation(this, eyeLocation)) {
            const float x = eyeLocation.x, y = eyeLocation.y;
            result.x = x;
            const float z = eyeLocation.z;
            result.y = y;
            result.z = z;
        } else if ((node = currentProcess ? AIProcess_GetHeadNode(currentProcess) : nullptr) != nullptr) {
            node->GetWorldTranslation(result);
        } else {
            result.z += GetCurrentEyeLevel();
        }
        break;
    }
    case kHead:
        if ((node = currentProcess ? AIProcess_GetHeadNode(currentProcess) : nullptr) != nullptr)
            node->GetWorldTranslation(result);
        else
            result.z += GetCurrentHeight() * real_3f59999a;
        break;
    case kTorso:
        if ((node = currentProcess ? AIProcess_GetTorsoNode(currentProcess) : nullptr) != nullptr)
            node->GetWorldTranslation(result);
        else
            result.z += GetCurrentHeight() * real_3f000000;
        break;
    case kLowerBody:
        result.z += GetCurrentHeight() * real_3e19999a;
        break;
    default:
        break;
    }
    return result;
}
}   // namespace ns_Actor_CalculateLOSLocation

// @f4 0x140dab4a0
namespace ns_Actor_IsPointInViewCone {
extern "C" float Actor_CalculateViewDelta_NiPoint3(float a, float b);
extern "C" float real_3f000000;

extern "C" bool Actor_IsPointInViewCone(float a, float b, float c)
{
    float r = Actor_CalculateViewDelta_NiPoint3(a, b);
    c *= real_3f000000;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    return c > r;
}
}   // namespace ns_Actor_IsPointInViewCone

// @f4 0x140dab700
namespace ns_Actor_IsPointInAimCone {
extern "C" float Actor_CalculateAimDelta(float a, float b);
extern "C" float real_3f000000;

extern "C" bool Actor_IsPointInAimCone(float a, float b, float c)
{
    float r = Actor_CalculateAimDelta(a, b);
    c *= real_3f000000;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    return c > r;
}
}   // namespace ns_Actor_IsPointInAimCone

// @f4 0x140dab9c0
namespace ns_Actor_IsPointInHeadingCone_NiPoint3_float {
// Computes the distance of the point from the object.  src: traced callee
extern "C" float Actor_CalculateHeadingDelta(void* pObject, void* pPoint);

// The comparison scale.  src: data in the executable
extern "C" float real_3f000000;

// Tells whether the point is farther than the scaled limit.
// src: reasoned name
bool Actor_IsPointInHeadingCone_NiPoint3_float(void* pObject, void* pPoint, float fLimit)
{
    float fDistance = Actor_CalculateHeadingDelta(pObject, pPoint);

    float& fScaled = fLimit;
    fScaled *= real_3f000000;
    return fScaled > fDistance;
}
}   // namespace ns_Actor_IsPointInHeadingCone_NiPoint3_float

// @f4 0x140dc9040
namespace ns_lambda_8c509d59_operator_call {
class Actor;
class BGSSoundDescriptorForm;

class BGSEquipIndex {
public:
    uint32_t index;
};

class TESObjectWEAP {
public:
    uint8_t pad00[0x1C8];
    BGSSoundDescriptorForm* idleSound;
};

struct InstanceData {
    uint8_t pad00[0x30];
    BGSSoundDescriptorForm* idleSound;
};

template <class T>
class BGSObjectInstanceT {
public:
    T* form;
    InstanceData* instanceData;
};

class EquippedWeaponData {
public:
    void PreloadWeapon(Actor* actor, const BGSObjectInstanceT<TESObjectWEAP>& inst);
    void SetupFireSounds(const Actor& actor, const BGSObjectInstanceT<TESObjectWEAP>& inst);
};

namespace ActorSounds {
void PlayWeaponIdleSound(const Actor& actor, BGSEquipIndex idx, const BGSSoundDescriptorForm& sound);
}

struct EquippedItem {
    BGSObjectInstanceT<TESObjectWEAP> instance;
    uint64_t pad10;
    BGSEquipIndex equipIndex;
    uint32_t pad1C;
    EquippedWeaponData* data;
};

struct Visitor {
    Actor* actor;
    const bool* playIdle;
};

uint32_t lambda_8c509d59_operator_call(Visitor* self, const EquippedItem* item) {
    BGSEquipIndex idx = item->equipIndex;
    item->data->PreloadWeapon(self->actor, item->instance);
    item->data->SetupFireSounds(*self->actor, item->instance);
    if (*self->playIdle) {
        BGSSoundDescriptorForm* snd = item->instance.instanceData
                                          ? item->instance.instanceData->idleSound
                                          : item->instance.form->idleSound;
        if (snd) {
            ActorSounds::PlayWeaponIdleSound(*self->actor, idx, *snd);
        }
    }
    return 1;
}
}   // namespace ns_lambda_8c509d59_operator_call

// @f4 0x140dc90e0
namespace ns_lambda_86b9eb0a_operator_call {
struct Actor {
    void* Call510() {
        typedef void* (*Fn)(Actor*);
        return (*(Fn**)(this))[0x510 / 8](this);
    }
    void Call768(void* a, uint32_t b) {
        typedef void (*Fn)(Actor*, void*, uint32_t);
        (*(Fn**)(this))[0x768 / 8](this, a, b);
    }
};

struct Functor {
    Actor* actor;
};

struct Tag4 {
    uint32_t v;
};

extern "C" uint32_t lambda_86b9eb0a_operator_call(const Functor* self, uint32_t kind, uint32_t unused, Tag4 arg4) {
    (void)unused;
    if (kind >= 9 && kind <= 11) {
        typedef void* (*Fn510)(Actor*);
        typedef void (*Fn768)(Actor*, void*, Tag4);
        void** vt = *reinterpret_cast<void***>(self->actor);
        void* p = reinterpret_cast<Fn510>(vt[0x510 / 8])(self->actor);
        reinterpret_cast<Fn768>(vt[0x768 / 8])(self->actor, p, arg4);
    }
    return 1;
}
}   // namespace ns_lambda_86b9eb0a_operator_call

// @f4 0x140dc9140
namespace ns_lambda_9f4591ff_operator_call {
// Reasoned: passes the owner's value to the target (virtual at 0x168).
class lambda_9f4591ff_operator_call_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();    virtual void Receive(void* value); // 0x168
};

struct lambda_9f4591ff_operator_call_Owner
{
    void* value;
};

int32_t lambda_9f4591ff_operator_call(lambda_9f4591ff_operator_call_Owner* owner, lambda_9f4591ff_operator_call_Target* target)
{
    target->Receive(owner->value);
    return 0;
}
}   // namespace ns_lambda_9f4591ff_operator_call

// @f4 0x140dc9170
namespace ns_lambda_9e0ce77e_operator_call {
struct Object
{
    char pad00[0x18];
    uint16_t low : 3;       // 0x18
    uint16_t busy : 1;
    uint16_t rest : 12;
};

void bhkNPCollisionObject_hktoNiTransform(Object* object);

int lambda_9e0ce77e_operator_call(void* unused, Object* object)
{
    bool wasBusy = object->busy;
    object->busy = 1;
    bhkNPCollisionObject_hktoNiTransform(object);
    if (wasBusy)
        object->busy = 1;
    else
        object->busy = 0;
    return 0;
}
}   // namespace ns_lambda_9e0ce77e_operator_call

// @f4 0x140dc91d0
namespace ns_lambda_9e0ce77e_helper_func_cdecl {
extern "C" void bhkNPCollisionObject_hktoNiTransform();

struct Object
{
    uint8_t unknown000[0x18];
    uint16_t unknown018 : 3;
    uint16_t flag018 : 1;
    uint16_t unknown019 : 12;
};

int lambda_9e0ce77e_helper_func_cdecl(Object* object)
{
    uint8_t wasSet = object->flag018;
    object->flag018 = 1;
    bhkNPCollisionObject_hktoNiTransform();
    if (wasSet)
    {
        object->flag018 = 1;
        return 0;
    }
    object->flag018 = 0;
    return 0;
}
}   // namespace ns_lambda_9e0ce77e_helper_func_cdecl

// @f4 0x140dc9270
namespace ns_lambda_0b9c2137_operator_call {
extern void* hkContainerHeapAllocator_s_alloc;

struct ValueArray {
    uint32_t* items;
    int32_t size;
    uint32_t sizeAndFlags;
};

struct SourceInfo {
    uint32_t flags;
};

struct ResultObject {
    void* unk00;
    uint8_t flag08;
    uint8_t flag09;
    uint16_t unk0a;
    uint32_t unk0c;
    ValueArray* values;
};

void bhkNPCollisionObject_GetBodyId(void* context, uint32_t* value);
bool bhkWorld_IsBodyAdded(void* handle, uint32_t value);
SourceInfo* bhkNPCollisionObject_GetCollisionFilterInfo(void* context, uint32_t* out);
void hkArrayUtil_reserveMore(void* lock, ValueArray* array, uint32_t itemSize);

int lambda_0b9c2137_operator_call(ResultObject* result, void* context)
{
    uint32_t value;
    uint32_t infoStorage;

    bhkNPCollisionObject_GetBodyId(context, &value);
    if (bhkWorld_IsBodyAdded(result->unk00, value))
        return 0;

    SourceInfo* info = bhkNPCollisionObject_GetCollisionFilterInfo(context, &infoStorage);
    if (((uint8_t)(info->flags >> 14) & 1) != 0)
        return 0;

    if (result->flag08 || result->flag09) {
        SourceInfo* other = bhkNPCollisionObject_GetCollisionFilterInfo(context, &infoStorage);
        if ((other->flags & 0x1f00) == 0x1400)
            return 0;
    }

    ValueArray* array = result->values;
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    uint32_t* slot = &array->items[array->size];
    if (slot != 0)
        *slot = value;
    ++array->size;

    return 0;
}
}   // namespace ns_lambda_0b9c2137_operator_call

// @f4 0x140dc9340
namespace ns_lambda_18c83139_operator_call {
void TaskQueueInterface_QueueReparentWeapon(char*, char*, char*, uint32_t, uint8_t);
extern char* TaskQueueInterface_pInstance;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_18c83139_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        uint32_t value2 = *reinterpret_cast<uint32_t*>((arg1 + 0x18));
        char* value3 = *reinterpret_cast<char**>(arg0);
        char* value4 = TaskQueueInterface_pInstance;
        TaskQueueInterface_QueueReparentWeapon(value4, value3, value1, value2, 0x0);
    }
    return 1;
}
}   // namespace ns_lambda_18c83139_operator_call

// @f4 0x140dc9390
namespace ns_lambda_41326815_operator_call {
// Handles the simple node kinds of an event.  src: reasoned name
extern "C" void Actor_RemoveTorch(void* object, uint32_t value);

// Initialises the node payload from the event.  src: reasoned name
extern "C" void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(void* payload, void* node, void* owner);

// Runs the secondary event step.  src: reasoned name
extern "C" void TESObjectREFR_RemoveAmmo(void* object, uint32_t value);

// A reference-counted object with a deleting slot.  src: reasoned name
struct RefObject {
    virtual void Delete(uint32_t flags);  // 0x00
    volatile long refCount;               // 0x08
};

// The node payload built for the complex case.  src: reasoned name
struct NodePayload {
    void* node;        // 0x00
    RefObject* ref;    // 0x08
};

// The virtual table entry used for the complex case.  src: reasoned name
struct ObjectVTable {
    void* unknown[0xa6];
    void (*Dispatch)(void* object, NodePayload* payload, uint32_t value, bool flag);  // 0x530
};

// The event target object.  src: reasoned name
struct Object {
    ObjectVTable* vtable;  // 0x00
};

// The event node: its kind byte sits at 0x1a.  src: reasoned name
struct EventNode {
    uint8_t pad00[0x1a];
    uint8_t kind;  // 0x1a
};

// The event being handled.  src: reasoned name
struct Event {
    EventNode* node;     // 0x00
    void* owner;         // 0x08
    uint8_t pad10[0x08];
    uint32_t value;      // 0x18
};

// Runs the event against the target object.  src: reasoned name
int32_t Event_Apply(Object** target, Event* event)
{
    EventNode* node = event->node;
    int32_t kind = node->kind;

    switch (kind) {
    case 0x22:
        Actor_RemoveTorch(*target, event->value);
        break;

    case 0x2b: {
        NodePayload payload;
        BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&payload, node, event->owner);
        (*target)->vtable->Dispatch(*target, &payload, event->value, true);

        RefObject* ref = payload.ref;
        if (ref != NULL) {
            if (_InterlockedDecrement(&ref->refCount) == 0)
                ref->Delete(1);
        }

        TESObjectREFR_RemoveAmmo(*target, event->value);
        break;
    }
    }

    return 1;
}
}   // namespace ns_lambda_41326815_operator_call

// @f4 0x140dc95b0
namespace ns_RemoveCollisionFromChildren_Actor {
class NiNode;
class NiCollisionObject;
class NiExtraData;
class NiTimeController;
class TESObjectREFR;
class hkTaskQueue;
class hkbnpPhysicsInterface;
class bhkIWorldStepListener;

// src: RTTI
class hknpBSWorld
{
public:
    void markForWrite();
    void unmarkForWrite();
    void hknpBSWorld_markForRead();
    void unmarkForRead();
};

// src: RTTI and modding community
// src: modding community
class NiObjectNET : public NiObject
{
public:
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraData** m_ppkExtra;
};

// src: modding community
class NiMatrix3
{
public:
    __declspec(align(16)) NiPoint3 m_kRow0;
    __declspec(align(16)) NiPoint3 m_kRow1;
    __declspec(align(16)) NiPoint3 m_kRow2;
};

// src: modding community
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: modding community
class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

// src: RTTI and modding community
template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer&);
    ~NiPointer();

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

private:
    T* m_pObject;
};

// src: modding community
class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiTransform m_kPreviousWorld;
    NiBound m_kWorldBound;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uiFlags;
    TESObjectREFR* m_pUserData;
    float m_fFadeAmount;
    uint32_t m_uiLastUpdatedFrameCounter;
};

// src: RTTI and modding community
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    // src: reasoned name for checked slot access
    bool TryGetAt(unsigned int index, const T*& slot) const
    {
        if (index < m_usSize)
        {
            slot = &m_pBase[index];
            return true;
        }
        return false;
    }

private:
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// src: PC_PDB_2019 0x140dc95b0
class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
    uint32_t DirtyState;
    float fMeshLODFadeAmount;
};

// src: modding community
class BSReadWriteLock
{
    uint32_t writerThread;
    uint32_t lockValue;
};

// src: PC_PDB_2019 0x140dc95b0
class bhkWorld : public NiObject
{
public:
    hkRefPtr<hkTaskQueue> spTaskQueue;
    struct
    {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase array;
    } StepListenerA;
    hkRefPtr<hkbnpPhysicsInterface> spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock;
    BSReadWriteLock CharRigidBodyManagerLock;
    BSReadWriteLock StepListenerALock;
    hkVector4f Origin;
    hkRefPtr<hknpBSWorld> spWorldNP;
};

// src: reasoned from the collision traversal and its enable flag
struct CollisionEnabledVisitor
{
    bool enabled;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_670f62c2(NiAVObject* root, const CollisionEnabledVisitor& visitor) throw();

// src: PC_PDB_2019 0x141d8bcd0
namespace bhkUtilFunctions
{
bool RemovePhysicsSubSystemFromWorld(NiAVObject& object);
}

// src: modding community
namespace BGSBodyPartDefs
{
enum LIMB_ENUM
{
    LIMB_TORSO = 0,
};
}

// Set when the current thread can skip marking the physics world.
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// src: PC_PDB_2019 0x140064d40
class bhkAutoWorldMark
{
public:
    enum MarkType
    {
        READ,
        WRITE,
        ALREADY_MARKED,
    };

    bhkAutoWorldMark(const bhkWorld* world, MarkType markType) : m_world(nullptr), m_markType(markType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            m_world = world ? world->spWorldNP.val() : nullptr;
            if (world && m_world)
            {
                if (m_markType == READ)
                    m_world->hknpBSWorld_markForRead();
                else
                    m_world->markForWrite();
            }
        }
        else
        {
            m_markType = ALREADY_MARKED;
        }
    }

    ~bhkAutoWorldMark()
    {
        if (hknpBSWorld* world = m_world)
        {
            if (m_markType == READ)
                world->unmarkForRead();
            else
                world->unmarkForWrite();
        }
    }

private:
    hknpBSWorld* m_world;
    MarkType m_markType;
};

namespace
{
// src: PC_PDB_2019 0x140dc95b0
bool RemoveCollisionFromChildren(const bhkWorld* apWorld, NiNode& arParent, BGSBodyPartDefs::LIMB_ENUM aeLimb)
{
    bool removed = false;
    if (aeLimb != BGSBodyPartDefs::LIMB_TORSO)
    {
        const auto& children = arParent.m_kChildren;
        const NiPointer<NiAVObject>* slot;
        for (unsigned int index = 0; children.TryGetAt(index, slot); ++index)
        {
            const NiPointer<NiAVObject>& child = *slot;
            if (child && child->m_spCollisionObject)
            {
                bhkUtilFunctions::RemovePhysicsSubSystemFromWorld(*child);
                removed = true;
            }
        }

        bhkAutoWorldMark mark(apWorld, bhkAutoWorldMark::WRITE);
        BSVisit_TraverseScenegraphNPCollision_lambda_670f62c2(&arParent, CollisionEnabledVisitor());
    }
    return removed;
}
}
}   // namespace ns_RemoveCollisionFromChildren_Actor

// @f4 0x140dc96b0
namespace ns_lambda_6bdf3dfc_operator_call {
extern "C" {
    void bhkUtilFunctions_RemovePhysicsSubSystemFromWorld(void* param);
}

struct TargetObject {
    void* vtable;
    uint8_t unk_field_08[248];
    uint64_t unk_field_100;
};

struct FlaggedObject {
    void* vtable;
    uint8_t unk_field_08[8];
    uint8_t flag_10;
};

int32_t lambda_6bdf3dfc_operator_call(FlaggedObject* self, TargetObject* target) {
    if (target->unk_field_100 != 0) {
        bhkUtilFunctions_RemovePhysicsSubSystemFromWorld(target);
        uint8_t* vtable_ptr = (uint8_t*)self->vtable;
        vtable_ptr[0] = 1;
    }
    return 1;
}
}   // namespace ns_lambda_6bdf3dfc_operator_call

// @f4 0x140dc96f0
namespace ns_lambda_670f62c2_operator_call {
extern "C" void bhkNPCollisionObject_GetCollisionFilterInfo(void* self, void* out);

extern "C" int lambda_670f62c2_operator_call(void* self, void* obj)
{
    if (obj != nullptr) {
        uint32_t flags;
        bhkNPCollisionObject_GetCollisionFilterInfo(obj, &flags);
        void** vtable = *reinterpret_cast<void***>(obj);
        flags |= 0x4000U;
        typedef void (*Fn)(void*, uint32_t);
        Fn fn = reinterpret_cast<Fn>(vtable[0x30]);
        fn(obj, flags);
    }
    return 0;
}
}   // namespace ns_lambda_670f62c2_operator_call

// @f4 0x140dc9740
namespace ns_lambda_670f62c2_helper_func_cdecl {
extern "C" void bhkNPCollisionObject_GetCollisionFilterInfo(void* self, uint32_t* out);

extern "C" uint32_t lambda_670f62c2_helper_func_cdecl(void* self)
{
    if (self != nullptr) {
        uint32_t flags;
        bhkNPCollisionObject_GetCollisionFilterInfo(self, &flags);
        flags |= 0x4000U;
        void** vtable = *reinterpret_cast<void***>(self);
        typedef void (*Fn)(void*, uint32_t);
        Fn fn = reinterpret_cast<Fn>(vtable[0x30]);
        fn(self, flags);
    }
    return 0;
}
}   // namespace ns_lambda_670f62c2_helper_func_cdecl
