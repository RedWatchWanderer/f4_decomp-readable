// Functions of game/ai/combat/CombatBehaviorUseCover in the original source (src: PDB 1.10.155).
#define AITIMER_SPECIAL_MEMBERS
#define BGSWORLDLOCATION_SPECIAL_MEMBERS
#define BSFASTNAVMESH_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIREFOBJECTCTOR_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatCoveredPath.h"
#include "combat/CombatPathingGoalPolicyFindFlankCover.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatPathDestinationNone.h"
#include "CombatSharedPathT.h"
#include "CombatPathRequestGeneric.h"
#include "CombatPathT.h"
#include "CombatPathingRequestGeneric.h"
#include "CombatPathRequest.h"
#include "combat/BSPathingRequest.h"
#include "BSTArray.inl"

// @f4 0x1411ca6f0  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x1411ca790  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT();

// @f4 0x1411ca7f0  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x1411ca890  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT();

// @f4 0x1411ca8f0  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x1411ca990  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT();

// @f4 0x1411ca9f0  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x1411caaf0  game/ai/combat/combatpathingrequestgeneric.h:59
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric(const CombatPathingGoalPolicyFindFlankCover&, const CombatPathingSearchPolicyStandard&);

// @f4 0x1411cab80  game/ai/combat/combatpathingrequestgeneric.h:58
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric();

// @f4 0x1411cb820  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::~CombatPathT();

// @f4 0x1411cb890  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::~CombatPathT();

// @f4 0x1411cb900  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::~CombatPathT();

// @f4 0x1411cb970  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::~CombatPathT();

// @f4 0x1411cf170  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::BuildPath();

// @f4 0x1411cf180  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::BuildPath();

// @f4 0x1411cf190  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::BuildPath();

// @f4 0x1411cf1a0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::BuildPath();

// @f4 0x1411cf1f0  game/ai/combat/CombatPath.h:295
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>* CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>>::CloneRequest();

// @f4 0x1411cf2f0  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CloneRequest();

// @f4 0x1411cf300  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CloneRequest();

// @f4 0x1411cf310  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CloneRequest();

// @f4 0x1411cf320  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CloneRequest();

// @f4 0x1411cf330  game/ai/combat/combatpathingrequestgeneric.inl:14
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::CopyTo(BSPathingRequest*) const;

// @f4 0x1411d0010  game/ai/combat/CombatPath.h:478
template CombatPathingRequest* CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::CreateRequest();
