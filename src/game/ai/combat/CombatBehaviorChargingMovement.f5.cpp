// Functions of game/ai/combat/CombatBehaviorChargingMovement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Actor.h"
#include "AITimeStamp.h"
#include "BSReadWriteLock.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <type_traits>
#include "Setting.h"
#include "AITimer.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "BSPathingLocation.h"
#include "NiPointer.h"

// @f4 0x1408479b0
namespace ns_CombatBehaviorContextChargingMovement_CheckShouldFlipThrow {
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
template <class T, class Handle>
static __forceinline bool ResolveHandle(const Handle &handle, NiPointer<T> &out, ReferenceHandle *mutableHandle) {
    if (handle.iBits) {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        out = static_cast<T *>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (out.ptr->m_uiRefCount >> 11) != index) {
            if (mutableHandle)
                mutableHandle->iBits = 0;
            out = 0;
        }
    } else
        out.reset();
    return out.ptr != 0;
}
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &handle, NiPointer<Actor> &out) {
    return ResolveHandle(handle, out, 0);
}
// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ReferenceHandle &handle, NiPointer<TESObjectREFR> &out) {
    return ResolveHandle(handle, out, &handle);
}
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
    Actor *direct;
    ActorHandle handle;
    ActorSource(Actor *ptr, const ActorHandle &h) : direct(ptr) { handle.iBits = (ptr ? BSUntypedPointerHandle_21_5_hNull : h).iBits; }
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

class BGSWorldLocation {
public:
    NiPoint3 Point;
    TESForm *pSpace;
};
// GetWorldLocation returns a class through the buffer following the receiver.
extern BGSWorldLocation *TESObjectREFR_GetWorldLocation(const TESObjectREFR *, BGSWorldLocation *);
class BGSKeyword;
struct CombatGroup {
    char state[0x18];
    unsigned targetCount;
};
// The shared primary table stops before slot 242. This call takes the actor and returns its group.
struct ActorVirtuals {
    void (*otherMethods[242])();
    CombatGroup *(*GetCombatGroup)(Actor *);
};
static inline CombatGroup *GetCombatGroup(Actor *actor) {
    return (*reinterpret_cast<ActorVirtuals **>(actor))->GetCombatGroup(actor);
}
// Slot one on the keyword base tests the supplied keyword and optional context.
struct KeywordVirtuals {
    void (*destructor)();
    bool (*HasKeyword)(const IKeywordFormBase *, const BGSKeyword *, void *);
};
static inline bool Matches(const IKeywordFormBase *base, const BGSKeyword *keyword) {
    return (*reinterpret_cast<const KeywordVirtuals *const *>(base))->HasKeyword(base, keyword, 0);
}
static inline bool HasFlag(const TESForm *form, unsigned bit) {
    return ((form->iFormFlags >> bit) & 1) != 0;
}
class CombatState {
public:
    char state[0x22];
    bool bTargetKnown;
    float GetUnreachableTargetDistance(Actor *apTarget) const;
};
class CombatController {
public:
    char behaviorState[0x48];
    CombatState *pCombatState;
    CombatState *GetState() { return pCombatState; }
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
static inline CombatController *GetController() {
    return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}
struct ReadGuard {
    BSReadWriteLock *lock;
    ReadGuard(BSReadWriteLock &l) : lock(&l) { lock->LockForRead(); }
    ~ReadGuard() {
        if (lock)
            lock->UnlockRead();
    }
};
struct LockedReferences {
    BSReadWriteLock lock;
    void *owner;
    void *collection;
};
struct LoadedReferences {
    char state[0x1f8];
    LockedReferences references;
};
extern LoadedReferences *pLoadedReferenceCollection;
extern BGSKeyword *KeywordCanBeThrownDO_SC_pForm;
extern float fCombatChargingHealthLow_uValue_str, AITimer_fTimer, fCombatChargingFlipThrowCheckTime_uValue_str, fCombatChargingFlipThrowCheckRadius_uValue_str, fCombatChargingFlipThrowCheckVeryNearRadius_uValue_str;
// The two direct actor calls take the receiver first. The shared class omits these methods.
extern unsigned char Actor_GetMobilityCrippled(const Actor *self);     // GetMobilityCrippled
extern float Actor_GetHealthPercentage_void(const Actor *self);             // GetHealthPercentage
extern bool BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_IsValid(const ReferenceHandle &aHandle); // IsValid
class CombatAnimation {
public:
    enum ANIM { FlipThrow = 27 };
    static bool CanExecute(Actor *apActor, ANIM aeAnim);
};
class CombatAIFormulas {
public:
    static unsigned CalcThrowMaxTargets(Actor *apActor);
};
class CombatUtilities {
public:
    static float CalculateDistanceSquared(const TESObjectREFR *apRef1, const TESObjectREFR *apRef2);
};
static inline bool HasEnoughHealth(const Actor *actor, float minimum) {
    return Actor_GetHealthPercentage_void(actor) > minimum;
}
static inline bool IsWithinRadius(const TESObjectREFR *reference, const Actor *actor, float radius) {
    float distance = CombatUtilities::CalculateDistanceSquared(reference, actor);
    return !(distance > radius * radius);
}
class CombatBehaviorContextChargingMovement;
struct NearbyObjectSearch {
    BGSKeyword *&throwable;
    CombatBehaviorContextChargingMovement *context;
    const float &radius;
    const bool &targetMustBeOnOtherSide;
    const BGSWorldLocation &attacker;
    const BGSWorldLocation &target;
    float &closestDistSqr;
    bool &result;
};
// The visitor receives the collection and a block of eight captures.
extern void BSTScatterTableBase_ForEachImpl_lambda_38c8ef60(void *, const NearbyObjectSearch &);
class CombatBehaviorContextChargingMovement {
public:
    char movementState[0x30];
    AITimeStamp AllowFlipDynamicObject, AllowRecheckNearDynamicObject;
    AITimeStamp AllowAOEAttack, AllowSideswipe, AllowChargeRoar, AllowDisengage;
    ReferenceHandle hDynamicObjectThatTargetIsNear;
    float fTimeInCloseProximityToTarget, fTimeNearTargetWithoutHitting;
    bool bKeepTryingToFlipThrow;
    bool CheckShouldFlipThrow(bool);
};
// src: PC_PDB_2019 0x1408479b0
bool CombatBehaviorContextChargingMovement::CheckShouldFlipThrow(bool abVeryNear) {
    bool bresult = false;
    CombatController *controller = GetController();
    ActorRef spattacker(ActorSource(controller->spCachedAttacker, ActorHandle(controller->hAttacker)));
    Actor *attacker = spattacker.actor;
    if (attacker && GetController()->pCombatState->bTargetKnown && !Actor_GetMobilityCrippled(attacker) &&
        CombatAnimation::CanExecute(attacker, CombatAnimation::FlipThrow)) {
        CombatGroup *group = GetCombatGroup(attacker);
        const unsigned count = group ? group->targetCount : 0;
        if (!group || count <= CombatAIFormulas::CalcThrowMaxTargets(attacker)) {
            if (abVeryNear || HasEnoughHealth(attacker, fCombatChargingHealthLow_uValue_str)) {
                bresult = bKeepTryingToFlipThrow && BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_IsValid(hDynamicObjectThatTargetIsNear);
                controller = GetController();
                ActorRef sptarget(ActorSource(controller->spCachedTarget, ActorHandle(controller->hTarget)));
                Actor *target = sptarget.actor;
                if (!(AllowFlipDynamicObject.fTimeStamp - AITimer_fTimer > 0) && target) {
                    if (!(AllowRecheckNearDynamicObject.fTimeStamp - AITimer_fTimer > 0)) {
                        AllowRecheckNearDynamicObject.fTimeStamp = fCombatChargingFlipThrowCheckTime_uValue_str + AITimer_fTimer;
                        float fradiusBase = fCombatChargingFlipThrowCheckRadius_uValue_str;
                        float radius = abVeryNear ? fCombatChargingFlipThrowCheckVeryNearRadius_uValue_str : fradiusBase;
                        float fclosestDistSqr = fradiusBase * fradiusBase;
                        BGSWorldLocation worldLocTarget;
                        TESObjectREFR_GetWorldLocation(target, &worldLocTarget);
                        BGSWorldLocation worldLocAttacker;
                        TESObjectREFR_GetWorldLocation(attacker, &worldLocAttacker);
                        bool btargetMustBeOnOtherSide =
                            GetController()->GetState()->GetUnreachableTargetDistance(target) <= 0;
                        BGSKeyword *pthrowable = KeywordCanBeThrownDO_SC_pForm;
                        NearbyObjectSearch search = {
                            pthrowable,       this,           radius,          btargetMustBeOnOtherSide,
                            worldLocAttacker, worldLocTarget, fclosestDistSqr, bresult};
                        LockedReferences *refs = &pLoadedReferenceCollection->references;
                        ReadGuard guard(refs->lock);
                        BSTScatterTableBase_ForEachImpl_lambda_38c8ef60(&refs->collection, search);
                    } else {
                        ReferenceHandle &objectHandle = hDynamicObjectThatTargetIsNear;
                        NiPointer<TESObjectREFR> spref;
                        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(objectHandle, spref);
                        TESObjectREFR *reference = spref.ptr;
                        if (reference) {
                            if (!HasFlag(reference, 11) && !HasFlag(reference, 5) &&
                                IsWithinRadius(reference, attacker, fCombatChargingFlipThrowCheckRadius_uValue_str) &&
                                Matches(reference, KeywordCanBeThrownDO_SC_pForm))
                                bresult = true;
                            else {
                                objectHandle.iBits = BSUntypedPointerHandle_21_5_hNull.iBits;
                                bKeepTryingToFlipThrow = false;
                            }
                        }
                    }
                }
            }
        }
    }
    return bresult;
}
}   // namespace ns_CombatBehaviorContextChargingMovement_CheckShouldFlipThrow

