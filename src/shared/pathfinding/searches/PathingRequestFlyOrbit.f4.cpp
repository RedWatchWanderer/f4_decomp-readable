// Functions of shared/pathfinding/searches/PathingRequestFlyOrbit in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/BSPathingRequest.h"
#include "combat/PathingRequestFlyOrbit.h"
#include "BSTPathingFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x140795cb0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PathingRequestFlyOrbit, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x140795d00  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyOrbit, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x140796080  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<PathingRequestFlyOrbit, BSPathingRequest>::Destroy(const BSPathingRequest*) const;
