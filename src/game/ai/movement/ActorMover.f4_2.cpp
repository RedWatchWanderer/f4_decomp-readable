// Functions of game/ai/movement/ActorMover in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/MovementParameters.h"
#include "types/IMovementParameters.h"
#include "BSTPathingFactoryManager.h"
#include "types/MovementParametersFixed.h"
#include "BSTCreateFactory.h"
#include "BSTCreateFactory.inl"

// @f4 0x140f23350  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementParameters, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x140f233a0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x140f233f0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x140f23440  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x140f23dc0  bssystem/bstcreatefactory.h:110
template IMovementParameters* BSTDerivedCreator<MovementParametersFixed, IMovementParameters>::Create() const;

// @f4 0x140f23e20  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<MovementParameters, IMovementParameters>::Destroy(const IMovementParameters*) const;

// @f4 0x140f23e40  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<MovementParametersFixed, IMovementParameters>::Destroy(const IMovementParameters*) const;
