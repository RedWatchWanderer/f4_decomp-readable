// Functions of game/ai/combat/CombatBehaviorFlankingMovement in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Setting.h"
#include <math.h>
#include <new>
#include "NiPoint3.h"
#include <type_traits>
#include "BSTArray.h"
#include <float.h>
#include <cstdint>
#include "shared/AStarNode.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/CombatPathBuilder.h"
#include "shared/CombatPathingSearchPolicyCharge.h"
#include "shared/CombatPathingSearchPolicyCovered.h"
#include "shared/CombatPathingSearchPolicyDistract.h"
#include "shared/CombatPathingSearchPolicyFlank.h"
#include "shared/CombatPathingSearchPolicyTunnel.h"
#include "shared/CombatPathingSearchPolicyWithdraw.h"
#include "shared/NavMeshInfo.h"
#include "shared/PathPoint.h"
#include "shared/SearchLimits.h"
#include "shared/SearchSettings.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/CombatPathingGoalPolicyFlankDistant.h"
#include "shared/CombatPathingGoalPolicy.h"
#include "shared/CombatPathingSearchPolicy.h"
#include "shared/CombatTargetLocationSearch.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "BSScrapArray.h"
#include "enums/BSContainer.h"
#include "types/CombatNavmeshSearch.h"

// @f4 0x14111a9d0  game/ai/combat/CombatBehaviorFlankingMovement.cpp:274
namespace ns_CombatFlankingSearchData_Setup {
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& point) const
    {
        return NiPoint3(x - point.x, y - point.y, z - point.z);
    }

    float GetZAngleFromVector() const;
    float GetZAngle() const
    {
        return (x == 0.0f && y == 0.0f) ? 0.0f : GetZAngleFromVector();
    }
    float UnitizeGetLength();
};

class CombatFlankingSearchData {
public:
    void Setup(const NiPoint3& position, const NiPoint3& targetPosition);

private:
    unsigned char referenceObjectPrefix[0x10];
    NiPoint3 StartLocation;
    NiPoint3 GoalLocation;
    NiPoint3 StartDirection;
    NiPoint3 ChosenLocation;
    float fStartAngle;
    float fGoalAngle;
    float fCurrentAngle;
    float fStartDistance;
    float fFlankDistance;
    float fRange;
};

extern SettingT<GameSettingCollection> fCombatFlankingGoalAngleNear;
extern SettingT<GameSettingCollection> fCombatFlankingNearDistance;
extern SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMinDistance;
extern SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMaxDistance;
extern SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMin;
extern SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMax;
float CombatAIFormulas_Interpolate(float value, float fromLow, float fromHigh, float toLow, float toHigh);

// src: PC_PDB_2019 0x14111a9d0
void CombatFlankingSearchData::Setup(const NiPoint3& arStartLocation, const NiPoint3& arGoalLocation)
{
    this->StartLocation = arStartLocation;
    this->GoalLocation = arGoalLocation;
    StartDirection = this->StartLocation - this->GoalLocation;
    fStartAngle = StartDirection.GetZAngle();
    fStartDistance = StartDirection.UnitizeGetLength();
    fGoalAngle = fCombatFlankingGoalAngleNear.uValue.f;
    fCurrentAngle = 0.0f;
    if (fStartDistance > fCombatFlankingNearDistance.uValue.f + fRange) {
        fFlankDistance = fFlankDistance >= fStartDistance ? fStartDistance : fFlankDistance;
        fGoalAngle = CombatAIFormulas_Interpolate(fStartDistance, fCombatFlankingGoalAngleFarMinDistance.uValue.f,
            fCombatFlankingGoalAngleFarMaxDistance.uValue.f, fCombatFlankingGoalAngleFarMin.uValue.f,
            fCombatFlankingGoalAngleFarMax.uValue.f);
    }
}
}   // namespace ns_CombatFlankingSearchData_Setup

// @f4 0x141129e60  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel {

struct BSNavmeshTriangleHandle {
    void *pNavMesh;
    unsigned short usTriangle;
};

class CombatNavmeshSearchNode {
public:
    BSNavmeshTriangleHandle triangle;
    NiPoint3 position;
    unsigned positionState;
    float distance;
    unsigned short edge;
    unsigned char depth, flags;
    NiPoint3 GetPosition() const { return position; }
};

struct BSFastNavmeshEdgeHandle {
    BSNavmeshTriangleHandle triangle;
    unsigned iEdgeIndex;
    BSFastNavmeshEdgeHandle &operator=(const BSFastNavmeshEdgeHandle &rhs)
    {
        triangle.pNavMesh = rhs.triangle.pNavMesh;
        triangle.usTriangle = rhs.triangle.usTriangle;
        iEdgeIndex = rhs.iEdgeIndex;
        return *this;
    }
};

