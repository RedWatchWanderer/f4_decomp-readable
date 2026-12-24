// Functions of game/ai/combat/CombatCoverUtilities in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include <math.h>
#include <new>

// @f4 0x14101b890
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatCoverUtilities_2 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 CombatNavmeshSearchT::AddGoalNode, and the project's
// verified Follow/Standard instantiation for its shared node and flag operations.

struct TraversalFlags;
struct PreferredLocationResult {
  TraversalFlags flag() const;
  unsigned value;
  PreferredLocationResult(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Preferred = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags PreferredLocationResult::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Preferred;
}
inline float distanceSquared(const NiPoint3& a, const NiPoint3& b) {
  NiPoint3 delta = a - b;
  return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
}
struct BSFastNavmeshTriHandle {
  const struct BSNavmesh *mesh;
  unsigned short triangle;
  BSFastNavmeshTriHandle() {}
  BSFastNavmeshTriHandle &operator=(const BSFastNavmeshTriHandle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
  BSFastNavmeshTriHandle surface;
  unsigned edge;
};
struct CombatNavmeshSearchNode {
  BSFastNavmeshTriHandle surface;
  NiPoint3 position;
  unsigned char padding1C[4];
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Link> struct AStarNode {
  float cost, heuristic;
  Node location;
  Link entry;
  unsigned __int64 key;
  AStarNode *parent;
  AStarNode **previous;
  AStarNode *next;
  AStarNode(const CombatNavmeshSearchNode &value)
      : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0),
        next(0) {}
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;
struct CombatPathingSearchArea;
struct CombatPathingRequest {
  char parameters[0xc0];
  float radius;
  char filters[0x94];
  CombatPathingSearchArea *searchArea;
};
struct CombatPathingSearchPolicyStandard { char policyState[0x18]; };
struct CombatNavmeshSearch {
  virtual CombatAStarNode* AddGoalNode(CombatAStarNode&, const NiPoint3&, unsigned short) = 0;
  unsigned int refCount;
  unsigned int alignment;
  char pool[0x58];
  char openList[0xb0];
  CombatAStarNode* lastSearchedNode;
  char searchState[0x170 - 0x120];
  CombatPathingRequest *settings;
  char goalState[0x1d0 - 0x178];
};
class CombatCoverEdgeLocation
{
    uint64_t packedLocation;
};

class CombatCoverSearch
{
public:
    unsigned int CalculateCoverRank(const CombatCoverEdgeLocation&) const;

