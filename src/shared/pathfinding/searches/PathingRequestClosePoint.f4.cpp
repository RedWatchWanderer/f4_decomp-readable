// Functions of shared/pathfinding/searches/PathingRequestClosePoint in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/PathingRequestClosePoint.h"
#include "types/BSPathingRequest.h"
#include "BSTPathingFactoryManager.h"
#include "BSTCreateFactory.h"
#include "BSTCreateFactory.inl"

// @f4 0x14078e9e0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PathingRequestClosePoint, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x14078ea30  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestClosePoint, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x14078ee70  bssystem/bstcreatefactory.h:110
template BSPathingRequest* BSTDerivedCreator<PathingRequestClosePoint, BSPathingRequest>::Create() const;

// @f4 0x14078eec0  bssystem/bstcreatefactory.h:111
class PathingRequestClosePoint;
template void BSTDerivedCreator<PathingRequestClosePoint, BSPathingRequest>::Destroy(const BSPathingRequest*) const;
