// Functions of bspathfinding/MovementPathManagerArbiter in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/MovementPathManagerArbiter.h"
#include "BSFixedString.h"
#include "types/MovementArbiter.h"
#include "BSTCreateFactoryManager.h"
#include "BSTCreateFactory.h"
#include "BSTCreateFactory.inl"

// @f4 0x142501270  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementPathManagerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1425012c0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerArbiter, MovementArbiter>, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1425020a0  bssystem/bstcreatefactory.h:110
template MovementArbiter* BSTDerivedCreator<MovementPathManagerArbiter, MovementArbiter>::Create() const;

// @f4 0x1425020f0  bssystem/bstcreatefactory.h:111
class MovementPathManagerArbiter;
template void BSTDerivedCreator<MovementPathManagerArbiter, MovementArbiter>::Destroy(const MovementArbiter*) const;
