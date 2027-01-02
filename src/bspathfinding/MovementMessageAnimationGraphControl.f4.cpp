// Functions of bspathfinding/MovementMessageAnimationGraphControl in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/MovementMessageFreezeDirection.h"
#include "types/MovementMessage.h"
#include "BSTPathingFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x1424f60a0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementMessageFreezeDirection, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x1424f60f0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementMessageFreezeDirection, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x1424f6450  bssystem/bstcreatefactory.h:111
class MovementMessageFreezeDirection;
template void BSTDerivedCreator<MovementMessageFreezeDirection, MovementMessage>::Destroy(const MovementMessage*) const;
