// Functions of bspathfinding/BSNavmeshMath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/BSNavmeshMath.h"

// @f4 0x1424c7ee0  bspathfinding/BSNavmeshMath.cpp:1688

// src: PC_PDB_2019 0x1424c7ee0
bool BSNavmeshMath::CheckSegmentsOverlap(const NiPoint3& arSegment1Start, const NiPoint3& arSegment1End,
                                         const NiPoint3& arSegment2Start, const NiPoint3& arSegment2End)
{
    const NiPoint3 segment1Vec = {arSegment1End.x - arSegment1Start.x, arSegment1End.y - arSegment1Start.y,
                                arSegment1End.z - arSegment1Start.z};
    const NiPoint3 vec1 = {arSegment2Start.x - arSegment1Start.x, arSegment2Start.y - arSegment1Start.y,
                            arSegment2Start.z - arSegment1Start.z};
    const float fdot1 = vec1.x * segment1Vec.x + vec1.y * segment1Vec.y + vec1.z * segment1Vec.z;
    const float fsegment1LengthSquared = segment1Vec.x * segment1Vec.x + segment1Vec.y * segment1Vec.y + segment1Vec.z * segment1Vec.z;

    // Q14: Accumulate the overlap result rather than returning from each comparison.
    bool bresult = false;
    if (fdot1 < fsegment1LengthSquared)
    {
        const NiPoint3 vec2 = {arSegment2End.x - arSegment1Start.x, arSegment2End.y - arSegment1Start.y,
                              arSegment2End.z - arSegment1Start.z};
        bresult = vec2.x * segment1Vec.x + vec2.y * segment1Vec.y + vec2.z * segment1Vec.z > 0.0f;
    }
    return bresult;
}
