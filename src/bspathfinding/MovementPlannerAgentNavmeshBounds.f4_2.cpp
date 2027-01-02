// Functions of bspathfinding/MovementPlannerAgentNavmeshBounds in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/MovementPlannerAgentNavmeshBounds.h"
#include "BSFixedString.h"
#include "types/MovementAgent.h"
#include "BSTCreateFactoryManager.h"
#include "BSTCreateFactory.h"
#include "BSTCreateFactory.inl"

// @f4 0x14254a220  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementPlannerAgentNavmeshBounds, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x14254a270  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentNavmeshBounds, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x14254acf0  bssystem/bstcreatefactory.h:110
template MovementAgent* BSTDerivedCreator<MovementPlannerAgentNavmeshBounds, MovementAgent>::Create() const;

// @f4 0x14254ad40  bssystem/bstcreatefactory.h:111
class MovementPlannerAgentNavmeshBounds;
template void BSTDerivedCreator<MovementPlannerAgentNavmeshBounds, MovementAgent>::Destroy(const MovementAgent*) const;
