// Functions of shared/pathfinding/movement/MovementHandlerAgentAnimationDriven in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/MovementHandlerAgentAnimationDriven.h"
#include "BSFixedString.h"
#include "types/MovementAgent.h"
#include "BSTCreateFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x140281960  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementHandlerAgentAnimationDriven, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1402819b0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1402822b0  bssystem/bstcreatefactory.h:111
class MovementHandlerAgentAnimationDriven;
template void BSTDerivedCreator<MovementHandlerAgentAnimationDriven, MovementAgent>::Destroy(const MovementAgent*) const;
