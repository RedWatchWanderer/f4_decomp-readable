// Functions of shared/pathfinding/pathing/PathingCell in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/PathingCell.h"
#include "types/BSPathingCell.h"
#include "BSTPathingFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x140776c80  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PathingCell, BSTSmartPointerPathingFactoryManager<BSPathingCell, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x140776cd0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<PathingCell, BSPathingCell>, BSTSmartPointerPathingFactoryManager<BSPathingCell, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x140777320  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<PathingCell, BSPathingCell>::Destroy(const BSPathingCell*) const;
