// Functions of bspathfinding/MovementStateFollowPath in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/MovementStateFollowPath.h"
#include "BSFixedString.h"
#include "types/MovementAgent.h"
#include "BSTCreateFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x14254f0d0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementStateFollowPath, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x14254f120  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementStateFollowPath, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x14254f460  bssystem/bstcreatefactory.h:111
class MovementStateFollowPath;
template void BSTDerivedCreator<MovementStateFollowPath, MovementAgent>::Destroy(const MovementAgent*) const;
