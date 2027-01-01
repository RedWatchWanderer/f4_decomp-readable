// Movement::SPEED_DIRECTION
// src: PC_PDB_2019
#pragma once

namespace Movement
{
    enum SPEED_DIRECTION
    {
        TRANSLATION,
        LEFT = 0,
        RIGHT,
        FORWARD,
        BACK,
        ROTATIONS,
        PITCH = 4,
        ROLL,
        YAW,
        DIR_COUNT,
    };
}
