// Functions of bspathfinding/BSPathingRequest in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/BSPathingRequest.h"
#include "BSTPathingFactoryManager.h"
#include "BSTCreateFactory.h"
#include "BSTCreateFactory.inl"

// @f4 0x1424c2fd0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BSPathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x1424c3020  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BSPathingRequest, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x1424c3a80  bssystem/bstcreatefactory.h:110
template BSPathingRequest* BSTDerivedCreator<BSPathingRequest, BSPathingRequest>::Create() const;

// @f4 0x1424c3ad0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<BSPathingRequest, BSPathingRequest>::Destroy(const BSPathingRequest*) const;
