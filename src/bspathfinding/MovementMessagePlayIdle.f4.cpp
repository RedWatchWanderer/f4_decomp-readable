// Functions of bspathfinding/MovementMessagePlayIdle in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/MovementMessagePlayIdle.h"
#include "types/MovementMessage.h"
#include "BSTPathingFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x1425380b0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementMessagePlayIdle, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x142538100  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementMessagePlayIdle, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x1425384e0  bssystem/bstcreatefactory.h:111
class MovementMessagePlayIdle;
template void BSTDerivedCreator<MovementMessagePlayIdle, MovementMessage>::Destroy(const MovementMessage*) const;
