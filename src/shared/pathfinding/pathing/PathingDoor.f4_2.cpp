// Functions of shared/pathfinding/pathing/PathingDoor in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/PathingDoor.h"
#include "types/BSPathingDoor.h"
#include "BSTPathingFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x140778f70  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PathingDoor, BSTSmartPointerPathingFactoryManager<BSPathingDoor, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x140778fc0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<PathingDoor, BSPathingDoor>, BSTSmartPointerPathingFactoryManager<BSPathingDoor, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x140779680  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<PathingDoor, BSPathingDoor>::Destroy(const BSPathingDoor*) const;
