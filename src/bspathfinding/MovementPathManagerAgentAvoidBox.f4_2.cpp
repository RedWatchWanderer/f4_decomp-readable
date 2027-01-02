// Functions of bspathfinding/MovementPathManagerAgentAvoidBox in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/MovementPathManagerAgentAvoidBox.h"
#include "BSFixedString.h"
#include "types/MovementAgent.h"
#include "BSTCreateFactoryManager.h"
#include "BSTCreateFactory.h"
#include "BSTCreateFactory.inl"

// @f4 0x14254c770  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementPathManagerAgentAvoidBox, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x14254c7c0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentAvoidBox, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x14254d0c0  bssystem/bstcreatefactory.h:110
template MovementAgent* BSTDerivedCreator<MovementPathManagerAgentAvoidBox, MovementAgent>::Create() const;

// @f4 0x14254d110  bssystem/bstcreatefactory.h:111
class MovementPathManagerAgentAvoidBox;
template void BSTDerivedCreator<MovementPathManagerAgentAvoidBox, MovementAgent>::Destroy(const MovementAgent*) const;
