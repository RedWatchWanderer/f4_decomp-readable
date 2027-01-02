// Functions of bspathfinding/MovementTweenerAgentTargetPosAndVel in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/MovementTweenerAgentTargetPosAndVel.h"
#include "BSFixedString.h"
#include "types/MovementAgent.h"
#include "BSTCreateFactoryManager.h"
#include "BSTCreateFactory.h"
#include "BSTCreateFactory.inl"

// @f4 0x142550560  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementTweenerAgentTargetPosAndVel, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1425505b0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1425508e0  bssystem/bstcreatefactory.h:110
template MovementAgent* BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>::Create() const;

// @f4 0x142550930  bssystem/bstcreatefactory.h:111
class MovementTweenerAgentTargetPosAndVel;
template void BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>::Destroy(const MovementAgent*) const;
