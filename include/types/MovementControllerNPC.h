// MovementControllerNPC: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/MovementControllerAI.h"

class MovementControllerNPC : public MovementControllerAI
{
public:
    // src: PC_PDB_2019
    enum QUEUED_MOVEMENT_TYPE_CHANGE
    {
        QMTC_NONE,
        QMTC_MOTION_DRIVEN,
        QMTC_ANIMATION_DRIVEN,
        QMTC_ANIMATION_DRIVEN_ALLOW_ROTATION,
    };

    // src: PC_PDB_2019
    enum MOVEMENT_TYPE
    {
        MT_ANIMATION,
        MT_CONTROLS,
        MT_AI_LAND,
        MT_AI_FLIGHT,
        MT_AI_LAND_ROT_PLUS_ANIMATION,
        MT_CONTROLS_ROT_PLUS_ANIMATION,
        MT_NODE_FOLLOWING,
        MT_DIRECT_CONTROL,
        MT_PLANNER_CONTROL,
        MT_DIRECT_CONTROL_ROT_PLUS_ANIMATION,
        MT_AI_LAND_LOW,
        MT_AI_FLIGHT_LOW,
        MT_AI_STATIC_PATH,
        MT_UNUSED_1,
        MT_UNUSED_2,
        MT_CONTROLS_WITH_TWEENER,
    };

    virtual ~MovementControllerNPC();
};
