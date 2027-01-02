// Functions of bspathfinding/MovementMessageWarpToMultiple in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/MovementMessageWarpToMultiple.h"
#include "types/MovementMessage.h"
#include "BSTPathingFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x142536080  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementMessageWarpToMultiple, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x1425360d0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToMultiple, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x142536600  bssystem/bstcreatefactory.h:111
class MovementMessageWarpToMultiple;
template void BSTDerivedCreator<MovementMessageWarpToMultiple, MovementMessage>::Destroy(const MovementMessage*) const;
