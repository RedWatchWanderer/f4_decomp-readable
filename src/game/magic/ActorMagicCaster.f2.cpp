// Functions of game/magic/ActorMagicCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140c52a00
namespace ns_ActorMagicCaster_InterruptCastImpl {
struct Actor;
struct MagicItem;
struct ActorValueInfo;

extern "C" {
extern unsigned char gSourceActionMap_0_eInterruptAction[];

bool MagicUtilities_UsesResourceWhileCharging(MagicItem* pSpell, int eCastingSource);
const ActorValueInfo* MagicUtilities_GetAssociatedResource(MagicItem* pSpell, int eCastingSource);
void SourceActionMap_DoAction(Actor* pCaster, unsigned int eAction);
}

struct ActorMagicCaster;

// Subset of the ActorMagicCaster vtable used here. // src: PDB 1.10.155
struct ActorMagicCasterVtbl
{
    void* pad0[0x68 / 8];                                             // 0x00
    Actor* (__fastcall* GetCasterAsActor)(ActorMagicCaster* pCaster); // 0x68
};

// Fields of ActorMagicCaster this function reads. // src: PDB 1.10.155
struct ActorMagicCaster
{
    ActorMagicCasterVtbl* vtable;                             // 0x00
    char pad08[0x20];                                         // 0x08
    MagicItem* pCurrentSpell;                                 // 0x28
    int eState;                                               // 0x30 MagicCaster::State
    char pad34[0x84];                                         // 0x34
    Actor* pCasterActor;                                      // 0xb8
    char padC0[0x10];                                         // 0xc0
    void (__fastcall* pfInterruptHandler)(Actor* pCaster);    // 0xd0
    char padD8[0x18];                                         // 0xd8
    float fCostCharged;                                       // 0xf0
    int eCastingSource;                                       // 0xf4 MagicSystem::CastingSource
    unsigned int uiFlags;                                     // 0xf8
};

struct ActorValueOwner;

// Subset of the ActorValueOwner vtable used here. // src: PDB 1.10.155
struct ActorValueOwnerVtbl
{
    void* slots00to28[6];                                                                                 // 0x00
    void (__fastcall* ModActorValue)(ActorValueOwner* pOwner, int eModifier, const ActorValueInfo* pInfo, float fDelta); // 0x30
};

struct ActorValueOwner
{
    ActorValueOwnerVtbl* vtable; // 0x00
};

struct Actor
{
    char pad0[0x58];                 // 0x00
    ActorValueOwner actorValueOwner; // 0x58
};

// Action recorded for each casting source. // src: PDB 1.10.155
struct SourceActionMap
{
    unsigned int eInterruptAction; // 0x00
    char pad04[0x0c];              // 0x04
};

// ActorMagicCaster::InterruptCastImpl // src: PC_PDB_2019 0x140c52a00
void ActorMagicCaster_InterruptCastImpl(ActorMagicCaster* pCaster, bool abRefund)
{
    MagicItem* pCurrentSpell = pCaster->pCurrentSpell;

    if (abRefund && MagicUtilities_UsesResourceWhileCharging(pCurrentSpell, pCaster->eCastingSource) && 0.0f < pCaster->fCostCharged)
    {
        if ((unsigned int)(pCaster->eState - 1) <= 3 || pCaster->eState == 6)
        {
            const ActorValueInfo* pResource = MagicUtilities_GetAssociatedResource(pCurrentSpell, pCaster->eCastingSource);
            if (pResource != nullptr)
            {
                Actor* pActor = pCaster->vtable->GetCasterAsActor(pCaster);
                pActor->actorValueOwner.vtable->ModActorValue(&pActor->actorValueOwner, 2, pResource, pCaster->fCostCharged);
            }
        }
    }

    // The second interrupt pass only flips the state bits: bit 5 is raised and bit 4 lowered.
    unsigned int uiFlags = pCaster->uiFlags;
    if (((unsigned char)(uiFlags >> 4) & 1) == 0 || ((unsigned char)(uiFlags >> 5) & 1) != 0)
    {
        int eCastingSource = pCaster->eCastingSource;
        Actor* pActor = pCaster->vtable->GetCasterAsActor(pCaster);
        if ((unsigned int)(eCastingSource - 3) > 1)
        {
            SourceActionMap* pMap = (SourceActionMap*)gSourceActionMap_0_eInterruptAction;
            unsigned int eAction = pMap[eCastingSource].eInterruptAction;
            if (eAction != 0x18a)
                SourceActionMap_DoAction(pActor, eAction);
        }
    }
    else
    {
        pCaster->uiFlags = (uiFlags & ~0x10u) | 0x20u;
    }

    void (__fastcall* pfInterruptHandler)(Actor*) = pCaster->pfInterruptHandler;
    if (pfInterruptHandler != nullptr)
        pfInterruptHandler(pCaster->pCasterActor);

    pCaster->uiFlags &= 0xfffffffcu;
}
}   // namespace ns_ActorMagicCaster_InterruptCastImpl

