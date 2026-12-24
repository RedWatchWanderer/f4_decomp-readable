// Functions of bsmain/BSOcclusionShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141cbeff0
namespace ns_BSOcclusionShape_TestLineSegment {
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }
    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
    NiPoint3 operator*(float fScalar) const { return NiPoint3(x * fScalar, y * fScalar, z * fScalar); }
    float operator*(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }
};

class NiPlane
{
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
};

class BSOcclusionShape
{
public:
    static bool TestLineSegment(NiPoint3& akPoint0, NiPoint3& akPoint1, NiPlane const& akPlane0, NiPlane const& akPlane1, NiPlane const& akPlane2);
};

// Intersects the segment with plane 0 and tests that the hit point is not behind plane 1 or plane 2.
// src: PC_PDB_2019 0x141cbeff0
bool BSOcclusionShape::TestLineSegment(NiPoint3& akPoint0, NiPoint3& akPoint1, NiPlane const& akPlane0, NiPlane const& akPlane1, NiPlane const& akPlane2)
{
    NiPoint3 direction = akPoint1 - akPoint0;
    NiPoint3 normal = akPlane0.m_kNormal;
    float denominator = normal * direction;
    if (denominator == 0.0f)
        return false;

    float t = (akPlane0.m_fConstant - akPoint0 * normal) / denominator;
    if (t < 0.0f || t > 1.0f)
        return false;

    NiPoint3 intersection = direction * t + akPoint0;
    if ((akPlane1.m_kNormal * intersection - akPlane1.m_fConstant) < -0.0001 || (akPlane2.m_kNormal * intersection - akPlane2.m_fConstant) < -0.0001)
        return false;
    return true;
}
}   // namespace ns_BSOcclusionShape_TestLineSegment
