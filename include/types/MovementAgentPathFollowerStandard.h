// MovementAgentPathFollowerStandard: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/MovementAgent.h"

class MovementAgentPathFollowerStandard : public MovementAgent
{
public:
    MovementAgentPathFollowerStandard();
    // src: PC_PDB_2019
    enum PATH_FOLLOWER_STATE
    {
        IDLE,
        PATH_START,
        PLAYING_START_IDLE,
        ROTATE_BEFORE_MOVING,
        FOLLOWING_PATH_FIRST_HALF,
        UNUSED_WAS_PICK_END_IDLE,
        PLAYING_END_IDLE,
        ROTATE_AFTER_MOVING,
        WAITING_FOR_FULL_STOP,
        PATH_INTERRUPTED,
        LOADED_PATH_COMPLETE,
        WAITING_FOR_PATH_UPDATE,
        PATH_COMPLETE,
        FOLLOWING_PATH_SECOND_HALF,
        WAITING_TO_PLAY_PATH_START_IDLE,
        DOING_SHORTCUT,
        ROTATE_WHILE_MOVING_FIRST_HALF,
        ROTATE_WHILE_MOVING_SECOND_HALF,
    };

    virtual ~MovementAgentPathFollowerStandard();
};
