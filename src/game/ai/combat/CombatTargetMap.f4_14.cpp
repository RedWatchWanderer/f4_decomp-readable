// Functions of game/ai/combat/CombatTargetMap in the original source (src: PDB 1.10.155).
#define AITIMER_SPECIAL_MEMBERS
#define BGSWORLDLOCATION_SPECIAL_MEMBERS
#define BSFASTNAVMESH_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIREFOBJECTCTOR_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatCoveredPath.h"
#include "combat/CombatPathingGoalPolicyFindTargetLocation.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatPathDestinationActor.h"
#include "combat/CombatCoverSearch.h"
#include "CombatSharedPathT.h"
#include "CombatPathRequestGeneric.h"
#include "CombatPathT.h"
#include "BSTCreateFactoryManager.h"
#include "combat/BSPathingRequest.h"
#include "CombatPathingRequestGeneric.h"
#include "BSTPathingFactoryManager.h"
#include "combat/CombatTargetLocation.h"
#include "combat/CombatTargetLocationSearch.h"
#include "combat/CombatTargetLocationSearchResult.h"
#include "BSTCreateFactory.inl"

// @f4 0x141099000  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x141099050  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x1410990a0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x1410990f0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x141099140  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x141099190  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CombatTargetLocation, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x1410991e0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CombatTargetLocationSearch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x141099230  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<CombatTargetLocationSearchResult, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x141099280  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x1410992d0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x141099320  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x141099370  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x1410993c0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x141099410  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x141099460  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x1410994b0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x14109d6d0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::Create() const;

// @f4 0x14109d720  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::Create() const;

// @f4 0x14109d770  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::Create() const;

// @f4 0x14109d7c0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::Create() const;

// @f4 0x14109d910  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>::Create() const;
