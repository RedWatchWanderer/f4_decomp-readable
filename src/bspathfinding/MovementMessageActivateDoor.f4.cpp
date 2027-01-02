// Functions of bspathfinding/MovementMessageActivateDoor in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/MovementMessageActivateDoor.h"
#include "types/MovementMessage.h"
#include "BSTPathingFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x142535170  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementMessageActivateDoor, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x1425351c0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementMessageActivateDoor, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x1425356e0  bssystem/bstcreatefactory.h:111
class MovementMessageActivateDoor;
template void BSTDerivedCreator<MovementMessageActivateDoor, MovementMessage>::Destroy(const MovementMessage*) const;
