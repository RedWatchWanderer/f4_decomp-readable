// Functions of game/ai/combat/CombatCoverUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include <new>
#include "NiPoint3.h"

// @f4 0x14101b510
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatCoverUtilities {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
struct TraversalFlags;
struct Coverage
{
    TraversalFlags flag() const;
    unsigned value;
    Coverage(bool v) : value(v) {}
};
struct TraversalFlags
{
    enum
    {
        ParentFlags = 3,
        Covered = 4
    };
    signed char bits;
    TraversalFlags(signed char b) : bits(b) {}
    operator signed char() const { return bits; }
    TraversalFlags operator|(TraversalFlags v) const { return TraversalFlags(bits | v.bits); }
};

inline TraversalFlags Coverage::flag() const
{
    if (!static_cast<unsigned char>(value))
        return 0;
    return TraversalFlags::Covered;
}
struct PathTriangle
{
    struct NavMeshInfo* mesh;
    unsigned short triangle;
    PathTriangle() {}
    PathTriangle& operator=(const PathTriangle& p)
    {
        mesh = p.mesh;
        triangle = p.triangle;
        return *this;
    }
    PathTriangle(const PathTriangle& p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct CombatNavmeshSearchNode
{
    PathTriangle surface;
    NiPoint3 position;
    unsigned positionState;
    float distance;
    unsigned short edge;
    unsigned char depth;
    signed char flags;
    bool hasTraversalFlag() const { return ((static_cast<unsigned>(flags) >> 2) & 1) != 0; }
    CombatNavmeshSearchNode(const CombatNavmeshSearchNode& p)
        : surface(p.surface), position(p.position), distance(p.distance), edge(p.edge), depth(p.depth),
          flags(p.flags)
    {
    }
};
struct BSFastNavmeshEdgeHandle
{
    PathTriangle surface;
    unsigned edge;
};
struct SearchNode
{
    float cost, heuristic;
    CombatNavmeshSearchNode location;
    BSFastNavmeshEdgeHandle entry;
    unsigned long long key;
    SearchNode* parent;
    SearchNode** previous;
    SearchNode* next;
    SearchNode(const CombatNavmeshSearchNode& value)
        : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0), next(0)
    {
    }
};
struct CombatPathingSearchArea;
extern bool CombatPathingSearchArea_CheckPreferredLocation(const CombatPathingSearchArea*, const NiPoint3&, float);
struct SearchSettings
{
    char parameters[0xc0];
    float radius;
    char filters[0x94];
    CombatPathingSearchArea* cover;
    Coverage coverageAt(const NiPoint3& point) const
    {
        if (cover && CombatPathingSearchArea_CheckPreferredLocation(cover, point, radius))
            return Coverage(true);
        return Coverage(false);
    }
};
struct InitialCost
{
    float cost, heuristic;
};
struct PathState
{
    char searchState[0x118];
    InitialCost* initial;
};
struct CombatCoverEdgeLocation
{
    unsigned fields[2];
};
struct CombatCoverSearch
{
    char policyState[0x18];
    float nearDistance, farDistance;
    char pathState[0x2c];
    NiPoint3 center;
    char coverState[0x60];
    CombatCoverEdgeLocation* entries;
    float rangeError(const NiPoint3& candidatePoint) const
    {
        float cost;
        NiPoint3 diff = candidatePoint - center;
        float d = diff.y * diff.y + diff.x * diff.x + diff.z * diff.z;
        if (d < nearDistance * nearDistance)
            cost = nearDistance - sqrtf(d);
        else if (d > farDistance * farDistance)
            cost = sqrtf(d) - farDistance;
        else
            cost = 0;
        return cost;
    }
};
struct CombatPathingSearchPolicyStandard
{
    char state[0x18];
};
extern float CombatPathingSearchPolicyStandard_CalculateCost(const CombatPathingSearchPolicyStandard&, const CombatNavmeshSearchNode&,
                           const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&, float);
struct CombatCostPolicy : CombatPathingSearchPolicyStandard
{
    float fallback;
};
struct FindCoverTunnelSearch
{
    char header[0x10];
    char pool[0x58];
    char openList[0x108];
    SearchSettings* settings;
    char searchData[0x58];
    PathState* pathState;
    CombatCoverSearch* goal;
    CombatCostPolicy policy;
};

extern unsigned CombatCoverSearch_CalculateCoverRank(const CombatCoverSearch*, const CombatCoverEdgeLocation&);
extern void* BSTObjectArena_Reserve_CombatBehaviorChargingMovement(void*);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void* self, void* apNode);
extern float fCombatPathingPreferredAreaCostMult_uValue_str, fCombatCoverGoalHeuristicOutsideRangeMult_uValue_str, fCombatCoverGoalHeuristicOutsideRangePenalty_uValue_str, fCombatCoverGoalHeuristicCoverRankMult_uValue_str;
extern const float real_7f7fffff, real_3f800000;

// src: RTTI identifies the FindCover tunnel search specialization.
SearchNode* CombatNavmeshSearchT_AddGoalNode_CombatCoverUtilities(FindCoverTunnelSearch* search, SearchNode* source, const NiPoint3& position,
                          unsigned short edge)
{
    SearchNode* result = 0;
    TraversalFlags flags(source->location.flags | TraversalFlags::ParentFlags);
    unsigned char level = source->location.depth;
    float lengthSoFar = source->location.distance;
    Coverage covered = search->settings->coverageAt(source->location.position);
    CombatNavmeshSearchNode location(source->location);
    location.edge = edge;
    location.depth = level;
    location.flags = covered.flag() | flags;
    location.distance = lengthSoFar;
    location.position = position;
    const NiPoint3 candidatePoint = location.position;
    bool hasTraversal = source->location.hasTraversalFlag();
    float scale = hasTraversal ? fCombatPathingPreferredAreaCostMult_uValue_str : real_3f800000;
    float cost = 0;
    switch (location.depth + 1)
    {
    case 1:
        cost = search->pathState->initial->heuristic;
        break;
    case 2: {
        CombatCoverSearch* goal = search->goal;
        cost = goal->rangeError(candidatePoint);
        if (cost > 0)
        {
            cost *= fCombatCoverGoalHeuristicOutsideRangeMult_uValue_str;
            cost += fCombatCoverGoalHeuristicOutsideRangePenalty_uValue_str;
        }
        const unsigned index = edge;
        CombatCoverEdgeLocation* entries = goal->entries;
        unsigned rank = CombatCoverSearch_CalculateCoverRank(goal, entries[index]);
        cost += (6u - rank) * fCombatCoverGoalHeuristicCoverRankMult_uValue_str;
        break;
    }
    }
    scale *= cost;
    if (scale < real_7f7fffff)
    {
        SearchNode* parent = source->parent ? source->parent : source;
        NiPoint3 delta(candidatePoint - parent->location.position);
        float length = sqrtf(delta.y * delta.y + delta.x * delta.x + delta.z * delta.z);
        // Tunnel pricing tests this local edge before the triangle index has been initialized.
        BSFastNavmeshEdgeHandle link;
        const CombatCostPolicy& policy = search->policy;
        float segment;
        if (link.surface.triangle == 0xffff)
        {
            segment = policy.fallback;
        }
        else
        {
            segment = CombatPathingSearchPolicyStandard_CalculateCost(policy, parent->location, location, link, length);
            // Only the pricing call receives the destination by reference.
            level = location.depth;
        }
        if (segment < real_7f7fffff)
        {
            location.distance = parent->location.distance + length;
            location.depth = level + 1;
            float accumulated = parent->cost;
            SearchNode* node = ::new (BSTObjectArena_Reserve_CombatBehaviorChargingMovement(search->pool)) SearchNode(location);
            node->cost = accumulated + segment;
            node->heuristic = scale;
            AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(search->openList, node);
            node->parent = parent;
            node->entry = source->entry;

            result = node;
        }
    }
    return result;
}
}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatCoverUtilities
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
