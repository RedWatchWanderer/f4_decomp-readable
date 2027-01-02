// Functions of shared/pathfinding/pathing/PathingRequest in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/BSPathingRequest.h"
#include "combat/PathingRequest.h"
#include "BSTPathingFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x14077b6a0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x14077b6f0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<PathingRequest, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x14077ba60  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<PathingRequest, BSPathingRequest>::Destroy(const BSPathingRequest*) const;
