// Functions of game/ai/combat/CombatBehaviorAvoidThreat in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Actor.h"
#include "AITimer.h"
#include "BSPathingLocation.h"
#include "MemoryManager.h"
#include <float.h>
#include "NiPointer.h"

// @f4 0x1410e30d0
namespace ns_CombatBehaviorAvoidThreat_Update {
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
// The handle is read through the first pointer and the owned actor is written through the second.
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &handle, NiPointer<Actor> &out) {
    if (handle.iBits) {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        out = static_cast<Actor *>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (out->m_uiRefCount >> 11) != index) {
            out = 0;
        }
    } else
        out = 0;
    return out != 0;
}
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
    Actor *direct;
    ActorHandle handle;
    ActorSource(Actor *ptr, ActorHandle h) : direct(ptr) { handle.iBits = (ptr ? BSUntypedPointerHandle_21_5_hNull : h).iBits; }
};
struct ActorRef {
    NiPointer<Actor> held;
    Actor *actor;
    explicit ActorRef(const ActorSource &source) {
        if (source.handle.iBits) {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
            actor = held;
        } else {
            actor = source.direct;
        }
    }
};

extern float TESObjectREFR_GetHealth(const TESObjectREFR *);
extern float Actor_GetRadius(const Actor *);
extern void BSPathingLocation_ctor_void(BSPathingLocation *);
extern void BSPathingLocation_dtor(BSPathingLocation *);
// The location is constructed before resolving the attacker and destroyed on both exits.
struct EndLocation : BSPathingLocation {
    EndLocation() { BSPathingLocation_ctor_void(this); }
    ~EndLocation() { BSPathingLocation_dtor(this); }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ReferenceHandle;
// The scoring and glance calls pass the address of a separate handle copy.
template <class Handle> struct HandleArgument : Handle {
    template <class H> HandleArgument(const H &h) { this->iBits = h.iBits; }
    HandleArgument(const HandleArgument &h) { this->iBits = h.iBits; }
};

struct CombatThreat {
    char objectData[0x14];
    ReferenceHandle hThreatRef;
    NiPoint3 ThreatLocation, ThreatAngle;
    float fRadius, fDamage;
};
struct CombatBehaviorContextAvoidThreat {
    CombatThreat *spThreat;
};
class CombatController {
  public:
    char behaviorState[0x48];
    void *pCombatState;
    char steering[0x18];
    ActorHandle hAttacker, hTarget;
    char actorState[0x108];
    Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
    char state[0x68];
    CombatController *pCombatController;
};

struct CombatBehaviorThread {
    char stackAndExecutionState[0x158];
    CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
extern void CombatBehaviorThread_SetFailed(CombatBehaviorThread *, bool);
extern void CombatBehaviorThread_Ascend_void(CombatBehaviorThread *);

struct CombatPath : NiRefObject {
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    bool CanResumePath() const { return eState != 1 && eState != 3 && eState != 7 && eState != 9; }
    virtual void Update();
    virtual void Start();
    virtual void Resume();
    virtual void Slot8();
    virtual bool GetEndLocation(BSPathingLocation &);
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void SetSpeed(int);
    unsigned hActor, eState, eLastState;
};
struct CombatAimController : NiRefObject {
    char aimState[0x40 - 16];
};
struct CommandOptions {
    unsigned value;
    CommandOptions(unsigned v) : value(v) {}
};
extern void *operator_new(size_t);
class CombatDisableAimController : public CombatAimController {
  public:
    // The constructor takes an untyped owner, a 32-bit priority and the options by value.
    CombatDisableAimController(void *owner, unsigned priority, CommandOptions options);
    static void *operator new(size_t n) { return operator_new(n); }
};
struct CombatObject : NiRefObject {};
struct CombatViewControllerGlance : CombatObject {
    static __forceinline void *Allocate() {
        return MemoryManager::Instance().Allocate(sizeof(CombatViewControllerGlance), 0, false);
    }
    char viewState[64 - sizeof(CombatObject)];
};
// The glance constructor receives storage first and a separate handle copy after the priority.
extern CombatViewControllerGlance *CombatViewControllerGlance_ctor(void *, CombatController *, int,
                                                 HandleArgument<ReferenceHandle>, float, float);
// Assignment returns the destination smart pointer by reference.
extern NiPointer<CombatAimController> &NiPointer_CombatAimController_operator_assign_CombatAimController(NiPointer<CombatAimController> *, CombatAimController *);
extern void CombatAimController_Start(CombatAimController *);
extern void CombatPath_Restart(CombatPath *);
extern bool CombatPath_QBuildingFailed(const CombatPath *);
extern void CombatPath_Stop(CombatPath *);
extern float CombatPath_GetPathDistance_void(const CombatPath *);
class CombatDialogueManager;
extern CombatDialogueManager *BSTSingletonSDMBase_pinstanceS_113;
extern bool CombatDialogueManager_StartDialogue_CombatController_int_int_bool_float(const CombatDialogueManager *, CombatController *, int, int, bool, float);
extern void CombatController_ClearStance(CombatController *);
extern float BSRandom_Float0To1();
class CombatBehaviorAvoidThreat;
// Both context lookups pass the action itself as the base subobject.
extern CombatBehaviorContextAvoidThreat *CombatBehaviorContextChild_GetContext_CombatBehaviorAvoidThreat(const CombatBehaviorAvoidThreat *);
extern void CombatController_AddCombatObject(CombatController *, CombatObject *);
class CombatThreatMap;
extern CombatThreatMap *BSTSingletonSDMBase_pinstanceS_46;
extern float CombatThreatMap_CalculateThreatScore_Actor_NiPoint3_float_float_CombatThreat(const CombatThreatMap *, Actor *, const NiPoint3 &, float, float,
                           const CombatThreat *);
// The first score call passes a stack copy of the actor handle by address.
extern float CombatThreatMap_CalculateThreatScore_CombatThreatMap(const CombatThreatMap *, HandleArgument<ActorHandle>, const NiPoint3 &, float,
                           float, float, float);
extern float AITimer_fTimer;
extern const float real_ff7fffff, real_bf800000;
extern float fCombatAvoidThreatThreatScorePercentage_uValue_str, fCombatAvoidThreatCalculateThreatScoreTime_uValue_str, fCombatAvoidThreatCheckThreatTime_uValue_str, fCombatAvoidThreatSprintChance_uValue_str, fCombatAvoidThreatSprintHealthPercentage_uValue_str, fCombatAvoidThreatSprintMinDistance_uValue_str,
    fCombatAvoidThreatGlanceTime_uValue_str, fCombatAvoidThreatCheckThreatInitialTime_uValue_str, fCombatAvoidThreatWaitTime_uValue_str, fCombatAvoidThreatSprintStopDistance_uValue_str;
static inline CombatController *Controller() { return CombatBehaviorController_pCurrentThread->pController->pCombatController; }
struct ThreatCheck {
    const CombatThreatMap *map;
    float Score(Actor *attacker, const HandleArgument<ActorHandle> &attackerHandle) const {
        return CombatThreatMap_CalculateThreatScore_CombatThreatMap(map, attackerHandle, attacker->data.Location, Actor_GetRadius(attacker),
                             TESObjectREFR_GetHealth(attacker), 0, fCombatAvoidThreatCalculateThreatScoreTime_uValue_str);
    }
};
struct CombatTimer : AITimer {
    bool Elapsed() const { return AITimer_fTimer - fStartTime >= fTargetTime; }
    void Start(float t) {
        fStartTime = AITimer_fTimer;
        fTargetTime = t;
    }
    void Clear() {
        fStartTime = -FLT_MAX;
        fTargetTime = -FLT_MAX;
    }
};
struct CombatBehaviorAvoidThreatBase {
    NiPointer<CombatPath> spPath;
    NiPointer<CombatPath> spInterruptedPath;
};
class CombatBehaviorAvoidThreat : public CombatBehaviorAvoidThreatBase {
  public:
    NiPointer<CombatAimController> spAimController;
    CombatTimer WaitTimer, CheckThreatTimer;
    float fThreatScore;
    void Update();
    static void Finish(bool failed) {
        CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed(thread, failed);
        CombatBehaviorThread_Ascend_void(thread);
    }
    bool ShouldRestart(Actor *actor, const NiPoint3 &location) const {
        float factor = fCombatAvoidThreatThreatScorePercentage_uValue_str;
        return CombatThreatMap_CalculateThreatScore_Actor_NiPoint3_float_float_CombatThreat(BSTSingletonSDMBase_pinstanceS_46, actor, location, 0, fCombatAvoidThreatCalculateThreatScoreTime_uValue_str, 0) >= fThreatScore * factor;
    }
    void ClearAim() {
        if (spAimController)
            spAimController = 0;
    }
};
// src: PC_PDB_2019 0x1410e30d0
void CombatBehaviorAvoidThreat::Update() {
    if (WaitTimer.fTargetTime > real_ff7fffff) {
        if (WaitTimer.Elapsed() || CheckThreatTimer.Elapsed()) {
            CombatController *controller = Controller();
            ActorRef spattacker(ActorSource(controller->spCachedAttacker, controller->hAttacker));
            Actor *attacker = spattacker.actor;

            ThreatCheck check = {BSTSingletonSDMBase_pinstanceS_46};
            float thresholdFactor = fCombatAvoidThreatThreatScorePercentage_uValue_str;
            HandleArgument<ActorHandle> attackerHandle(Controller()->hAttacker);
            if (check.Score(attacker, attackerHandle) >= thresholdFactor * fThreatScore) {
                CombatPath_Restart(spPath);
                WaitTimer.Clear();
            } else if (WaitTimer.Elapsed()) {
                CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
            }
            CheckThreatTimer.Start(fCombatAvoidThreatCheckThreatTime_uValue_str);
        }
        return;
    }
    spPath->Update();
    if (spPath->eState == 6) {
        bool failed = CombatPath_QBuildingFailed(spPath);
        Finish(failed);
    } else if (spPath->eLastState == 7 && spPath->CanResumePath()) {
        CombatDialogueManager_StartDialogue_CombatController_int_int_bool_float(BSTSingletonSDMBase_pinstanceS_113, Controller(), 3, 31, false, real_bf800000);
        CombatController_ClearStance(Controller());
        CombatController *controller = Controller();
        ActorRef spattacker(ActorSource(controller->spCachedAttacker, controller->hAttacker));
        Actor *attacker = spattacker.actor;

        float chance = fCombatAvoidThreatSprintChance_uValue_str;
        if (BSRandom_Float0To1() <= chance) {
            CombatThreat *threat = CombatBehaviorContextChild_GetContext_CombatBehaviorAvoidThreat(this)->spThreat;
            float damageFactor = fCombatAvoidThreatSprintHealthPercentage_uValue_str;
            float damage = threat->fDamage;
            if (damage > TESObjectREFR_GetHealth(attacker) * damageFactor) {
                float minDistance = fCombatAvoidThreatSprintMinDistance_uValue_str;
                if (CombatPath_GetPathDistance_void(spPath) > minDistance) {
                    NiPointer_CombatAimController_operator_assign_CombatAimController(&spAimController,
                                  new CombatDisableAimController(Controller(), 6, 0x80000000u));
                    CombatAimController_Start(spAimController);
                    spPath->SetSpeed(7);
                }
            }
        }
        CombatBehaviorContextAvoidThreat *context = CombatBehaviorContextChild_GetContext_CombatBehaviorAvoidThreat(this);
        void *memory = CombatViewControllerGlance::Allocate();
        CombatController_AddCombatObject(Controller(),
                      memory
                          ? CombatViewControllerGlance_ctor(memory, Controller(), 4,
                                          context->spThreat
                                              ? HandleArgument<ReferenceHandle>(context->spThreat->hThreatRef)
                                              : HandleArgument<ReferenceHandle>(BSUntypedPointerHandle_21_5_hNull),
                                          0, fCombatAvoidThreatGlanceTime_uValue_str)
                          : 0);
        spPath->Resume();
        CheckThreatTimer.Start(fCombatAvoidThreatCheckThreatInitialTime_uValue_str);
    } else if (spPath->eState == 5) {
        ClearAim();
        WaitTimer.Start(fCombatAvoidThreatWaitTime_uValue_str);
    } else if (spPath->eState == 2 && CheckThreatTimer.Elapsed()) {
        EndLocation endLocation;
        CombatController *controller = Controller();
        ActorRef spattacker(ActorSource(controller->spCachedAttacker, controller->hAttacker));
        Actor *attacker = spattacker.actor;

        if (!spAimController &&
            CombatThreatMap_CalculateThreatScore_Actor_NiPoint3_float_float_CombatThreat(BSTSingletonSDMBase_pinstanceS_46, attacker, attacker->data.Location, 0, fCombatAvoidThreatCalculateThreatScoreTime_uValue_str, 0) <= 0) {
            CombatPath_Stop(spPath);
        } else {
            if (spPath->GetEndLocation(endLocation) && ShouldRestart(attacker, endLocation.Location)) {
                CombatPath_Restart(spPath);
            } else if (spAimController) {
                float minDistance = fCombatAvoidThreatSprintStopDistance_uValue_str;
                if (CombatPath_GetPathDistance_void(spPath) < minDistance)
                    ClearAim();
            }
        }
        CheckThreatTimer.Start(fCombatAvoidThreatCheckThreatTime_uValue_str);
    }
}
}   // namespace ns_CombatBehaviorAvoidThreat_Update
