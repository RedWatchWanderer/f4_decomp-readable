// Functions of game/ai/combat/CombatBehaviorFlankingMovement in the original source (src: PDB 1.10.155).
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
#include "combat/CombatPathingGoalPolicyDistract.h"
#include "combat/CombatPathingSearchPolicyDistract.h"
#include "combat/CombatPathingGoalPolicyFlank.h"
#include "combat/CombatPathingSearchPolicyFlank.h"
#include "combat/CombatPathingGoalPolicyFlankDistant.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "CombatNavmeshSearchTunnel.inl"
#include "CombatNavmeshSearchT.inl"

// @f4 0x141128f60  game/ai/combat/CombatPathBuilder.inl:266
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract>>::AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>&, const NiPoint3&, unsigned short);

// @f4 0x1411291e0  game/ai/combat/CombatPathBuilder.inl:266
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>::AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>&, const NiPoint3&, unsigned short);

// @f4 0x141129460  game/ai/combat/CombatPathBuilder.inl:266
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank>>::AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>&, const NiPoint3&, unsigned short);

// @f4 0x1411296e0  game/ai/combat/CombatPathBuilder.inl:266
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>&, const NiPoint3&, unsigned short);

// @f4 0x141129960  game/ai/combat/CombatPathBuilder.inl:266
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>&, const NiPoint3&, unsigned short);

// @f4 0x141129be0  game/ai/combat/CombatPathBuilder.inl:266
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>::AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>&, const NiPoint3&, unsigned short);

// @f4 0x14112a500  game/ai/combat/CombatPathBuilder.inl:242
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddNode(const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*, float);

// @f4 0x14112a640  game/ai/combat/CombatPathBuilder.inl:242
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>::AddNode(const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*, float);

// @f4 0x14112a770  game/ai/combat/CombatPathBuilder.inl:219
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract>>::AddStartNode(const BSFastNavmeshTriLocation&, float);

// @f4 0x14112a8e0  game/ai/combat/CombatPathBuilder.inl:219
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>::AddStartNode(const BSFastNavmeshTriLocation&, float);

// @f4 0x14112aa50  game/ai/combat/CombatPathBuilder.inl:219
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank>>::AddStartNode(const BSFastNavmeshTriLocation&, float);

// @f4 0x14112abc0  game/ai/combat/CombatPathBuilder.inl:219
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::AddStartNode(const BSFastNavmeshTriLocation&, float);

// @f4 0x14112d6e0  game/ai/combat/CombatPathBuilder.inl:503
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::CreateNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*, const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&);

// @f4 0x14112da60  game/ai/combat/CombatPathBuilder.inl:503
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>::CreateNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*, const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&);

// @f4 0x141134620  game/ai/combat/CombatPathBuilder.inl:465
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract>>::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*);

// @f4 0x1411346c0  game/ai/combat/CombatPathBuilder.inl:465
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*);

// @f4 0x141138610  game/ai/combat/CombatPathBuilder.inl:305
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank>>::Search();

// @f4 0x141138920  game/ai/combat/CombatPathBuilder.inl:305
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::Search();

// @f4 0x141138f10  game/ai/combat/CombatTunnelPath.inl:103
template CombatNavmeshSearch::STATE CombatNavmeshSearchTunnel<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>::Search();

// @f4 0x141139160  game/ai/combat/CombatTunnelPath.inl:103
template CombatNavmeshSearch::STATE CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::Search();

// @f4 0x1411393b0  game/ai/combat/CombatTunnelPath.inl:103
template CombatNavmeshSearch::STATE CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>::Search();