// @f4 0x140848d90
namespace ns_CombatBehaviorSideswipe_Update {
// CombatBehaviorSideswipe::Update (0x140848d90, 966 bytes).
// src: PC_PDB_2019 0x140848d90
//
// One behaviour step of the sideswipe action: the aim controller is pointed at the attacker's
// current attack (a power attack aims differently from an ordinary one), the location search
// result is handed to the charging movement context while the path is still searching, and the
// action fails and ascends when the context no longer allows a sideswipe, when the path failed
// (the unreachable distance of its destination is then recorded on the combat state) or when the
// path is no longer moving the actor close enough to its target.

// gamebryo/corelibs/nimain/nirefobject.h
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    // src: PC_PDB_2019 0x1400118f0 (NiRefObject::DecRefCount returns the new count)
    unsigned int DecRefCount()
    {
        const unsigned int uiCount =
            static_cast<unsigned int>(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }

    unsigned int m_uiRefCount;
};

// The handled objects keep the free-list bits of their handle in the low bits of the count.
class BSHandleRefObject : public NiRefObject
{
public:
    unsigned int DecRefCount()
    {
        const unsigned int uiCount =
            static_cast<unsigned int>(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));
        if ((uiCount & 0x3ff) == 0)
            DeleteThis();
        return uiCount;
    }
};

// src: PC_PDB_2019 NiPointer<Actor>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() { }

    __forceinline NiPointer& operator=(T* apObject)
    {
        T* const pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;

private:
    NiPointer(const NiPointer&);
};

// A smart pointer that releases its object when the step that holds it ends.
template <class T>
class NiPointerHolder : public NiPointer<T>
{
public:
    ~NiPointerHolder()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }
};

