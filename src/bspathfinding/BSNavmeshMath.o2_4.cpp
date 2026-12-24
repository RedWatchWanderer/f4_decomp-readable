// Functions of bspathfinding/BSNavmeshMath in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1424c57e0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_BSNavmeshMath_ProjectPointOntoLine {
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSNavmeshMath: static helpers only)
class BSNavmeshMath
{
public:
    static void ProjectPointOntoLine(const NiPoint3& aPoint, const NiPoint3& aLineStart, const NiPoint3& aLineEnd, NiPoint3& arRetPoint, bool* apRetInSegment);
};

// Projects aPoint onto the line through aLineStart and aLineEnd. *apRetInSegment (if given) tells whether the
// projection falls strictly between the two points.
// src: PC_PDB_2019 0x1424c57e0
void BSNavmeshMath::ProjectPointOntoLine(const NiPoint3& aPoint, const NiPoint3& aLineStart, const NiPoint3& aLineEnd, NiPoint3& arRetPoint, bool* apRetInSegment)
{
    NiPoint3 kDirection = aLineEnd - aLineStart;
    NiPoint3 kToPoint = aPoint;
    kToPoint -= aLineStart;
    if (apRetInSegment)
        *apRetInSegment = true;

    float fDot = kDirection.x * kToPoint.x + kDirection.y * kToPoint.y + kDirection.z * kToPoint.z;
    if (!(fDot > 0.0f) && apRetInSegment)
        *apRetInSegment = false;

    float fLengthSq = kDirection.x * kDirection.x;
    fLengthSq += kDirection.y * kDirection.y;
    fLengthSq += kDirection.z * kDirection.z;
    if (!(fLengthSq > fDot) && apRetInSegment)
        *apRetInSegment = false;

    // Q14: the result is written member by member through a __restrict pointer, so the three sums are formed
    // before the first store, as in the game
    NiPoint3* __restrict pRetPoint = &arRetPoint;
    kDirection *= fDot / fLengthSq;
    pRetPoint->x = aLineStart.x + kDirection.x;
    pRetPoint->y = aLineStart.y + kDirection.y;
    pRetPoint->z = aLineStart.z + kDirection.z;
}
}   // namespace ns_BSNavmeshMath_ProjectPointOntoLine
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
