#include "Actor.h"
#include "ActorValue.h"

class TESNPC;
class TESBoundObject : public TESForm {};

static inline bool IsDown(const Actor *actor) {
    return actor->nLifeState == 7 || actor->nLifeState == 8;
}

static inline bool HasFlag(const Actor *actor, unsigned bit) {
    return (static_cast<unsigned char>(actor->uiFlags >> bit) & 1) != 0;
}

enum COMMAND_TYPE {
    COMMAND_NONE = 0,
    COMMAND_CALL = 1,
    COMMAND_FOLLOW = 2,
    COMMAND_MOVE = 3,
    COMMAND_ATTACK = 4,
    COMMAND_INSPECT = 5,
    COMMAND_RETRIEVE = 6,
    COMMAND_STAY = 7,
    COMMAND_HEAL = 9,
    COMMAND_ASSIGN = 10,
    COMMAND_RIDE = 11,
    COMMAND_ENTER = 12
};
class PlayerCharacter : public Actor {
  public:
    bool CloseEnoughForPlayerToActivate(const TESObjectREFR *) const;
    COMMAND_TYPE EvaluateForCommandType(Actor *apActor, TESObjectREFR *apTarget) const;
};
// Member calls pass the process, actor or NPC as the first argument.
#define GetCommandWorkShopState AIProcess_GetCommandWorkShopState
#define GetPipboyLightOverrideKeyword PowerArmor_GetFurnitureKeyword
#define GetCanDoFavor Actor_GetCanDoFavor
#define GetActorCommandWorkshopState Actor_GetCommandState
#define IsFollowing Actor_IsFollowing_2
#define GetNPC Actor_GetNPC
#define ComputePlayerOnElevatorOverridePackage TESNPC_ComputeFollowerCommandPackage
#define GetPackageSetAsPcurrent Actor_GetPackageSetAsPcurrent
#define GetShouldAttackActor Actor_GetShouldAttackActor
#define SeatAvailableOnMount Actor_SeatAvailableOnMount
#define PlayerCanCommandHealTarget ActorUtils_PlayerCanCommandHealTarget
#define playerCharacter pPlayer_2
#define workshopKeyword WorkShopObject_DO_pForm

extern bool GetCommandWorkShopState(const AIProcess *);
extern BGSKeyword *GetPipboyLightOverrideKeyword();
extern bool GetCanDoFavor(const Actor *, bool);
extern bool GetActorCommandWorkshopState(Actor *);
extern bool IsFollowing(Actor *, Actor *);
extern TESNPC *GetNPC(const Actor *);
extern TESPackage *ComputePlayerOnElevatorOverridePackage(TESNPC *, Actor *);
extern TESPackage *GetPackageSetAsPcurrent(Actor *);
extern bool GetShouldAttackActor(Actor *, Actor *, char);
extern bool SeatAvailableOnMount(const Actor *, const Actor *);
extern bool PlayerCanCommandHealTarget(const Actor &);
extern PlayerCharacter *playerCharacter;
extern BGSKeyword *workshopKeyword;
enum BaseFormType {
    Activator = 27,
    Armor = 29,
    Book,
    Container,
    Door,
    Ingredient,
    Light,
    Misc,
    Flora = 41,
    Furniture,
    Weapon,
    Ammo,
    NPC,
    Alchemy = 48,
    Note = 50,
    Projectile,
    Terminal = 55
};
// src: PC_PDB_2019 0x140eb6490
COMMAND_TYPE
PlayerCharacter::EvaluateForCommandType(Actor *apActor, TESObjectREFR *apTarget) const {
    COMMAND_TYPE selected;
    COMMAND_TYPE result = COMMAND_MOVE;
    bool workshop =
        apActor && apActor->pCurrentProcess && GetCommandWorkShopState(apActor->pCurrentProcess);
    bool playerShouldActivate = CloseEnoughForPlayerToActivate(apTarget);
    if (apTarget) {
        switch (apTarget->data.pObjectReference->cFormType) {
        case Activator:
        case Flora:
            if (!workshop) {
                result = playerShouldActivate ? COMMAND_NONE : COMMAND_INSPECT;
                break;
            }
            result = apTarget->HasKeyword(workshopKeyword, 0) ? COMMAND_ASSIGN : COMMAND_NONE;
            break;
        case Armor:
        case Book:
        case Container:
        case Ingredient:
        case Light:
        case Misc:
        case Weapon:
        case Ammo:
        case Alchemy:
        case Note:
        case Projectile:
            if (workshop)
                result = COMMAND_ASSIGN;
            else
                result = COMMAND_RETRIEVE;
            break;
        case Door:
        case Furniture:
        case Terminal:
            if (workshop) {
                if (apTarget->HasKeyword(workshopKeyword, 0))
                    result = COMMAND_ASSIGN;
            } else if (playerShouldActivate)
                result = COMMAND_NONE;
            else {
                BGSKeyword *keyword = GetPipboyLightOverrideKeyword();
                result = apTarget->HasKeyword(keyword, 0) ? COMMAND_ENTER : COMMAND_INSPECT;
            }
            break;
        case NPC: {
            Actor *pact = apTarget->cFormType == ACHR_ID ? static_cast<Actor *>(apTarget) : 0;
            if (workshop)
                result = COMMAND_NONE;
            else if (pact) {
                bool targetDown = IsDown(pact);
                bool actorDown = apActor && IsDown(apActor);
                if (targetDown || actorDown) {
                    if ((apActor == apTarget || !apActor) && PlayerCanCommandHealTarget(*pact)) {
                        selected = COMMAND_HEAL;
                        // Healing bypasses both command restrictions.
                        goto done;
                    }
                    result = COMMAND_NONE;
                } else if (!apActor && GetCanDoFavor(pact, false))
                    result = COMMAND_CALL;
                else if (apTarget == apActor) {
                    if (!GetActorCommandWorkshopState(pact))
                        result = COMMAND_CALL;
                    else {
                        ActorValueInfo *waiting = ActorValue::QInstance().pWAITING_FOR_PLAYER;
                        if (pact->GetActorValue(*waiting) < 1.0f &&
                            (IsFollowing(pact, playerCharacter) ||
                             GetPackageSetAsPcurrent(pact) ==
                                 ComputePlayerOnElevatorOverridePackage(GetNPC(pact), pact)))
                            result = COMMAND_STAY;
                        else
                            result = COMMAND_FOLLOW;
                    }
                } else if (!apActor || playerShouldActivate)
                    result = COMMAND_NONE;
                else if (pact->IsDead(false))
                    result = COMMAND_RETRIEVE;
                else if (GetShouldAttackActor(pact, playerCharacter, -1))
                    result = COMMAND_ATTACK;
                else if (HasFlag(pact, 1) && SeatAvailableOnMount(this, pact))
                    result = COMMAND_RIDE;
                else
                    result = COMMAND_INSPECT;
            }
            break;
        }
        default:
            if (workshop)
                result = apTarget->HasKeyword(workshopKeyword, 0) ? COMMAND_ASSIGN : COMMAND_NONE;
            break;
        }
    }
    if (!workshop && (HasFlag(playerCharacter, 31) || (apActor && HasFlag(apActor, 31))))
        selected = COMMAND_NONE;
    else
        selected = result;
done:
    return selected;
}