template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() { }
    BSPointerHandle(const BSPointerHandle& arHandle) : H(arHandle) { }
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        H::operator=(arHandle);
        return *this;
    }
};

class Actor;
class HandleManager;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// The handle manager resolves a handle into a smart pointer: it touches the handle and the smart
// pointer it is given and nothing else, so the holder an action keeps for the length of one
// behaviour step stays private to that action.
__declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
};

// src: PC_PDB_2019 BGSWorldLocation  (shared/tesforms/world/bgsworldlocation.h)
class BSPathingLocation;
class TESForm;

class BGSWorldLocation
{
public:
    BGSWorldLocation(const BSPathingLocation& arLocation);

    NiPoint3 Point;
    TESForm* pSpace;
};

// src: modding community form layout
class TESForm
{
public:
    virtual ~TESForm();

    void* pSourceFiles;
    unsigned int uiFormFlags;
    unsigned int uiFormID;
    unsigned short usInGameFormFlags;
    unsigned char ucFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class BGSAttackData : public NiRefObject
{
public:
    std::aligned_storage<0x18, 8>::type AttackData;          // +0x010
    __forceinline bool QSideswipeAttack() const
    {
        return ((uiAttackDataFlags >> 2) & 1) != 0;
    }

    unsigned int uiAttackDataFlags;                          // +0x028 (bit 2: a sideswipe)
};

class Actor : public TESObjectREFR
{
public:
    const NiPointer<BGSAttackData>& GetCurrentAttackData() const;

    std::aligned_storage<0x100, 8>::type ActorData;          // +0x030
    unsigned int uiActorFlagsLow : 25;                       // +0x130
    unsigned int eAttackState : 3;
    unsigned int uiActorFlagsHigh : 4;
};

class CombatState
{
public:
    void ModifyUnreachableTargetDistance(Actor* apTarget, const BGSWorldLocation& arLocation,
                                         float afDistance, bool abAdd);
};

class CombatTargetLocation : public NiRefObject
{
};

class CombatTargetLocationSearch : public NiRefObject
{
public:
    std::aligned_storage<0x50, 8>::type SearchData;          // +0x010
    float fMaxDistance;                                      // +0x060
};

class CombatTargetLocationSearchResult : public NiRefObject
{
public:
    bool GetResult(NiPointer<CombatTargetLocation>& arspLocation);
};

class CombatChargingSearchData : public NiRefObject
{
};

class CombatDisableAimController : public NiRefObject
{
public:
    std::aligned_storage<0x18, 8>::type ControllerData;      // +0x010
    unsigned int uiAimMode;                                  // +0x028
    unsigned int uiAimModeGoal;                              // +0x02c
};

// src: PC_PDB_2019 0x1411d8f80
class BSPathingRequest;

class CombatPath : public NiRefObject
{
public:
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;
    virtual bool GetPathDistance(float& arfDistance) const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arLocation) const;
    virtual void Update();
    virtual void Unk_006();
    virtual void Unk_007();
    virtual void Unk_008();
    virtual void Unk_009();
    virtual void Unk_010();
    virtual void Unk_011();
    virtual void Unk_012();
    virtual void Unk_013();
    virtual void Unk_014();
    virtual void Unk_015();
    virtual void Unk_016();
    virtual const BSPathingRequest* QPathingRequest() const;

    unsigned int uiRequestID;                                // +0x010
    unsigned int eState;                                     // +0x014
    unsigned int eSearchState;                               // +0x018
};

class BSPathingLocation
{
public:
    NiPoint3 Point;
    unsigned int uiFlags;
    unsigned long long uiTarget;
};

class BSPathingRequest
{
public:
    std::aligned_storage<0x58, 8>::type RequestData;         // +0x000
    BSPathingLocation kDestination;                          // +0x058
};

class CombatActorContext
{
public:
    std::aligned_storage<0x48, 8>::type ContextData;         // +0x000
    CombatState* pCombatState;                               // +0x048
    std::aligned_storage<0x18, 8>::type ContextData050;      // +0x050
    ActorHandle hAttacker;                                   // +0x068
    ActorHandle hTarget;                                     // +0x06c
    std::aligned_storage<0x108, 8>::type ContextData070;     // +0x070
    Actor* pCachedAttacker;                                  // +0x178
    Actor* pCachedTarget;                                    // +0x180
};

class CombatBehaviorContextData
{
public:
    std::aligned_storage<0x68, 8>::type BehaviorData;        // +0x000
    CombatActorContext* pActorContext;                       // +0x068
};

// One context on the behaviour thread's context stack: where the context's data sits in the
// thread's context buffer.
class CombatBehaviorContextEntry
{
public:
    unsigned long long uiContextType;                        // +0x000
    unsigned int uiContextOffset;                            // +0x008
    unsigned int uiContextSize;                              // +0x00c
};

class CombatBehaviorContextStack
{
public:
    char* pBuffer;                                           // +0x000
    unsigned long long uiBufferSize;                         // +0x008
    unsigned int uiCapacityAndLocal;                         // +0x010 (bit 31: entries are local)
    unsigned int uiEntryCount;                               // +0x014
    CombatBehaviorContextEntry* pEntries;                    // +0x018 (the local entries, when
                                                             //         bit 31 of the capacity is set)
};

// src: PC_PDB_2019 0x1410c7be0
class CombatBehaviorThread
{
public:
    void SetFailed(bool abFailed);
    void Ascend();

