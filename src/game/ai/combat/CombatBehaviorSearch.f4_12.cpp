// Functions of game/ai/combat/CombatBehaviorSearch in the original source (src: PDB 1.10.155).
#define BSFASTNAVMESH_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAYITERATORS_SPECIAL_MEMBERS
#define BSTARRAYTEMPLATES_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTSMALLARRAY_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIREFOBJECTCTOR_SPECIAL_MEMBERS
#define NISQRT_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "combat/CombatPathingGoalPolicyInvestigateLocation.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatPathingGoalPolicySearch.h"
#include "combat/CombatPathingGoalPolicySearchWander.h"
#include "CombatNavmeshSearchTunnel.inl"
#include "CombatNavmeshSearchT.inl"

// @f4 0x1411a88a0  game/ai/combat/CombatPathBuilder.inl:266
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>&, const NiPoint3&, unsigned short);

// @f4 0x1411a8b50  game/ai/combat/CombatPathBuilder.inl:266
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>::AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>&, const NiPoint3&, unsigned short);

// @f4 0x1411a8df0  game/ai/combat/CombatPathBuilder.inl:266
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>&, const NiPoint3&, unsigned short);

// @f4 0x1411a9070  game/ai/combat/CombatPathBuilder.inl:266
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>::AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>&, const NiPoint3&, unsigned short);

// @f4 0x1411a92f0  game/ai/combat/CombatPathBuilder.inl:266
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>&, const NiPoint3&, unsigned short);

// @f4 0x1411a9570  game/ai/combat/CombatPathBuilder.inl:266
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>::AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>&, const NiPoint3&, unsigned short);

// @f4 0x1411a9800  game/ai/combat/CombatPathBuilder.inl:242
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddNode(const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*, float);

// @f4 0x1411a9940  game/ai/combat/CombatPathBuilder.inl:242
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>::AddNode(const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*, float);

// @f4 0x1411aa380  game/ai/combat/CombatPathBuilder.inl:219
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddStartNode(const BSFastNavmeshTriLocation&, float);

// @f4 0x1411aa500  game/ai/combat/CombatPathBuilder.inl:219
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>::AddStartNode(const BSFastNavmeshTriLocation&, float);

// @f4 0x1411aa680  game/ai/combat/CombatPathBuilder.inl:219
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddStartNode(const BSFastNavmeshTriLocation&, float);

// @f4 0x1411aa7d0  game/ai/combat/CombatPathBuilder.inl:219
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>::AddStartNode(const BSFastNavmeshTriLocation&, float);

// @f4 0x1411ac1e0  game/ai/combat/CombatPathBuilder.inl:503
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::CreateNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*, const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&);

// @f4 0x1411ac570  game/ai/combat/CombatPathBuilder.inl:503
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>::CreateNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*, const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&);

// @f4 0x1411ac8f0  game/ai/combat/CombatPathBuilder.inl:503
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::CreateNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*, const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&);

// @f4 0x1411acc80  game/ai/combat/CombatPathBuilder.inl:503
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>::CreateNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*, const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&);

// @f4 0x1411ad000  game/ai/combat/CombatPathBuilder.inl:503
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::CreateNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*, const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&);

// @f4 0x1411ad3c0  game/ai/combat/CombatPathBuilder.inl:503
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>::CreateNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*, const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&);

// @f4 0x1411b3ee0  game/ai/combat/CombatPathBuilder.inl:465
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*);

// @f4 0x1411b3fb0  game/ai/combat/CombatPathBuilder.inl:465
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*);

// @f4 0x1411b8510  game/ai/combat/CombatTunnelPath.inl:103
template CombatNavmeshSearch::STATE CombatNavmeshSearchTunnel<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>::Search();

// @f4 0x1411b8760  game/ai/combat/CombatTunnelPath.inl:103
template CombatNavmeshSearch::STATE CombatNavmeshSearchTunnel<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>::Search();

// @f4 0x1411b89b0  game/ai/combat/CombatTunnelPath.inl:103
template CombatNavmeshSearch::STATE CombatNavmeshSearchTunnel<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>::Search();
