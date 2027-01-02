// Functions of shared/pathfinding/pathing/PathingLockData in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/PathingLockData.h"
#include "shared/BSPathingLockData.h"
#include "BSTPathingFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x14077a7e0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PathingLockData, BSTSmartPointerPathingFactoryManager<BSPathingLockData, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x14077a830  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<PathingLockData, BSPathingLockData>, BSTSmartPointerPathingFactoryManager<BSPathingLockData, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x14077aec0  bssystem/bstcreatefactory.h:111
class PathingLockData;
template void BSTDerivedCreator<PathingLockData, BSPathingLockData>::Destroy(const BSPathingLockData*) const;
