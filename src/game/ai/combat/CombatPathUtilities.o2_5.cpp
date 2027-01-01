// Functions of game/ai/combat/CombatPathUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <cstdint>
#include <stdint.h>
#include "shared/AStarNode.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/BSPathingRequest.h"
#include "shared/BSPathingSolution.h"
#include "shared/CombatPathBuilder.h"
#include "shared/CombatPathingSearchPolicyCharge.h"
#include "shared/CombatPathingSearchPolicyCovered.h"
#include "shared/CombatPathingSearchPolicyDistract.h"
#include "shared/CombatPathingSearchPolicyFlank.h"
#include "shared/CombatPathingSearchPolicyTunnel.h"
#include "shared/CombatPathingSearchPolicyWithdraw.h"
#include "shared/CombatPathDestinationLocation.h"
#include "shared/CombatPathRequestOrbit.h"
#include "shared/CombatSharedPathT.h"
#include "shared/CombatPathRequestFlight.h"
#include "shared/CombatPathDestinationActor.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatPathingGoalPolicyFollow.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "types/CombatPathDestinationFollowActor.h"
#include "types/CombatPathManager.h"
#include "types/BSNavmesh.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/BGSWorldLocation.h"
#include "enums/BSContainer.h"
#include "types/CombatPath.h"
#include "types/CombatNavmeshSearch.h"

void* CombatPathRequestAdapter_PathingRequestFlyAction_Queue(void*, void*);

void* CombatPathRequestStraightPath_Build(void*, void*);

void* CombatPathRequestAdapter_PathingRequestFly_Queue(void*, void*);

void* CombatPathRequestAdapter_PathingRequestFlyOrbit_Queue(void*, void*);

void* CombatPathRequestAdapter_PathingRequestFly_Queue(void*, void*);

void* CombatPathRequestAdapter_PathingRequestFlyLand_Queue(void*, void*);

void* CombatPathRequestAdapter_PathingRequestFly_Queue(void*, void*);

void* CombatPathRequestAdapter_PathingRequestFlyLand_Queue(void*, void*);

void CombatPathingSearchPolicyStandard_SaveGame(char*, void*);
void CombatPathingGoalPolicyFollow_SaveGame(char*, void*);

// @f4 0x1412385f0  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct FollowGoalEntry {
    uint32_t unk00;
    uint32_t unk04;
    NiPoint3 Location; // +0x08, sizeof == 20
};