    std::aligned_storage<0x128, 8>::type ThreadData;         // +0x000
    CombatBehaviorContextStack* pContextStack;               // +0x128
    unsigned long long uiContextIndex;                       // +0x130
    std::aligned_storage<0x20, 8>::type ThreadData138;       // +0x138
    CombatBehaviorContextData* pContextData;                 // +0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// The null actor handle, the sideswipe switch, the path failure allowance, the current AI time
// and the time in close proximity a sideswipe needs.
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
extern bool bCombatChargingAimPowerAttacks_uValue_str;
extern const unsigned int uiCombatChargingRepathThresholdFail_uValue_str;
extern const float AITimer_fTimer;
extern const float fCombatChargingSideswipeRelentTime_uValue_str;

class CombatTrackTargetAimController;
class CombatActorHitEvent;
class CombatMeleeAttackEvent;
class CombatNonSupportContactEvent;
class CombatBehaviorAction;

template <class TContext>
class CombatBehaviorContext
{
};

template <class TSink, class TEvent>
class CombatBehaviorEventSink
{
};

class AITimeStamp
{
public:
    float fTime;
};

// src: PC_PDB_2019 CombatBehaviorContextCloseMovement  (game/ai/combat/combatbehaviorclosemovement.h)
class CombatBehaviorContextCloseMovement : public CombatBehaviorContext<CombatBehaviorContextCloseMovement>
{
public:
    NiPointer<CombatTrackTargetAimController> spAimController;      // +0x000
    NiPointer<CombatTargetLocation> spTargetLocation;               // +0x008
};

class CombatProblematicTargets
{
public:
    unsigned long long Targets000;
    unsigned long long Targets008;
    unsigned long long Targets010;
};

// src: PC_PDB_2019 CombatBehaviorContextChargingMovement
// (game/ai/combat/combatbehaviorchargingmovement.h)
class CombatBehaviorContextChargingMovement :
    public CombatBehaviorContextCloseMovement,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatActorHitEvent>,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatMeleeAttackEvent>
{
public:
    bool QCanSideswipe() const;
    bool CheckMoveTarget() const;

    NiPointer<CombatTargetLocation> spChargeTargetLocation;         // +0x018
    ActorHandle hMoveTarget;                                        // +0x020
    NiPointer<Actor> spPriorityTarget;                              // +0x028
    AITimeStamp AllowFlipDynamicObject;                             // +0x030
    AITimeStamp AllowRecheckNearDynamicObject;                      // +0x034
    AITimeStamp AllowAOEAttack;                                     // +0x038
    AITimeStamp AllowSideswipe;                                     // +0x03c
    AITimeStamp AllowChargeRoar;                                    // +0x040
    AITimeStamp AllowDisengage;                                     // +0x044
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDynamicObjectThatTargetIsNear;
    float fTimeInCloseProximityToTarget;                            // +0x04c
    float fTimeNearTargetWithoutHitting;                            // +0x050
    bool bKeepTryingToFlipThrow;                                    // +0x054
    CombatProblematicTargets ProblematicFlipThrowTargets;           // +0x058
};

// An actor named by the context: its cached pointer, and the handle to resolve when there is none.
struct CombatActorRef
{
    CombatActorRef(Actor* apActor, const ActorHandle& arhContext)
        : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : arhContext)
    {
    }

    Actor* pActor;
    ActorHandle hActor;
};

// An actor held for the length of a behaviour step: the smart pointer that keeps a resolved actor
// alive, and the pointer to use (the resolved one, or the context's cached one).
struct CombatActorPtr
{
    NiPointer<Actor> spActor;
    Actor* pActor;
};

class CombatBehaviorAccessors
{
public:
    static ActorHandle GetAttackerHandle()
    {
        return CombatBehaviorController_pCurrentThread->pContextData->pActorContext->hAttacker;
    }
    static Actor* GetCachedAttacker()
    {
        return CombatBehaviorController_pCurrentThread->pContextData->pActorContext->pCachedAttacker;
    }
    static CombatState* GetCombatState()
    {
        return CombatBehaviorController_pCurrentThread->pContextData->pActorContext->pCombatState;
    }

    __forceinline static Actor* GetAttacker(CombatActorPtr& arAttacker)
    {
        const ActorHandle hContext = GetAttackerHandle();
        const CombatActorRef kRef(GetCachedAttacker(), hContext);
        Actor* pAcquired = 0;
        arAttacker.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(kRef.hActor, arAttacker.spActor);
            pAcquired = arAttacker.spActor.m_pObject;
            arAttacker.pActor = pAcquired;
        }
        else
        {
            arAttacker.pActor = kRef.pActor;
        }
        return pAcquired;
    }

    // The context of the behaviour node the thread is running, in the thread's context buffer.
    __forceinline static CombatBehaviorContextChargingMovement* GetCurrentContext()
    {
        CombatBehaviorThread* const pThread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorContextStack* const pStack = pThread->pContextStack;
        const unsigned long long uiContext = pThread->uiContextIndex;
        const CombatBehaviorContextEntry* const pEntries =
            (pStack->uiCapacityAndLocal & 0x80000000) != 0
                ? reinterpret_cast<const CombatBehaviorContextEntry*>(&pStack->pEntries)
                : pStack->pEntries;
        return reinterpret_cast<CombatBehaviorContextChargingMovement*>(
            pStack->pBuffer +
            pEntries[static_cast<unsigned int>(uiContext)].uiContextOffset);
    }
};

template <class TContext, class TAction>
class CombatBehaviorContextChild
{
public:
    TContext* GetContext() const;
};

template <class TContext>
class CombatBehaviorContextAction :
    public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

// src: PC_PDB_2019 CombatBehaviorSideswipe  (game/ai/combat/combatbehaviorchargingmovement.h)
class CombatBehaviorSideswipe :
    public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>,
    public CombatBehaviorEventSink<CombatBehaviorSideswipe, const CombatNonSupportContactEvent>
{
public:
    void Update();
    void Enter();

    NiPointer<CombatPath> spPath;                                               // +0x008
    NiPointer<CombatDisableAimController> spAimController;                      // +0x010
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;               // +0x018
    NiPointer<CombatTargetLocationSearchResult> spTargetLocationSearchResult;   // +0x020
    NiPointer<CombatChargingSearchData> spSearchData;                           // +0x028
    unsigned int uiConsecutiveSideswipePathFailures;                            // +0x030
};