// @f4 0x140c53360
namespace ns_ActorMagicCaster_CheckCast {
struct ActorValueInfo;
struct EntryRecord;

struct ActorValueOwner
{
    float GetValue(ActorValueInfo* value)
    {
        typedef float (*Getter)(ActorValueOwner*, ActorValueInfo*);
        Getter** table = reinterpret_cast<Getter**>(this);
        return (*table)[0x8 / sizeof(Getter)](this, value);
    }
    float GetBaseValue(ActorValueInfo* value)
    {
        typedef float (*Getter)(ActorValueOwner*, ActorValueInfo*);
        Getter** table = reinterpret_cast<Getter**>(this);
        return (*table)[0x18 / sizeof(Getter)](this, value);
    }
};

struct ActorHeader
{
    uint8_t data[0x58];
};

struct Actor : ActorHeader, ActorValueOwner
{
};

struct ObjectReference
{
    uint8_t header[0x98];
    EntryRecord** entries;
    uint64_t unknownA0;
    uint32_t entryCount;

    int32_t State()
    {
        typedef int32_t (*Getter)(ObjectReference*);
        Getter** table = reinterpret_cast<Getter**>(this);
        return (*table)[0x338 / sizeof(Getter)](this);
    }
    int32_t Mode()
    {
        typedef int32_t (*Getter)(ObjectReference*);
        Getter** table = reinterpret_cast<Getter**>(this);
        return (*table)[0x348 / sizeof(Getter)](this);
    }
    bool IsLocked()
    {
        typedef bool (*Getter)(ObjectReference*);
        Getter** table = reinterpret_cast<Getter**>(this);
        return (*table)[0x388 / sizeof(Getter)](this);
    }
};

struct EntryTarget
{
    uint8_t header[0xd0];
    uint32_t flags;
    uint8_t unknownD4[0x20];
    uint32_t ownerIndex;
};

struct EntryRecord
{
    uint64_t unknown00;
    uint64_t unknown08;
    EntryTarget* target;
};

struct Settings
{
    uint8_t header[0x28];
    ActorValueInfo* value;
};

struct ActorMagicCaster
{
    void* vtable;
    uint8_t unknown08[0x20];
    ObjectReference* defaultReference;
    int32_t requirementType;
    uint8_t unknown34[0x84];
    Actor* actor;
    uint8_t unknownC0[0x34];
    uint32_t slot;
    uint32_t flags;

    bool IsInactive() const { return (flags >> 1) & 1; }

    bool UsesBonus()
    {
        typedef bool (*Getter)(ActorMagicCaster*);
        Getter** table = reinterpret_cast<Getter**>(this);
        return (*table)[0xb8 / sizeof(Getter)](this);
    }

