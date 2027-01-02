// Functions of shared/pathfinding/searches/PathingRequestFlyLand in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/BSPathingRequest.h"
#include "combat/PathingRequestFlyLand.h"
#include "BSTPathingFactoryManager.h"
#include "BSTCreateFactory.h"
#include "BSTCreateFactory.inl"

// @f4 0x140795670  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PathingRequestFlyLand, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x1407956c0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyLand, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x1407959d0  bssystem/bstcreatefactory.h:110
template BSPathingRequest* BSTDerivedCreator<PathingRequestFlyLand, BSPathingRequest>::Create() const;

// @f4 0x140795a20  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<PathingRequestFlyLand, BSPathingRequest>::Destroy(const BSPathingRequest*) const;
