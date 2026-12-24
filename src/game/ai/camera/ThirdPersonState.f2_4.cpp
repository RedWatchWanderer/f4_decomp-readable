// Functions of game/ai/camera/ThirdPersonState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x1412556a0
namespace ns_CalcCameraDistanceFromSearchHitPoint {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }


    float Length() const { return sqrtf(x * x + y * y + z * z); }
    float Dot(const NiPoint3& rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
    float Unitize();
};

extern const NiPoint3 NiPoint3_ZERO_2;
extern const float real_3f800000;
extern const float real_358637bd;
extern const float real_41700000;

inline float NiPoint3::Unitize()
{
    float fLength = Length();

    if (fLength > real_358637bd) {
        float fRecip = real_3f800000 / fLength;
        x *= fRecip;
        y *= fRecip;
        z *= fRecip;
    } else {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
        fLength = 0.0f;
    }
    return fLength;
}

class BSNavmeshMath {
public:
    static float DistanceFromSegment(const NiPoint3& aPoint, const NiPoint3& aSegmentStart, const NiPoint3& aSegmentEnd, bool* apRetInSegment, NiPoint3* apPointOnSegment);
};

// src: PC_PDB_2019 0x1412556a0
float CalcCameraDistanceFromSearchHitPoint(const NiPoint3& arCasterOrigin, const NiPoint3& arCasterEnd, const NiPoint3& arPlayerToCameraDir, float aCameraDist, const NiPoint3& arHitPoint)
{
    NiPoint3 pointOnLine = NiPoint3_ZERO_2;
    float fDistFromLine = BSNavmeshMath::DistanceFromSegment(arHitPoint, arCasterOrigin, arCasterEnd, 0, &pointOnLine);
    NiPoint3 hitDir = arHitPoint - arCasterOrigin;
    hitDir.Unitize();

    float fDot = hitDir.Dot(arPlayerToCameraDir);
    float fLineDist = (pointOnLine - arCasterOrigin).Length();
    if (fDot < 0.0f)
        fDot = 0.0f;
    float fOffLine = 0.0f;
    if (fDistFromLine >= real_41700000)
        fOffLine = fDistFromLine - real_41700000;
    return (fLineDist - real_41700000) * fDot + (real_3f800000 - fDot) * aCameraDist + fOffLine * 1.7f;
}
}   // namespace ns_CalcCameraDistanceFromSearchHitPoint