// src: PC_PDB_2019 0x140848d90
void CombatBehaviorSideswipe::Update()
{
    spPath->Update();

    if (bCombatChargingAimPowerAttacks_uValue_str && spAimController.m_pObject)
    {
        bool bPowerAttack = false;
        CombatActorPtr spattacker;
        Actor* const pAcquiredAttacker = CombatBehaviorAccessors::GetAttacker(spattacker);

        if (spattacker.pActor)
        {
            const unsigned int eAttackState = spattacker.pActor->eAttackState;
            if (eAttackState != 0 && eAttackState != 4)
            {
                const NiPointer<BGSAttackData>& spAttackData =
                    spattacker.pActor->GetCurrentAttackData();
                bPowerAttack = spAttackData.m_pObject != 0 &&
                               spAttackData.m_pObject->QSideswipeAttack();
            }
        }

        CombatDisableAimController* const pAimController = spAimController.m_pObject;
        const unsigned int uiAimMode = bPowerAttack ? 2 : 6;
        pAimController->uiAimMode = uiAimMode;
        pAimController->uiAimModeGoal = uiAimMode;

        if (pAcquiredAttacker)
            pAcquiredAttacker->DecRefCount();
    }

    NiPointerHolder<CombatTargetLocation> sptargetLocation;
    sptargetLocation.m_pObject = 0;

    const CombatPath* const pPath = spPath.m_pObject;
    if (pPath->eSearchState == 1 || pPath->eSearchState == 7)
    {
        const unsigned int uiState = pPath->eState;
        if (uiState != 1 && uiState != 3 && uiState != 7 && uiState != 9)
        {
            if (spTargetLocationSearchResult->GetResult(sptargetLocation))
            {
                CombatTargetLocation* const pTargetLocation = sptargetLocation.m_pObject;
                CombatBehaviorAccessors::GetCurrentContext()->spChargeTargetLocation =
                    pTargetLocation;
            }
        }
    }

    if (!CombatBehaviorAccessors::GetCurrentContext()->QCanSideswipe())
    {
        CombatBehaviorThread* const pThread = CombatBehaviorController_pCurrentThread;
        pThread->SetFailed(true);
        pThread->Ascend();
    }
    else if (spPath->eState == 6)
    {
        if (++uiConsecutiveSideswipePathFailures <= uiCombatChargingRepathThresholdFail_uValue_str)
        {
            CombatBehaviorContextChargingMovement* const pContext = GetContext();
            if (pContext->AllowSideswipe.fTime - AITimer_fTimer <= 0.0f && pContext->QCanSideswipe())
            {
                Enter();
                return;
            }
        }

        spSearchData = 0;
        const BGSWorldLocation kDestination(spPath->QPathingRequest()->kDestination);
        CombatBehaviorAccessors::GetCombatState()->ModifyUnreachableTargetDistance(
            0, kDestination, spTargetLocationSearch->fMaxDistance, true);
        CombatBehaviorThread* const pThread = CombatBehaviorController_pCurrentThread;
        pThread->SetFailed(true);
        pThread->Ascend();
    }
    else
    {
        const CombatPath* __restrict pFailedPath = spPath.m_pObject;
        if (pFailedPath->eState - 1 <= 3 && GetContext()->CheckMoveTarget() &&
            fCombatChargingSideswipeRelentTime_uValue_str > GetContext()->fTimeInCloseProximityToTarget)
        {
            if (spPath->eState == 2)
                uiConsecutiveSideswipePathFailures = 0;
            return;
        }

        spSearchData = 0;
        CombatBehaviorController_pCurrentThread->Ascend();
    }
}
}   // namespace ns_CombatBehaviorSideswipe_Update

// @f4 0x14087f790
namespace ns_CombatSharedPathT_CombatCoveredPath_UpdatePartner {
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The static lookup receives the mutable handle and output pointer by reference.
// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

class CombatActorPtr {
public:
  NiPointer<Actor> spHeld;
  Actor *pActor;
  explicit CombatActorPtr(ActorHandle hActor) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(hActor, spHeld);
    pActor = spHeld;
  }
};

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
extern float AITimer_fTimer;
template <class T> class CombatFlagsT {
public:
  T iFlags;
};
class BSPathingRequest {
public:
  // The release passes the delete flag to the first virtual slot.
  virtual void *DestroyInPlace(unsigned);
  long uiRefCount;
};
class BSPathingSolution;
extern void BSPathingSolution_dtor(BSPathingSolution *);
// The location copy and both destructor calls are out of line.
extern void BSPathingLocation_ctor_BSPathingLocation(BSPathingLocation *self, const BSPathingLocation &other);
extern void BSPathingLocation_dtor(BSPathingLocation *self);
struct BSPathingNode {
  BSPathingLocation Location;
  void *spActionAtNode;
  NiPoint3 Tangent;
};
class BSPathingSolution {
public:
  long uiRefCount;
  char pathState[0x90 - 4];
  BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
  void Destroy() {
    BSPathingSolution_dtor(this);
    MemoryManager::Instance().Deallocate(this, false);
  }
  const NiPoint3 *firstLocation() const {
    if (!CurrentPathingNodes.size)
      return nullptr;
    return &static_cast<const BSPathingNode *>(CurrentPathingNodes.data)->Location.Location;
  }
};
template <> class BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> {
public:
  BSPathingSolution *ptr;
  BSTSmartPointer(BSPathingSolution *p = 0) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->uiRefCount);
  }
  ~BSTSmartPointer() {
    BSPathingSolution *p = ptr;
    if (p && !_InterlockedDecrement(&p->uiRefCount))
      p->Destroy();
  }
};
template <> class BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> {
public:
  BSPathingRequest *ptr;
  BSTSmartPointer(BSPathingRequest *p) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->uiRefCount);
  }
  ~BSTSmartPointer() {
    BSPathingRequest *p = ptr;
    if (p && !_InterlockedDecrement(&p->uiRefCount))
      p->DestroyInPlace(1);
  }
};
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> SolutionPtr;
typedef BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> RequestPtr;
class CombatPathingSolution {
public:
  SolutionPtr spPath;
  float fPosition;
  CombatPathingSolution(BSPathingSolution *p) : spPath(p), fPosition(0) {}
};
class CombatPathingData {
public:
  char movementState[0xc0];
  float fSpeed;
  float GetSpeed() const { return fSpeed; }
  void SetSpeed(float f) { fSpeed = f; }
};
class CombatPathController;
class CombatPath : public NiRefObject {
public:
  virtual unsigned GetObjectType() const;
  virtual void SaveGame(class BGSSaveGameBuffer *) const;
  virtual void LoadGame(class BGSLoadGameBuffer *);
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void pathSlot8();
  virtual bool GetPathDestination(BSPathingLocation &) const;
  virtual bool GetPathDistance(float &) const;
  virtual bool CheckFinalPathSegment() const;
  virtual bool CalculatePathLocation(float, NiPoint3 &) const;
  virtual void pathSlot13();
  virtual void pathSlot14();
  virtual void SetAccelerationDecelerationMult(float, float);
  virtual void pathSlot16();
  virtual CombatPathingData *GetPathingData();
  virtual BSPathingRequest *GetPathingRequest();
  void Repath();
  enum STATE { RUNNING = 2 };
  ActorHandle hActor;
  STATE eState, eLastState;
  int eSpeed;
  AITimer RetryTimer, WaitTimer;
  CombatPathController *spPathController;
  CombatFlagsT<int> Flags;
};