    bool CheckCast(ObjectReference* reference, bool useBonus, float* value, uint32_t* reason, bool useBase);
};

extern Actor* TESObjectREFR_pPlayerRefr;

bool PlayerCharacter_IsGodMode();
ActorValueInfo* MagicUtilities_GetAssociatedResource(ObjectReference* reference, uint32_t slot);
float MagicItem_GetCost(ObjectReference* reference, Actor* actor);
float MagicFormulas_CalcDualCastCost(ActorValueOwner* owner, float value);
bool MagicUtilities_UsesResourceWhileCasting(ObjectReference* reference, uint32_t slot);
bool MagicUtilities_UsesResourceOnRelease(ObjectReference* reference, uint32_t slot);
bool ActiveEffectFactory_CheckCast(ActorMagicCaster* caster, ObjectReference* reference, EntryRecord* entry, uint32_t* reason);
uint8_t Actor_WhoIsCasting(Actor* actor);
bool EffectArchetypes_IsFlagSet(uint32_t flags, uint32_t mask);
uint32_t MagicUtilities_GetAssociatedResourceReason(ObjectReference* reference, uint32_t slot);
bool Actor_IsInCastPowerList(Actor* actor, ObjectReference* reference);
Settings* BSTSingletonImplicit_ActorValue_QInstance();
float MagicFormulas_GetWortcraftEffectStrength(float scalar);

bool ActorMagicCaster::CheckCast(ObjectReference* reference, bool useBonus, float* value, uint32_t* reason, bool useBase)
{
    bool result = true;
    if (!IsInactive()) {
        if (reason)
            *reason = 0;
        if (!reference && !defaultReference) {
            result = false;
        } else {
            const bool unrestricted = actor == TESObjectREFR_pPlayerRefr && PlayerCharacter_IsGodMode();
            ObjectReference* target = reference;
            if (!reference) {
                target = defaultReference;
                useBonus = UsesBonus();
            }

            float required = 0.0f;
            ActorValueInfo* actorValue = MagicUtilities_GetAssociatedResource(target, slot);
            if (actorValue) {
                required = MagicItem_GetCost(target, actor);
                if (useBonus)
                    required = MagicFormulas_CalcDualCastCost(actor, required);
            }

            bool meetsValue = true;
            if (!unrestricted && target) {
                const int32_t type = requirementType;
                if (type >= 0) {
                    bool applies = false;
                    switch (type) {
                    case 0:
                    case 1:
                        applies = actorValue != 0;
                        break;
                    case 4:
                        applies = MagicUtilities_UsesResourceWhileCasting(target, slot);
                        break;
                    case 5:
                        applies = MagicUtilities_UsesResourceOnRelease(target, slot);
                        break;
                    }
                    if (applies && actorValue && required != 0.0f) {
                        const float current = useBase ? actor->GetBaseValue(actorValue) : actor->GetValue(actorValue);
                        if (target->Mode() == 2)
                            meetsValue = current > 0.0f;
                        else
                            meetsValue = current >= required;
                    }
                }
            }

            const bool scan = !target || target->State() != 6 || target->Mode() != 0;
            bool blocked = false;
            bool failed = false;
            if (scan) {
                uint32_t failure = 0;
                for (uint32_t i = 0; i < target->entryCount && !blocked; ++i) {
                    EntryRecord* entry = target->entries[i];
                    if (!ActiveEffectFactory_CheckCast(this, reference, entry, &failure)) {
                        failed = true;
                        if (reason)
                            *reason = failure;
                        break;
                    }
                    if (entry) {
                        const uint8_t mask = Actor_WhoIsCasting(actor);
                        EntryTarget* entryTarget = entry->target;
                        if (entryTarget->ownerIndex == 0 && EffectArchetypes_IsFlagSet(entryTarget->flags, 0x20))
                        {
                            const uint8_t bit = static_cast<uint8_t>(1 << slot);
                            blocked = (mask & static_cast<uint8_t>(~bit)) != 0;
                        }
                    }
                }
            }

            if (reason) {
                if (!meetsValue)
                    *reason = MagicUtilities_GetAssociatedResourceReason(target, slot);
                else if (blocked)
                    *reason = 4;
            }

            if (failed) {
                result = false;
            } else {
                switch (target->State()) {
                case 2:
                    if (!unrestricted && Actor_IsInCastPowerList(actor, target)) {
                        if (reason)
                            *reason = 2;
                        result = false;
                        break;
                    }
                case 3:
                    if (!unrestricted && Actor_IsInCastPowerList(actor, target)) {
                        result = false;
                        break;
                    }
                case 0:
                    result = unrestricted || (meetsValue && !blocked);
                    break;
                case 5:
                case 12:
                    result = unrestricted || (meetsValue && !blocked);
                    break;
                case 13:
                    result = unrestricted || !blocked;
                    break;
                case 8:
                    if (target->IsLocked()) {
                        *value = 0.0f;
                    } else {
                        const float strength = actor->GetValue(BSTSingletonImplicit_ActorValue_QInstance()->value);
                        if (value)
                            *value = MagicFormulas_GetWortcraftEffectStrength(strength);
                    }
                    result = true;
                    break;
                case 6:
                case 7:
                    result = true;
                    break;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_ActorMagicCaster_CheckCast
