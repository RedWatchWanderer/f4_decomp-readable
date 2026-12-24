// Functions of game/ai/combat/CombatBehaviorFlankingMovement in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include "Actor.h"
#include "BSPathingLocation.h"

// @f4 0x14111c2e0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatPathingSearchPolicyFlank_Setup {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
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
// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle &handle, NiPointer<Actor> &out) {
    if (handle.iBits) {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        out = static_cast<Actor *>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (out.ptr->m_uiRefCount >> 11) != index) {
            handle.iBits = 0;
            out = 0;
        }
    } else
        out.reset();
    return out.ptr != 0;
}

extern const float NiPoint3_ZERO_2, NiPoint3_ZERO_y, NiPoint3_ZERO_z;
struct BSFastNavmeshTriHandle {
    void *pNavMesh;
    unsigned short usTriangle;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};
// The location header omits the method. Its object precedes the output reference.
extern bool BSPathingLocation_GetFastNavMeshTriLocation(BSPathingLocation const *self, BSFastNavmeshTriLocation &arRetLocation);
struct CombatPathBuilder {
    char state[0x18];
    BSPathingLocation StartLocation;
};
struct CombatPathingRequest {
    char configuration[0x3b];
    unsigned char locationType;
    float height;
    float Tangent;
    char motion[0x58 - 0x44];
    NiPoint3 GoalLocation;
    char requestState[0x140 - 0x64];
    ActorHandle hActor;
    unsigned Flags;
    bool Updating() const { return (static_cast<unsigned char>(Flags >> 1) & 1) != 0; }
};
class CombatNavmeshSearch {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void AddStartNode(const BSFastNavmeshTriLocation &, float);
    char search[0x160];
    CombatPathBuilder *pBuilder;
    CombatPathingRequest *spRequest;
};
class CombatFlankingSearchData {
public:
    char baseData[16];
    NiPoint3 StartLocation, GoalLocation, StartDirection, ChosenLocation;
    float fStartAngle, fGoalAngle, fCurrentAngle, fStartDistance, fFlankDistance, fRange;
    unsigned uiDirection;
    void Setup(const NiPoint3 &, const NiPoint3 &);
};
class CombatPathingSearchPolicyStandard {
public:
    CombatNavmeshSearch *pSearch;
    CombatPathingRequest *pRequest;
    bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
    void Setup(CombatNavmeshSearch *);
};
class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard {
    CombatFlankingSearchData *spSearchData;
    class CombatTargetLocationSearch *spTargetLocationSearch;

public:
    void Setup(CombatNavmeshSearch *);
};
// Heading is returned as a float from virtual slot 199.
struct ActorMethods {
    void *inheritedMethods[199];
    float (*GetHeading)(Actor *);
};
class CombatActorPtr {
public:
    NiPointer<Actor> spHeld;
    Actor *pActor;
    explicit CombatActorPtr(ActorHandle handle) {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, spHeld);
        pActor = spHeld.ptr;
    }
    Actor *Get() const { return pActor; }
};
extern float GetAngleDelta(float, float);
extern float DEG_360_CombatBehaviorFlankingMovement, DEG_180_CombatBehaviorFlankingMovement, TWOPI_CombatBehaviorFlankingMovement, fCombatFlankingDirectionStartAngleMax_uValue_str, fCombatFlankingDirectionStartAngleMin_uValue_str, fCombatFlankingDirectionStartAngleCost_uValue_str,
    DEG_1_CombatBehaviorFlankingMovement, DEG_90_CombatBehaviorFlankingMovement, DEG_15_CombatBehaviorFlankingMovement;
