// Functions of bspathfinding/MovementMessageNewPath in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/MovementMessageNewPath.h"
#include "types/MovementMessage.h"
#include "BSTPathingFactoryManager.h"
#include "types/MovementMessagePathComplete.h"
#include "types/MovementMessagePathFailed.h"
#include "BSTCreateFactory.h"

// @f4 0x1425545f0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementMessageNewPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x142554640  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementMessagePathComplete, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x142554690  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementMessagePathFailed, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x1425546e0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementMessageNewPath, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x142554730  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementMessagePathComplete, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x142554780  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementMessagePathFailed, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x1425551d0  bssystem/bstcreatefactory.h:111
class MovementMessageNewPath;
template void BSTDerivedCreator<MovementMessageNewPath, MovementMessage>::Destroy(const MovementMessage*) const;

// @f4 0x1425551f0  bssystem/bstcreatefactory.h:111
class MovementMessagePathComplete;
template void BSTDerivedCreator<MovementMessagePathComplete, MovementMessage>::Destroy(const MovementMessage*) const;

// @f4 0x142555210  bssystem/bstcreatefactory.h:111
class MovementMessagePathFailed;
template void BSTDerivedCreator<MovementMessagePathFailed, MovementMessage>::Destroy(const MovementMessage*) const;
