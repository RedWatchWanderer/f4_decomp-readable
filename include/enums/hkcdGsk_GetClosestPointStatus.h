// hkcdGsk::GetClosestPointStatus
// src: PDB
#pragma once

namespace hkcdGsk {
enum GetClosestPointStatus
{
    STATUS_OK_NOT_PENTRATING = 0,
    STATUS_OK_PENETRATING = 1,
    STATUS_PD_HEURISTIC_SAMPLING = 2,
    STATUS_PD_OUT_OF_MEMORY = 3,
    STATUS_OK_FLAG = 4,
    STATUS_PD_DISTANCE_TOO_BIG = 5,
    STATUS_PENETRATING = 6,
    STATUS_PD_UNSOLVABLE = 7,
};
}
