// Functions of shared/pathfinding/pathing/QuestPathingRequest in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/QuestPathingRequest.h"
#include "types/BSPathingRequest.h"
#include "BSTPathingFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x1402893b0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<QuestPathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x140289400  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<QuestPathingRequest, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x14028a1d0  bssystem/bstcreatefactory.h:111
class QuestPathingRequest;
template void BSTDerivedCreator<QuestPathingRequest, BSPathingRequest>::Destroy(const BSPathingRequest*) const;
