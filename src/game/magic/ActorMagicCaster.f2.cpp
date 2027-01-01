// Functions of game/magic/ActorMagicCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MagicTarget.h"
#include "TESObjectREFR.h"
#include "enums/MagicSystem.h"

// @f4 0x140c52a00  game/magic/ActorMagicCaster.cpp:454
namespace ns_ActorMagicCaster_InterruptCastImpl {
class ActorValueInfo;
class MagicItem;

enum ACTOR_VALUE_MODIFIER { AVM_PERMANENT, AVM_TEMPORARY, AVM_DAMAGE, AVM_COUNT };
enum DEFAULT_OBJECT { DO_COUNT = 0x18a };

class ActorValueOwner
{
public:
    // Slot 6.
    void ModActorValue(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo& arInfo, float afDelta)
    {
        (*reinterpret_cast<void (***)(ActorValueOwner*, ACTOR_VALUE_MODIFIER, const ActorValueInfo&, float)>(this))[6](this, aeModifier, arInfo, afDelta);
    }
};

class Actor
{
public:
    char pad00[0x58];
    ActorValueOwner valueOwner;   // 0x58 (a base of the actor)
};

namespace MagicSystem {
enum CannotCastReason : int;
enum CastingSource { LEFT_HAND, RIGHT_HAND, OTHER, INSTANT, CASTING_SOURCE_COUNT };
}

namespace MagicUtilities {
const ActorValueInfo* GetAssociatedResource(const MagicItem* apSpell, MagicSystem::CastingSource aeSource);
bool UsesResourceWhileCharging(const MagicItem* apSpell, MagicSystem::CastingSource aeSource);
}

namespace SourceActionMap {
bool DoAction(Actor* apCaster, DEFAULT_OBJECT aeAction);
}

// gSourceActionMap from its first eInterruptAction (0xC in) on: a row of four actions for each casting source.
extern const DEFAULT_OBJECT DAT_143786494[][4];

class ActorMagicCaster
{
public:
    enum State { NO_SPELL, REQUEST, CHARGE, READY, CAST, RELEASE, FIND_TARGETS, ERR_SPELL_DISABLED, ERR_ALREADY_CASTING, ERR_CANNOT_CAST };

    enum Flags { DUAL_CAST = 0x1, SKIP_CHECK_CAST = 0x2, START_CLONE_TASK = 0x4, CASTING_ART_ATTACHED = 0x8, CHECK_DEFERRED_INTERRUPT = 0x10, DEFER_INTERRUPT = 0x20 };

    virtual ~ActorMagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;   // slot 13

    bool IsFlagSet(unsigned int auiFlag) const { return (uiFlags & auiFlag) != 0; }
    void InterruptCastingAnimation();

    char pad08[0x20];
    MagicItem* pCurrentSpell;                    // 0x28
    State eState;                                // 0x30
    char pad34[0x84];
    Actor* pCasterActor;                         // 0xB8
    char padC0[0x10];
    void (*pfInterruptHandler)(Actor*);          // 0xD0
    char padD8[0x18];
    float fCostCharged;                          // 0xF0
    MagicSystem::CastingSource eCastingSource;   // 0xF4
    unsigned int uiFlags;                        // 0xF8
};

inline void ActorMagicCaster::InterruptCastingAnimation()
{
    const int source = eCastingSource;
    Actor* pactor = GetCasterAsActor();
    if (source != MagicSystem::INSTANT && source != MagicSystem::CASTING_SOURCE_COUNT) {
        DEFAULT_OBJECT eaction = DAT_143786494[source][0];
        if (eaction != DO_COUNT) {
            SourceActionMap::DoAction(pactor, eaction);
        }
    }
}

// src: PC_PDB_2019 0x140c52a00
void ActorMagicCaster::InterruptCastImpl(bool abRefund)
{
    MagicItem* pcurrentSpell = pCurrentSpell;
    if (abRefund && MagicUtilities::UsesResourceWhileCharging(pcurrentSpell, eCastingSource) && 0.0f < fCostCharged) {
        if ((eState >= REQUEST && eState <= CAST) || eState == FIND_TARGETS) {
            const ActorValueInfo* presource = MagicUtilities::GetAssociatedResource(pcurrentSpell, eCastingSource);
            if (presource) {
                Actor* pactor = GetCasterAsActor();
                pactor->valueOwner.ModActorValue(AVM_DAMAGE, *presource, fCostCharged);
            }
        }
    }

    if (!IsFlagSet(CHECK_DEFERRED_INTERRUPT) || IsFlagSet(DEFER_INTERRUPT)) {
        InterruptCastingAnimation();
    } else {
        uiFlags = (uiFlags & ~CHECK_DEFERRED_INTERRUPT) | DEFER_INTERRUPT;
    }

    if (pfInterruptHandler) {
        pfInterruptHandler(pCasterActor);
    }
    uiFlags &= ~(DUAL_CAST | SKIP_CHECK_CAST);
}
}   // namespace ns_ActorMagicCaster_InterruptCastImpl

