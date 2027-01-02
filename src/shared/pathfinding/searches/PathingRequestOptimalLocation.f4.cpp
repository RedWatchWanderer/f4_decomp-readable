// Functions of shared/pathfinding/searches/PathingRequestOptimalLocation in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/PathingRequestOptimalLocation.h"
#include "types/BSPathingRequest.h"
#include "BSTPathingFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x140797c10  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PathingRequestOptimalLocation, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x140797c60  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestOptimalLocation, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x140797ff0  bssystem/bstcreatefactory.h:111
class PathingRequestOptimalLocation;
template void BSTDerivedCreator<PathingRequestOptimalLocation, BSPathingRequest>::Destroy(const BSPathingRequest*) const;
