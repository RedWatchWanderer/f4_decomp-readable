// Functions of bspathfinding/BSPathingSearchRayCast in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <math.h>

// @f4 0x1425560c0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSPathingSearchRayCast_RayCastRecurse {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 edec9b8. Pathing and jump message layouts.
extern const float fJumpMoveDistanceC, fJumpStartDistanceC;
class BSPathingNode;
template<class T, int N> class BSTSmallArray;
typedef BSTSmallArray<BSPathingNode,8> NodeArray;
class MovementMessage : public BSIntrusiveRefCounted {
public:
    virtual ~MovementMessage();
};
struct IPathFollowerAction {
    virtual ~IPathFollowerAction();
};
class MovementMessageJump : public MovementMessage, public IPathFollowerAction {
public:
    MovementMessageJump(float afJumpHeight);
    float fJumpHeight;
    bool ClampJumpDistance;
};
template<> class BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount> {
public:
    MovementMessage* pPtr;
    explicit BSTSmartPointer(MovementMessage* msg) : pPtr(msg) {
        if (pPtr) _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }
};
typedef BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount> ActionPtr;
class BSPathingRequest;
template<> class BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount> {
public:
    BSPathingRequest* pPtr;
};
class BSPrecisionTimer {
    __int64 iStartTime,iTargetTime;
};

// The layout-only location header lacks the two constructors.
// Add consumes indirect by-value parameters and releases their references.
BSPathingLocation* BSPathingLocation_ctor_BSPathingLocation(BSPathingLocation*, const BSPathingLocation&);
BSPathingLocation* BSPathingLocation_ctor_NiPoint3_BSPathingLocation(BSPathingLocation*, const NiPoint3&, const BSPathingLocation&);
unsigned BSTArray_Add_BSPathingLocation_BSPathingSearchRayCast(NodeArray*, BSPathingLocation*);
unsigned BSTArray_Add_BSPathingSearchRayCast(NodeArray*, BSPathingLocation*, ActionPtr*);

struct PathNodeLocation : BSPathingLocation {
    PathNodeLocation(const BSPathingLocation& loc) { BSPathingLocation_ctor_BSPathingLocation(this,loc); }
    PathNodeLocation(const NiPoint3& p,const BSPathingLocation& hint) { BSPathingLocation_ctor_NiPoint3_BSPathingLocation(this,p,hint); }
};
struct PathPoints : BSTArray<NiPoint3,BSScrapArrayAllocator> {
    typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> Functor;
    explicit PathPoints(unsigned count) {
        InitialReserve(Functor(this),count,sizeof(NiPoint3));
    }
    ~PathPoints() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    __forceinline void Add(const NiPoint3& p) {
        unsigned i = AddUninitialized(Functor(this),capacity,sizeof(NiPoint3));
        if (i != 0xffffffff) {
            NiPoint3* slot = static_cast<NiPoint3*>(data) + i;
            if (slot) new (slot) NiPoint3(p);
        }
    }
    NiPoint3& operator[](unsigned i) { return static_cast<NiPoint3*>(data)[i]; }
};

static __forceinline float computeDirection(NiPoint3& result,const NiPoint3& arGoal, const BSPathingLocation& arStart) {
    NiPoint3 delta; delta = arGoal-arStart.Location;
    float distance = delta.UnitizeGetLength();
    const NiPoint3 direction(delta);
    result = direction;
    return distance;
}
class BSPathingSearchRayCast {
public:
    virtual ~BSPathingSearchRayCast();
    BSPathingLocation StartLocation, GoalLocation;
    BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount> spRequest;
    int eType;
    NiPoint3 BoundsMin,BoundsMax;
    float fActorRadius;
    int iStackSize;
    class bhkWorld* pHavokWorld;
    class bhkPickData* pPickData;
    BSPrecisionTimer UpdateTimer;
    float fMaxDrop,fMaxStep,fMaxJump;
    bool RayCast(const NiPoint3& aStart,const NiPoint3& aGoal,NiPoint3& aRetLoc,float afStepHeight);
    bool RayCastRecurse(const BSPathingLocation&,const NiPoint3&,NodeArray&);
};
static_assert(sizeof(BSPathingSearchRayCast)==200 && sizeof(MovementMessageJump)==32 && sizeof(PathPoints)==32,"pathing");

// src: PC_PDB_2019 0x1425560c0
bool BSPathingSearchRayCast::RayCastRecurse(const BSPathingLocation& arStart, const NiPoint3& arGoal, NodeArray& arPathNodeArray)
{
    NiPoint3 direction;
    float distance=computeDirection(direction,arGoal,arStart);
    BSPathingLocation start;
    BSTArray_Add_BSPathingLocation_BSPathingSearchRayCast(&arPathNodeArray,BSPathingLocation_ctor_BSPathingLocation(&start,arStart));
    int steps = int(distance / fActorRadius);
    float lastX=arStart.Location.x,lastY=arStart.Location.y,lastZ=arStart.Location.z;
    NiPoint3 currentStart(lastX,lastY,lastZ);
    PathPoints pathArray(steps);
    pathArray.Add(NiPoint3(lastX,lastY,lastZ));

    NiPoint3 snappedGoal = NiPoint3::ZERO;
    bool success = true;
    for (int i=0; i<=steps && success; ++i) {
        NiPoint3 currentPos = i < steps ? NiPoint3(lastX,lastY,lastZ) + fActorRadius * direction : NiPoint3(arGoal);
        currentPos.z = lastZ;
        success = RayCast(currentStart,currentPos,snappedGoal,fMaxStep);
        if (!success && fMaxJump > 0.0f && RayCast(currentStart,currentPos,snappedGoal,fMaxJump)) {
            float minStep = fJumpMoveDistanceC / fActorRadius;
            float t = float(i) - fJumpStartDistanceC / fActorRadius;
            if (t <= minStep) t = minStep;
            int j = int(t);
            NiPoint3 jumpPoint = j < i ? pathArray[j] + (pathArray[j+1] - pathArray[j]) * (t-float(j)) : NiPoint3(pathArray[j]);
            void* memory = MemoryManager::Instance().Allocate(sizeof(MovementMessageJump),0,false);
            ActionPtr action(memory ? new (memory) MovementMessageJump(fMaxJump) : 0);
            BSPathingLocation jumpLocation, landingLocation;
            BSTArray_Add_BSPathingSearchRayCast(&arPathNodeArray,BSPathingLocation_ctor_NiPoint3_BSPathingLocation(&jumpLocation,jumpPoint,arStart),&action);
            BSTArray_Add_BSPathingLocation_BSPathingSearchRayCast(&arPathNodeArray,BSPathingLocation_ctor_NiPoint3_BSPathingLocation(&landingLocation,snappedGoal,arStart));
            success = true;
        }
        currentStart = snappedGoal;
        lastX=snappedGoal.x; lastY=snappedGoal.y; lastZ=snappedGoal.z;
        pathArray.Add(NiPoint3(snappedGoal));
    }
    BSPathingLocation end;
    BSTArray_Add_BSPathingLocation_BSPathingSearchRayCast(&arPathNodeArray,BSPathingLocation_ctor_NiPoint3_BSPathingLocation(&end,snappedGoal,arStart));
    return success && fabsf(snappedGoal.z - arGoal.z) < 64.0f;
}
}   // namespace ns_BSPathingSearchRayCast_RayCastRecurse
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
