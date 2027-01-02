// Functions of game/ai/movement/MovementHandlerAgentDirectControl in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/MovementHandlerAgentDirectControl.h"
#include "BSFixedString.h"
#include "types/MovementAgent.h"
#include "BSTCreateFactoryManager.h"
#include "BSTCreateFactory.h"
#include "BSTCreateFactory.inl"

// @f4 0x140f387b0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementHandlerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140f38800  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140f38b80  bssystem/bstcreatefactory.h:110
template MovementAgent* BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>::Create() const;

// @f4 0x140f38bd0  bssystem/bstcreatefactory.h:111
class MovementHandlerAgentDirectControl;
template void BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>::Destroy(const MovementAgent*) const;
