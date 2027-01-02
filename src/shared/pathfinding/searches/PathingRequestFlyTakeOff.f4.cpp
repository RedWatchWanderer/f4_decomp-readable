// Functions of shared/pathfinding/searches/PathingRequestFlyTakeOff in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/PathingRequestFlyTakeOff.h"
#include "types/BSPathingRequest.h"
#include "BSTPathingFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x1407961e0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PathingRequestFlyTakeOff, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x140796230  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x1407965b0  bssystem/bstcreatefactory.h:111
class PathingRequestFlyTakeOff;
template void BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest>::Destroy(const BSPathingRequest*) const;
