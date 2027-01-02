// Functions of shared/pathfinding/searches/PathingRequestCover in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/PathingRequestCover.h"
#include "types/BSPathingRequest.h"
#include "BSTPathingFactoryManager.h"
#include "BSTCreateFactory.h"
#include "BSTCreateFactory.inl"

// @f4 0x140791a00  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PathingRequestCover, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x140791a50  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestCover, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x140791d60  bssystem/bstcreatefactory.h:110
template BSPathingRequest* BSTDerivedCreator<PathingRequestCover, BSPathingRequest>::Create() const;

// @f4 0x140791db0  bssystem/bstcreatefactory.h:111
class PathingRequestCover;
template void BSTDerivedCreator<PathingRequestCover, BSPathingRequest>::Destroy(const BSPathingRequest*) const;
