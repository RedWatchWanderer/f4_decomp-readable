// Scaleform::Render::StrokerTypes
// src: PC_PDB_2019
#pragma once

namespace Scaleform
{
namespace Render
{
struct StrokerTypes
{
    // src: PC_PDB_2019
    enum LineCapType
    {
        ButtCap,
        SquareCap,
        RoundCap,
    };

    enum LineJoinType
    {
        MiterJoin,
        MiterBevelJoin,
        RoundJoin,
        BevelJoin,
    };
};
}
}
