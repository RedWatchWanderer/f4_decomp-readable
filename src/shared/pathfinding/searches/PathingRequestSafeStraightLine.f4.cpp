// Functions of shared/pathfinding/searches/PathingRequestSafeStraightLine in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/PathingRequestSafeStraightLine.h"
#include "types/BSPathingRequest.h"
#include "BSTPathingFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x140798790  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PathingRequestSafeStraightLine, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x1407987e0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestSafeStraightLine, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x140798b80  bssystem/bstcreatefactory.h:111
class PathingRequestSafeStraightLine;
template void BSTDerivedCreator<PathingRequestSafeStraightLine, BSPathingRequest>::Destroy(const BSPathingRequest*) const;
