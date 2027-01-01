// hkVertexFormat::ComponentUsage
// src: PC_PDB_2019
#pragma once

namespace hkVertexFormat_ComponentUsage
{
    enum ComponentUsage
    {
        USAGE_NONE,
        USAGE_POSITION,
        USAGE_NORMAL,
        USAGE_COLOR,
        USAGE_TANGENT,
        USAGE_BINORMAL,
        USAGE_BLEND_MATRIX_INDEX,
        USAGE_BLEND_WEIGHTS,
        USAGE_BLEND_WEIGHTS_LAST_IMPLIED,
        USAGE_TEX_COORD,
        USAGE_POINT_SIZE,
        USAGE_USER,
        USAGE_LAST,
    };
}
