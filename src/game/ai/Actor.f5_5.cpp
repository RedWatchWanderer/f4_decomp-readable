// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "AIProcess.h"
#include "ActorValue.h"
#include "Actor.h"
#include "NiPointer.h"

// @f4 0x140d906e0
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
namespace ns_Actor_GetShouldAttackActor {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct BSHandleEntry
{
    unsigned uiEntryData;
    BSHandleRefObject* pPointer;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& aHandle, NiPointer<Actor>& spSmartPointerOut)
{
    unsigned uiHandle = aHandle.iBits;
    if (uiHandle)
    {
        unsigned uiIndex = uiHandle & 0x1fffff;
        unsigned uiAge = uiHandle & 0x3e00000;
        BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        spSmartPointerOut = static_cast<Actor*>(rEntry.pPointer);
        unsigned uiEntryData = rEntry.uiEntryData;
        if (!((uiEntryData >> 26) & 1) || (uiEntryData & 0x3e00000) != uiAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != uiIndex)
            spSmartPointerOut = 0;
    }
    else
    {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

class PlayerCharacter : public Actor
{
  public:
    char playerData[0xdfc - sizeof(Actor)];
    unsigned char otherFlags : 7;
    unsigned char bEscaping : 1;
};

class ActorKnowledge : public NiRefObject
{
  public:
    ActorHandle hOwner;
    ActorHandle hTarget;
    int eFactionFightReaction;
    AITimeStamp fShouldAttackTargetTimeStamp;
    char detectionData[0x48 - 0x20];
    int iFlags;
    void SetAttack(bool value)
    {
        if (value)
            iFlags |= 4;
        else
            iFlags &= ~4;
    }
};

struct ActorQueries
{
    void (*referenceMethods[126])();
    bool (*IsChild)(const Actor*);
    void (*actorMethods[127])();
    bool (*IsInCombat)(const Actor*);
};

static inline const ActorQueries& Queries(const Actor* actor)
{
    return **reinterpret_cast<const ActorQueries* const*>(actor);
}

static inline bool GetActorFlag(const Actor* actor, unsigned bit)
{
    return (*reinterpret_cast<const unsigned*>(actor->m_uFlags) >> bit) & 1;
}

static inline bool GetMoreFlag(const Actor* actor, unsigned bit)
{
    return (actor->uiFlags >> bit) & 1;
}

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
// GetCommandingActor writes the returned handle into the caller's second argument.
extern ActorHandle* AIProcess_GetCommandingActor(const AIProcess* process, ActorHandle* result);
extern bool AIProcess_GetEndAlarm(const AIProcess* process);
extern ActorKnowledge* AIProcess_CreateActorKnowledge(AIProcess* process, Actor* apOwner, Actor* apTarget);

static inline NiPointer<Actor> GetCommandingActor(const Actor* actor)
{
    ActorHandle handle;
    if (actor->pCurrentProcess)
        AIProcess_GetCommandingActor(actor->pCurrentProcess, &handle);
    else
        handle = BSUntypedPointerHandle_21_5_hNull;
    NiPointer<Actor> result;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, result);
    return result;
}

class TESFaction;
class TBO_InstanceData : public BSIntrusiveRefCounted
{
  public:
    virtual ~TBO_InstanceData();
};
class BGSObjectInstance
{
  public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = spInstanceData;
        if (data && !data->DecRef())
            delete data;
    }
};

extern bool Actor_IsAngryWithPlayer(Actor* self);
extern bool Actor_IsInCombatWithActor(const Actor* self, Actor* apActor);
extern bool ActorUtils_ShouldFrenziedAttack(Actor& arAggressor, const Actor& arTarget, bool& arAttack);
// Both reaction results are compared as signed 32-bit enum values.
extern int ActorKnowledge_CalculateFightReaction(ActorKnowledge* self);
extern int Actor_CalculateFactionFightReaction(Actor* self, Actor* apActor, bool abIgnoreCrimeFaction);
extern bool Actor_IsFleeing(Actor* self);
extern TESFaction* Actor_GetCrimeTrackingFaction(const Actor* self);
extern bool TESFaction_IsPlayerResistingArrest(TESFaction* self);
// The assistance result is compared as a 32-bit enum.
extern int Actor_GetActorAggression(Actor* self);
// The entry point selector is passed as a 32-bit enum.
extern bool BGSEntryPoint_HandleEntryPoint(int aeEntryPoint, Actor* apActor, ...);
extern NiPointer<PlayerCharacter> pPlayer;
extern float AITimer_fTimer;

static inline bool InProcess(const Actor* actor, int level)
{
    return (actor->pCurrentProcess ? (int)actor->pCurrentProcess->ucProcessLevel : -1) == level;
}

static inline ActorKnowledge* CreateKnowledge(Actor* owner, Actor* target)
{
    return owner->pCurrentProcess ? AIProcess_CreateActorKnowledge(owner->pCurrentProcess, owner, target) : 0;
}

// The shared Actor declaration omits this member. The recursive call passes the receiver first.
// src: PC_PDB_2019 0x140d906e0
bool GetShouldAttackActor(Actor* self, Actor* apActor, char acAttacked)
{
    ActorValueInfo* pAggressionInfo = ActorValue::QInstance().pAGGRESSION;
    int aggression = (int)self->GetActorValue(*pAggressionInfo);
    if (aggression == -1 || apActor == self)
        return false;
    Actor* pOwner = (GetActorFlag(self, 26) && !Actor_IsAngryWithPlayer(self)) ? (PlayerCharacter*)pPlayer
                    : GetMoreFlag(self, 16)                          ? (Actor*)GetCommandingActor(self)
                                                                     : 0;
    AIProcess* playerProcess = pPlayer->pCurrentProcess;
    bool bEndAlarm = AIProcess_GetEndAlarm(playerProcess);
    if (pOwner)
    {
        if (!(apActor == pPlayer && !bEndAlarm &&
              ((GetActorFlag(self, 26) &&
                (GetMoreFlag(self, 11) || (Actor_IsAngryWithPlayer(self) && aggression > 0))) ||
               (GetMoreFlag(self, 16) && GetMoreFlag(self, 11)))))
        {
            if (!Queries(apActor).IsInCombat(apActor))
                return false;
            if (Queries(apActor).IsChild(apActor))
                return false;
            if (!Actor_IsInCombatWithActor(apActor, pOwner) && !Actor_IsInCombatWithActor(apActor, self))
                return false;
        }
        return true;
    }
    {
        NiPointer<Actor> spowner = GetCommandingActor(apActor);
        Actor* pTargetOwner = GetActorFlag(apActor, 26) && !Actor_IsAngryWithPlayer(apActor) ? (PlayerCharacter*)pPlayer
                                                                                   : (Actor*)spowner;
        if (pTargetOwner)
            return GetShouldAttackActor(self, pTargetOwner, acAttacked);
    }
    bool bAttack = false;
    if (!ActorUtils_ShouldFrenziedAttack(*self, *apActor, bAttack))
    {
        ActorKnowledge* pKnowledge = InProcess(apActor, 0) ? CreateKnowledge(self, apActor) : 0;
        if (acAttacked == -1 && pKnowledge)
        {
            AITimeStamp time = pKnowledge->fShouldAttackTargetTimeStamp;
            if (time.fTimeStamp == AITimer_fTimer)
                return (((unsigned)pKnowledge->iFlags >> 2) & 1) ? true : false;
        }
        int eReaction;
        if (pKnowledge)
        {
            eReaction = pKnowledge->eFactionFightReaction;
            if (eReaction == 4)
                eReaction = ActorKnowledge_CalculateFightReaction(pKnowledge);
        }
        else
        {
            eReaction = Actor_CalculateFactionFightReaction(self, apActor, false);
        }
        bool bfight = acAttacked == 1;
        if (acAttacked == -1 && apActor != pPlayer && Actor_IsInCombatWithActor(apActor, self))
        {
            if (!Actor_IsFleeing(apActor))
                bfight = true;
        }
        if (apActor == pPlayer && !GetMoreFlag(apActor, 15))
        {
            if (GetActorFlag(self, 30))
            {
                if (pPlayer->bEscaping)
                    goto attack; // Escaping uses the shared positive decision.
                TESFaction* pFaction = Actor_GetCrimeTrackingFaction(self);
                if (pFaction && TESFaction_IsPlayerResistingArrest(pFaction))
                    goto attack; // Resisting arrest joins the same positive decision.
            }
            if (!bEndAlarm && GetMoreFlag(self, 11))
            {
                bAttack = true;
                goto entry; // The alarm override skips the fight test.
            }
        }
        if (bfight)
        {
            if (Actor_GetActorAggression(apActor) == 3)
                goto attack; // The assistance override skips the reaction check.
            if ((unsigned)(eReaction - 2) <= 1)
                goto entry; // Both reactions keep the existing decision.
        attack:
            bAttack = true;
        }
        else
        {
            switch (aggression)
            {
            case 0:
                if (eReaction == 1 && GetMoreFlag(apActor, 15))
                    bAttack = true;
                break;
            case 1:
                if (eReaction == 1)
                    bAttack = true;
                break;
            case 2:
                if (eReaction <= 1)
                    bAttack = true;
                break;
            }
        }
    entry:
        BGSObjectInstance instance(apActor, 0);
        BGSEntryPoint_HandleEntryPoint(7, self, &instance, &bAttack);
        if (acAttacked == -1 && pKnowledge)
        {
            AITimeStamp time = {AITimer_fTimer};
            bool attackResult = bAttack;
            pKnowledge->fShouldAttackTargetTimeStamp = time;
            pKnowledge->SetAttack(attackResult);
        }
    }
    return bAttack;
}
}   // namespace ns_Actor_GetShouldAttackActor
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
