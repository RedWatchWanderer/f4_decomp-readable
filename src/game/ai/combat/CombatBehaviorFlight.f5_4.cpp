// Functions of game/ai/combat/CombatBehaviorFlight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Actor.h"
#include "AIProcess.h"
#include <float.h>

// @f4 0x1411519f0
namespace ns_CombatBehaviorPerchAttack_Update {
template <class T> class NiPointer {
public:
    T *ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
    void reset() {
        if (ptr) {
            NiPointer previous;
            previous.ptr = ptr;
            ptr = 0;
        }
    }
    NiPointer &operator=(T *p) {
        if (ptr != p) {
            T *old = ptr;
            if (p)
                p->IncRefCount();
            ptr = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ReferenceHandle;
template <class T, class Handle> static __forceinline bool ResolveHandle(const Handle &handle, NiPointer<T> &out) {
    if (handle.iBits) {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        out = static_cast<T *>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (out.ptr->m_uiRefCount >> 11) != index) {
            out = 0;
        }
    } else
        out.reset();
    return out.ptr != 0;
}
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &handle, NiPointer<Actor> &out) {
    return ResolveHandle(handle, out);
}
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ReferenceHandle &handle, NiPointer<TESObjectREFR> &out) {
    return ResolveHandle(handle, out);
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
            actor = held.ptr;
        } else {
            actor = source.direct;
        }
    }
};

struct CombatState;
class CombatController {
public:
    char behaviorState[0x48];
    CombatState *pCombatState;
    char steering[0x18];
    ActorHandle hAttacker, hTarget;
    char actorState[0x108];
    Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
    char state[0x68];
    CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
    void SetFailed(bool);
    void Ascend();
    char stackAndExecutionState[0x158];
    CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
extern float AITimer_fTimer;
class CombatPath : public NiRefObject {
public:
    virtual void PathOperation02();
    virtual void PathOperation03();
    virtual void PathOperation04();
    virtual void Update();
    unsigned hActor;
    int eState;
    bool failed() const { return eState == 6; }
    bool running() const { return eState >= 1 && eState <= 4; }
};

struct CombatDisableActionController : NiRefObject {};
struct CombatTimer : AITimer {
    bool active() const { return -FLT_MAX < fTargetTime; }
    bool elapsed() const { return AITimer_fTimer - fStartTime >= fTargetTime; }
    void Start(float t) {
        fStartTime = AITimer_fTimer;
        fTargetTime = t;
    }
    void Reset() {
        fStartTime = -FLT_MAX;
        fTargetTime = -FLT_MAX;
    }
};
class CombatAIFormulas {
public:
    static float CalcPerchAttackTime(Actor *apActor);
};
class CombatBehaviorPerchAttack {
protected:
    bool CheckTargetAngle(TESObjectREFR *apPerch, Actor *apTarget) const;

public:
    NiPointer<CombatPath> spPath;
    NiPointer<CombatDisableActionController> spDisableActionController;
    CombatTimer WaitTimer, CheckTargetTimer;
    void Update();
};
// The direct actor calls use the actor as receiver. The shared class lacks these members.
extern bool Actor_HasRequestedFlight(Actor *self);       // HasRequestedFlight
extern bool Actor_EnterFurniture(Actor *self);       // EnterFurniture
extern bool Actor_IsMidAction(Actor *self);       // IsMidAction
extern bool Actor_CanFly(Actor const *self); // CanFly
extern void Actor_RequestFlight(Actor *self);       // RequestFlight
extern void Actor_ClearFurniture(Actor *self);       // ClearFurniture

// The shared process class omits this getter. The caller supplies the result buffer after the receiver.
extern const ReferenceHandle *AIProcess_GetCurrentFurniture(const AIProcess *, ReferenceHandle *);
// src: PC_PDB_2019 0x1411519f0
void CombatBehaviorPerchAttack::Update() {
    CombatController *state = CombatBehaviorController_pCurrentThread->pController->pCombatController;
    ActorRef spattacker(ActorSource(state->spCachedAttacker, state->hAttacker));
    if (!WaitTimer.active()) {
        if (spPath.ptr) {
            spPath.ptr->Update();
            if (spPath.ptr->failed()) {
                CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
                thread->SetFailed(true);
                thread->Ascend();
            } else if (!spPath.ptr->running())
                spPath = 0;
        } else {
            unsigned flyState = spattacker.actor->nFlyState;
            if (flyState == 5) {
                if (!Actor_HasRequestedFlight(spattacker.actor)) {
                    Actor_EnterFurniture(spattacker.actor);
                    spDisableActionController = 0;
                    WaitTimer.Start(CombatAIFormulas::CalcPerchAttackTime(spattacker.actor));
                }
            } else if (flyState == 2)
                CombatBehaviorController_pCurrentThread->Ascend();
        }
    }
    if (CheckTargetTimer.active() && CheckTargetTimer.elapsed()) {
        if (spPath.ptr || WaitTimer.active()) {
            state = CombatBehaviorController_pCurrentThread->pController->pCombatController;
            ActorRef sptarget(ActorSource(state->spCachedTarget, state->hTarget));
            ReferenceHandle handle;
            AIProcess *process = spattacker.actor->pCurrentProcess;
            const ReferenceHandle *occupied = AIProcess_GetCurrentFurniture(process, &handle);
            NiPointer<TESObjectREFR> spperch;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(*occupied, spperch);
            if (spperch.ptr && !CheckTargetAngle(spperch.ptr, sptarget.actor)) {
                if (WaitTimer.active())
                    WaitTimer.fTargetTime = -1.0f;
                else
                    CombatBehaviorController_pCurrentThread->Ascend();
            }
        }
        CheckTargetTimer.Start(1.0f);
    }
    if (WaitTimer.active() && WaitTimer.elapsed() && !Actor_IsMidAction(spattacker.actor) &&
        Actor_CanFly(spattacker.actor)) {
        spPath = 0;
        Actor_RequestFlight(spattacker.actor);
        Actor_ClearFurniture(spattacker.actor);
        WaitTimer.Reset();
        CheckTargetTimer.Reset();
    }
}
}   // namespace ns_CombatBehaviorPerchAttack_Update
