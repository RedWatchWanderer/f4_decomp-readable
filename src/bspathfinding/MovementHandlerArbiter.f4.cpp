// Functions of bspathfinding/MovementHandlerArbiter in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/MovementHandlerArbiter.h"
#include "BSFixedString.h"
#include "types/MovementArbiter.h"
#include "BSTCreateFactoryManager.h"
#include "BSTCreateFactory.h"
#include "BSTCreateFactory.inl"

// @f4 0x1424e88f0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementHandlerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x1424e8940  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter>, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x1424e9210  bssystem/bstcreatefactory.h:110
template MovementArbiter* BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter>::Create() const;

// @f4 0x1424e9260  bssystem/bstcreatefactory.h:111
class MovementHandlerArbiter;
template void BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter>::Destroy(const MovementArbiter*) const;
