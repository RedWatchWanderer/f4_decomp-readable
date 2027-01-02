// Functions of bspathfinding/MovementPathManagerAgentLoadedAreaMonitor in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/MovementPathManagerAgentLoadedAreaMonitor.h"
#include "BSFixedString.h"
#include "types/MovementAgent.h"
#include "BSTCreateFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x14253f7e0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementPathManagerAgentLoadedAreaMonitor, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x14253f830  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentLoadedAreaMonitor, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x14253fb70  bssystem/bstcreatefactory.h:111
class MovementPathManagerAgentLoadedAreaMonitor;
template void BSTDerivedCreator<MovementPathManagerAgentLoadedAreaMonitor, MovementAgent>::Destroy(const MovementAgent*) const;
