// Functions of bspathfinding/MovementAgentPathFollowerStandard in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/MovementAgentPathFollowerStandard.h"
#include "BSFixedString.h"
#include "types/MovementAgent.h"
#include "BSTCreateFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x14250b190  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementAgentPathFollowerStandard, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x14250b1e0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x14250c0b0  bssystem/bstcreatefactory.h:111
class MovementAgentPathFollowerStandard;
template void BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent>::Destroy(const MovementAgent*) const;
