// Functions of shared/pathfinding/searches/PathingRequestLOS in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/PathingRequestLOS.h"
#include "types/BSPathingRequest.h"
#include "BSTPathingFactoryManager.h"
#include "BSTCreateFactory.h"
#include "BSTCreateFactory.inl"

// @f4 0x1407971d0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PathingRequestLOS, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x140797220  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestLOS, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x1407976b0  bssystem/bstcreatefactory.h:110
template BSPathingRequest* BSTDerivedCreator<PathingRequestLOS, BSPathingRequest>::Create() const;

// @f4 0x140797710  bssystem/bstcreatefactory.h:111
class PathingRequestLOS;
template void BSTDerivedCreator<PathingRequestLOS, BSPathingRequest>::Destroy(const BSPathingRequest*) const;
