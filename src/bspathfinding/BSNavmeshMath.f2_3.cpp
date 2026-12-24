// Functions of bspathfinding/BSNavmeshMath in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1424c4ca0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmeshMath_DistanceFromSegment2D {
#define NIPOINT3_SPECIAL_MEMBERS

class BSNavmeshMath
{
public:
    static float DistanceFromSegment2D(const NiPoint3& arPoint, const NiPoint3& arSegmentStart,
                                       const NiPoint3& arSegmentEnd);
};

// src: PC_PDB_2019 0x1424c4ca0
float BSNavmeshMath::DistanceFromSegment2D(const NiPoint3& arPoint, const NiPoint3& arSegmentStart,
                                           const NiPoint3& arSegmentEnd)
{
    NiPoint3 direction(arSegmentEnd.x - arSegmentStart.x, arSegmentEnd.y - arSegmentStart.y, 0.0f);
    float length = sqrtf(direction.y * direction.y + direction.x * direction.x);
    if (length > 1e-6f) {
        const float invLength = 1.0f / length;
        direction.x *= invLength;
        direction.y *= invLength;
    } else {
        direction.x = 0.0f;
        direction.y = 0.0f;
        length = 0.0f;
    }

    // Q14: Form the relative point in place before projecting it onto the segment.
    NiPoint3 relative(arPoint.x, arPoint.y, 0.0f);
    relative.x -= arSegmentStart.x;
    relative.y -= arSegmentStart.y;
    const float projection = direction.y * relative.y + direction.x * relative.x;
    if (projection <= length)
        length = projection < 0.0f ? 0.0f : projection;

    const float along = length;
    NiPoint3 delta(direction.x * along + arSegmentStart.x - arPoint.x,
                   direction.y * along + arSegmentStart.y - arPoint.y, 0.0f);
    return sqrtf(delta.x * delta.x + delta.y * delta.y);
}
}   // namespace ns_BSNavmeshMath_DistanceFromSegment2D
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1424c4df0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmeshMath_GetInnerAngle {
#define NIPOINT3_SPECIAL_MEMBERS

extern "C" float acosf(float);
extern "C" float sqrtf(float);
extern const float RAD_TO_DEG_BSNavmeshMath; // RAD_TO_DEG

class BSNavmeshMath
{
public:
    static float GetInnerAngle(const NiPoint3& aVCenter, const NiPoint3& aV1, const NiPoint3& aV2);
};

// src: PC_PDB_2019 0x1424c4df0
float BSNavmeshMath::GetInnerAngle(const NiPoint3& aVCenter, const NiPoint3& aV1, const NiPoint3& aV2)
{
    const NiPoint3 first(aV1.x - aVCenter.x, aV1.y - aVCenter.y, aV1.z - aVCenter.z);
    const NiPoint3 second(aV2.x - aVCenter.x, aV2.y - aVCenter.y, aV2.z - aVCenter.z);
    // Q14: The first squared length sums Y before X; the second sums X before Y.
    const float firstLength = sqrtf(first.y * first.y + first.x * first.x + first.z * first.z);
    const float secondLength = sqrtf(second.x * second.x + second.y * second.y + second.z * second.z);
    const float dot = first.x * second.x + first.y * second.y + first.z * second.z;
    float cosine = dot / (firstLength * secondLength);
    if (cosine > 1.0f)
        cosine = 1.0f;
    else if (cosine < -1.0f)
        cosine = -1.0f;
    return acosf(cosine) * RAD_TO_DEG_BSNavmeshMath;
}
}   // namespace ns_BSNavmeshMath_GetInnerAngle
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
