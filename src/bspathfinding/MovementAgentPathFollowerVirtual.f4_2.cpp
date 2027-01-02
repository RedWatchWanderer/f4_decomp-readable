// Functions of bspathfinding/MovementAgentPathFollowerVirtual in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/MovementAgentPathFollowerVirtual.h"
#include "BSFixedString.h"
#include "types/MovementAgent.h"
#include "BSTCreateFactoryManager.h"
#include "BSTCreateFactory.h"
#include "BSTCreateFactory.inl"

// @f4 0x142543790  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementAgentPathFollowerVirtual, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1425437e0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerVirtual, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x142543ac0  bssystem/bstcreatefactory.h:110
template MovementAgent* BSTDerivedCreator<MovementAgentPathFollowerVirtual, MovementAgent>::Create() const;

// @f4 0x142543b10  bssystem/bstcreatefactory.h:111
class MovementAgentPathFollowerVirtual;
template void BSTDerivedCreator<MovementAgentPathFollowerVirtual, MovementAgent>::Destroy(const MovementAgent*) const;
