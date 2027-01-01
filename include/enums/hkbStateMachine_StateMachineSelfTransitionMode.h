// hkbStateMachine::StateMachineSelfTransitionMode
// src: PC_PDB_2019
#pragma once

namespace hkbStateMachine_StateMachineSelfTransitionMode
{
    enum StateMachineSelfTransitionMode
    {
        SELF_TRANSITION_MODE_NO_TRANSITION,
        SELF_TRANSITION_MODE_TRANSITION_TO_START_STATE,
        SELF_TRANSITION_MODE_FORCE_TRANSITION_TO_START_STATE,
    };
}
