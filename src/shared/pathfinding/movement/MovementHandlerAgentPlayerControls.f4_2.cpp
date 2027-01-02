// Functions of shared/pathfinding/movement/MovementHandlerAgentPlayerControls in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/MovementHandlerAgentPlayerControls.h"
#include "BSFixedString.h"
#include "types/MovementAgent.h"
#include "BSTCreateFactoryManager.h"
#include "BSTCreateFactory.h"
#include "BSTCreateFactory.inl"

// @f4 0x140284fb0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<MovementHandlerAgentPlayerControls, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(const BSFixedString&);

// @f4 0x140285000  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(const BSFixedString&);

// @f4 0x140285940  bssystem/bstcreatefactory.h:110
template MovementAgent* BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent>::Create() const;

// @f4 0x140285990  bssystem/bstcreatefactory.h:111
class MovementHandlerAgentPlayerControls;
template void BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent>::Destroy(const MovementAgent*) const;