    uint8_t pad00[0x18];
    float minimumRange;
    float maximumRange;
    uint8_t pad20[0x2c];
    NiPoint3 rangeOrigin;
    uint8_t pad58[0x60];
    BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator> coverLocations;
    const CombatCoverEdgeLocation& getLocation(unsigned short index) const {
      return (static_cast<const CombatCoverEdgeLocation*>(coverLocations.QBuffer()))[static_cast<size_t>(index)];
    }

};

struct CombatPathingGoalPolicyFindCover {
  CombatNavmeshSearch* goalSearch;
  const CombatCoverSearch* coverSearch;
  float GetHeuristic(const CombatNavmeshSearchNode& node) const;
  float GetGoalHeuristic(const CombatNavmeshSearchNode& node) const;
};
template<class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
  virtual CombatAStarNode* AddGoalNode(CombatAStarNode& source, const NiPoint3& position, unsigned short edge);
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CombatPathingSearchArea *, const NiPoint3 &, float);
inline PreferredLocationResult checkPreferredLocation(const CombatPathingRequest &settings,
                         const NiPoint3 &point) {
  if (settings.searchArea && CombatPathingSearchArea_CheckPreferredLocation(settings.searchArea, point, settings.radius))
    return PreferredLocationResult(true);
  return PreferredLocationResult(false);
}
extern float CombatPathingSearchPolicyStandard_CalculateCost(const CombatPathingSearchPolicyStandard &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
extern void *BSTObjectArena_Reserve_CombatBehaviorChargingMovement(void *);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void *, CombatAStarNode *);
extern float fCombatPathingPreferredAreaCostMult_uValue_str; // preferred-area cost multiplier
extern float fCombatCoverGoalHeuristicOutsideRangeMult_uValue_str; // range penalty scale
extern float fCombatCoverGoalHeuristicOutsideRangePenalty_uValue_str; // range penalty offset
extern float fCombatCoverGoalHeuristicCoverRankMult_uValue_str; // cost per cover rank
extern const float real_7f7fffff; // Maximum path cost (FLT_MAX)
inline float CombatPathingGoalPolicyFindCover::GetHeuristic(const CombatNavmeshSearchNode& node) const {
    const CombatCoverSearch& cover = *coverSearch;
    const float squared = distanceSquared(node.position, cover.rangeOrigin);
    float delta;
    if (squared < cover.minimumRange * cover.minimumRange) { delta = cover.minimumRange; delta -= sqrtf(squared); }
    else if (squared > cover.maximumRange * cover.maximumRange) { delta = sqrtf(squared); delta -= cover.maximumRange; }
    else delta = 0.0f;
    return delta;
}
__forceinline float CombatPathingGoalPolicyFindCover::GetGoalHeuristic(const CombatNavmeshSearchNode& node) const {
  float estimate = 0.0f;
  switch (1 + static_cast<int>(node.depth)) {
  case 2: {
    estimate = GetHeuristic(node);
    if (estimate > 0.0f)
      estimate = estimate * fCombatCoverGoalHeuristicOutsideRangeMult_uValue_str + fCombatCoverGoalHeuristicOutsideRangePenalty_uValue_str;
    const unsigned int rank = coverSearch->CalculateCoverRank(static_cast<const CombatCoverEdgeLocation*>(coverSearch->coverLocations.QBuffer())[node.edge]);
    estimate += (6u - rank) * fCombatCoverGoalHeuristicCoverRankMult_uValue_str;
    break;
  }
  case 1:
    estimate = goalSearch->lastSearchedNode->heuristic;
    break;
  }
  return estimate;
}
// src: RTTI identifies the FindCover goal and Standard search policy.
template <>
CombatAStarNode* CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::AddGoalNode(
    CombatAStarNode& source, const NiPoint3& position, unsigned short edge) {
  CombatAStarNode *result = 0;
  TraversalFlags flags(source.location.flags | TraversalFlags::ParentFlags);
  unsigned char level = source.location.depth;
  float lengthSoFar = source.location.distance;
  PreferredLocationResult preferred = checkPreferredLocation(*this->settings, source.location.position);
  CombatNavmeshSearchNode location(source.location);
  location.edge = edge;
  location.depth = level;
  location.flags = preferred.flag() | flags;
  location.distance = lengthSoFar;
  location.position = position;
  const NiPoint3 candidatePoint = location.position;
  float cost = (source.location.hasTraversalFlag() ? fCombatPathingPreferredAreaCostMult_uValue_str : 1.0f) * GetGoalHeuristic(location);
  if (!(cost >= real_7f7fffff)) {
    CombatAStarNode *parent = source.parent ? source.parent : &source;
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(distanceSquared(candidatePoint, parent->location.position));
    float segment = CombatPathingSearchPolicyStandard_CalculateCost(*this, parent->location, location,
                                  segmentKey, length);
    if (!(segment >= real_7f7fffff)) {
      location.distance = parent->location.distance + length;
      ++location.depth;
      float accumulated = parent->cost;
      CombatAStarNode *node =
          ::new (BSTObjectArena_Reserve_CombatBehaviorChargingMovement(this->pool)) CombatAStarNode(location);
      node->cost = accumulated + segment;
      node->heuristic = cost;
      AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(this->openList, node);
      node->parent = parent;
      node->entry = source.entry;
      result = node;
    }
  }
  return result;
}

}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatCoverUtilities_2
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
