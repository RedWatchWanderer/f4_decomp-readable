// Functions of shared/pathfinding/searches/PathingRequestFlyHover in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/BSPathingRequest.h"
#include "combat/PathingRequestFlyHover.h"
#include "BSTPathingFactoryManager.h"
#include "BSTCreateFactory.h"
#include "BSTCreateFactory.inl"

// @f4 0x140794280  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PathingRequestFlyHover, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x1407942d0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyHover, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x140794b50  bssystem/bstcreatefactory.h:110
template BSPathingRequest* BSTDerivedCreator<PathingRequestFlyHover, BSPathingRequest>::Create() const;

// @f4 0x140794ba0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<PathingRequestFlyHover, BSPathingRequest>::Destroy(const BSPathingRequest*) const;
