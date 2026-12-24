// Functions of game/ai/combat/CombatBehaviorFlight in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimeStamp.h"
#include "AITimer.h"
#include "Actor.h"
#include "BSPathingLocation.h"
#include "BSPointerHandle.h"
#include "BSScrapArray.h"
#include "NiPoint3A.h"
#include "NiPointer.h"
#include <float.h>

// @f4 0x14114f7a0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorHover_Update {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

struct CombatPathFlag {
    __int64 iFlags;
    CombatPathFlag(__int64 f) : iFlags(f) {}
};
template <class T> class CombatFlagsT {
  public:
    T flags;
    template <class F> CombatFlagsT(const F &f) : flags(f.iFlags) {}
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The static lookup takes the handle and the output pointer by reference.
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
    const unsigned iBits = aHandle.iBits;
    if (iBits) {
        const unsigned iIndex = iBits & 0x1fffff;
        const unsigned iAge = iBits & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<Actor *>(entry.pObject);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

extern float AITimer_fTimer;
static inline void StartTimer(AITimer &timer, float duration) {
    timer.fStartTime = AITimer_fTimer;
    timer.fTargetTime = duration;
}
static inline float Elapsed(const AITimer &timer) { return AITimer_fTimer - timer.fStartTime; }
static inline float Elapsed(const AITimeStamp &stamp) { return AITimer_fTimer - stamp.fTimeStamp; }
class CombatController {
  public:
    char behaviorState[0x48];
    struct State {
        char targetState[0x48];
        AITimeStamp fTargetLastSeenTimeStamp;
        AITimeStamp LastSeen() const { return fTargetLastSeenTimeStamp; }
    };
    State *pCombatState;
    struct Style {
        char combatParameters[0x1b4];
        float minHoverRange, maxHoverRange;
    };
    Style *pCombatStyle;
    char steering[0x10];
    ActorHandle hAttacker, hTarget;
    char actorState[0x108];
    Actor *spCachedAttacker, *spCachedTarget;
};

class CombatBehaviorController {
  public:
    char state[0x68];
    CombatController *pCombatController;
};
class CombatBehaviorThread {
  public:
    char stackAndExecutionState[0x158];
    CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
// Each lookup reads a separate copy of the controller handle.
struct ActorHandleCopy : ActorHandle {
    ActorHandleCopy(const ActorHandle &h) { iBits = h.iBits; }
    ActorHandleCopy(const ActorHandleCopy &h) { iBits = h.iBits; }
};
struct ActorSource {
    Actor *direct;
    ActorHandleCopy handle;
    ActorSource(Actor *a, const ActorHandle &h) : direct(a), handle(a ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
    NiPointer<Actor> held;
    Actor *actor;
    ActorRef(const ActorSource &source) {
        if (source.handle.iBits) {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
            actor = held;
        } else
            actor = source.direct;
    }
};

extern NiPoint3 NiPoint3_ZERO_2;
extern float fCombatAnticipateTime_uValue_str, fCombatHoverOptimalRangeBufferDistance_uValue_str, fCombatHoverHeightMax_uValue_str, fCombatHoverHeightMin_uValue_str;
extern unsigned iCombatHoverLocationCheckCount_uValue_str;
class TESWorldSpace;
extern TESWorldSpace *TESObjectREFR_GetWorldSpace(const TESObjectREFR *);
extern float Actor_GetFlightRadius(const Actor *);
extern void CombatUtilities_CalculateAnticipatedLocation(TESObjectREFR *, float, NiPoint3 &);
extern float BSRandom_Float(float, float);
extern bool CombatController_CheckAim_NiPoint3(const CombatController *, const NiPoint3 &);

extern BSPathingLocation &BSPathingLocation_operator_assign(BSPathingLocation *, const BSPathingLocation &);
// The temporary location releases its cell immediately after assignment.
extern void BSPathingLocation_dtor(BSPathingLocation *);
class Pathing;
// The member returns the caller's location buffer, which goes straight to assignment.
extern BSPathingLocation &Pathing_MakePathingLocation_Actor(Pathing *, BSPathingLocation *, const Actor *);
extern Pathing *BSTSingletonSDMBase_pinstanceS_3;

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
  public:
    ~BSScrapArray() {
        T *p = static_cast<T *>(data);
        if (p) {
            unsigned n = size;
            for (unsigned i = 0; i < n; ++i)
                p[i].~T();
            Deallocate();
            size = 0;
        }
    }
    T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};
// The last argument receives the flight positions that the shuffle consumes.
extern void TESWorldSpace_FindQualifyingFlightMaxHeightLocationsFromPoint(const TESWorldSpace *, const NiPoint3 &, float, float, float, float,
                          BSScrapArray<NiPoint3> &);
class CombatPath : public NiRefObject {
  public:
    virtual unsigned GetObjectType() const;
    virtual void SaveGame(class BGSSaveGameBuffer *) const;
    virtual void LoadGame(class BGSLoadGameBuffer *);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    unsigned hActor, eState;
    bool Failed() const { return eState == 6; }
    bool Active() const { return eState >= 1 && eState <= 4; }
};

class PathingRequest {
  public:
    virtual ~PathingRequest();
    void *pathingData;
    BSPathingLocation start;
    char requestState[0x140 - 0x40];
    void SetStart(const BSPathingLocation &loc) {
        unsigned char saved = start.uiClientData;
        BSPathingLocation_operator_assign(&start, loc);
        start.uiClientData = saved;
    }
};
class PathingRequestFly : public PathingRequest {
    unsigned hRef;
    const void *pIdle;
    float fIdleTargetSpeed, fHeightOffsetMin, fHeightOffsetMax;
    bool bUseHeightOffset;

  public:
    PathingRequestFly();
};
extern void CombatBehaviorThread_SetFailed(CombatBehaviorThread *, bool);
extern void CombatBehaviorThread_Ascend_void(CombatBehaviorThread *);
extern float CombatAIFormulas_CalcHoverTime(Actor *);
extern float CombatAIFormulas_CalcHoverStrafeTime(Actor *);
extern bool Actor_RequestStopHover(Actor *);
// The shuffle call receives the address of the local point array.
extern void Shuffle_NiPoint3_BSScrapArrayAllocator(BSScrapArray<NiPoint3> *);
extern float CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3(const TESObjectREFR *, const NiPoint3 &);
extern bool PathBuilderFlight_ValidateVector(const PathingRequestFly &, const NiPoint3 &, const NiPoint3 &, float);
extern CombatPath *CombatPathUtilities_CreateStraightPath(Actor *, const NiPoint3 &, float, CombatFlagsT<__int64>);
// The path factory result goes straight to this folded pointer assignment.
extern NiPointer<CombatPath> &NiPointer_CombatPath_operator_assign_CombatPath(NiPointer<CombatPath> *, CombatPath *);
extern float fCombatHoverLOSLostTimeLimit_uValue_str, fCombatHoverStrafeMinHoverTime_uValue_str, fCombatHoverStrafeDistanceMin_uValue_str;
static inline bool Started(const AITimer &t) { return t.fTargetTime > -FLT_MAX; }
static inline bool Expired(const AITimer &t) { return Elapsed(t) >= t.fTargetTime; }

class CombatBehaviorHover {
  public:
    NiPointer<CombatPath> spPath;
    NiPointer<class CombatTrackTargetAimController> spAimController;
    AITimer HoverTimer, StrafeTimer;
    void Update();
};
// src: PC_PDB_2019 0x14114f7a0
void CombatBehaviorHover::Update() {
    CombatController *controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
    ActorRef spattacker(ActorSource(controller->spCachedAttacker, ActorHandleCopy(controller->hAttacker)));
    Actor *attacker = spattacker.actor;
    if (spPath) {
        spPath->Update();
        if (spPath->Failed()) {
            CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
            CombatBehaviorThread_SetFailed(thread, true);
            CombatBehaviorThread_Ascend_void(thread);
        } else if (!spPath->Active()) {
            if (!Started(HoverTimer))
                StartTimer(HoverTimer, CombatAIFormulas_CalcHoverTime(attacker));
            StartTimer(StrafeTimer, CombatAIFormulas_CalcHoverStrafeTime(attacker));
            spPath = 0;
        }
        return;
    }
    if (!Started(HoverTimer)) {
        if (attacker->nFlyState != 3)
            CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
        return;
    }
    if (Expired(HoverTimer)) {
        Actor_RequestStopHover(attacker);
        HoverTimer.fStartTime = -FLT_MAX;
        HoverTimer.fTargetTime = -FLT_MAX;
        return;
    }
    if (Elapsed(HoverTimer) >= fCombatHoverLOSLostTimeLimit_uValue_str &&
        Elapsed(CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatState->LastSeen()) >= fCombatHoverLOSLostTimeLimit_uValue_str) {
        HoverTimer.fTargetTime = -1.0f;
        return;
    }
    if (Elapsed(StrafeTimer) < StrafeTimer.fTargetTime)
        return;
    TESWorldSpace *world = TESObjectREFR_GetWorldSpace(attacker);
    if (world && HoverTimer.fTargetTime + HoverTimer.fStartTime - AITimer_fTimer > fCombatHoverStrafeMinHoverTime_uValue_str) {
        controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
        ActorRef sptarget(ActorSource(controller->spCachedTarget, ActorHandleCopy(controller->hTarget)));
        NiPoint3 targetLocation = NiPoint3_ZERO_2;
        CombatUtilities_CalculateAnticipatedLocation(sptarget.actor, fCombatAnticipateTime_uValue_str, targetLocation);
        controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
        float minimum = controller->pCombatStyle->minHoverRange - fCombatHoverOptimalRangeBufferDistance_uValue_str;
        float maximum = controller->pCombatStyle->maxHoverRange + fCombatHoverOptimalRangeBufferDistance_uValue_str;
        BSScrapArray<NiPoint3> strafeLocationArray;
        TESWorldSpace_FindQualifyingFlightMaxHeightLocationsFromPoint(world, targetLocation, Actor_GetFlightRadius(attacker), minimum, maximum,
                      targetLocation.z + fCombatHoverHeightMax_uValue_str, strafeLocationArray);
        Shuffle_NiPoint3_BSScrapArrayAllocator(&strafeLocationArray);
        // Both local vectors back aligned SIMD loads and stores.
        __declspec(align(16)) NiPoint3A target(targetLocation);
        __declspec(align(16)) NiPoint3A direction;
        _mm_store_ps(&direction.x, _mm_sub_ps(_mm_load_ps(&attacker->data.Location.x), _mm_load_ps(&target.x)));
        unsigned tested = 0;
        for (unsigned i = 0; i < strafeLocationArray.size && tested < iCombatHoverLocationCheckCount_uValue_str; ++i) {
            NiPoint3 strafeLocation = strafeLocationArray[i];
            float altitude = BSRandom_Float(targetLocation.z + fCombatHoverHeightMin_uValue_str, targetLocation.z + fCombatHoverHeightMax_uValue_str);
            if (strafeLocation.z <= altitude)
                strafeLocation.z = altitude;
            NiPoint3 delta = strafeLocation - targetLocation;
            float dot = direction.x * delta.x + direction.y * delta.y + direction.z * delta.z;
            if (dot < 0.0f)
                continue;
            const float minimumDistance = fCombatHoverStrafeDistanceMin_uValue_str;
            if (CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3(attacker, strafeLocation) > minimumDistance * minimumDistance) {
                ++tested;
                PathingRequestFly request;
                BSPathingLocation start;
                request.SetStart(Pathing_MakePathingLocation_Actor(BSTSingletonSDMBase_pinstanceS_3, &start, attacker));
                BSPathingLocation_dtor(&start);
                if (PathBuilderFlight_ValidateVector(request, attacker->data.Location, strafeLocation, Actor_GetFlightRadius(attacker)) &&
                    CombatController_CheckAim_NiPoint3(controller, strafeLocation)) {
                    NiPointer_CombatPath_operator_assign_CombatPath(&spPath, CombatPathUtilities_CreateStraightPath(attacker, strafeLocation, -1.0f, CombatPathFlag(5)));
                    spPath->Start();
                    break;
                }
            }
        }
    }
    StartTimer(StrafeTimer, spPath ? -FLT_MAX : CombatAIFormulas_CalcHoverStrafeTime(spattacker.actor));
}
}   // namespace ns_CombatBehaviorHover_Update
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
