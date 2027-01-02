// Functions of bspathfinding/MovementHandlerAgentAngleGain in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/MovementHandlerAgentAngleGain.h"
#include "BSFixedString.h"
#include "types/MovementAgent.h"
#include "BSTCreateFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x142547680  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementHandlerAgentAngleGain, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1425476d0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAngleGain, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x142547a10  bssystem/bstcreatefactory.h:111
class MovementHandlerAgentAngleGain;
template void BSTDerivedCreator<MovementHandlerAgentAngleGain, MovementAgent>::Destroy(const MovementAgent*) const;
