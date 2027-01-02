// Functions of game/ai/combat/CombatCoverUtilities in the original source (src: PDB 1.10.155).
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
#include "combat/CombatPathingSearchPolicy.h"
#include "combat/CombatPathingGoalPolicyFindCover.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatCoverSearch.inl"
#include "CombatNavmeshSearchTunnel.inl"
#include "CombatNavmeshSearchT.inl"

// @f4 0x14101f9b0  game/ai/combat/CombatPathBuilder.inl:563
template CombatPathingSearchPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetSearchPolicy(unsigned int);

// @f4 0x14101fa30  game/ai/combat/CombatPathBuilder.inl:563
template CombatPathingSearchPolicy* CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::GetSearchPolicy(unsigned int);

// @f4 0x141020840  game/ai/combat/CombatPathBuilder.h:372
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>& CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QCurrentNode() const;

// @f4 0x141020850  game/ai/combat/CombatPathBuilder.h:372
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>& CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::QCurrentNode() const;

// @f4 0x141020900  game/ai/combat/CombatPathBuilder.h:366
template CombatPathingGoalPolicyFindCover& CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QGoalPolicy();

// @f4 0x141020910  game/ai/combat/CombatPathBuilder.h:366
template CombatPathingGoalPolicyFindCover& CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::QGoalPolicy();

// @f4 0x141020b40  game/ai/combat/CombatPathBuilder.h:367
template CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>& CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QSearchPolicy();

// @f4 0x141020b50  game/ai/combat/CombatPathBuilder.h:367
template CombatPathingSearchPolicyStandard& CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::QSearchPolicy();