struct BSFastNavmeshTriLocation {
    BSNavmesh* pNavMesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavMesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_32c8a2a2(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_32c8a2a2(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool StartSearch(CombatNavmeshSearch* search);   // +0x48
    virtual bool FinishSearch(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float ActorAttributes_fRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, ActorAttributes_fRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_32c8a2a2(spSearchArea->Shapes, fn) != BSContainer::Continue) {
                return false;
            }
        }
        return true;
    }
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        NONE = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFollow {
public:
    uint8_t unk00[0x38];
    FollowGoalEntry* pGoals;
    uint8_t unk40[0x14];
    uint32_t uiBestGoal;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1412385f0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE eresult = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->StartSearch(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                eresult = STATE_SUCCESS;
            } else {
                eresult = (pLastSearchedNode == 0) ? STATE_FAILED : NONE;
                if (eresult == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    eresult = STATE_SUCCESS;
                }
            }
            if (eresult == ::CombatNavmeshSearch::FINISHED && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pGoals[this->uiBestGoal].Location;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    eresult = STATE_FAILED;
                }
            }
        }
        eState = eresult;
    }

    if (eState != NONE && !spRequest->FinishSearch(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel

// @f4 0x1412388b0  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct FollowGoalEntry {
    uint32_t unk00;
    uint32_t unk04;
    NiPoint3 Location; // +0x08, sizeof == 20
};

struct BSFastNavmeshTriLocation {
    BSNavmesh* pNavMesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavMesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_32c8a2a2(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_32c8a2a2(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool StartSearch(CombatNavmeshSearch* search);   // +0x48
    virtual bool FinishSearch(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float ActorAttributes_fRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, ActorAttributes_fRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_32c8a2a2(spSearchArea->Shapes, fn) != BSContainer::Continue) {
                return false;
            }
        }
        return true;
    }
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        NONE = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFollow {
public:
    uint8_t unk00[0x38];
    FollowGoalEntry* pGoals;
    uint8_t unk40[0x14];
    uint32_t uiBestGoal;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1412388b0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE eresult = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->StartSearch(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                eresult = STATE_SUCCESS;
            } else {
                eresult = (pLastSearchedNode == 0) ? STATE_FAILED : NONE;
                if (eresult == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    eresult = STATE_SUCCESS;
                }
            }
            if (eresult == ::CombatNavmeshSearch::FINISHED && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pGoals[this->uiBestGoal].Location;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    eresult = STATE_FAILED;
                }
            }
        }
        eState = eresult;
    }

    if (eState != NONE && !spRequest->FinishSearch(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard

void* CombatPathDestinationRef_SetupRequest(void*, void*);

void* CombatPathDestinationRefs_SetupRequest(void*, void*);

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathDestinationRefs_SetupRequest(void*, void*);

void* CombatPathDestinationRef_SetupRequest(void*, void*);

void* CombatPathDestinationLocations_SetupRequest(void*, void*);

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathDestinationLocations_SetupRequest(void*, void*);

void* CombatPathDestinationRef_SetupRequest(void*, void*);

void* CombatPathDestinationRefs_SetupRequest(void*, void*);

void* CombatPathDestinationLocations_SetupRequest(void*, void*);

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathDestinationLocations_SetupRequest(void*, void*);

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathDestinationLocations_SetupRequest(void*, void*);

void* CombatPathRequestFlight_SetupRequest(void*, void*);

class CombatCoveredPath;
class CombatPathDestinationLocations;
class CombatPathRequestMultiGoal;
template <class T0, class T1, class T2> class CombatPathT;
template <class T> class CombatSharedPathT;

class CombatCoveredPath;
class CombatPathDestinationActor;
class CombatPathRequestStandard;
template <class T0, class T1, class T2> class CombatPathT;
template <class T> class CombatSharedPathT;

void* CombatPathRequestWeightedMultiGoal_SetupRequest(void*, void*);

void* CombatPathRequestFlight_SetupRequest(void*, void*);

void* CombatPathRequestLanding_SetupRequest(void*, void*);

class CombatPath;
class CombatPathDestinationLocation;
class CombatPathRequestRotatePath;
template <class T0, class T1, class T2> class CombatPathT;
template <class T> class CombatSharedPathT;

class CombatPath;
class CombatPathDestinationLocation;
class CombatPathRequestStraightPath;
template <class T0, class T1, class T2> class CombatPathT;
template <class T> class CombatSharedPathT;

void* CombatPathRequestFlight_SetupRequest(void*, void*);

void* CombatPathRequestHover_SetupRequest(void*, void*);

void* CombatPathRequestOrbit_SetupRequest(void*, void*);

void* CombatPathRequestHover_SetupRequest(void*, void*);

void* CombatPathRequestOrbit_SetupRequest(void*, void*);

// @f4 0x1412397a0  game/ai/combat/combatpathingrequestgeneric.inl:30
bool CombatPathingRequest_SetupSearch();
char* CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFollow(char*);
void CombatPathingGoalPolicyFollow_operator_assign(char*, char*);
char* CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyFollow(char* self, char* apSearch)
{
    bool bresult = CombatPathingRequest_SetupSearch();
    if (bresult != 0) {
        char* result2 = CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFollow(apSearch);
        if (result2 != 0) {
            CombatPathingGoalPolicyFollow_operator_assign(result2, (self + 0x168));
        }
        char* result5 = CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(apSearch);
        if (result5 != 0) {
            char* value6 = *reinterpret_cast<char**>((self + 0x1D0));
            *reinterpret_cast<char**>(result5) = value6;
            char* value7 = *reinterpret_cast<char**>((self + 0x1D8));
            *reinterpret_cast<char**>((result5 + 0x8)) = value7;
            char* value8 = *reinterpret_cast<char**>((self + 0x1E0));
            *reinterpret_cast<char**>((result5 + 0x10)) = value8;
        }
    }
    return bresult;
}

void* CombatPathRequestAdapter_PathingRequestFly_Start(void*, void*);

void* CombatPathRequest_CombatPathingRequestMultiGoal_Start(void*, void*);

void* CombatPathRequest_CombatPathingRequestStandard_Start(void*, void*);

void* CombatPathRequest_CombatPathingRequestMultiGoal_Start(void*, void*);

void* CombatPathRequestAdapter_PathingRequestFly_Start(void*, void*);

void* CombatPathRequestAdapter_PathingRequestFlyLand_Start(void*, void*);

void* CombatPathRequestStraightPath_Start(void*, void*);

void* CombatPathRequestStraightPath_Start(void*, void*);

void* CombatPathRequestAdapter_PathingRequestFly_Start(void*, void*);

void* CombatPathRequestAdapter_PathingRequestFlyHover_Start(void*, void*);

void* CombatPathRequestAdapter_PathingRequestFlyOrbit_Start(void*, void*);

void* CombatPathRequest_CombatPathingRequestStandard_Start(void*, void*);

void* CombatPathRequest_Start_CombatPathingGoalPolicyFollow(void*, void*);

void* CombatPathRequestAdapter_PathingRequestFlyHover_Start(void*, void*);

void* CombatPathRequestAdapter_PathingRequestFlyOrbit_Start(void*, void*);

void* CombatPathRequest_CombatPathingRequestStandard_Start(void*, void*);

// @f4 0x14123a3c0  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel {
struct CombatPathingRequest {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool StartSearch(void* parent);
};
struct CombatNavmeshSearchT {
    uint64_t pad0[0x118 / 8];
    void* pLastSearchedNode;
    uint64_t pad1[(0x170 - 0x120) / 8];
    CombatPathingRequest* spRequest;
};
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT* self) {
    bool bresult = (self->pLastSearchedNode != 0);
    if (!bresult && self->spRequest->StartSearch(self)) {
        bresult = true;
    }
    return bresult;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel

// @f4 0x14123a410  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard {
struct CombatPathingRequest {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool StartSearch(void* parent);
};
struct CombatNavmeshSearchT {
    uint64_t pad0[0x118 / 8];
    void* pLastSearchedNode;
    uint64_t pad1[(0x170 - 0x120) / 8];
    CombatPathingRequest* spRequest;
};
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard(CombatNavmeshSearchT* self) {
    bool bresult = (self->pLastSearchedNode != 0);
    if (!bresult && self->spRequest->StartSearch(self)) {
        bresult = true;
    }
    return bresult;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard

class StateMachineOwner;
int CombatPathDestinationRef_Update(void* stateMachine, StateMachineOwner* owner);
void CombatPath_Restart(StateMachineOwner* owner);
void CombatPath_SetState(StateMachineOwner* owner, int state);
