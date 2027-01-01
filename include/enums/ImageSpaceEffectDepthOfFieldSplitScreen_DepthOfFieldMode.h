// ImageSpaceEffectDepthOfFieldSplitScreen::DepthOfFieldMode
// src: PC_PDB_2019
#pragma once

namespace ImageSpaceEffectDepthOfFieldSplitScreen_DepthOfFieldMode
{
    enum DepthOfFieldMode
    {
        DOF_FRONT_BACK,
        DOF_FRONT,
        DOF_BACK,
        DOF_NONE,
        DOF_MODE_MASK = 3,
        DOF_NO_SKY_MASK,
        DOF_RADIUS_MASK = 120,
        DOF_RADIUS_SHIFT = 3,
    };
}
