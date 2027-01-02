// Functions of shared/pathfinding/searches/PathingRequestFly in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/BSPathingRequest.h"
#include "combat/PathingRequestFly.h"
#include "BSTPathingFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x140792b80  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<PathingRequestFly, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x140792bd0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestFly, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x140792f70  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<PathingRequestFly, BSPathingRequest>::Destroy(const BSPathingRequest*) const;
