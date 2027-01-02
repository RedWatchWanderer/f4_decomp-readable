// Functions of bspathfinding/MovementAgentActorAvoider in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/MovementAgentActorAvoider.h"
#include "BSFixedString.h"
#include "types/MovementAgent.h"
#include "BSTCreateFactoryManager.h"
#include "BSTCreateFactory.h"
#include "BSTCreateFactory.inl"

// @f4 0x142545db0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementAgentActorAvoider, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x142545e00  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementAgentActorAvoider, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x142546900  bssystem/bstcreatefactory.h:110
template MovementAgent* BSTDerivedCreator<MovementAgentActorAvoider, MovementAgent>::Create() const;

// @f4 0x142546950  bssystem/bstcreatefactory.h:111
class MovementAgentActorAvoider;
template void BSTDerivedCreator<MovementAgentActorAvoider, MovementAgent>::Destroy(const MovementAgent*) const;
