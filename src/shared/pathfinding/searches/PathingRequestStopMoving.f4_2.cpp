// Functions of shared/pathfinding/searches/PathingRequestStopMoving in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/PathingRequestStopMoving.h"
#include "types/BSPathingRequest.h"
#include "BSTPathingFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x140798c90  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PathingRequestStopMoving, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x140798ce0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestStopMoving, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x140799080  bssystem/bstcreatefactory.h:111
class PathingRequestStopMoving;
template void BSTDerivedCreator<PathingRequestStopMoving, BSPathingRequest>::Destroy(const BSPathingRequest*) const;
