// Functions of bsmain/BSBezierCurve in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray_inst.h"

// @f4 0x141cf7b50
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSBezierCurve_GetPosition {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


class BSBezierCurve {
public:
    NiPoint3 GetPosition(float afTime) const;

protected:
    float GetBernsteinValue(unsigned int degree, unsigned int index, float time) const;
    struct Sample;
    BSTArray<NiPoint3, BSTArrayHeapAllocator> PointsA;
    BSTArray<Sample, BSTArrayHeapAllocator> SamplesA;
};

extern "C" const NiPoint3 NiPoint3_ZERO_2;

// src: PC_PDB_2019 0x141cf7b50
NiPoint3 BSBezierCurve::GetPosition(float afTime) const
{
    unsigned int index = 0;
    const unsigned int count = PointsA.size;
    float y = NiPoint3_ZERO_2.y;
    float z = NiPoint3_ZERO_2.z;
    NiPoint3 result(NiPoint3_ZERO_2.x, y, z);
    if (index < count) {
        const NiPoint3* point = static_cast<const NiPoint3*>(PointsA.data);
        do {
            const float weight = GetBernsteinValue(count - 1, index, afTime);
            const NiPoint3& controlPoint = *point;
            const NiPoint3 contribution = weight * controlPoint;
            z += contribution.z;
            result.z = z;
            result.x += contribution.x;
            y += contribution.y;
            result.y = y;
            ++point;
        } while (++index < count);
    }
    return result;
}
}   // namespace ns_BSBezierCurve_GetPosition
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
