// Functions of bspathfinding/BSNavmeshMath in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1424c5390
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_BSNavmeshMath_ProjectPointOntoSegment_NiPoint3_NiPoint3_NiPoint3 {
#define NIPOINT3OPS_SPECIAL_MEMBERS

inline float Dot(const NiPoint3& a, const NiPoint3& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline float SqrLength(const NiPoint3& v)
{
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

class BSNavmeshMath
{
public:
    static float ProjectPointOntoSegment(const NiPoint3& arPoint, const NiPoint3& arSegmentStart, const NiPoint3& arSegmentEnd);
};

// src: PC_PDB_2019 0x1424c5390
float BSNavmeshMath::ProjectPointOntoSegment(const NiPoint3& arPoint, const NiPoint3& arSegmentStart, const NiPoint3& arSegmentEnd)
{
    float fT = 0.0f;
    NiPoint3 kSeg = arSegmentEnd - arSegmentStart;
    NiPoint3 kDiff = arPoint - arSegmentStart;
    float fDot = Dot(kDiff, kSeg);
    if (fDot > fT)
    {
        float fLenSq = SqrLength(kSeg);
        if (fDot >= fLenSq)
            fT = 1.0f;
        else
            fT = fDot / fLenSq;
    }
    return fT;
}
}   // namespace ns_BSNavmeshMath_ProjectPointOntoSegment_NiPoint3_NiPoint3_NiPoint3
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