extern unsigned iCombatFlankingDirectionOffsetCount_uValue_str;
extern float real_7f7fffff;
// The remainder call preserves the original period for the negative result.
extern float fmodf_2(float, float);
static inline float WrapAngle(float angle) {
    float full = DEG_360_CombatBehaviorFlankingMovement;
    float wrapped = fmodf_2(angle, full);
    if (wrapped < 0)
        wrapped += full;
    return wrapped;
}
// src: PC_PDB_2019 0x14111c2e0
void CombatPathingSearchPolicyFlank::Setup(CombatNavmeshSearch *apSearch) {
    CombatPathingSearchPolicyStandard::Setup(apSearch);
    BSFastNavmeshTriLocation startNode;
    BSPathingLocation_GetFastNavMeshTriLocation(&pSearch->pBuilder->StartLocation, startNode);
    if ((pSearch->spRequest->locationType & 3) != 1) {
        spSearchData->Setup(pSearch->pBuilder->StartLocation.Location, pSearch->spRequest->GoalLocation);
        CombatActorPtr spactor(pSearch->spRequest->hActor);
        Actor *actor = spactor.Get();
        float fdirectionCostArray[2] = {0, 0};
        float direction = 0;
        float angle;
        if (actor) {
            float start = WrapAngle(spSearchData->fStartAngle - DEG_180_CombatBehaviorFlankingMovement);
            angle = start - (*reinterpret_cast<ActorMethods **>(actor))->GetHeading(actor);
            direction = 0;
            if (angle != 0) {
                direction = 1;
                if (angle < 0) {
                    if (angle > -3.14159265f) {
                        angle = -angle;
                        direction = -1;
                    } else
                        angle += TWOPI_CombatBehaviorFlankingMovement;
                } else if (angle > 3.14159265f) {
                    angle = TWOPI_CombatBehaviorFlankingMovement - angle;
                    direction = -1;
                }
            }
            angle = fabsf(angle);
        } else {
            angle = 0;
        }
        fdirectionCostArray[direction > 0] = angle > DEG_1_CombatBehaviorFlankingMovement * fCombatFlankingDirectionStartAngleMax_uValue_str   ? real_7f7fffff
                                             : angle > fCombatFlankingDirectionStartAngleMin_uValue_str * DEG_1_CombatBehaviorFlankingMovement ? fCombatFlankingDirectionStartAngleCost_uValue_str
                                                                                     : 0.0f;
        if (iCombatFlankingDirectionOffsetCount_uValue_str + 1) {
            unsigned i = 0, odd = 1;
            do {
                if (fdirectionCostArray[1] < real_7f7fffff) {
                    spSearchData->uiDirection = i * 2;
                    pSearch->AddStartNode(startNode, fdirectionCostArray[1]);
                }
                if (fdirectionCostArray[0] < real_7f7fffff) {
                    spSearchData->uiDirection = odd;
                    pSearch->AddStartNode(startNode, fdirectionCostArray[0]);
                }
                ++i;
                odd += 2;
            } while (i < iCombatFlankingDirectionOffsetCount_uValue_str + 1);
        }

    } else {
        unsigned side = spSearchData->uiDirection & 1;
        if (!pSearch->spRequest->Updating()) {
            spSearchData->Setup(pSearch->pBuilder->StartLocation.Location, pSearch->spRequest->GoalLocation);
            float halfTurn = DEG_90_CombatBehaviorFlankingMovement;
            side =
                halfTurn > fabsf(GetAngleDelta(halfTurn + spSearchData->fStartAngle, pSearch->spRequest->Tangent));
        }
        for (unsigned i = 0; i < iCombatFlankingDirectionOffsetCount_uValue_str + 1; ++i) {
            spSearchData->uiDirection = side + i * 2;
            pSearch->AddStartNode(startNode, 0.0f);
        }
        if (pSearch->spRequest->Updating()) {
            NiPoint3 vec = pSearch->pBuilder->StartLocation.Location - pSearch->spRequest->GoalLocation;
            float angle;
            if (vec.x == 0 && vec.y == 0)
                angle = 0;
            else {

                if (side) {
                    float start = spSearchData->fStartAngle;
                    angle = start - vec.GetZAngleFromVector();
                } else {
                    float start = spSearchData->fStartAngle;
                    angle = vec.GetZAngleFromVector() - start;
                }
            }
            angle = (angle >= -DEG_15_CombatBehaviorFlankingMovement && angle <= 0) ? 0.0f : WrapAngle(angle);
            spSearchData->fCurrentAngle = angle > spSearchData->fCurrentAngle ? angle : spSearchData->fCurrentAngle;
        }
    }
    NiPoint3 &chosen = spSearchData->ChosenLocation;
    chosen.x = NiPoint3_ZERO_2;
    chosen.y = NiPoint3_ZERO_y;
    chosen.z = NiPoint3_ZERO_z;
}
}   // namespace ns_CombatPathingSearchPolicyFlank_Setup
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
