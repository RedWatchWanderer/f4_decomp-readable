// Functions of bspathfinding/MovementAgentActorState in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/MovementAgentActorState.h"
#include "BSFixedString.h"
#include "types/MovementAgent.h"
#include "BSTCreateFactoryManager.h"
#include "BSTCreateFactory.h"
#include "BSTCreateFactory.inl"

// @f4 0x142503160  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementAgentActorState, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1425031b0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementAgentActorState, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x142503570  bssystem/bstcreatefactory.h:110
template MovementAgent* BSTDerivedCreator<MovementAgentActorState, MovementAgent>::Create() const;

// @f4 0x1425035c0  bssystem/bstcreatefactory.h:111
class MovementAgentActorState;
template void BSTDerivedCreator<MovementAgentActorState, MovementAgent>::Destroy(const MovementAgent*) const;
