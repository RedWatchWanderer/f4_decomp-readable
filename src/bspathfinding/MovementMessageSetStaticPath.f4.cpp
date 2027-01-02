// Functions of bspathfinding/MovementMessageSetStaticPath in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/MovementMessageSetStaticPath.h"
#include "types/MovementMessage.h"
#include "BSTPathingFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x142538620  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementMessageSetStaticPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x142538670  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x1425389d0  bssystem/bstcreatefactory.h:111
class MovementMessageSetStaticPath;
template void BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage>::Destroy(const MovementMessage*) const;
