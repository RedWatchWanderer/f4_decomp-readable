// Functions of bspathfinding/BSNavmeshMath in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include <math.h>

// @f4 0x1424c74d0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmeshMath_LineSegmentToLine2DIntersection_NiPoint3_NiPoint3_NiPoint3_NiPoint3_NiPoint3 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 BSNavmeshMath (static methods from the map)
class BSNavmeshMath {
public:
    static bool LineSegmentToLine2DIntersection(const NiPoint3& arSegmentStart, const NiPoint3& arSegmentEnd, const NiPoint3& arLineStart, const NiPoint3& arLineEnd, NiPoint3* apOutIntersection);
};

// src: PC_PDB_2019 0x1424c74d0
bool BSNavmeshMath::LineSegmentToLine2DIntersection(const NiPoint3& arSegmentStart, const NiPoint3& arSegmentEnd, const NiPoint3& arLineStart, const NiPoint3& arLineEnd, NiPoint3* apOutIntersection)
{
    NiPoint3 kStart = arSegmentStart;   // src: reasoned. Q14: the segment start is read once into a local, the game keeps its x and y in registers
    NiPoint3 kSeg = arSegmentEnd - kStart;   // src: reasoned (segment direction)
    NiPoint3 kLine = arLineEnd - arLineStart;   // src: reasoned (line direction)

    float fDenom = kLine.x * kSeg.y - kLine.y * kSeg.x;   // src: reasoned. Q14: operand order of the 2D cross product as the game multiplies it
    if (fDenom == 0.0f)
        return false;

    NiPoint3 kDiff = kStart - arLineStart;   // src: reasoned
    float fT = (kDiff.x * kLine.y - kDiff.y * kLine.x) / fDenom;   // src: reasoned (position along the segment)
    if (fT < 0.0f || fT > 1.0f)
        return false;

    if (apOutIntersection)
        *apOutIntersection = kStart + kSeg * fT;
    return true;
}
}   // namespace ns_BSNavmeshMath_LineSegmentToLine2DIntersection_NiPoint3_NiPoint3_NiPoint3_NiPoint3_NiPoint3
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1424c94b0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmeshMath_FindPointOnCircleAtGivenOffsetFromLine {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424c94b0 (FindPointOnCircleAtGivenOffsetFromLine and its parameter names)
// src: PC_PDB_2019 0x1424c93a0 (RaySphereIntersection); PDB 1.10.155 (class key, its parameter names)
class BSNavmeshMath
{
public:
    static unsigned int RaySphereIntersection(const NiPoint3& arRayStart, const NiPoint3& arRayDelta, const NiPoint3& arSphereCenter,
                                              float afSphereRadius, float& arfRetTOI, float& arfRetTOE);
    static bool FindPointOnCircleAtGivenOffsetFromLine(const NiPoint3& arPointOnLine, const NiPoint3& arLineTangent,
                                                       const NiPoint3& arLineOffset, const NiPoint3& arCircleCenter,
                                                       float afCircleRadius, NiPoint3& arOutPointOnCircle);
};

// src: PC_PDB_2019 0x1424c93a0 (function name); PDB 1.10.155 (parameter names)
// Where the ray start + t * delta enters and leaves the circle around the sphere's centre in the XY plane: the two
// roots of the quadratic, FLT_MAX when the ray misses; returns the number of roots found.
unsigned int BSNavmeshMath::RaySphereIntersection(const NiPoint3& arRayStart, const NiPoint3& arRayDelta, const NiPoint3& arSphereCenter,
                                                  float afSphereRadius, float& arfRetTOI, float& arfRetTOE)
{
    arfRetTOI = FLT_MAX;
    arfRetTOE = FLT_MAX;
    float fDeltaX = arRayDelta.x;   // Q14: ours, kept for the bytes (the PDB lists no locals)
    float fDeltaY = arRayDelta.y;   // Q14: ours, kept for the bytes (the PDB lists no locals)
    float fDx = arRayStart.x - arSphereCenter.x;   // Q14: ours, kept for the bytes (the PDB lists no locals)
    float fDy = arRayStart.y - arSphereCenter.y;   // Q14: ours, kept for the bytes (the PDB lists no locals)
    float fA = fDeltaX * fDeltaX + fDeltaY * fDeltaY;   // Q14: ours, kept for the bytes (the PDB lists no locals)
    float fB = (fDx * fDeltaX + fDy * fDeltaY) * 2.0f;   // Q14: ours, kept for the bytes (the PDB lists no locals)
    // Q14: ours, kept for the bytes (the PDB lists no locals)
    float fDiscriminant = fB * fB - 4.0f * fA * (fDx * fDx + fDy * fDy - afSphereRadius * afSphereRadius);
    unsigned int uiRoots = 0;   // Q14: ours, kept for the bytes (the PDB lists no locals)
    if (fDiscriminant > 0.0f)
    {
        float fInv = 1.0f / (2.0f * fA);   // Q14: ours, kept for the bytes (the PDB lists no locals)
        float fRoot = sqrtf(fDiscriminant);   // Q14: ours, kept for the bytes (the PDB lists no locals)
        arfRetTOI = (-fB - fRoot) * fInv;
        arfRetTOE = (fRoot - fB) * fInv;
        uiRoots = 2;
    }
    return uiRoots;
}

// src: PC_PDB_2019 0x1424c94b0
// The point where the line, moved by the offset, first enters the circle (XY plane); false when it misses the circle.
bool BSNavmeshMath::FindPointOnCircleAtGivenOffsetFromLine(const NiPoint3& arPointOnLine, const NiPoint3& arLineTangent,
                                                           const NiPoint3& arLineOffset, const NiPoint3& arCircleCenter,
                                                           float afCircleRadius, NiPoint3& arOutPointOnCircle)
{
    float fEnter;
    float fExit;
    // Q14: ours, kept for the bytes (the PDB lists no locals)
    bool bFound = RaySphereIntersection(arPointOnLine + arLineOffset, arLineTangent, arCircleCenter, afCircleRadius, fEnter, fExit) == 2;
    if (bFound)
        arOutPointOnCircle = arPointOnLine + arLineOffset + arLineTangent * fEnter;
    return bFound;
}
}   // namespace ns_BSNavmeshMath_FindPointOnCircleAtGivenOffsetFromLine
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
