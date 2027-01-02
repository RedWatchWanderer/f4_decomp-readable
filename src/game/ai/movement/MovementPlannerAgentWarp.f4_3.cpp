// Functions of game/ai/movement/MovementPlannerAgentWarp in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/MovementPlannerAgentWarp.h"
#include "BSFixedString.h"
#include "types/MovementAgent.h"
#include "BSTCreateFactoryManager.h"
#include "BSTCreateFactory.h"
#include "BSTCreateFactory.inl"

// @f4 0x140f3e8e0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementPlannerAgentWarp, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f3e930  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f3ecd0  bssystem/bstcreatefactory.h:110
template MovementAgent* BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>::Create() const;

// @f4 0x140f3ed20  bssystem/bstcreatefactory.h:111
class MovementPlannerAgentWarp;
template void BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>::Destroy(const MovementAgent*) const;
