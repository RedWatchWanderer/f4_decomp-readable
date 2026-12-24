// Functions of bspathfinding/BSNavmeshMath in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include <float.h>

// @f4 0x1424c4ef0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmeshMath_GetFullXYAngle {
// BSNavmeshMath::GetFullXYAngle: the angle in the XY plane from aV1 to aV2 around aVCenter, over the full 0-360 degrees
// (the inner angle, or 360 minus it when aV2 lies on the other side than abLeft asks for).
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern float RAD_TO_DEG_BSNavmeshMath;       // degrees per radian (57.29578), a writable global

// src: PC_PDB_2019 (class key)
class BSNavmeshMath {
public:
    static float GetFullXYAngle(const NiPoint3& aVCenter, const NiPoint3& aV1, const NiPoint3& aV2, bool abLeft);
};

inline float Dot3(const NiPoint3& a, const NiPoint3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float Length3(const NiPoint3& a) { return sqrtf(a.x * a.x + a.y * a.y + a.z * a.z); }

// src: PC_PDB_2019 0x1424c4ef0
float BSNavmeshMath::GetFullXYAngle(const NiPoint3& aVCenter, const NiPoint3& aV1, const NiPoint3& aV2, bool abLeft)
{
    const NiPoint3 kV1(aV1.x - aVCenter.x, aV1.y - aVCenter.y, 0.0f);
    const NiPoint3 kV2(aV2.x - aVCenter.x, aV2.y - aVCenter.y, 0.0f);
    const float fDot = Dot3(kV1, kV2);
    const float fLen = Length3(kV1) * Length3(kV2);
    float fCos = fDot / fLen;
    if (fCos > 1.0f)
        fCos = 1.0f;
    else if (fCos < -1.0f)
        fCos = -1.0f;
    const float fAngle = acosf(fCos) * RAD_TO_DEG_BSNavmeshMath;
    const float fCross = kV1.x * kV2.y - kV1.y * kV2.x;
    if ((fCross != 0.0f && abLeft && fCross < 0.0f) || (!abLeft && fCross > 0.0f))
        return 360.0f - fAngle;
    return fAngle;
}
}   // namespace ns_BSNavmeshMath_GetFullXYAngle
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1424c9720
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmeshMath_DoNavmeshTrianglesIntersect {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424c9720 (class, member names and parameter names)
class BSNavmeshMath
{
public:
    static bool IsPointInsideTriangle(const NiPoint3& arTriP0, const NiPoint3& arTriP1, const NiPoint3& arTriP2,
        const NiPoint3& arPoint, float& afHeight, float afMaxAbove, float afMaxBelow);
    static bool Find2DIntersection(const NiPoint3& arSegAP0, const NiPoint3& arSegAP1, const NiPoint3& arSegBP0,
        const NiPoint3& arSegBP1);
    static bool DoNavmeshTrianglesIntersect(const NiPoint3& arTriAP0, const NiPoint3& arTriAP1,
        const NiPoint3& arTriAP2, const NiPoint3& arTriBP0, const NiPoint3& arTriBP1, const NiPoint3& arTriBP2,
        float afMinHeight, float afDistanceEpsilon);
};

// Q14: smaller and larger of two values, written as min and max helpers
inline float NavMin(float a, float b) { return a < b ? a : b; }
inline float NavMax(float a, float b) { return a > b ? a : b; }

// Two navmesh triangles intersect when their bounding boxes (raised by afMinHeight) overlap and either a corner of
// one lies inside the other or two of their edges cross in the xy plane. Corners closer than afDistanceEpsilon count
// as shared: tests that involve a shared corner are skipped.
// src: PC_PDB_2019 0x1424c9720
bool BSNavmeshMath::DoNavmeshTrianglesIntersect(const NiPoint3& arTriAP0, const NiPoint3& arTriAP1,
    const NiPoint3& arTriAP2, const NiPoint3& arTriBP0, const NiPoint3& arTriBP1, const NiPoint3& arTriBP2,
    float afMinHeight, float afDistanceEpsilon)
{
    bool bIntersect = false;  // Q14: one result, set before the bounding boxes (decides the register seats)
    NiPoint3 kMinA;
    NiPoint3 kMaxA;
    kMinA.x = NavMin(arTriAP0.x, NavMin(arTriAP1.x, arTriAP2.x));
    kMinA.y = NavMin(arTriAP0.y, NavMin(arTriAP1.y, arTriAP2.y));
    kMinA.z = NavMin(arTriAP0.z, NavMin(arTriAP1.z, arTriAP2.z));
    kMaxA.x = NavMax(arTriAP0.x, NavMax(arTriAP1.x, arTriAP2.x));
    kMaxA.y = NavMax(arTriAP0.y, NavMax(arTriAP1.y, arTriAP2.y));
    kMaxA.z = NavMax(arTriAP0.z, NavMax(arTriAP1.z, arTriAP2.z)) + afMinHeight;

    NiPoint3 kMinB;
    NiPoint3 kMaxB;
    kMinB.x = NavMin(arTriBP0.x, NavMin(arTriBP1.x, arTriBP2.x));
    kMinB.y = NavMin(arTriBP0.y, NavMin(arTriBP1.y, arTriBP2.y));
    kMinB.z = NavMin(arTriBP0.z, NavMin(arTriBP1.z, arTriBP2.z));
    kMaxB.x = NavMax(arTriBP0.x, NavMax(arTriBP1.x, arTriBP2.x));
    kMaxB.y = NavMax(arTriBP0.y, NavMax(arTriBP1.y, arTriBP2.y));
    kMaxB.z = NavMax(arTriBP0.z, NavMax(arTriBP1.z, arTriBP2.z)) + afMinHeight;

    if (!(kMinB.x > kMaxA.x || kMaxB.x < kMinA.x || kMinB.y > kMaxA.y || kMaxB.y < kMinA.y || kMinB.z > kMaxA.z ||
        kMaxB.z < kMinA.z))  // Q14: the tests nest in the overlap branch so both false exits share the epilogue order
    {
        float fEpsilonSqr = afDistanceEpsilon * afDistanceEpsilon;
        // Q14: scoped difference temporaries stored through bShared before the named flags match the original scheduling
        bool bShared[9];
        { NiPoint3 d = arTriAP0 - arTriBP0; bShared[0] = fEpsilonSqr > d.Dot(d); }
        { NiPoint3 d = arTriAP1 - arTriBP0; bShared[1] = fEpsilonSqr > d.Dot(d); }
        { NiPoint3 d = arTriAP2 - arTriBP0; bShared[2] = fEpsilonSqr > d.Dot(d); }
        { NiPoint3 d = arTriAP0 - arTriBP1; bShared[3] = fEpsilonSqr > d.Dot(d); }
        { NiPoint3 d = arTriAP1 - arTriBP1; bShared[4] = fEpsilonSqr > d.Dot(d); }
        { NiPoint3 d = arTriAP2 - arTriBP1; bShared[5] = fEpsilonSqr > d.Dot(d); }
        { NiPoint3 d = arTriAP0 - arTriBP2; bShared[6] = fEpsilonSqr > d.Dot(d); }
        { NiPoint3 d = arTriAP1 - arTriBP2; bShared[7] = fEpsilonSqr > d.Dot(d); }
        { NiPoint3 d = arTriAP2 - arTriBP2; bShared[8] = fEpsilonSqr > d.Dot(d); }
        bool bA0B0 = bShared[0], bA1B0 = bShared[1], bA2B0 = bShared[2];
        bool bA0B1 = bShared[3], bA1B1 = bShared[4], bA2B1 = bShared[5];
        bool bA0B2 = bShared[6], bA1B2 = bShared[7], bA2B2 = bShared[8];

        float fdontCare;
        if ((!bA0B0 && !bA1B0 && !bA2B0 &&
                   IsPointInsideTriangle(arTriAP0, arTriAP1, arTriAP2, arTriBP0, fdontCare, FLT_MAX, FLT_MAX)) ||
            (!bA0B1 && !bA1B1 && !bA2B1 &&
                IsPointInsideTriangle(arTriAP0, arTriAP1, arTriAP2, arTriBP1, fdontCare, FLT_MAX, FLT_MAX)) ||
            (!bA0B2 && !bA1B2 && !bA2B2 &&
                IsPointInsideTriangle(arTriAP0, arTriAP1, arTriAP2, arTriBP2, fdontCare, FLT_MAX, FLT_MAX)) ||
            (!bA0B0 && !bA0B1 && !bA0B2 &&
                IsPointInsideTriangle(arTriBP0, arTriBP1, arTriBP2, arTriAP0, fdontCare, FLT_MAX, FLT_MAX)) ||
            (!bA1B0 && !bA1B1 && !bA1B2 &&
                IsPointInsideTriangle(arTriBP0, arTriBP1, arTriBP2, arTriAP1, fdontCare, FLT_MAX, FLT_MAX)) ||
            (!bA2B0 && !bA2B1 && !bA2B2 &&
                IsPointInsideTriangle(arTriBP0, arTriBP1, arTriBP2, arTriAP2, fdontCare, FLT_MAX, FLT_MAX)) ||
            (!bA0B0 && !bA1B1 && !bA0B1 && !bA1B0 && Find2DIntersection(arTriAP0, arTriAP1, arTriBP0, arTriBP1)) ||
            (!bA1B0 && !bA2B1 && !bA1B1 && !bA2B0 && Find2DIntersection(arTriAP1, arTriAP2, arTriBP0, arTriBP1)) ||
            (!bA2B0 && !bA0B1 && !bA2B1 && !bA0B0 && Find2DIntersection(arTriAP2, arTriAP0, arTriBP0, arTriBP1)) ||
            (!bA0B1 && !bA1B2 && !bA0B2 && !bA1B1 && Find2DIntersection(arTriAP0, arTriAP1, arTriBP1, arTriBP2)) ||
            (!bA1B1 && !bA2B2 && !bA1B2 && !bA2B1 && Find2DIntersection(arTriAP1, arTriAP2, arTriBP1, arTriBP2)) ||
            (!bA2B1 && !bA0B2 && !bA2B2 && !bA0B1 && Find2DIntersection(arTriAP2, arTriAP0, arTriBP1, arTriBP2)) ||
            (!bA0B2 && !bA1B0 && !bA0B0 && !bA1B2 && Find2DIntersection(arTriAP0, arTriAP1, arTriBP2, arTriBP0)) ||
            (!bA1B2 && !bA2B0 && !bA1B0 && !bA2B2 && Find2DIntersection(arTriAP1, arTriAP2, arTriBP2, arTriBP0)) ||
            (!bA2B2 && !bA0B0 && !bA2B0 && !bA0B2 && Find2DIntersection(arTriAP2, arTriAP0, arTriBP2, arTriBP0)))
            bIntersect = true;
    }
    return bIntersect;
}
}   // namespace ns_BSNavmeshMath_DoNavmeshTrianglesIntersect
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
