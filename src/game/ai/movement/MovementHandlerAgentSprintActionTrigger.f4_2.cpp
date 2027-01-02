// Functions of game/ai/movement/MovementHandlerAgentSprintActionTrigger in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/MovementHandlerAgentSprintActionTrigger.h"
#include "BSFixedString.h"
#include "types/MovementAgent.h"
#include "BSTCreateFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x140f3a280  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementHandlerAgentSprintActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f3a2d0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f3a6e0  bssystem/bstcreatefactory.h:111
class MovementHandlerAgentSprintActionTrigger;
template void BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>::Destroy(const MovementAgent*) const;
