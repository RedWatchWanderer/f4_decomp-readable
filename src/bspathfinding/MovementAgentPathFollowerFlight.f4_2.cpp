// Functions of bspathfinding/MovementAgentPathFollowerFlight in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/MovementAgentPathFollowerFlight.h"
#include "BSFixedString.h"
#include "types/MovementAgent.h"
#include "BSTCreateFactoryManager.h"
#include "BSTCreateFactory.h"
#include "BSTCreateFactory.inl"

// @f4 0x142542170  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementAgentPathFollowerFlight, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1425421c0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerFlight, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1425425f0  bssystem/bstcreatefactory.h:110
template MovementAgent* BSTDerivedCreator<MovementAgentPathFollowerFlight, MovementAgent>::Create() const;

// @f4 0x142542640  bssystem/bstcreatefactory.h:111
class MovementAgentPathFollowerFlight;
template void BSTDerivedCreator<MovementAgentPathFollowerFlight, MovementAgent>::Destroy(const MovementAgent*) const;
