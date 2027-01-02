// Functions of shared/pathfinding/searches/PathingRequestClosestGoal in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/PathingRequestClosestGoal.h"
#include "types/BSPathingRequest.h"
#include "BSTPathingFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x14078fae0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PathingRequestClosestGoal, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x14078fb30  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestClosestGoal, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x140790840  bssystem/bstcreatefactory.h:111
class PathingRequestClosestGoal;
template void BSTDerivedCreator<PathingRequestClosestGoal, BSPathingRequest>::Destroy(const BSPathingRequest*) const;