// @f4 0x140c53360  game/magic/ActorMagicCaster.cpp:966
namespace ns_ActorMagicCaster_CheckCast {
struct ActorValueInfo;
struct EffectItem;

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

struct MagicItem
{
    uint8_t header[0x98];
    EffectItem** listOfEffects_pBuffer;
    uint64_t unknownA0;
    uint32_t listOfEffects_iSize;

    int32_t State()
    {
        typedef int32_t (*Getter)(MagicItem*);
        Getter** table = reinterpret_cast<Getter**>(this);
        return (*table)[0x338 / sizeof(Getter)](this);
    }
    int32_t Mode()
    {
        typedef int32_t (*Getter)(MagicItem*);
        Getter** table = reinterpret_cast<Getter**>(this);
        return (*table)[0x348 / sizeof(Getter)](this);
    }
    bool IsLocked()
    {
        typedef bool (*Getter)(MagicItem*);
        Getter** table = reinterpret_cast<Getter**>(this);
        return (*table)[0x388 / sizeof(Getter)](this);
    }
};

struct EffectSetting
{
    uint8_t header[0xd0];
    uint32_t data_eArchetype;
    uint8_t unknownD4[0x20];
    uint32_t data_eDelivery;
};

struct EffectItem
{
    uint64_t unknown00;
    uint64_t unknown08;
    EffectSetting* pEffectSetting;
};

struct ActorValue
{
    uint8_t header[0x28];
    ActorValueInfo* pALCHEMY;
};

struct ActorMagicCaster
{
    void* vtable;
    uint8_t unknown08[0x20];
    MagicItem* pCurrentSpell;
    int32_t eState;
    uint8_t unknown34[0x84];
    Actor* pCasterActor;
    uint8_t unknownC0[0x34];
    uint32_t eCastingSource;
    uint32_t uiFlags;

    bool IsInactive() const { return (uiFlags >> 1) & 1; }

    bool UsesBonus()
    {
        typedef bool (*Getter)(ActorMagicCaster*);
        Getter** table = reinterpret_cast<Getter**>(this);
        return (*table)[0xb8 / sizeof(Getter)](this);
    }

