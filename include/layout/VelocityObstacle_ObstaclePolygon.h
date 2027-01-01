// VelocityObstacle::ObstaclePolygon: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct VelocityObstacle_ObstaclePolygon
{
    char pad00[0xa0];
    int eType;   // 0xa0
    char pada4[0x4];
};   // 0xa8
}
