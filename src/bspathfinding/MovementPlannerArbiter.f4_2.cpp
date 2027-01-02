// Functions of bspathfinding/MovementPlannerArbiter in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/MovementPlannerArbiter.h"
#include "BSFixedString.h"
#include "types/MovementArbiter.h"
#include "BSTCreateFactoryManager.h"
#include "BSTCreateFactory.h"
#include "BSTCreateFactory.inl"

// @f4 0x14253d640  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementPlannerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x14253d690  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter>, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x14253e940  bssystem/bstcreatefactory.h:110
template MovementArbiter* BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter>::Create() const;

// @f4 0x14253e990  bssystem/bstcreatefactory.h:111
class MovementPlannerArbiter;
template void BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter>::Destroy(const MovementArbiter*) const;
