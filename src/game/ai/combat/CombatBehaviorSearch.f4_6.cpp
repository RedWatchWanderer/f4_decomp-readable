// Functions of game/ai/combat/CombatBehaviorSearch in the original source (src: PDB 1.10.155).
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
#include "combat/CombatPathingGoalPolicyInvestigateLocation.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "CombatPathRequestGeneric.h"
#include "combat/CombatPathingGoalPolicySearch.h"
#include "combat/CombatPathingGoalPolicySearchWander.h"
#include "combat/CombatCoveredPath.h"
#include "combat/CombatPathDestinationLocation.h"
#include "CombatSharedPathT.h"
#include "CombatPathT.h"
#include "combat/CombatPathDestinationNone.h"
#include "CombatPathingRequestGeneric.h"
#include "BSTArray.inl"

// @f4 0x1411a23f0  game/ai/combat/CombatPath.h:476
template CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>::CombatPathRequestGeneric(const CombatPathingGoalPolicyInvestigateLocation&, const CombatPathingSearchPolicyStandard&);

// @f4 0x1411a2470  game/ai/combat/CombatPath.h:475
template CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>::CombatPathRequestGeneric();

// @f4 0x1411a2500  game/ai/combat/CombatPath.h:476
template CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>::CombatPathRequestGeneric(const CombatPathingGoalPolicySearch&, const CombatPathingSearchPolicyStandard&);

// @f4 0x1411a2630  game/ai/combat/CombatPath.h:476
template CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>::CombatPathRequestGeneric(const CombatPathingGoalPolicySearchWander&, const CombatPathingSearchPolicyStandard&);

// @f4 0x1411a26a0  game/ai/combat/CombatPath.h:475
template CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>::CombatPathRequestGeneric();

// @f4 0x1411a26d0  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x1411a2750  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT();

// @f4 0x1411a2800  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x1411a2910  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x1411a2960  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT();

// @f4 0x1411a29d0  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x1411a2a50  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT();

// @f4 0x1411a2b00  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x1411a2c10  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x1411a2c60  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT();

// @f4 0x1411a2cd0  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x1411a2d50  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT();

// @f4 0x1411a2e00  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x1411a2f10  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x1411a2f50  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT();

// @f4 0x1411a2fb0  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x1411a3030  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT();

// @f4 0x1411a3100  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x1411a3240  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x1411a3300  game/ai/combat/combatpathingrequestgeneric.h:59
template CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric(const CombatPathingGoalPolicyInvestigateLocation&, const CombatPathingSearchPolicyStandard&);

// @f4 0x1411a33d0  game/ai/combat/combatpathingrequestgeneric.h:58
template CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric();

// @f4 0x1411a3430  game/ai/combat/combatpathingrequestgeneric.h:59
template CombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric(const CombatPathingGoalPolicySearch&, const CombatPathingSearchPolicyStandard&);

// @f4 0x1411a3530  game/ai/combat/combatpathingrequestgeneric.h:59
template CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric(const CombatPathingGoalPolicySearchWander&, const CombatPathingSearchPolicyStandard&);

// @f4 0x1411a35f0  game/ai/combat/combatpathingrequestgeneric.h:58
template CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric();

// @f4 0x1411a4960  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x1411a49d0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::~CombatPathT();

// @f4 0x1411a4a30  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::~CombatPathT();

// @f4 0x1411a4a90  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x1411a4b00  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::~CombatPathT();

// @f4 0x1411a4b60  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::~CombatPathT();

// @f4 0x1411a4bc0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x1411a4c30  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::~CombatPathT();

// @f4 0x1411a4c90  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::~CombatPathT();

// @f4 0x1411a4cf0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x1411a4d60  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::~CombatPathT();

// @f4 0x1411a4dc0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::~CombatPathT();
