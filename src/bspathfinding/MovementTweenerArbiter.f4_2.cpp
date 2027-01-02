// Functions of bspathfinding/MovementTweenerArbiter in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/MovementTweenerArbiter.h"
#include "BSFixedString.h"
#include "types/MovementArbiter.h"
#include "BSTCreateFactoryManager.h"
#include "BSTCreateFactory.h"
#include "BSTCreateFactory.inl"

// @f4 0x1424f74b0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementTweenerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1424f7500  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter>, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1424f7cb0  bssystem/bstcreatefactory.h:110
template MovementArbiter* BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter>::Create() const;

// @f4 0x1424f7d00  bssystem/bstcreatefactory.h:111
class MovementTweenerArbiter;
template void BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter>::Destroy(const MovementArbiter*) const;