    bool CheckCast(MagicItem* reference, bool useBonus, float* value, uint32_t* reason, bool useBase);
};

extern Actor* TESObjectREFR_pPlayerRefr;

bool PlayerCharacter_IsGodMode();
ActorValueInfo* MagicUtilities_GetAssociatedResource(MagicItem* reference, uint32_t slot);
float MagicItem_GetCost(MagicItem* reference, Actor* actor);
float MagicFormulas_CalcDualCastCost(ActorValueOwner* owner, float value);
bool MagicUtilities_UsesResourceWhileCasting(MagicItem* reference, uint32_t slot);
bool MagicUtilities_UsesResourceOnRelease(MagicItem* reference, uint32_t slot);
bool ActiveEffectFactory_CheckCast(ActorMagicCaster* caster, MagicItem* reference, EffectItem* entry, uint32_t* reason);
uint8_t Actor_WhoIsCasting(Actor* actor);
bool EffectArchetypes_IsFlagSet(uint32_t flags, uint32_t mask);
uint32_t MagicUtilities_GetAssociatedResourceReason(MagicItem* reference, uint32_t slot);
bool Actor_IsInCastPowerList(Actor* actor, MagicItem* reference);
ActorValue* BSTSingletonImplicit_ActorValue_QInstance();
float MagicFormulas_GetWortcraftEffectStrength(float scalar);

bool ActorMagicCaster::CheckCast(MagicItem* apSpell, bool abDualCast, float* afEffectStrength, uint32_t* apReason, bool abUseBaseMagicka)
{
    bool bok = true;
    if (!IsInactive()) {
        if (apReason)
            *apReason = 0;
        if (!apSpell && !pCurrentSpell) {
            bok = false;
        } else {
            const bool bpcGod = pCasterActor == TESObjectREFR_pPlayerRefr && PlayerCharacter_IsGodMode();
            MagicItem* puseSpell = apSpell;
            if (!apSpell) {
                puseSpell = pCurrentSpell;
                abDualCast = UsesBonus();
            }

            float fspellCost = 0.0f;
            ActorValueInfo* presource = MagicUtilities_GetAssociatedResource(puseSpell, eCastingSource);
            if (presource) {
                fspellCost = MagicItem_GetCost(puseSpell, pCasterActor);
                if (abDualCast)
                    fspellCost = MagicFormulas_CalcDualCastCost(pCasterActor, fspellCost);
            }

            bool benoughResource = true;
            if (!bpcGod && puseSpell) {
                const int32_t type = eState;
                if (type >= 0) {
                    bool bdoResourceCheck = false;
                    switch (type) {
                    case 0:
                    case 1:
                        bdoResourceCheck = presource != 0;
                        break;
                    case 4:
                        bdoResourceCheck = MagicUtilities_UsesResourceWhileCasting(puseSpell, eCastingSource);
                        break;
                    case 5:
                        bdoResourceCheck = MagicUtilities_UsesResourceOnRelease(puseSpell, eCastingSource);
                        break;
                    }
                    if (bdoResourceCheck && presource && fspellCost != 0.0f) {
                        const float favailableResource = abUseBaseMagicka ? pCasterActor->GetBaseValue(presource) : pCasterActor->GetValue(presource);
                        if (puseSpell->Mode() == 2)
                            benoughResource = favailableResource > 0.0f;
                        else
                            benoughResource = favailableResource >= fspellCost;
                    }
                }
            }

            const bool bcheckSpell = !puseSpell || puseSpell->State() != 6 || puseSpell->Mode() != 0;
            bool bmultiCastDQ = false;
            bool failed = false;
            if (bcheckSpell) {
                uint32_t uieffectReason = 0;
                for (uint32_t i = 0; i < puseSpell->listOfEffects_iSize && !bmultiCastDQ; ++i) {
                    EffectItem* entry = puseSpell->listOfEffects_pBuffer[i];
                    if (!ActiveEffectFactory_CheckCast(this, apSpell, entry, &uieffectReason)) {
                        failed = true;
                        if (apReason)
                            *apReason = uieffectReason;
                        break;
                    }
                    if (entry) {
                        const uint8_t uccastersCasting = Actor_WhoIsCasting(pCasterActor);
                        EffectSetting* entryTarget = entry->pEffectSetting;
                        if (entryTarget->data_eDelivery == MagicSystem::SELF && EffectArchetypes_IsFlagSet(entryTarget->data_eArchetype, 0x20))
                        {
                            const uint8_t bit = static_cast<uint8_t>(1 << eCastingSource);
                            bmultiCastDQ = (uccastersCasting & static_cast<uint8_t>(~bit)) != 0;
                        }
                    }
                }
            }

            if (apReason) {
                if (!benoughResource)
                    *apReason = MagicUtilities_GetAssociatedResourceReason(puseSpell, eCastingSource);
                else if (bmultiCastDQ)
                    *apReason = 4;
            }

            if (failed) {
                bok = false;
            } else {
                switch (puseSpell->State()) {
                case 2:
                    if (!bpcGod && Actor_IsInCastPowerList(pCasterActor, puseSpell)) {
                        if (apReason)
                            *apReason = 2;
                        bok = false;
                        break;
                    }
                case 3:
                    if (!bpcGod && Actor_IsInCastPowerList(pCasterActor, puseSpell)) {
                        bok = false;
                        break;
                    }
                case 0:
                    bok = bpcGod || (benoughResource && !bmultiCastDQ);
                    break;
                case 5:
                case 12:
                    bok = bpcGod || (benoughResource && !bmultiCastDQ);
                    break;
                case 13:
                    bok = bpcGod || !bmultiCastDQ;
                    break;
                case 8:
                    if (puseSpell->IsLocked()) {
                        *afEffectStrength = 0.0f;
                    } else {
                        const float falchemyskill = pCasterActor->GetValue(BSTSingletonImplicit_ActorValue_QInstance()->pALCHEMY);
                        if (afEffectStrength)
                            *afEffectStrength = MagicFormulas_GetWortcraftEffectStrength(falchemyskill);
                    }
                    bok = true;
                    break;
                case 6:
                case 7:
                    bok = true;
                    break;
                }
            }
        }
    }
    return bok;
}
}   // namespace ns_ActorMagicCaster_CheckCast
