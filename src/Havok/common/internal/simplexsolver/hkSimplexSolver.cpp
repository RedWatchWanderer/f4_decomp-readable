// Functions of Havok/common/internal/simplexsolver/hkSimplexSolver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141a8c880
namespace ns_hkSimplexSolverSortInfo {
// Layout fits the Havok surface constraint (plane, velocity, frictions, priority); names reasoned.
struct hkSurfaceConstraintInfo
{
    hkVector4f m_plane;
    hkVector4f m_velocity;
    float m_staticFriction;
    float m_extraUpStaticFriction;
    float m_extraDownStaticFriction;
    float m_dynamicFriction;
    int m_priority;
};

// Names reasoned from the function name.
struct hkSupportPlane
{
    void* pUnknown00;       // meaning unknown
    hkSurfaceConstraintInfo* m_constraint;
    void* pUnknown10;       // meaning unknown
};

struct hkSimplexSolverInfo
{
    hkSupportPlane m_supportPlanes[4];
    int m_numSupportPlanes;
};

// src: PC_PDB_2019 0x141a8c880
void hkSimplexSolverSortInfo(hkSimplexSolverInfo& info)
{
    for (int i = 0; i < info.m_numSupportPlanes - 1; i++)
    {
        for (int j = i + 1; j < info.m_numSupportPlanes; j++)
        {
            hkSupportPlane& a = info.m_supportPlanes[i];
            hkSupportPlane& b = info.m_supportPlanes[j];
            if (a.m_constraint->m_priority < b.m_constraint->m_priority)
                continue;
            if (a.m_constraint->m_priority == b.m_constraint->m_priority
                && a.m_constraint->m_velocity.lengthSquared3().isLess(b.m_constraint->m_velocity.lengthSquared3()))
                continue;
            hkSupportPlane t = a;
            a = b;
            b = t;
        }
    }
}
}   // namespace ns_hkSimplexSolverSortInfo

// @f4 0x141a8c970
namespace ns_hkSimplexSolverSolveTest1d {
extern const float real_ba83126f;

// src: PC_PDB_2019 0x141a8c970
int hkSimplexSolverSolveTest1d(const __m128* sci, const __m128* velocityIn)
{
    float eps = real_ba83126f;
    __m128 e = _mm_shuffle_ps(_mm_load_ss(&eps), _mm_load_ss(&eps), 0);
    __m128 v = _mm_load_ps((const float*)velocityIn);
    v = _mm_mul_ps(_mm_sub_ps(v, sci[1]), sci[0]);
    __m128 sum = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(v, v, 0x55), _mm_shuffle_ps(v, v, 0)), _mm_shuffle_ps(v, v, 0xaa));
    int c = _mm_ucomilt_ss(sum, e);
    int result = 0;
    return result + c;
}
}   // namespace ns_hkSimplexSolverSolveTest1d
