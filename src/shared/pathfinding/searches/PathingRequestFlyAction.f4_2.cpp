// Functions of shared/pathfinding/searches/PathingRequestFlyAction in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/BSPathingRequest.h"
#include "combat/PathingRequestFlyAction.h"
#include "BSTPathingFactoryManager.h"
#include "BSTCreateFactory.h"
#include "BSTCreateFactory.inl"

// @f4 0x140793890  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PathingRequestFlyAction, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x1407938e0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyAction, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x140793bf0  bssystem/bstcreatefactory.h:110
template BSPathingRequest* BSTDerivedCreator<PathingRequestFlyAction, BSPathingRequest>::Create() const;

// @f4 0x140793c40  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<PathingRequestFlyAction, BSPathingRequest>::Destroy(const BSPathingRequest*) const;
