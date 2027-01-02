// Functions of bspathfinding/MovementMessageBlocked in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/MovementMessageBlocked.h"
#include "types/MovementMessage.h"
#include "BSTPathingFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x142536950  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementMessageBlocked, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x1425369a0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementMessageBlocked, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x142536d00  bssystem/bstcreatefactory.h:111
class MovementMessageBlocked;
template void BSTDerivedCreator<MovementMessageBlocked, MovementMessage>::Destroy(const MovementMessage*) const;
