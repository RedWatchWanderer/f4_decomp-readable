// Functions of bspathfinding/BSNavmeshMath in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1424c86b0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmeshMath_DoCircleAndSegmentIntersect {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class BSNavmeshMath
{
public:
    static bool DoCircleAndSegmentIntersect(const NiPoint3& aCircleCenter, float afCircleRadius, const NiPoint3& aSegmentStart,
                                            const NiPoint3& aSegmentEnd);
};

// src: reasoned name (dot product; the engine's NiPoint3::Dot, which the shared NiPoint3.h does not declare)
inline float Dot(const NiPoint3& a, const NiPoint3& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// src: PC_PDB_2019 0x1424c86b0
bool BSNavmeshMath::DoCircleAndSegmentIntersect(const NiPoint3& aCircleCenter, float afCircleRadius, const NiPoint3& aSegmentStart,
                                                const NiPoint3& aSegmentEnd)
{
    NiPoint3 kClosest = aSegmentStart;
    NiPoint3 kSegment = aSegmentEnd - aSegmentStart;
    float fT = Dot(aCircleCenter - aSegmentStart, kSegment);
    if (fT > 0.0f)
    {
        float fLengthSq = Dot(kSegment, kSegment);
        if (!(fLengthSq > fT))
            kClosest = aSegmentEnd;
        else
            kClosest = aSegmentStart + kSegment * (fT / fLengthSq);
    }
    NiPoint3 kDiff = aCircleCenter - kClosest;
    return afCircleRadius * afCircleRadius > Dot(kDiff, kDiff);
}
}   // namespace ns_BSNavmeshMath_DoCircleAndSegmentIntersect
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