template <class Node, class Link>
class AStarNode {
public:
    float fCost;
    Node NodeData;
    Link ParentLink;
    unsigned __int64 iKey;
    AStarNode *pParentAStarNode;
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;

template <class Node, class Link, int N>
class AStarSearch {
public:
    virtual ~AStarSearch();
    AStarNode<Node, Link> *AddNode(unsigned __int64 aiKey, const Node &aNodeData, float afCost, float afHeuristic) throw();
    char heapAndQueue[0x110];
    AStarNode<Node, Link> *pLastSearchedNode;
    bool InProgress() const { return pLastSearchedNode != 0; }
    AStarNode<Node, Link> *GetLastSearchedNode() const { return pLastSearchedNode; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    virtual CombatAStarNode *AddNode(const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink, CombatAStarNode *apParentNode, float afCostMult) = 0;
    char searchData[0x1d0 - 0x120];
};

class CombatPathingGoalPolicyDistract {
public:
    char goalData[0x18];
    NiPoint3 GoalLocation;
    char goalPad[0x30 - 0x24];
    float GetHeuristic(const CombatNavmeshSearchNode &arNode) const
    {
        NiPoint3 kPos = arNode.GetPosition();
        float dz = kPos.z - GoalLocation.z;
        float dx = kPos.x - GoalLocation.x;
        float dy = kPos.y - GoalLocation.y;
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }
};

struct CombatFlankingSearchData {
    char pad[0x58];
    unsigned uiDirection;
};

class CombatPathingSearchPolicyFlank {
public:
    float CalculateCost(const CombatNavmeshSearchNode &arStartLocation, const CombatNavmeshSearchNode &arEndLocation, const BSFastNavmeshEdgeHandle &arConnection, float afDistance) throw();
    CombatNavmeshSearch *pSearch;
    char policyPad[0x18 - 8];
    CombatFlankingSearchData *pLayerData;
    char policyPad2[0x58 - 0x20];
    float fTunnelCost;
};

class CombatPathingSearchPolicyDistract : public CombatPathingSearchPolicyFlank {
};

template <class Policy>
class CombatPathingSearchPolicyTunnel : public Policy {
public:
    float CalculateCost(const CombatNavmeshSearchNode &arStartLocation, const CombatNavmeshSearchNode &arEndLocation, const BSFastNavmeshEdgeHandle &arConnection, float afDistance)
    {
        if (arConnection.triangle.usTriangle == 0xffff)
            return fTunnelCost;
        return Policy::CalculateCost(arStartLocation, arEndLocation, arConnection, afDistance);
    }
    unsigned GetLayer() const
    {
        if (pSearch->InProgress()) {
            CombatAStarNode *pLast = pSearch->GetLastSearchedNode();
            if (pLast->pParentAStarNode && !pLast->ParentLink.triangle.pNavMesh && pLast->ParentLink.triangle.usTriangle == 0xffff)
                return 0xf;
            return (unsigned)pLast->iKey & 0xf;
        }
        return pLayerData->uiDirection;
    }
};

template <class Goal, class Policy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public Goal, public Policy {
public:
    virtual CombatAStarNode *AddNode(const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink, CombatAStarNode *apParentNode, float afCostMult);
};

static inline unsigned MakeKey(const CombatNavmeshSearchNode &arNode, unsigned auiLayer)
{
    return auiLayer | (((int)arNode.position.y & 0x3fff) << 4) | (((int)arNode.position.x << 18) & 0xfffc0000);
}

static inline float GetDistance(const NiPoint3 &a, const NiPoint3 &b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

// src: PC_PDB_2019 0x141129e60
template <>
CombatAStarNode *CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract> >::AddNode(const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink, CombatAStarNode *apParentNode, float afCostMult)
{
    const CombatNavmeshSearchNode &parentNode = apParentNode->NodeData;
    float fCost = CalculateCost(parentNode, arNode, arLink, GetDistance(parentNode.position, arNode.position));
    if (fCost > 1073741824.0f)
        fCost = 1073741824.0f;
    else if (fCost < 0.0f)
        fCost = 0.0f;
    fCost = fCost * afCostMult + apParentNode->fCost;
    unsigned uiKey = MakeKey(arNode, GetLayer());
    CombatAStarNode *pnode = AStarSearch::AddNode(uiKey, arNode, fCost, GetHeuristic(arNode));
    if (pnode) {
        pnode->pParentAStarNode = apParentNode;
        pnode->ParentLink = arLink;
    }
    return pnode;
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel

// @f4 0x14112a010  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract {
extern SettingT<GameSettingCollection> fCombatPathingAddNodeMaxCost;

class NiPoint3 {
public:
    float x, y, z;

    float Distance(const NiPoint3& other) const {
        float dx = x - other.x;
        float dy = y - other.y;
        float dz = z - other.z;
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex, Flags;
};

template<class Node, class Link>
class AStarNode {
public:
    float fCost, fHeuristic;
    Node NodeData;
    Link ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;

template<class T, unsigned int N> class BSTSmallArray;
struct UnknownLayerSource;

// Virtual slots from the game vtables; this function uses none of them.
template<class Node, class Link, int Dimensions>
class AStarSearch {
public:
    virtual ~AStarSearch();
protected:
    virtual bool GetNodeConnections(const AStarNode<Node, Link>* apNode,
                                    BSTSmallArray<AStarNode<Node, Link>*, Dimensions>& arConnections) = 0;
    virtual bool IsGoalNode(const AStarNode<Node, Link>* apNode) = 0;
public:
    AStarNode<Node, Link>* AddNode(unsigned __int64 key, const Node& node, float cost, float heuristic);
    UnknownLayerSource* GetLayerSource() const { return pLayerSource; }
    // The members of this base are unknown, except the pointer the flank node key reads at +118.
    unsigned __int64 uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30;
    unsigned __int64 uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60;
    unsigned __int64 uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88, uiUnknown90;
    unsigned __int64 uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8, uiUnknownC0;
    unsigned __int64 uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8, uiUnknownF0;
    unsigned __int64 uiUnknownF8, uiUnknown100, uiUnknown108, uiUnknown110;  // +08..+117 meaning unknown
    UnknownLayerSource* pLayerSource;  // +118 meaning unknown (read as the node key layer source)
    unsigned __int64 uiUnknown120, uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140, uiUnknown148;
    unsigned __int64 uiUnknown150, uiUnknown158, uiUnknown160;  // +120..+167 meaning unknown
};

class CombatPathingRequest;
class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    virtual SearchNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
    virtual void UnknownVirtual20();
    virtual SearchNode* AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
                                SearchNode* apParentNode, float afCostMult);
private:
    // Fields from the PDB (CombatNavmeshSearch, size 0x1D0); this function uses none of them.
    CombatPathBuilder* pBuilder;                       // +168
    CombatPathingRequest* spRequest;                                   // +170 BSTSmartPointer<CombatPathingRequest> (not declared)
    // +178 NodeArray, +190 LinkArray, +1A8 WaypointArray: BSTArrays of 0x18 bytes, not declared here.
    unsigned __int64 uiUnknown178, uiUnknown180, uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0;
    unsigned __int64 uiUnknown1A8, uiUnknown1B0, uiUnknown1B8;
    const SearchNode* pAlternateGoalNode;              // +1C0
    int eState;                                        // +1C8 CombatNavmeshSearch::STATE
};

// Size 0x30 is from the PDB. Only +0x18 is used here: the point the heuristic measures to (name inferred).
class CombatPathingGoalPolicyDistract {
protected:
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10;  // +00..+17 meaning unknown
    NiPoint3 goalPosition;
    float fUnknown24;                  // +24 meaning unknown
    unsigned __int64 uiUnknown28;      // +28..+2F meaning unknown
};

// Layouts unknown. Only the members this function reads are declared, at the offsets it reads.
struct UnknownLayerSource {
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;  // +00..+2F meaning unknown
    void* pUnknown30;                  // +30 meaning unknown
    unsigned short usUnknown38;        // +38 meaning unknown (0xFFFF tested)
    unsigned short usUnknown3A, usUnknown3C, usUnknown3E;  // +3A..+3F meaning unknown
    unsigned __int64 uiUnknown40;      // +40 meaning unknown
    unsigned uiFlags;                  // +48, the low 4 bits are used as the key layer
    unsigned uiUnknown4C;              // +4C meaning unknown
    void* pUnknown50;                  // +50 meaning unknown
    unsigned Layer() const {
        if (pUnknown50 && !pUnknown30 && usUnknown38 == 0xFFFF)
            return 15;
        return uiFlags & 15;
    }
};
struct CombatFlankingSearchData {
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;
    unsigned __int64 uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50;  // +00..+57 meaning unknown
    unsigned uiLayer;                  // +58 used as the node key layer (name inferred)
};

// Size 0x18 is from the PDB (offset of the base in the FlankDistant search). Only the search pointer is used here.
class CombatPathingSearchPolicyStandard {
protected:
    CombatNavmeshSearch* pSearch;      // +00 (Setup takes a CombatNavmeshSearch*)
    unsigned __int64 pRequest, uiUnknown10;  // +08..+17 meaning unknown
};

class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard {
protected:
    unsigned GetLayer() const {
        return pSearch->pLayerSource ? pSearch->GetLayerSource()->Layer() : pFlankingData->uiLayer;
    }
    CombatFlankingSearchData* pFlankingData;  // +18 (Setup calls CombatFlankingSearchData::Setup on it)
public:
    float CalculateCost(const CombatNavmeshSearchNode&, const CombatNavmeshSearchNode&,
                        const BSFastNavmeshEdgeHandle&, float);
};

// The distract search policy reuses the flank cost (the target calls the flank CalculateCost on it).
class CombatPathingSearchPolicyDistract : public CombatPathingSearchPolicyFlank {
};

template<class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual SearchNode* AddNode(const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&,
                                SearchNode*, float);
};

// src: PC_PDB_2019 0x14112a010
template<>
SearchNode* CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>::AddNode(
    const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
    SearchNode* apParentNode, float afCostMult)
{
    const CombatNavmeshSearchNode& parentNode = apParentNode->NodeData;
    float distance = parentNode.Location.Distance(arNode.Location);
    float cost = CalculateCost(parentNode, arNode, arLink, distance);
    float maxCost = fCombatPathingAddNodeMaxCost.uValue.f;
    cost = cost > maxCost ? maxCost : (cost >= 0.0f ? cost : 0.0f);
    float totalCost = apParentNode->fCost + cost * afCostMult;

    // Node key, as in the game's CombatPathingSearchPolicyFlank::GetNodeKey.
    unsigned layer = GetLayer();
    const NiPoint3& location = arNode.Location;
    int x = static_cast<int>(location.x);
    int y = static_cast<int>(location.y);
    unsigned key = layer | (((x & 0x3fff) << 18) | ((y & 0x3fff) << 4));

    typedef AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> Search;
    SearchNode* pnode = Search::AddNode(key, arNode, totalCost, arNode.Location.Distance(goalPosition));
    if (pnode) {
        pnode->pParentAStarNode = apParentNode;
        pnode->ParentLink.pNavmesh = arLink.pNavmesh;
        pnode->ParentLink.usTriangle = arLink.usTriangle;
        pnode->ParentLink.iEdgeIndex = arLink.iEdgeIndex;
    }
    return pnode;
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract

// @f4 0x14112a1b0  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel {

struct BSNavmeshTriangleHandle {
    void *pNavMesh;
    unsigned short usTriangle;
};

class CombatNavmeshSearchNode {
public:
    BSNavmeshTriangleHandle triangle;
    NiPoint3 position;
    unsigned positionState;
    float distance;
    unsigned short edge;
    unsigned char depth, flags;
    NiPoint3 GetPosition() const { return position; }
};

struct BSFastNavmeshEdgeHandle {
    BSNavmeshTriangleHandle triangle;
    unsigned iEdgeIndex;
    BSFastNavmeshEdgeHandle &operator=(const BSFastNavmeshEdgeHandle &rhs)
    {
        triangle.pNavMesh = rhs.triangle.pNavMesh;
        triangle.usTriangle = rhs.triangle.usTriangle;
        iEdgeIndex = rhs.iEdgeIndex;
        return *this;
    }
};

template <class Node, class Link>
class AStarNode {
public:
    float fCost;
    Node NodeData;
    Link ParentLink;
    unsigned __int64 iKey;
    AStarNode *pParentAStarNode;
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;

template <class Node, class Link, int N>
class AStarSearch {
public:
    virtual ~AStarSearch();
    AStarNode<Node, Link> *AddNode(unsigned __int64 aiKey, const Node &aNodeData, float afCost, float afHeuristic) throw();
    char heapAndQueue[0x110];
    AStarNode<Node, Link> *pLastSearchedNode;
    bool InProgress() const { return pLastSearchedNode != 0; }
    AStarNode<Node, Link> *GetLastSearchedNode() const { return pLastSearchedNode; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    virtual CombatAStarNode *AddNode(const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink, CombatAStarNode *apParentNode, float afCostMult) = 0;
    char searchData[0x1d0 - 0x120];
};

class CombatPathingGoalPolicyFlank {
public:
    char goalData[0x18];
    NiPoint3 GoalLocation;
    char goalPad[0x38 - 0x24];
    float GetHeuristic(const CombatNavmeshSearchNode &arNode) const
    {
        NiPoint3 kPos = arNode.GetPosition();
        float dz = kPos.z - GoalLocation.z;
        float dx = kPos.x - GoalLocation.x;
        float dy = kPos.y - GoalLocation.y;
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }
};

struct CombatFlankingSearchData {
    char pad[0x58];
    unsigned uiDirection;
};

class CombatPathingSearchPolicyFlank {
public:
    float CalculateCost(const CombatNavmeshSearchNode &arStartLocation, const CombatNavmeshSearchNode &arEndLocation, const BSFastNavmeshEdgeHandle &arConnection, float afDistance) throw();
    CombatNavmeshSearch *pSearch;
    char policyPad[0x18 - 8];
    CombatFlankingSearchData *pLayerData;
    char policyPad2[0x58 - 0x20];
    float fTunnelCost;
};

template <class Policy>
class CombatPathingSearchPolicyTunnel : public Policy {
public:
    float CalculateCost(const CombatNavmeshSearchNode &arStartLocation, const CombatNavmeshSearchNode &arEndLocation, const BSFastNavmeshEdgeHandle &arConnection, float afDistance)
    {
        if (arConnection.triangle.usTriangle == 0xffff)
            return fTunnelCost;
        return Policy::CalculateCost(arStartLocation, arEndLocation, arConnection, afDistance);
    }
    unsigned GetLayer() const
    {
        if (pSearch->InProgress()) {
            CombatAStarNode *pLast = pSearch->GetLastSearchedNode();
            if (pLast->pParentAStarNode && !pLast->ParentLink.triangle.pNavMesh && pLast->ParentLink.triangle.usTriangle == 0xffff)
                return 0xf;
            return (unsigned)pLast->iKey & 0xf;
        }
        return pLayerData->uiDirection;
    }
};

template <class Goal, class Policy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public Goal, public Policy {
public:
    virtual CombatAStarNode *AddNode(const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink, CombatAStarNode *apParentNode, float afCostMult);
};

static inline unsigned MakeKey(const CombatNavmeshSearchNode &arNode, unsigned auiLayer)
{
    return auiLayer | (((int)arNode.position.y & 0x3fff) << 4) | (((int)arNode.position.x << 18) & 0xfffc0000);
}

static inline float GetDistance(const NiPoint3 &a, const NiPoint3 &b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

// src: PC_PDB_2019 0x14112a1b0
template <>
CombatAStarNode *CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank> >::AddNode(const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink, CombatAStarNode *apParentNode, float afCostMult)
{
    const CombatNavmeshSearchNode &parentNode = apParentNode->NodeData;
    float fCost = CalculateCost(parentNode, arNode, arLink, GetDistance(parentNode.position, arNode.position));
    if (fCost > 1073741824.0f)
        fCost = 1073741824.0f;
    else if (fCost < 0.0f)
        fCost = 0.0f;
    fCost = fCost * afCostMult + apParentNode->fCost;
    unsigned uiKey = MakeKey(arNode, GetLayer());
    CombatAStarNode *pnode = AStarSearch::AddNode(uiKey, arNode, fCost, GetHeuristic(arNode));
    if (pnode) {
        pnode->pParentAStarNode = apParentNode;
        pnode->ParentLink = arLink;
    }
    return pnode;
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel

// @f4 0x14112a360  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank {
extern SettingT<GameSettingCollection> fCombatPathingAddNodeMaxCost;

class NiPoint3 {
public:
    float x, y, z;

    float Distance(const NiPoint3& other) const {
        float dx = x - other.x;
        float dy = y - other.y;
        float dz = z - other.z;
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex, Flags;
};

template<class Node, class Link>
class AStarNode {
public:
    float fCost, fHeuristic;
    Node NodeData;
    Link ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;

template<class T, unsigned int N> class BSTSmallArray;

// Virtual slots from the game vtables; this function uses none of them.
template<class Node, class Link, int Dimensions>
class AStarSearch {
public:
    virtual ~AStarSearch();
protected:
    virtual bool GetNodeConnections(const AStarNode<Node, Link>* apNode,
                                    BSTSmallArray<AStarNode<Node, Link>*, Dimensions>& arConnections) = 0;
    virtual void UnknownVirtual10() = 0;
public:
    AStarNode<Node, Link>* AddNode(unsigned __int64 key, const Node& node, float cost, float heuristic);
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    virtual SearchNode* AddStartNode(const BSFastNavmeshTriLocation& arLocation, float afCost);
    virtual void UnknownVirtual20();
    virtual SearchNode* AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
                                SearchNode* apParentNode, float afCostMult);
private:
    // Size 0x1D0 is from the PDB (offset of the CombatPathingGoalPolicyFlank base); the members are unknown.
    unsigned __int64 uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30;
    unsigned __int64 uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60;
    unsigned __int64 uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88, uiUnknown90;
    unsigned __int64 uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8, uiUnknownC0;
    unsigned __int64 uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8, uiUnknownF0;
    unsigned __int64 uiUnknownF8, uiUnknown100, uiUnknown108, uiUnknown110, uiUnknown118, uiUnknown120;
    unsigned __int64 uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140, uiUnknown148, uiUnknown150;
    unsigned __int64 uiUnknown158, uiUnknown160, uiUnknown168, uiUnknown170, uiUnknown178, uiUnknown180;
    unsigned __int64 uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0, uiUnknown1A8, uiUnknown1B0;
    unsigned __int64 uiUnknown1B8, uiUnknown1C0, uiUnknown1C8;  // +08..+1CF meaning unknown
};

// Size 0x38 is from the PDB. Only +0x18 is used here: the point the heuristic measures to (name inferred).
class CombatPathingGoalPolicyFlank {
protected:
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10;  // +00..+17 meaning unknown
    NiPoint3 goalPosition;
    float fUnknown24;                  // +24 meaning unknown
    unsigned __int64 uiUnknown28, uiUnknown30;  // +28..+37 meaning unknown
};

// Layouts unknown. Only the members this function reads are declared, at the offsets it reads.
struct UnknownLayerSource {
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;  // +00..+2F meaning unknown
    void* pUnknown30;                  // +30 meaning unknown
    unsigned short usUnknown38;        // +38 meaning unknown (0xFFFF tested)
    unsigned short usUnknown3A, usUnknown3C, usUnknown3E;  // +3A..+3F meaning unknown
    unsigned __int64 uiUnknown40;      // +40 meaning unknown
    unsigned uiFlags;                  // +48, the low 4 bits are used as the key layer
    unsigned uiUnknown4C;              // +4C meaning unknown
    void* pUnknown50;                  // +50 meaning unknown
    unsigned Layer() const {
        if (pUnknown50 && !pUnknown30 && usUnknown38 == 0xFFFF)
            return 15;
        return uiFlags & 15;
    }
};
struct UnknownSearchContext {
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;
    unsigned __int64 uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58;
    unsigned __int64 uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88;
    unsigned __int64 uiUnknown90, uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8;
    unsigned __int64 uiUnknownC0, uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8;
    unsigned __int64 uiUnknownF0, uiUnknownF8, uiUnknown100, uiUnknown108, uiUnknown110;  // +00..+117 meaning unknown
    UnknownLayerSource* pLayerSource;  // +118
    UnknownLayerSource* Source() const { return pLayerSource; }
};
struct CombatFlankingSearchData {
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;
    unsigned __int64 uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50;  // +00..+57 meaning unknown
    unsigned uiDirection;                  // +58
};

class CombatPathingSearchPolicyFlank {
protected:
    unsigned GetLayer() const {
        return pContext->pLayerSource ? pContext->Source()->Layer() : pDefault->uiDirection;
    }
    UnknownSearchContext* pContext;    // +00
    unsigned __int64 uiUnknown08, uiUnknown10;  // +08..+17 meaning unknown
    CombatFlankingSearchData* pDefault;     // +18
public:
    float CalculateCost(const CombatNavmeshSearchNode&, const CombatNavmeshSearchNode&,
                        const BSFastNavmeshEdgeHandle&, float);
};

template<class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual SearchNode* AddNode(const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&,
                                SearchNode*, float);
};

// src: PC_PDB_2019 0x14112a360
template<>
SearchNode* CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::AddNode(
    const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
    SearchNode* apParentNode, float afCostMult)
{
    const CombatNavmeshSearchNode& parentNode = apParentNode->NodeData;
    float distance = parentNode.Location.Distance(arNode.Location);
    float cost = CalculateCost(parentNode, arNode, arLink, distance);
    float maxCost = fCombatPathingAddNodeMaxCost.uValue.f;
    cost = cost > maxCost ? maxCost : (cost >= 0.0f ? cost : 0.0f);
    float totalCost = apParentNode->fCost + cost * afCostMult;

    unsigned layer = GetLayer();
    const NiPoint3& location = arNode.Location;
    int x = static_cast<int>(location.x);
    int y = static_cast<int>(location.y);
    unsigned key = layer | (((x & 0x3fff) << 18) | ((y & 0x3fff) << 4));

    typedef AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> Search;
    SearchNode* pnode = Search::AddNode(key, arNode, totalCost, arNode.Location.Distance(goalPosition));
    if (pnode) {
        pnode->pParentAStarNode = apParentNode;
        pnode->ParentLink.pNavmesh = arLink.pNavmesh;
        pnode->ParentLink.usTriangle = arLink.usTriangle;
        pnode->ParentLink.iEdgeIndex = arLink.iEdgeIndex;
    }
    return pnode;
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank

#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x14112c7e0  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel {

// Layouts used here follow the PC development symbols and the 1.10.163 code.
class NavMeshInfo;

// src: PC_PDB_2019 0x14112c7e0 (node and edge types)
struct BSFastNavmeshTriHandle
{
    NavMeshInfo *pNavMeshInfo;
    unsigned short usTriangleIndex;

    BSFastNavmeshTriHandle &operator=(const BSFastNavmeshTriHandle &rhs)
    {
        pNavMeshInfo = rhs.pNavMeshInfo;
        usTriangleIndex = rhs.usTriangleIndex;
        return *this;
    }
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int iEdgeIndex;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Position;

    void SetPosition(const NiPoint3 &position)
    {
        Position.x = position.x;
        Position.y = position.y;
        Position.z = position.z;
    }

    BSFastNavmeshTriLocation &operator=(const BSFastNavmeshTriLocation &rhs)
    {
        BSFastNavmeshTriHandle::operator=(rhs);
        SetPosition(rhs.Position);
        return *this;
    }
};

template <class T> class CombatFlagsT
{
    T flags;

  public:
    CombatFlagsT() : flags(0)
    {
    }
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
  public:
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    CombatFlagsT<char> Flags;

    CombatNavmeshSearchNode() : fDistance(0.0f), usUserData(0), ucGoalIndex(0), Flags()
    {
    }
};

template <class Node, class Link> class AStarNode
{
  public:
    float fCost;
    float fHeuristic;
    Node NodeData;
    Link ParentLink;
    unsigned __int64 iKey;
    AStarNode *pParentAStarNode;
    AStarNode **ppPrevNode;
    AStarNode *pNextNode;

    AStarNode() : fCost(0.0f), fHeuristic(0.0f), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0)
    {
    }
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;
typedef unsigned __int64 NodeKey;

// src: PC_PDB_2019 0x14087aef0
template <class T, class Allocator, unsigned BlockSize> class BSTObjectArena
{
    std::aligned_storage<0x40, 8>::type arenaState;

    void *Reserve();

  public:
    void Create(T *&out)
    {
        void *storage = Reserve();
        if (storage)
            out = ::new (storage) T;
        else
            out = 0;
    }
};

// src: PC_PDB_2019 0x14087d640
template <class Key, class Value, class Entry, class Allocator, unsigned PageSize, unsigned Options>
class BSTBTreePolicy
{
    struct Node
    {
        // A page reserves room for its child pointers, entry count, and alignment.
        enum
        {
            kEntryCapacity =
                (PageSize - sizeof(void *) - sizeof(unsigned)) / (sizeof(Entry) + sizeof(void *))
        };
        Entry Entries[kEntryCapacity];
        Node *pNodes[kEntryCapacity + 1];
        unsigned uiUsedEntries;
    };

    uint64_t treeState;
    Node *pRoot;

  public:
    bool SetAtImpl(const Key &key, const Value &value);

    // src: PC_PDB_2019 0x14085ae10 (Search<ExtractValueFunctor>)
  private:
    struct ExtractValueFunctor
    {
        Value &output;
        void operator()(const Entry &entry) const
        {
            output = entry.value;
        }
    };
    template <class Functor> static bool Search(const Node *node, const Key &key, Functor &visit)
    {
        do
        {
            unsigned lo = 0;
            const unsigned count = node->uiUsedEntries;
            unsigned hi = count;
            if (hi)
            {
                do
                {
                    unsigned mid = (lo + hi) / 2;
                    if (key <= node->Entries[mid].key)
                        hi = mid;
                    else
                        lo = mid + 1;
                } while (lo < hi);
                if (hi < count && node->Entries[hi].key == key)
                {
                    const Entry &entry = node->Entries[hi];
                    visit(entry);
                    return true;
                }
            }
            node = node->pNodes[hi];
        } while (node);
        return false;
    }

  public:
    bool Find(const Key &key, Value &value) const
    {
        ExtractValueFunctor extract = {value};
        return pRoot && Search(pRoot, key, extract);
    }
};

// src: PC_PDB_2019 0x14087d640 (AStarSearch and its map entry)
template <class Node, class Link, unsigned Flags> class AStarSearch
{
  protected:
    typedef AStarNode<Node, Link> SearchNode;
    struct MapEntry
    {
        NodeKey key;
        SearchNode *value;
    };

    std::aligned_storage<0x10, 8>::type searchHeader;
    BSTObjectArena<SearchNode, BSTObjectArenaHeapAlloc, 512> nodeArena;
    BSTBTreePolicy<NodeKey, SearchNode *, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> nodeMap;

    enum NodeUpdate
    {
        Created,
        Improved,
        Unchanged
    };
    static NodeUpdate UpdateNode(CombatAStarNode *&pnode, float cost)
    {
        if (cost >= pnode->fCost)
            return Unchanged;
        else
        {
            CombatAStarNode *existing = pnode;
            if (existing->ppPrevNode)
                *existing->ppPrevNode = existing->pNextNode;
            if (existing->pNextNode)
                existing->pNextNode->ppPrevNode = existing->ppPrevNode;
            existing->ppPrevNode = 0;
            existing->pNextNode = 0;
            pnode->fCost = cost;
            return Improved;
        }
    }
};

// src: reasoned name for the search bounds and distance limits
struct CombatPathingRequest
{
    std::aligned_storage<0x10, 8>::type requestState;
    NiPoint3 Start_Location_Location;
    std::aligned_storage<0x130, 4>::type filterState;
    float fSearchRadius;
    float fSearchDistance;
};

// src: PC_PDB_2019 0x14112c7e0 (search and policy base types)
// The state spans cover portions of the base layouts unused by node creation.
class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
    std::aligned_storage<0x110, 8>::type navmeshSearchState;

  protected:
    const CombatPathingRequest *pSearchLimits;

  private:
    std::aligned_storage<0x58, 8>::type navmeshSearchContext;
};

class CombatPathingGoalPolicyDistract
{
    std::aligned_storage<0x18, 8>::type goalState;

  protected:
    NiPoint3 GoalPosition;

  private:
    std::aligned_storage<0xc, 4>::type goalOptions;
};

// src: PC_PDB_2019 0x14111af30
class CombatPathingSearchPolicyFlank
{
  public:
    unsigned GetNodeKey(const CombatNavmeshSearchNode &node);
    float CalculateCost(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &node,
                        const BSFastNavmeshEdgeHandle &link, float distance);
};

class CombatPathingSearchPolicyDistract : public CombatPathingSearchPolicyFlank
{
    std::aligned_storage<0x58, 8>::type pathingCostState;

  protected:
    float fTunnelCost;
};

template <class Policy> class CombatPathingSearchPolicyTunnel : public Policy
{
  protected:
    float CalculateCost(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &node,
                        const BSFastNavmeshEdgeHandle &link, float distance)
    {
        if (link.usTriangleIndex == 0xffff)
            return this->fTunnelCost;
        return Policy::CalculateCost(parent, node, link, distance);
    }
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
  protected:
    CombatAStarNode *CreateNode(const CombatAStarNode *apParentNode, const CombatNavmeshSearchNode &arNode,
                                const BSFastNavmeshEdgeHandle &arLink);
};

extern const float real_7f7fffff;

// src: reasoned names for position and distance calculations
inline float SquaredDistance(const NiPoint3 &position, const NiPoint3 &origin)
{
    const float x = position.x - origin.x;
    const float y = position.y - origin.y;
    const float z = position.z - origin.z;
    return x * x + y * y + z * z;
}

inline float Distance(const NiPoint3 &position, const NiPoint3 &origin)
{
    return sqrtf(SquaredDistance(position, origin));
}

// src: PC_PDB_2019 0x14112c7e0
template <class GoalPolicy, class SearchPolicy>
CombatAStarNode *CombatNavmeshSearchT<GoalPolicy, SearchPolicy>::CreateNode(
    const CombatAStarNode *apParentNode, const CombatNavmeshSearchNode &arNode,
    const BSFastNavmeshEdgeHandle &arLink)
{
    CombatAStarNode *pnode = 0;
    if (apParentNode)
    {
        const CombatPathingRequest *limits = pSearchLimits;
        const float radius = limits->fSearchRadius;
        if (radius >= real_7f7fffff ||
            !(SquaredDistance(arNode.Position, limits->Start_Location_Location) > radius * radius))
        {
            const float length = Distance(arNode.Position, apParentNode->NodeData.Position);
            const float distance = length + apParentNode->NodeData.fDistance;
            if (!(distance > limits->fSearchDistance))
            {
                float cost = CalculateCost(apParentNode->NodeData, arNode, arLink, length);
                if (!(cost >= real_7f7fffff))
                {
                    cost += apParentNode->fCost;
                    const NodeKey key = GetNodeKey(arNode);
                    NodeUpdate update;
                    bool found = nodeMap.Find(key, pnode);
                    if (found)
                    {
                        update = UpdateNode(pnode, cost);
                    }
                    else
                    {
                        nodeArena.Create(pnode);
                        pnode->iKey = key;
                        pnode->fCost = cost;
                        nodeMap.SetAtImpl(key, pnode);
                        update = Created;
                    }

                    switch (update)
                    {
                    case Created:
                        pnode->NodeData = arNode;
                        pnode->NodeData.fDistance = distance;
                        pnode->fHeuristic = Distance(arNode.Position, GoalPosition);
                        pnode->ParentLink = arLink;
                        break;
                    case Improved:
                        pnode->ParentLink = arLink;
                        pnode->NodeData.SetPosition(arNode.Position);
                        pnode->NodeData.fDistance = distance;
                        break;
                    default:
                        pnode = 0;
                        break;
                    }
                }
            }
        }
    }
    return pnode;
}

template CombatAStarNode *CombatNavmeshSearchT<
    CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract>>::
    CreateNode(const CombatAStarNode *, const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &);
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel

// @f4 0x14112cbb0  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract {
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  CombatNavmeshSearchNode() : distance(0), edge(0), depth(0), flags(0) {}
  CombatNavmeshSearchNode &operator=(const CombatNavmeshSearchNode &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  float fCost, fHeuristic;
  CombatNavmeshSearchNode NodeData;
  BSFastNavmeshEdgeHandle ParentLink;
  PathKey iKey;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pParentAStarNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle **ppPrevNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pNextNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle()
      : fCost(0), fHeuristic(0), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0) {}
};
struct AStarSearch_MapEntry {
  PathKey First;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *Second;
};
struct BSTBTreePolicy_Node {
  AStarSearch_MapEntry Entries[84];
  BSTBTreePolicy_Node *pNodes[85];
  unsigned uiUsedEntries;
};
// A full page holds 84 ordered key and node pairs and 85 children.
struct BSTBTreePolicy {
  unsigned uiActiveEntry, uiAllocatedSize;
  BSTBTreePolicy_Node *pRoot;
  BSTBTreePolicy_Node *pAvailNodes;
  bool find(const PathKey &key, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *&node) const {
    for (BSTBTreePolicy_Node *page = pRoot; page;) {
      unsigned first = 0, last = page->uiUsedEntries;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->Entries[mid].First)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->uiUsedEntries && page->Entries[last].First == key) {
          node = page->Entries[last].Second;
          return true;
        }
      }
      page = page->pNodes[last];
    }
    return false;
  }
};
struct CostPolicy;
extern float CombatPathingSearchPolicyFlank_CalculateCost(CostPolicy &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
extern unsigned CombatPathingSearchPolicyFlank_GetNodeKey(CostPolicy &, const CombatNavmeshSearchNode &);
struct CostPolicy { unsigned char state; };
struct Frontier {
  char pool[0x40];
  BSTBTreePolicy index;
};
struct CombatNavmeshSearchT {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *spRequest;
  char settings[0x70];
  PathPoint Goal_Location;
  char goalOptions[12];
  CostPolicy policy;
};
extern const float real_7f7fffff;
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(BSTBTreePolicy *, const PathKey &, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *const &);

enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *&node, float cost) {
  if (cost >= node->fCost)
    return Unchanged;
  else {
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *old = node;
    if (old->ppPrevNode)
      *old->ppPrevNode = old->pNextNode;
    if (old->pNextNode)
      old->pNextNode->ppPrevNode = old->ppPrevNode;
    old->ppPrevNode = 0;
    old->pNextNode = 0;
    node->fCost = cost;
    return Improved;
  }
}
AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract(CombatNavmeshSearchT *search, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *source,
                          const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink) {
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *node = 0;
  if (source) {
    SearchLimits *limits = search->spRequest;
    if (limits->radius >= FLT_MAX ||
        arNode.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(arNode.position.squaredDistance(source->NodeData.position));
      float distance = length + source->NodeData.distance;
      if (distance <= limits->distance) {
        float cost = CombatPathingSearchPolicyFlank_CalculateCost(search->policy, source->NodeData, arNode, arLink, length);
        if (cost < real_7f7fffff) {
          cost += source->fCost;
          PathKey key = CombatPathingSearchPolicyFlank_GetNodeKey(search->policy, arNode);
          NodeUpdate status;
          if (search->frontierState.index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve_CombatNavmeshSearchNode(search->frontierState.pool);
            node = storage ? ::new (storage) AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle : 0;
            node->iKey = key;
            node->fCost = cost;
            BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(&search->frontierState.index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->NodeData = arNode;
            node->NodeData.distance = distance;
            node->fHeuristic =
                sqrtf(arNode.position.squaredDistance(search->Goal_Location));
            node->ParentLink = arLink;
            break;
          case Improved:
            node->ParentLink = arLink;
            node->NodeData.position = arNode.position;
            node->NodeData.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract

// @f4 0x14112cf60  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel {

// Layouts used here follow the PC development symbols and the 1.10.163 code.

// src: PC_PDB_2019 0x14112cf60 (node and edge types)
struct BSFastNavmeshTriHandle
{
    NavMeshInfo *pNavMeshInfo;
    unsigned short usTriangleIndex;

    BSFastNavmeshTriHandle &operator=(const BSFastNavmeshTriHandle &rhs)
    {
        pNavMeshInfo = rhs.pNavMeshInfo;
        usTriangleIndex = rhs.usTriangleIndex;
        return *this;
    }
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int iEdgeIndex;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Position;

    void SetPosition(const NiPoint3 &position)
    {
        Position.x = position.x;
        Position.y = position.y;
        Position.z = position.z;
    }

    BSFastNavmeshTriLocation &operator=(const BSFastNavmeshTriLocation &rhs)
    {
        BSFastNavmeshTriHandle::operator=(rhs);
        SetPosition(rhs.Position);
        return *this;
    }
};

template <class T> class CombatFlagsT
{
    T flags;

  public:
    CombatFlagsT() : flags(0)
    {
    }
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
  public:
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    CombatFlagsT<char> Flags;

    CombatNavmeshSearchNode() : fDistance(0.0f), usUserData(0), ucGoalIndex(0), Flags()
    {
    }
};

template <class Node, class Link> class AStarNode
{
  public:
    float fCost;
    float fHeuristic;
    Node NodeData;
    Link ParentLink;
    unsigned __int64 iKey;
    AStarNode *pParentAStarNode;
    AStarNode **ppPrevNode;
    AStarNode *pNextNode;

    AStarNode() : fCost(0.0f), fHeuristic(0.0f), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0)
    {
    }
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;
typedef unsigned __int64 NodeKey;

// src: PC_PDB_2019 0x14087aef0
template <class T, class Allocator, unsigned BlockSize> class BSTObjectArena
{
    std::aligned_storage<0x40, 8>::type arenaState;

    void *Reserve();

  public:
    void Create(T *&out)
    {
        void *storage = Reserve();
        if (storage)
            out = ::new (storage) T;
        else
            out = 0;
    }
};

// src: PC_PDB_2019 0x14087d640
template <class Key, class Value, class Entry, class Allocator, unsigned PageSize, unsigned Options>
class BSTBTreePolicy
{
    struct Node
    {
        // A page reserves room for its child pointers, entry count, and alignment.
        enum
        {
            kEntryCapacity =
                (PageSize - sizeof(void *) - sizeof(unsigned)) / (sizeof(Entry) + sizeof(void *))
        };
        Entry Entries[kEntryCapacity];
        Node *pNodes[kEntryCapacity + 1];
        unsigned uiUsedEntries;
    };

    uint64_t treeState;
    Node *pRoot;

  public:
    bool SetAtImpl(const Key &key, const Value &value);

    // src: PC_PDB_2019 0x14085ae10 (Search<ExtractValueFunctor>)
  private:
    struct ExtractValueFunctor
    {
        Value &output;
        void operator()(const Entry &entry) const
        {
            output = entry.value;
        }
    };
    template <class Functor> static bool Search(const Node *node, const Key &key, Functor &visit)
    {
        do
        {
            unsigned lo = 0;
            const unsigned count = node->uiUsedEntries;
            unsigned hi = count;
            if (hi)
            {
                do
                {
                    unsigned mid = (lo + hi) / 2;
                    if (key <= node->Entries[mid].key)
                        hi = mid;
                    else
                        lo = mid + 1;
                } while (lo < hi);
                if (hi < count && node->Entries[hi].key == key)
                {
                    const Entry &entry = node->Entries[hi];
                    visit(entry);
                    return true;
                }
            }
            node = node->pNodes[hi];
        } while (node);
        return false;
    }

  public:
    bool Find(const Key &key, Value &value) const
    {
        ExtractValueFunctor extract = {value};
        return pRoot && Search(pRoot, key, extract);
    }
};

// src: PC_PDB_2019 0x14087d640 (AStarSearch and its map entry)
template <class Node, class Link, unsigned Flags> class AStarSearch
{
  protected:
    typedef AStarNode<Node, Link> SearchNode;
    struct MapEntry
    {
        NodeKey key;
        SearchNode *value;
    };

    std::aligned_storage<0x10, 8>::type searchHeader;
    BSTObjectArena<SearchNode, BSTObjectArenaHeapAlloc, 512> nodeArena;
    BSTBTreePolicy<NodeKey, SearchNode *, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> nodeMap;

    enum NodeUpdate
    {
        Created,
        Improved,
        Unchanged
    };
    static NodeUpdate UpdateNode(CombatAStarNode *&pnode, float cost)
    {
        if (cost >= pnode->fCost)
            return Unchanged;
        else
        {
            CombatAStarNode *existing = pnode;
            if (existing->ppPrevNode)
                *existing->ppPrevNode = existing->pNextNode;
            if (existing->pNextNode)
                existing->pNextNode->ppPrevNode = existing->ppPrevNode;
            existing->ppPrevNode = 0;
            existing->pNextNode = 0;
            pnode->fCost = cost;
            return Improved;
        }
    }
};

// src: reasoned name for the search bounds and distance limits
struct CombatPathingRequest
{
    std::aligned_storage<0x10, 8>::type requestState;
    NiPoint3 Start_Location_Location;
    std::aligned_storage<0x130, 4>::type filterState;
    float fSearchRadius;
    float fSearchDistance;
};

// src: PC_PDB_2019 0x14112cf60 (search and policy base types)
// The state spans cover portions of the base layouts unused by node creation.
class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
    std::aligned_storage<0x110, 8>::type navmeshSearchState;

  protected:
    const CombatPathingRequest *pSearchLimits;

  private:
    std::aligned_storage<0x58, 8>::type navmeshSearchContext;
};

class CombatPathingGoalPolicyFlank
{
    std::aligned_storage<0x18, 8>::type goalState;

  protected:
    NiPoint3 GoalPosition;

  private:
    std::aligned_storage<0x14, 4>::type goalOptions;
};

// src: PC_PDB_2019 0x14111af30
class CombatPathingSearchPolicyFlank
{
  public:
    unsigned GetNodeKey(const CombatNavmeshSearchNode &node);
    float CalculateCost(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &node,
                        const BSFastNavmeshEdgeHandle &link, float distance);

  private:
    std::aligned_storage<0x58, 8>::type pathingCostState;

  protected:
    float fTunnelCost;
};

template <class Policy> class CombatPathingSearchPolicyTunnel : public Policy
{
  protected:
    float CalculateCost(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &node,
                        const BSFastNavmeshEdgeHandle &link, float distance)
    {
        if (link.usTriangleIndex == 0xffff)
            return this->fTunnelCost;
        return Policy::CalculateCost(parent, node, link, distance);
    }
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
  protected:
    CombatAStarNode *CreateNode(const CombatAStarNode *apParentNode, const CombatNavmeshSearchNode &arNode,
                                const BSFastNavmeshEdgeHandle &arLink);
};

extern const float real_7f7fffff;

// src: reasoned names for position and distance calculations
inline float SquaredDistance(const NiPoint3 &position, const NiPoint3 &origin)
{
    const float x = position.x - origin.x;
    const float y = position.y - origin.y;
    const float z = position.z - origin.z;
    return x * x + y * y + z * z;
}

inline float Distance(const NiPoint3 &position, const NiPoint3 &origin)
{
    return sqrtf(SquaredDistance(position, origin));
}

// src: PC_PDB_2019 0x14112cf60
template <class GoalPolicy, class SearchPolicy>
CombatAStarNode *CombatNavmeshSearchT<GoalPolicy, SearchPolicy>::CreateNode(
    const CombatAStarNode *apParentNode, const CombatNavmeshSearchNode &arNode,
    const BSFastNavmeshEdgeHandle &arLink)
{
    CombatAStarNode *pnode = 0;
    if (apParentNode)
    {
        const CombatPathingRequest *limits = pSearchLimits;
        const float radius = limits->fSearchRadius;
        if (radius >= real_7f7fffff ||
            !(SquaredDistance(arNode.Position, limits->Start_Location_Location) > radius * radius))
        {
            const float length = Distance(arNode.Position, apParentNode->NodeData.Position);
            const float distance = length + apParentNode->NodeData.fDistance;
            if (!(distance > limits->fSearchDistance))
            {
                float cost = CalculateCost(apParentNode->NodeData, arNode, arLink, length);
                if (!(cost >= real_7f7fffff))
                {
                    cost += apParentNode->fCost;
                    const NodeKey key = GetNodeKey(arNode);
                    NodeUpdate update;
                    bool found = nodeMap.Find(key, pnode);
                    if (found)
                    {
                        update = UpdateNode(pnode, cost);
                    }
                    else
                    {
                        nodeArena.Create(pnode);
                        pnode->iKey = key;
                        pnode->fCost = cost;
                        nodeMap.SetAtImpl(key, pnode);
                        update = Created;
                    }

                    switch (update)
                    {
                    case Created:
                        pnode->NodeData = arNode;
                        pnode->NodeData.fDistance = distance;
                        pnode->fHeuristic = Distance(arNode.Position, GoalPosition);
                        pnode->ParentLink = arLink;
                        break;
                    case Improved:
                        pnode->ParentLink = arLink;
                        pnode->NodeData.SetPosition(arNode.Position);
                        pnode->NodeData.fDistance = distance;
                        break;
                    default:
                        pnode = 0;
                        break;
                    }
                }
            }
        }
    }
    return pnode;
}

template CombatAStarNode *CombatNavmeshSearchT<
    CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank>>::
    CreateNode(const CombatAStarNode *, const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &);
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel

// @f4 0x14112d330  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank {
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  CombatNavmeshSearchNode() : distance(0), edge(0), depth(0), flags(0) {}
  CombatNavmeshSearchNode &operator=(const CombatNavmeshSearchNode &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  float fCost, fHeuristic;
  CombatNavmeshSearchNode NodeData;
  BSFastNavmeshEdgeHandle ParentLink;
  PathKey iKey;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pParentAStarNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle **ppPrevNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pNextNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle()
      : fCost(0), fHeuristic(0), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0) {}
};
struct AStarSearch_MapEntry {
  PathKey First;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *Second;
};
struct BSTBTreePolicy_Node {
  AStarSearch_MapEntry Entries[84];
  BSTBTreePolicy_Node *pNodes[85];
  unsigned uiUsedEntries;
};
// A full page holds 84 ordered key and node pairs and 85 children.
struct BSTBTreePolicy {
  unsigned uiActiveEntry, uiAllocatedSize;
  BSTBTreePolicy_Node *pRoot;
  BSTBTreePolicy_Node *pAvailNodes;
  bool find(const PathKey &key, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *&node) const {
    for (BSTBTreePolicy_Node *page = pRoot; page;) {
      unsigned first = 0, last = page->uiUsedEntries;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->Entries[mid].First)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->uiUsedEntries && page->Entries[last].First == key) {
          node = page->Entries[last].Second;
          return true;
        }
      }
      page = page->pNodes[last];
    }
    return false;
  }
};
struct CostPolicy;
extern float CombatPathingSearchPolicyFlank_CalculateCost(CostPolicy &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
extern unsigned CombatPathingSearchPolicyFlank_GetNodeKey(CostPolicy &, const CombatNavmeshSearchNode &);
struct CostPolicy { unsigned char state; };
struct Frontier {
  char pool[0x40];
  BSTBTreePolicy index;
};
struct CombatNavmeshSearchT {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *spRequest;
  char settings[0x70];
  PathPoint Goal_Location;
  char goalOptions[20];
  CostPolicy policy;
};
extern const float real_7f7fffff;
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(BSTBTreePolicy *, const PathKey &, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *const &);

enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *&node, float cost) {
  if (cost >= node->fCost)
    return Unchanged;
  else {
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *old = node;
    if (old->ppPrevNode)
      *old->ppPrevNode = old->pNextNode;
    if (old->pNextNode)
      old->pNextNode->ppPrevNode = old->ppPrevNode;
    old->ppPrevNode = 0;
    old->pNextNode = 0;
    node->fCost = cost;
    return Improved;
  }
}
AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank(CombatNavmeshSearchT *search, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *source,
                          const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink) {
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *node = 0;
  if (source) {
    SearchLimits *limits = search->spRequest;
    if (limits->radius >= FLT_MAX ||
        arNode.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(arNode.position.squaredDistance(source->NodeData.position));
      float distance = length + source->NodeData.distance;
      if (distance <= limits->distance) {
        float cost = CombatPathingSearchPolicyFlank_CalculateCost(search->policy, source->NodeData, arNode, arLink, length);
        if (cost < real_7f7fffff) {
          cost += source->fCost;
          PathKey key = CombatPathingSearchPolicyFlank_GetNodeKey(search->policy, arNode);
          NodeUpdate status;
          if (search->frontierState.index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve_CombatNavmeshSearchNode(search->frontierState.pool);
            node = storage ? ::new (storage) AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle : 0;
            node->iKey = key;
            node->fCost = cost;
            BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(&search->frontierState.index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->NodeData = arNode;
            node->NodeData.distance = distance;
            node->fHeuristic =
                sqrtf(arNode.position.squaredDistance(search->Goal_Location));
            node->ParentLink = arLink;
            break;
          case Improved:
            node->ParentLink = arLink;
            node->NodeData.position = arNode.position;
            node->NodeData.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank

// @f4 0x1411303d0  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathTriangle {
  class BSNavmesh *pNavMesh;
  unsigned short usTriangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : pNavMesh(m), usTriangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return pNavMesh == p.pNavMesh && usTriangle == p.usTriangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    pNavMesh = p.pNavMesh;
    usTriangle = p.usTriangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : pNavMesh(p.pNavMesh), usTriangle(p.usTriangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 Location;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), Location(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), iEdgeIndex(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && iEdgeIndex == e.iEdgeIndex;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float fCost, fHeuristic;
  Node NodeData;
  Edge ParentLink;
  unsigned __int64 iKey;
  AStarNode *parent;
  AStarNode **ppPrevNode;
  AStarNode *pNextNode;
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *Vertices_pBuffer;
  char vertexStorage[16];
  BSNavmeshTriangle *Triangles_pBuffer;
  char triangleStorage[8];
  unsigned Triangles_iSize;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = Triangles_pBuffer[triangle];
    NiPoint3 center(Vertices_pBuffer[t.Vertices[0]]);
    center += Vertices_pBuffer[t.Vertices[1]];
    center += Vertices_pBuffer[t.Vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach_lambda_65d78d84(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_65d78d84(this, visitor) == BSContainer::Continue;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float ActorAttributes_fRadius;
  char agentData[0x94];
  CombatPathingSearchArea *spSearchArea;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct CombatPathBuilder {
  char requestState[0x60];
  BlockedEdgeList BadLinkArray;
};
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  char state[0x2f];
  unsigned char NodeData_Flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pLastSearchedNode;
  char searchData[0x48];
  CombatPathBuilder *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatObject;
class CombatPathingGoalPolicyDistract : public CombatPathingGoalPolicy {
  BSFastNavmeshTriLocation GoalLocation;
  CombatObject *pDistraction;
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
class CombatPathingSearchPolicyDistract : public CombatPathingSearchPolicyStandard {};
extern bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float fCombatPathingLocationCenterOffsetMult_uValue_str;
extern const float real_38d1b717;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable, this};
    unsigned index = BSTArrayBase_AddUninitialized(
        &count, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
template <class S>
class CombatPathingSearchPolicyTunnel : public S {
public:
  bool GetNodeConnections(const SearchNode *apNode, ConnectionArray &arNodeArray) throw();
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x1411303d0
template <>
bool CombatNavmeshSearchT<
    CombatPathingGoalPolicyDistract,
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract>>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(pLastSearchedNode->NodeData_Flags & 1) &&
      !CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract>::
          GetNodeConnections(apNode, nodeArray)) {
    const PathTriangle &parent = source.parent ? source.parent->NodeData.surface
                                               : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(source.NodeData.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->BadLinkArray.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices_NiPoint3(hmatchingEdge.surface.pNavMesh, hmatchingEdge.surface.usTriangle,
                    hmatchingEdge.iEdgeIndex, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 point = edgeVertexArray[0];
      NiPoint3 delta = edgeVertexArray[1] - point;
      float fvecSquaredLength = delta.dot(delta);
      float projection = (source.NodeData.position - point).dot(delta) /
                         (fvecSquaredLength > real_38d1b717 ? fvecSquaredLength : real_38d1b717);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      delta *= projection;
      point += delta;
      point += (dest.pNavMesh->GetCenter(dest.usTriangle) - point) * fCombatPathingLocationCenterOffsetMult_uValue_str;
      if (spRequest->spSearchArea &&
          !spRequest->spSearchArea->Contains(point, spRequest->ActorAttributes_fRadius))
        continue;
      BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.pNavMesh, dest.usTriangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  pLastSearchedNode->NodeData_Flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel

// @f4 0x1411309c0  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathTriangle {
  class BSNavmesh *pNavMesh;
  unsigned short usTriangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : pNavMesh(m), usTriangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return pNavMesh == p.pNavMesh && usTriangle == p.usTriangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    pNavMesh = p.pNavMesh;
    usTriangle = p.usTriangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : pNavMesh(p.pNavMesh), usTriangle(p.usTriangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 Location;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), Location(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), iEdgeIndex(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && iEdgeIndex == e.iEdgeIndex;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float fCost, fHeuristic;
  Node NodeData;
  Edge ParentLink;
  unsigned __int64 iKey;
  AStarNode *parent;
  AStarNode **ppPrevNode;
  AStarNode *pNextNode;
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *Vertices_pBuffer;
  char vertexStorage[16];
  BSNavmeshTriangle *Triangles_pBuffer;
  char triangleStorage[8];
  unsigned Triangles_iSize;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = Triangles_pBuffer[triangle];
    NiPoint3 center(Vertices_pBuffer[t.Vertices[0]]);
    center += Vertices_pBuffer[t.Vertices[1]];
    center += Vertices_pBuffer[t.Vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach_lambda_65d78d84(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_65d78d84(this, visitor) == BSContainer::Continue;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float ActorAttributes_fRadius;
  char agentData[0x94];
  CombatPathingSearchArea *spSearchArea;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct CombatPathBuilder {
  char requestState[0x60];
  BlockedEdgeList BadLinkArray;
};
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  char state[0x2f];
  unsigned char NodeData_Flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pLastSearchedNode;
  char searchData[0x48];
  CombatPathBuilder *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatObject;
class CombatPathingGoalPolicyDistract : public CombatPathingGoalPolicy {
  BSFastNavmeshTriLocation GoalLocation;
  CombatObject *pDistraction;
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
extern bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float fCombatPathingLocationCenterOffsetMult_uValue_str;
extern const float real_38d1b717;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable, this};
    unsigned index = BSTArrayBase_AddUninitialized(
        &count, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
class CombatPathingSearchPolicyDistract : public CombatPathingSearchPolicyStandard {
public:
  bool GetNodeConnections(const SearchNode *apNode, ConnectionArray &arNodeArray) throw();
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x1411309c0
template <>
bool CombatNavmeshSearchT<
    CombatPathingGoalPolicyDistract,
    CombatPathingSearchPolicyDistract>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(pLastSearchedNode->NodeData_Flags & 1) &&
      !CombatPathingSearchPolicyDistract::
          GetNodeConnections(apNode, nodeArray)) {
    const PathTriangle &parent = source.parent ? source.parent->NodeData.surface
                                               : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(source.NodeData.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->BadLinkArray.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices_NiPoint3(hmatchingEdge.surface.pNavMesh, hmatchingEdge.surface.usTriangle,
                    hmatchingEdge.iEdgeIndex, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 point = edgeVertexArray[0];
      NiPoint3 delta = edgeVertexArray[1] - point;
      float fvecSquaredLength = delta.dot(delta);
      float projection = (source.NodeData.position - point).dot(delta) /
                         (fvecSquaredLength > real_38d1b717 ? fvecSquaredLength : real_38d1b717);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      delta *= projection;
      point += delta;
      point += (dest.pNavMesh->GetCenter(dest.usTriangle) - point) * fCombatPathingLocationCenterOffsetMult_uValue_str;
      if (spRequest->spSearchArea &&
          !spRequest->spSearchArea->Contains(point, spRequest->ActorAttributes_fRadius))
        continue;
      BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.pNavMesh, dest.usTriangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  pLastSearchedNode->NodeData_Flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract

// @f4 0x141130fb0  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathTriangle {
  class BSNavmesh *pNavMesh;
  unsigned short usTriangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : pNavMesh(m), usTriangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return pNavMesh == p.pNavMesh && usTriangle == p.usTriangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    pNavMesh = p.pNavMesh;
    usTriangle = p.usTriangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : pNavMesh(p.pNavMesh), usTriangle(p.usTriangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 Location;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), Location(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), iEdgeIndex(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && iEdgeIndex == e.iEdgeIndex;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float fCost, fHeuristic;
  Node NodeData;
  Edge ParentLink;
  unsigned __int64 iKey;
  AStarNode *parent;
  AStarNode **ppPrevNode;
  AStarNode *pNextNode;
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *Vertices_pBuffer;
  char vertexStorage[16];
  BSNavmeshTriangle *Triangles_pBuffer;
  char triangleStorage[8];
  unsigned Triangles_iSize;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = Triangles_pBuffer[triangle];
    NiPoint3 center(Vertices_pBuffer[t.Vertices[0]]);
    center += Vertices_pBuffer[t.Vertices[1]];
    center += Vertices_pBuffer[t.Vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach_lambda_65d78d84(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_65d78d84(this, visitor) == BSContainer::Continue;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float ActorAttributes_fRadius;
  char agentData[0x94];
  CombatPathingSearchArea *spSearchArea;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct CombatPathBuilder {
  char requestState[0x60];
  BlockedEdgeList BadLinkArray;
};
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  char state[0x2f];
  unsigned char NodeData_Flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pLastSearchedNode;
  char searchData[0x48];
  CombatPathBuilder *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatObject;
class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicy {
  BSFastNavmeshTriLocation GoalLocation;
  CombatObject *pTarget;
  CombatObject *pFlankTarget;
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard {};
extern bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float fCombatPathingLocationCenterOffsetMult_uValue_str;
extern const float real_38d1b717;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable, this};
    unsigned index = BSTArrayBase_AddUninitialized(
        &count, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
template <class S>
class CombatPathingSearchPolicyTunnel : public S {
public:
  bool GetNodeConnections(const SearchNode *apNode, ConnectionArray &arNodeArray) throw();
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x141130fb0
template <>
bool CombatNavmeshSearchT<
    CombatPathingGoalPolicyFlank,
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank>>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(pLastSearchedNode->NodeData_Flags & 1) &&
      !CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank>::
          GetNodeConnections(apNode, nodeArray)) {
    const PathTriangle &parent = source.parent ? source.parent->NodeData.surface
                                               : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(source.NodeData.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->BadLinkArray.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices_NiPoint3(hmatchingEdge.surface.pNavMesh, hmatchingEdge.surface.usTriangle,
                    hmatchingEdge.iEdgeIndex, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 point = edgeVertexArray[0];
      NiPoint3 delta = edgeVertexArray[1] - point;
      float fvecSquaredLength = delta.dot(delta);
      float projection = (source.NodeData.position - point).dot(delta) /
                         (fvecSquaredLength > real_38d1b717 ? fvecSquaredLength : real_38d1b717);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      delta *= projection;
      point += delta;
      point += (dest.pNavMesh->GetCenter(dest.usTriangle) - point) * fCombatPathingLocationCenterOffsetMult_uValue_str;
      if (spRequest->spSearchArea &&
          !spRequest->spSearchArea->Contains(point, spRequest->ActorAttributes_fRadius))
        continue;
      BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.pNavMesh, dest.usTriangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  pLastSearchedNode->NodeData_Flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel

// @f4 0x1411315a0  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathTriangle {
  class BSNavmesh *pNavMesh;
  unsigned short usTriangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : pNavMesh(m), usTriangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return pNavMesh == p.pNavMesh && usTriangle == p.usTriangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    pNavMesh = p.pNavMesh;
    usTriangle = p.usTriangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : pNavMesh(p.pNavMesh), usTriangle(p.usTriangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 Location;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), Location(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), iEdgeIndex(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && iEdgeIndex == e.iEdgeIndex;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float fCost, fHeuristic;
  Node NodeData;
  Edge ParentLink;
  unsigned __int64 iKey;
  AStarNode *parent;
  AStarNode **ppPrevNode;
  AStarNode *pNextNode;
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *Vertices_pBuffer;
  char vertexStorage[16];
  BSNavmeshTriangle *Triangles_pBuffer;
  char triangleStorage[8];
  unsigned Triangles_iSize;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = Triangles_pBuffer[triangle];
    NiPoint3 center(Vertices_pBuffer[t.Vertices[0]]);
    center += Vertices_pBuffer[t.Vertices[1]];
    center += Vertices_pBuffer[t.Vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach_lambda_65d78d84(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_65d78d84(this, visitor) == BSContainer::Continue;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float ActorAttributes_fRadius;
  char agentData[0x94];
  CombatPathingSearchArea *spSearchArea;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct CombatPathBuilder {
  char requestState[0x60];
  BlockedEdgeList BadLinkArray;
};
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  char state[0x2f];
  unsigned char NodeData_Flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pLastSearchedNode;
  char searchData[0x48];
  CombatPathBuilder *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatObject;
class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicy {
  BSFastNavmeshTriLocation GoalLocation;
  CombatObject *pTarget;
  CombatObject *pFlankTarget;
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
extern bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float fCombatPathingLocationCenterOffsetMult_uValue_str;
extern const float real_38d1b717;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable, this};
    unsigned index = BSTArrayBase_AddUninitialized(
        &count, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard {
public:
  bool GetNodeConnections(const SearchNode *apNode, ConnectionArray &arNodeArray) throw();
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x1411315a0
template <>
bool CombatNavmeshSearchT<
    CombatPathingGoalPolicyFlank,
    CombatPathingSearchPolicyFlank>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(pLastSearchedNode->NodeData_Flags & 1) &&
      !CombatPathingSearchPolicyFlank::
          GetNodeConnections(apNode, nodeArray)) {
    const PathTriangle &parent = source.parent ? source.parent->NodeData.surface
                                               : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(source.NodeData.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->BadLinkArray.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices_NiPoint3(hmatchingEdge.surface.pNavMesh, hmatchingEdge.surface.usTriangle,
                    hmatchingEdge.iEdgeIndex, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 point = edgeVertexArray[0];
      NiPoint3 delta = edgeVertexArray[1] - point;
      float fvecSquaredLength = delta.dot(delta);
      float projection = (source.NodeData.position - point).dot(delta) /
                         (fvecSquaredLength > real_38d1b717 ? fvecSquaredLength : real_38d1b717);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      delta *= projection;
      point += delta;
      point += (dest.pNavMesh->GetCenter(dest.usTriangle) - point) * fCombatPathingLocationCenterOffsetMult_uValue_str;
      if (spRequest->spSearchArea &&
          !spRequest->spSearchArea->Contains(point, spRequest->ActorAttributes_fRadius))
        continue;
      BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.pNavMesh, dest.usTriangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  pLastSearchedNode->NodeData_Flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank

// @f4 0x141131b90  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathTriangle {
  class BSNavmesh *pNavMesh;
  unsigned short usTriangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : pNavMesh(m), usTriangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return pNavMesh == p.pNavMesh && usTriangle == p.usTriangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    pNavMesh = p.pNavMesh;
    usTriangle = p.usTriangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : pNavMesh(p.pNavMesh), usTriangle(p.usTriangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 Location;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), Location(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), iEdgeIndex(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && iEdgeIndex == e.iEdgeIndex;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float fCost, fHeuristic;
  Node NodeData;
  Edge ParentLink;
  unsigned __int64 iKey;
  AStarNode *parent;
  AStarNode **ppPrevNode;
  AStarNode *pNextNode;
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *Vertices_pBuffer;
  char vertexStorage[16];
  BSNavmeshTriangle *Triangles_pBuffer;
  char triangleStorage[8];
  unsigned Triangles_iSize;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = Triangles_pBuffer[triangle];
    NiPoint3 center(Vertices_pBuffer[t.Vertices[0]]);
    center += Vertices_pBuffer[t.Vertices[1]];
    center += Vertices_pBuffer[t.Vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach_lambda_65d78d84(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_65d78d84(this, visitor) == BSContainer::Continue;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float ActorAttributes_fRadius;
  char agentData[0x94];
  CombatPathingSearchArea *spSearchArea;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct CombatPathBuilder {
  char requestState[0x60];
  BlockedEdgeList BadLinkArray;
};
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  char state[0x2f];
  unsigned char NodeData_Flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pLastSearchedNode;
  char searchData[0x48];
  CombatPathBuilder *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
extern bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float fCombatPathingLocationCenterOffsetMult_uValue_str;
extern const float real_38d1b717;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable, this};
    unsigned index = BSTArrayBase_AddUninitialized(
        &count, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
template <class S>
class CombatPathingSearchPolicyTunnel : public S {
public:
  bool GetNodeConnections(const SearchNode *apNode, ConnectionArray &arNodeArray) throw();
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x141131b90
template <>
bool CombatNavmeshSearchT<
    CombatPathingGoalPolicyFlankDistant,
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(pLastSearchedNode->NodeData_Flags & 1) &&
      !CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::
          GetNodeConnections(apNode, nodeArray)) {
    const PathTriangle &parent = source.parent ? source.parent->NodeData.surface
                                               : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(source.NodeData.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->BadLinkArray.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices_NiPoint3(hmatchingEdge.surface.pNavMesh, hmatchingEdge.surface.usTriangle,
                    hmatchingEdge.iEdgeIndex, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 point = edgeVertexArray[0];
      NiPoint3 delta = edgeVertexArray[1] - point;
      float fvecSquaredLength = delta.dot(delta);
      float projection = (source.NodeData.position - point).dot(delta) /
                         (fvecSquaredLength > real_38d1b717 ? fvecSquaredLength : real_38d1b717);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      delta *= projection;
      point += delta;
      point += (dest.pNavMesh->GetCenter(dest.usTriangle) - point) * fCombatPathingLocationCenterOffsetMult_uValue_str;
      if (spRequest->spSearchArea &&
          !spRequest->spSearchArea->Contains(point, spRequest->ActorAttributes_fRadius))
        continue;
      BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.pNavMesh, dest.usTriangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  pLastSearchedNode->NodeData_Flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel

// @f4 0x141132180  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyStandard {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathTriangle {
  class BSNavmesh *pNavMesh;
  unsigned short usTriangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : pNavMesh(m), usTriangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return pNavMesh == p.pNavMesh && usTriangle == p.usTriangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    pNavMesh = p.pNavMesh;
    usTriangle = p.usTriangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : pNavMesh(p.pNavMesh), usTriangle(p.usTriangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 Location;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), Location(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), iEdgeIndex(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && iEdgeIndex == e.iEdgeIndex;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float fCost, fHeuristic;
  Node NodeData;
  Edge ParentLink;
  unsigned __int64 iKey;
  AStarNode *parent;
  AStarNode **ppPrevNode;
  AStarNode *pNextNode;
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *Vertices_pBuffer;
  char vertexStorage[16];
  BSNavmeshTriangle *Triangles_pBuffer;
  char triangleStorage[8];
  unsigned Triangles_iSize;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = Triangles_pBuffer[triangle];
    NiPoint3 center(Vertices_pBuffer[t.Vertices[0]]);
    center += Vertices_pBuffer[t.Vertices[1]];
    center += Vertices_pBuffer[t.Vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach_lambda_65d78d84(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_65d78d84(this, visitor) == BSContainer::Continue;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float ActorAttributes_fRadius;
  char agentData[0x94];
  CombatPathingSearchArea *spSearchArea;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct CombatPathBuilder {
  char requestState[0x60];
  BlockedEdgeList BadLinkArray;
};
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  char state[0x2f];
  unsigned char NodeData_Flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pLastSearchedNode;
  char searchData[0x48];
  CombatPathBuilder *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
extern bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float fCombatPathingLocationCenterOffsetMult_uValue_str;
extern const float real_38d1b717;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable, this};
    unsigned index = BSTArrayBase_AddUninitialized(
        &count, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlankDistant(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x141132180
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant,
                          CombatPathingSearchPolicyStandard>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(pLastSearchedNode->NodeData_Flags & 1)) {
    const PathTriangle &parent = source.parent ? source.parent->NodeData.surface
                                               : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(source.NodeData.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->BadLinkArray.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices_NiPoint3(hmatchingEdge.surface.pNavMesh, hmatchingEdge.surface.usTriangle,
                    hmatchingEdge.iEdgeIndex, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 point = edgeVertexArray[0];
      NiPoint3 delta = edgeVertexArray[1] - point;
      float fvecSquaredLength = delta.dot(delta);
      float projection = (source.NodeData.position - point).dot(delta) /
                         (fvecSquaredLength > real_38d1b717 ? fvecSquaredLength : real_38d1b717);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      delta *= projection;
      point += delta;
      point += (dest.pNavMesh->GetCenter(dest.usTriangle) - point) * fCombatPathingLocationCenterOffsetMult_uValue_str;
      if (spRequest->spSearchArea &&
          !spRequest->spSearchArea->Contains(point, spRequest->ActorAttributes_fRadius))
        continue;
      BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.pNavMesh, dest.usTriangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlankDistant(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  pLastSearchedNode->NodeData_Flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyStandard

// @f4 0x1411344d0  game/ai/combat/CombatBehaviorFlankingMovement.cpp:1245
namespace ns_CombatPathingGoalPolicyDistract_IsGoal {

class CombatNavmeshSearchNode {
public:
    char precedingFields[0x10];
    NiPoint3 Location;
};

class CombatPathBuilder {
public:
    char precedingFields[0x48];
    unsigned int flags;
};

class CombatNavmeshSearch {
public:
    char precedingFields[0x118];
    CombatPathBuilder* builder;
};

class CombatFlankingSearchData {
public:
    char precedingFields[0x34];
    NiPoint3 ChosenLocation;
    char remainingSearchState[0x18];
    unsigned int uiDirection;
};

class CombatPathingGoalPolicy {
public:
    enum RESULT { kNotGoal, kGoal };

protected:
    CombatNavmeshSearch* search;
};

class CombatPathingGoalPolicyDistract : public CombatPathingGoalPolicy {
public:
    RESULT IsGoal(const CombatNavmeshSearchNode& node);

private:
    char Goal[0x20];
    CombatFlankingSearchData* spSearchData;
};

// src: PC_PDB_2019 0x1411344d0
CombatPathingGoalPolicy::RESULT CombatPathingGoalPolicyDistract::IsGoal(const CombatNavmeshSearchNode& arNode) {
    const RESULT eresult = spSearchData->ChosenLocation == arNode.Location ? kGoal : kNotGoal;
    if (eresult == kGoal)
        spSearchData->uiDirection = search->builder->flags & 0xf;
    return eresult;
}
}   // namespace ns_CombatPathingGoalPolicyDistract_IsGoal
