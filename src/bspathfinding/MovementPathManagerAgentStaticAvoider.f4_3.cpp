// Functions of bspathfinding/MovementPathManagerAgentStaticAvoider in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/MovementPathManagerAgentStaticAvoider.h"
#include "BSFixedString.h"
#include "types/MovementAgent.h"
#include "BSTCreateFactoryManager.h"
#include "BSTCreateFactory.h"
#include "BSTCreateFactory.inl"

// @f4 0x14252ee50  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementPathManagerAgentStaticAvoider, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x14252eea0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x14252f4b0  bssystem/bstcreatefactory.h:110
template MovementAgent* BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent>::Create() const;

// @f4 0x14252f500  bssystem/bstcreatefactory.h:111
class MovementPathManagerAgentStaticAvoider;
template void BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent>::Destroy(const MovementAgent*) const;