class CombatPathManager {
public:
  bool GetPath(const CombatPath *, SolutionPtr &);
  bool SetPath(const CombatPath *, const RequestPtr &, const SolutionPtr &);
};
extern CombatPathManager *BSTSingletonSDMBase_pinstanceS_112;
class Pathing;
// The member call passes the destination after this and returns it for the copy constructor.
extern BSPathingLocation *Pathing_MakePathingLocation_Actor(Pathing *self, BSPathingLocation *result, const Actor *actor);
extern Pathing *BSTSingletonSDMBase_pinstanceS_3;
class CombatPathUtilities {
public:
  static float CalculateFollowDistance(const Actor &, const Actor &, float);
  static bool CheckLocationNearPath(const CombatPathingSolution &, BSPathingLocation &, float,
                                    NiPoint3 &);
};
class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *, const TESObjectREFR *);
};
// An empty solution passes null in the position argument, so the reference is shown as a pointer.
extern float CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3(const TESObjectREFR *, const NiPoint3 *);
extern SettingT<GameSettingCollection> fCombatSharedPathStartPartnerDistance;
extern SettingT<GameSettingCollection> fCombatSharedPathStartPartnerPathDistance;
extern SettingT<GameSettingCollection> fCombatSharedPathUpdatePartnerTime;
class CombatMovementRequest {
public:
  char header[8];
  unsigned count;
  unsigned priority;
  int flags;
  unsigned Type() const { return (flags >> 29) & 7; }
};
template <class T> static inline void clear(BSTArray<T, BSTArrayHeapAllocator> &array) {
  if (array.data) {
    array.Deallocate();
    array.size = 0;
  }
}
class CombatCoveredPath : public CombatPath {
  char coverState[0x38];

protected:
  void Repath();
};
template <class Base> class CombatSharedPathT : public Base {
  SolutionPtr spPath;
  NiPointer<CombatPath> spMeetPartnerPath, spPartnerPath, spPartnerFollowPath;
  NiPointer<CombatMovementRequest> spMovementRequest;
  BSTArray<ActorHandle, BSTArrayHeapAllocator> PartnerArray;
  typename Base::STATE eInternalState;
  CombatFlagsT<int> InternalFlags;
  AITimer UpdateTimer;
  float fPathLength, fFollowPathLength;
  const ActorHandle &GetPartner() const {
    return PartnerArray.size ? *static_cast<const ActorHandle *>(PartnerArray.data) : BSUntypedPointerHandle_21_5_hNull;
  }

protected:
  bool StartQueuedPath();
  void UpdatePartner();
  void BeginPath();
  void ClearCurrentPartner();
};

struct CheckDistanceProxy {
  float fDistanceSquared, fOffsetDistance;
  CheckDistanceProxy(float distance, float offset)
      : fDistanceSquared(distance), fOffsetDistance(offset) {}
  bool operator<(float range) const {
    range += fOffsetDistance;
    return fDistanceSquared < range * range;
  }
};

