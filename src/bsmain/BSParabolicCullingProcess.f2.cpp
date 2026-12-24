// Functions of bsmain/BSParabolicCullingProcess in the original source (src: PDB 1.10.155).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x1429777b0
namespace ns_BSParabolicCullingProcess_TestBaseVisibility_NiBound {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    float Dot(const NiPoint3& other) const { return x * other.x + y * other.y + z * other.z; }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
};

struct NiBound {
    NiPoint3 center;
    float radius;
};

struct NiPlane {
    NiPoint3 normal;
    float constant;

    float Distance(const NiPoint3& point) const { return normal.Dot(point) - constant; }
};

class BSParabolicCullingProcess {
public:
    bool TestBaseVisibility(const NiBound& bound);

    uint8_t unk000[0x1a8];
    void* unk1A8;
    NiPlane plane;
    NiBound sphere;
};

// src: RTTI
bool BSParabolicCullingProcess::TestBaseVisibility(const NiBound& bound) {
    float sphereDistance = (bound.center - sphere.center).Length();
    float planeDistance = plane.Distance(bound.center);
    if (sphereDistance - bound.radius - sphere.radius < 0.0f) {
        if (planeDistance - bound.radius < 0.0f)
            return true;
        int side = planeDistance < 0.0f ? 2 : (planeDistance > 0.0f ? 1 : 0);
        if (unk1A8 || side == 1)
            return true;
    }
    return false;
}
}   // namespace ns_BSParabolicCullingProcess_TestBaseVisibility_NiBound

// @f4 0x142977950
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSParabolicCullingProcess_TestParabolicCulling {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// A sphere: its centre and its radius (the radius also readable as an int).
class NiBound {
public:
    NiPoint3 m_kCenter;
    union {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

// A plane: its normal and the distance of the origin along that normal.
class NiPlane {
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
};

class NiAccumulator;
class NiCamera;

// A pointer to an object (layout only: the data member this function reads).
template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class BSCullingProcess {
public:
    uint8_t unk000[0x1A0];   // layout not known yet; the first field of the derived class is at 0x1A0
};

class BSParabolicCullingProcess : public BSCullingProcess {
public:
    float fCameraRadius;
    NiPointer<NiAccumulator> spBackAccumulator;
    NiPlane kCameraPlane;
    NiBound kCameraBound;
    uint32_t uiAppendState;
    NiPointer<NiCamera> spOwnedCamera;

protected:
    unsigned int TestParabolicCulling(NiBound const& arBound);
};

// Culls a bound against the camera's sphere, split in two by the camera plane. The result tells which accumulators
// append it: bit 0 the main accumulator, bit 1 the back accumulator. A bound outside the sphere, or behind the plane
// when there is no back accumulator, is not appended at all.
// src: PC_PDB_2019 0x142977950
unsigned int BSParabolicCullingProcess::TestParabolicCulling(NiBound const& arBound)
{
    unsigned int uiResult = 0;

    // distance between the surfaces of the bound and of the camera sphere
    NiPoint3 kDiff = arBound.m_kCenter - kCameraBound.m_kCenter;
    float fBoundDist = kDiff.Length() - arBound.m_fRadius - kCameraBound.m_fRadius;
    // signed distance of the bound's centre from the camera plane
    float fPlaneDist = arBound.m_kCenter.x * kCameraPlane.m_kNormal.x + arBound.m_kCenter.y * kCameraPlane.m_kNormal.y + arBound.m_kCenter.z * kCameraPlane.m_kNormal.z - kCameraPlane.m_fConstant;
    if (fBoundDist < 0.0f) {
        if (fPlaneDist - arBound.m_fRadius < 0.0f) {
            // the bound reaches across the plane: both accumulators, or the only one there is
            uiResult = spBackAccumulator.m_pObject ? 3 : 1;
        } else {
            // the bound lies entirely on one side of the plane: 1 in front of it, 0 on it, 2 behind it
            int iSide = (fPlaneDist < 0.0f) ? 2 : ((fPlaneDist > 0.0f) ? 1 : 0);
            // the main accumulator takes what is in front of the plane, the back accumulator what is not
            uiResult = iSide == 1 ? 1 : 2;
            if (!spBackAccumulator.m_pObject && uiResult == 2)
                uiResult = 0;
        }
    }
    return uiResult;
}
}   // namespace ns_BSParabolicCullingProcess_TestParabolicCulling
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x142977af0
namespace ns_NiPlane_WhichSideDistance {
// Classifies a value: 0 for zero, 1 for positive, 2 for negative.
int NiPlane_WhichSideDistance(float value)
{
    if (value < 0.0f)
        return 2;
    return value > 0.0f ? 1 : 0;
}
}   // namespace ns_NiPlane_WhichSideDistance
