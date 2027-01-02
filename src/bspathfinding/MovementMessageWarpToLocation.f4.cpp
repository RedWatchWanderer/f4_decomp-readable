// Functions of bspathfinding/MovementMessageWarpToLocation in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/MovementMessageWarpToLocation.h"
#include "types/MovementMessage.h"
#include "BSTPathingFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x142535950  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementMessageWarpToLocation, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x1425359a0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToLocation, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x142535d40  bssystem/bstcreatefactory.h:111
class MovementMessageWarpToLocation;
template void BSTDerivedCreator<MovementMessageWarpToLocation, MovementMessage>::Destroy(const MovementMessage*) const;