static inline CheckDistanceProxy CheckDistance(const Actor *actor, const Actor *target, float offset) {
  return CheckDistanceProxy(CombatUtilities::CalculateDistanceSquared(actor, target), offset);
}
static inline CheckDistanceProxy CheckDistance(const Actor *actor, const NiPoint3 *location, float offset) {
  return CheckDistanceProxy(CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3(actor, location), offset);
}
static inline bool IsNearPath(const CombatPathingSolution &path, const Actor *actor, float follow,
                              float extra) {
  BSPathingLocation original, copy;
  BSPathingLocation_ctor_BSPathingLocation(&copy, *Pathing_MakePathingLocation_Actor(BSTSingletonSDMBase_pinstanceS_3, &original, actor));
  NiPoint3 closest;
  bool near = CombatPathUtilities::CheckLocationNearPath(path, copy, follow + extra, closest);
  BSPathingLocation_dtor(&copy);
  BSPathingLocation_dtor(&original);
  return near;
}
template <>
// src: PC_PDB_2019 0x14087f790
void CombatSharedPathT<CombatCoveredPath>::UpdatePartner() {
  CombatActorPtr spactor(hActor);
  CombatActorPtr sppartner(GetPartner());
  if (!spactor.pActor || !sppartner.pActor || spMovementRequest->Type() == 3 ||
      spMovementRequest->count < 2) {
    ClearCurrentPartner();
    clear(PartnerArray);
    BeginPath();
  } else if (spMovementRequest->Type() == 1 &&
             AITimer_fTimer - UpdateTimer.fStartTime >= UpdateTimer.fTargetTime) {
    float follow = CombatPathUtilities::CalculateFollowDistance(*sppartner.pActor, *spactor.pActor, 0);
    bool near = CheckDistance(sppartner.pActor, spactor.pActor,
                              fCombatSharedPathStartPartnerDistance.Float()) < follow ||
                CheckDistance(sppartner.pActor, spPath.ptr->firstLocation(),
                              fCombatSharedPathStartPartnerDistance.Float()) < follow;
    if (!near) {
      CombatPathingSolution path(spPath.ptr);
      near =
          IsNearPath(path, sppartner.pActor, follow, fCombatSharedPathStartPartnerPathDistance.Float());
    }
    if (near) {
      SolutionPtr sppartnerPath;
      if (spPartnerPath && BSTSingletonSDMBase_pinstanceS_112->GetPath(spPartnerPath, sppartnerPath)) {
        BSTSingletonSDMBase_pinstanceS_112->SetPath(this, GetPathingRequest(), sppartnerPath);
        GetPathingData()->SetSpeed(spPartnerPath->GetPathingData()->GetSpeed());
      }
      if (!StartQueuedPath())
        Repath();
    }
    const float interval = fCombatSharedPathUpdatePartnerTime.Float();
    UpdateTimer.fStartTime = AITimer_fTimer;
    UpdateTimer.fTargetTime = interval;
  }
}
}   // namespace ns_CombatSharedPathT_CombatCoveredPath_UpdatePartner

// @f4 0x14087fb60
namespace ns_CombatSharedPathT_CombatPath_UpdatePartner {
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The static lookup receives the mutable handle and output pointer by reference.
// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

class CombatActorPtr {
public:
  NiPointer<Actor> spHeld;
  Actor *pActor;
  explicit CombatActorPtr(ActorHandle hActor) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(hActor, spHeld);
    pActor = spHeld;
  }
};

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
extern float AITimer_fTimer;
template <class T> class CombatFlagsT {
public:
  T iFlags;
};
class BSPathingRequest {
public:
  virtual void *DestroyInPlace(unsigned);
  long uiRefCount;
};
class BSPathingSolution;
// Release destroys the solution before freeing its storage.
extern void BSPathingSolution_dtor(BSPathingSolution *);
// The location copy and both releases call out of line.
extern void BSPathingLocation_ctor_BSPathingLocation(BSPathingLocation *, const BSPathingLocation &);
extern void BSPathingLocation_dtor(BSPathingLocation *);
struct ScopedLocation {
  BSPathingLocation location;
  ScopedLocation() {}
  ScopedLocation(const ScopedLocation &src) {
    BSPathingLocation_ctor_BSPathingLocation(&location, src.location);
  }
  ~ScopedLocation() { BSPathingLocation_dtor(&location); }
};
struct BSPathingNode {
  BSPathingLocation Location;
  void *spActionAtNode;
  NiPoint3 Tangent;
};
class BSPathingSolution {
public:
  long uiRefCount;
  char pathState[0x90 - 4];
  BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
  void Destroy() {
    BSPathingSolution_dtor(this);
    MemoryManager::Instance().Deallocate(this, false);
  }
  const BSPathingNode *first() const {
    return !CurrentPathingNodes.size
               ? 0
               : static_cast<const BSPathingNode *>(CurrentPathingNodes.data);
  }
};
template <class T,
          template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;
template <> class BSTSmartPointer<BSPathingSolution> {
public:
  BSPathingSolution *ptr;
  BSTSmartPointer(BSPathingSolution *p = 0) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->uiRefCount);
  }
  ~BSTSmartPointer() {
    BSPathingSolution *p = ptr;
    if (p && !_InterlockedDecrement(&p->uiRefCount))
      p->Destroy();
  }
};
template <> class BSTSmartPointer<BSPathingRequest> {
public:
  BSPathingRequest *ptr;
  BSTSmartPointer(BSPathingRequest *p) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->uiRefCount);
  }
  ~BSTSmartPointer() {
    BSPathingRequest *p = ptr;
    if (p && !_InterlockedDecrement(&p->uiRefCount))
      p->DestroyInPlace(1);
  }
};
typedef BSTSmartPointer<BSPathingSolution> SolutionPtr;
typedef BSTSmartPointer<BSPathingRequest> RequestPtr;
class CombatPathingSolution {
public:
  SolutionPtr spPath;
  float fPosition;
  CombatPathingSolution(BSPathingSolution *p) : spPath(p), fPosition(0) {}
};
class CombatPathingData {
public:
  char movementState[0xc0];
  float fSpeed;
  float GetSpeed() const { return fSpeed; }
  void SetSpeed(float f) { fSpeed = f; }
};
class CombatPathController;
class CombatPath : public NiRefObject {
public:
  virtual unsigned GetObjectType() const;
  virtual void SaveGame(class BGSSaveGameBuffer *) const;
  virtual void LoadGame(class BGSLoadGameBuffer *);
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  // Unused virtual slots keep the two path queries at their original indices.
  virtual void pathSlot8();
  virtual bool GetPathDestination(BSPathingLocation &) const;
  virtual bool GetPathDistance(float &) const;
  virtual bool CheckFinalPathSegment() const;
  virtual bool CalculatePathLocation(float, NiPoint3 &) const;
  virtual void pathSlot13();
  virtual void pathSlot14();
  virtual void SetAccelerationDecelerationMult(float, float);
  virtual void pathSlot16();
  virtual CombatPathingData *GetPathingData();
  virtual BSPathingRequest *GetPathingRequest();
  void Repath();
  enum STATE { RUNNING = 2 };
  ActorHandle hActor;
  STATE eState, eLastState;
  int eSpeed;
  AITimer RetryTimer, WaitTimer;
  CombatPathController *spPathController;
  CombatFlagsT<int> Flags;
};

