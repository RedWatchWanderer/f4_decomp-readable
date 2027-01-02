// Functions of shared/pathfinding/searches/PathingRequestFlee in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/PathingRequestFlee.h"
#include "types/BSPathingRequest.h"
#include "BSTPathingFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x1407920c0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PathingRequestFlee, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x140792110  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlee, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x140792490  bssystem/bstcreatefactory.h:111
class PathingRequestFlee;
template void BSTDerivedCreator<PathingRequestFlee, BSPathingRequest>::Destroy(const BSPathingRequest*) const;
