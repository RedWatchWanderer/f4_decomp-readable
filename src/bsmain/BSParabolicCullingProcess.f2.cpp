// Functions of bsmain/BSParabolicCullingProcess in the original source (src: PDB 1.10.155).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include <math.h>
#include "NiPoint3.h"
#include "types/NiAccumulator.h"
#include "types/NiCamera.h"
#include "types/BSCullingProcess.h"
#include "types/NiPlane.h"

// @f4 0x1429777b0  bsmain/BSParabolicCullingProcess.cpp:307
namespace ns_BSParabolicCullingProcess_TestBaseVisibility_NiBound {

struct NiBound {
    NiPoint3 m_kCenter;
    float radius;
};

struct NiPlane {
    NiPoint3 m_kNormal;
    float m_fConstant;

    float Distance(const NiPoint3& point) const { return m_kNormal.Dot(point) - m_fConstant; }
};

class BSParabolicCullingProcess {
public:
    bool TestBaseVisibility(const NiBound& bound);

    uint8_t unk000[0x1a8];
    NiAccumulator* spBackAccumulator_m_pObject;
    NiPlane kCameraPlane;
    NiBound kCameraBound;
};

// src: RTTI
bool BSParabolicCullingProcess::TestBaseVisibility(const NiBound& aBound) {
    float sphereDistance = (aBound.m_kCenter - kCameraBound.m_kCenter).Length();
    float fplanedist = kCameraPlane.Distance(aBound.m_kCenter);
    if (sphereDistance - aBound.radius - kCameraBound.radius < 0.0f) {
        if (fplanedist - aBound.radius < 0.0f)
            return true;
        int iboundside = fplanedist < 0.0f ? 2 : (fplanedist > 0.0f ? 1 : 0);
        if (spBackAccumulator_m_pObject || iboundside == 1)
            return true;
    }
    return false;
}
}   // namespace ns_BSParabolicCullingProcess_TestBaseVisibility_NiBound

// @f4 0x142977950  bsmain/BSParabolicCullingProcess.cpp:53
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSParabolicCullingProcess_TestParabolicCulling {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS




// A pointer to an object (layout only: the data member this function reads).
template <class T>
class NiPointer {
public:
    T* m_pObject;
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
    unsigned int uiresult = 0;

    // distance between the surfaces of the bound and of the camera sphere
    NiPoint3 kDiff = arBound.m_kCenter - kCameraBound.m_kCenter;
    float fBoundDist = kDiff.Length() - arBound.m_fRadius - kCameraBound.m_fRadius;
    // signed distance of the bound's centre from the camera plane
    float fplanedist = arBound.m_kCenter.x * kCameraPlane.m_kNormal.x + arBound.m_kCenter.y * kCameraPlane.m_kNormal.y + arBound.m_kCenter.z * kCameraPlane.m_kNormal.z - kCameraPlane.m_fConstant;
    if (fBoundDist < 0.0f) {
        if (fplanedist - arBound.m_fRadius < 0.0f) {
            // the bound reaches across the plane: both accumulators, or the only one there is
            uiresult = spBackAccumulator.m_pObject ? 3 : 1;
        } else {
            // the bound lies entirely on one side of the plane: 1 in front of it, 0 on it, 2 behind it
            int iboundside = (fplanedist < 0.0f) ? 2 : ((fplanedist > 0.0f) ? 1 : 0);
            // the main accumulator takes what is in front of the plane, the back accumulator what is not
            uiresult = iboundside == 1 ? 1 : 2;
            if (!spBackAccumulator.m_pObject && uiresult == 2)
                uiresult = 0;
        }
    }
    return uiresult;
}
}   // namespace ns_BSParabolicCullingProcess_TestParabolicCulling
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x142977af0  gamebryo/corelibs/nimain/NiPlane.h:49
// Classifies a value: 0 for zero, 1 for positive, 2 for negative.
int NiPlane_WhichSideDistance(float afDistance)
{
    if (afDistance < 0.0f)
        return 2;
    return afDistance > 0.0f ? 1 : 0;
}