class CombatPathManager {
public:
  bool GetPath(const CombatPath *, SolutionPtr &);
  bool SetPath(const CombatPath *, const RequestPtr &, const SolutionPtr &);
};
extern CombatPathManager *BSTSingletonSDMBase_pinstanceS_112;
class Pathing;
// The factory receives its return buffer after this and the caller releases the
// result.
extern ScopedLocation *Pathing_MakePathingLocation_Actor(Pathing *, ScopedLocation *,
                                     const Actor *);
extern Pathing *BSTSingletonSDMBase_pinstanceS_3;
class CombatPathUtilities {
public:
  static float CalculateFollowDistance(const Actor &, const Actor &, float);
  static bool CheckLocationNearPath(const CombatPathingSolution &,
                                    BSPathingLocation &, float, NiPoint3 &);
};
class CombatUtilities {
public:
  struct CheckDistanceProxy {
    float fDistanceSquared, fOffsetDistance;
    CheckDistanceProxy(float distance, float offset)
        : fDistanceSquared(distance), fOffsetDistance(offset) {}
    bool operator<(float range) const {
      range += fOffsetDistance;
      return fDistanceSquared < range * range;
    }
  };
  template <class T>
  static CheckDistanceProxy CheckDistance(const Actor *actor, const T &target,
                                          float offset) {
    return CheckDistanceProxy(CalculateDistanceSquared(actor, target), offset);
  }
  static float CalculateDistanceSquared(const TESObjectREFR *,
                                        const TESObjectREFR *);
  static float CalculateDistanceSquared(const TESObjectREFR *,
                                        const NiPoint3 &);
};
extern const float fCombatSharedPathStartPartnerDistance_uValue_str, fCombatSharedPathStartPartnerPathDistance_uValue_str, fCombatSharedPathUpdatePartnerTime_uValue_str;
static inline float PartnerOffset() { return fCombatSharedPathStartPartnerDistance_uValue_str; }
class CombatMovementRequest {
public:
  char header[8];
  unsigned count;
  unsigned priority;
  int flags;
  unsigned Type() const { return (flags >> 29) & 7; }
};
template <class Base> class CombatSharedPathT : public Base {
  SolutionPtr spPath;
  NiPointer<CombatPath> spMeetPartnerPath, spPartnerPath, spPartnerFollowPath;
  NiPointer<CombatMovementRequest> spMovementRequest;
  BSTArray<ActorHandle, BSTArrayHeapAllocator> PartnerArray;
  typename Base::STATE eInternalState;
  CombatFlagsT<int> InternalFlags;
  AITimer UpdateTimer;
  float fPathLength, fFollowPathLength;
  const ActorHandle &GetPartner() const {
    return PartnerArray.size
               ? *static_cast<const ActorHandle *>(PartnerArray.data)
               : BSUntypedPointerHandle_21_5_hNull;
  }

protected:
  bool StartQueuedPath();
  void UpdatePartner();
  void BeginPath();
  void ClearCurrentPartner();
};

static inline void
ClearPartners(BSTArray<ActorHandle, BSTArrayHeapAllocator> &partners) {
  if (partners.data) {
    partners.Deallocate();
    partners.size = 0;
  }
}
static inline bool IsNearPath(const CombatPathingSolution &path,
                              const ScopedLocation &loc, float follow,
                              float extra) {
  ScopedLocation copy(loc);
  NiPoint3 closest;
  return CombatPathUtilities::CheckLocationNearPath(path, copy.location,
                                                    follow + extra, closest);
}
// src: PC_PDB_2019 0x14087fb60
template <> void CombatSharedPathT<CombatPath>::UpdatePartner() {
  CombatActorPtr spactor(hActor);
  CombatActorPtr sppartner(GetPartner());
  if (!spactor.pActor || !sppartner.pActor ||
      spMovementRequest->Type() == 3 ||
      spMovementRequest->count < 2) {
    ClearCurrentPartner();
    ClearPartners(PartnerArray);
    BeginPath();
  } else if (spMovementRequest->Type() == 1 &&
             AITimer_fTimer - UpdateTimer.fStartTime >=
                 UpdateTimer.fTargetTime) {
    float follow = CombatPathUtilities::CalculateFollowDistance(
        *sppartner.pActor, *spactor.pActor, 0);
    bool near = CombatUtilities::CheckDistance(sppartner.pActor, spactor.pActor,
                                               PartnerOffset()) < follow ||
                CombatUtilities::CheckDistance(
                    sppartner.pActor, spPath.ptr->first()->Location.Location,
                    PartnerOffset()) < follow;
    if (!near) {
      CombatPathingSolution path(spPath.ptr);
      ScopedLocation partnerLocation;
      near = IsNearPath(
          path,
          *Pathing_MakePathingLocation_Actor(BSTSingletonSDMBase_pinstanceS_3, &partnerLocation, sppartner.pActor),
          follow, fCombatSharedPathStartPartnerPathDistance_uValue_str);
    }
    if (near) {
      SolutionPtr sppartnerPath;
      if (spPartnerPath &&
          BSTSingletonSDMBase_pinstanceS_112->GetPath(spPartnerPath, sppartnerPath)) {
        BSTSingletonSDMBase_pinstanceS_112->SetPath(this, GetPathingRequest(), sppartnerPath);
        GetPathingData()->SetSpeed(
            spPartnerPath->GetPathingData()->GetSpeed());
      }
      if (!StartQueuedPath())
        Repath();
    }
    float interval = fCombatSharedPathUpdatePartnerTime_uValue_str;
    UpdateTimer.fStartTime = AITimer_fTimer;
    UpdateTimer.fTargetTime = interval;
  }
}
}   // namespace ns_CombatSharedPathT_CombatPath_UpdatePartner
