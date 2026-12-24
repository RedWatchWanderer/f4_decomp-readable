// Functions of Havok/physics/internal/dynamics/solver/constraintatom/hknpConstraintAtomSolver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1417a90f0
namespace ns_hkPadSpu_hknpSolverVelocity_val {
// src: PC_PDB_2019 0x1417a90f0  hkPadSpu<hknpSolverSumVelocity const*>::val
struct hkPadSpu
{
    void* ptr;                // 0x00
    void* val() const;
};

void* hkPadSpu::val() const
{
    return ptr;
}
}   // namespace ns_hkPadSpu_hknpSolverVelocity_val

// @f4 0x1417a9100
namespace ns_hkPadSpu_hknpSolverSumVelocity_val {
// src: PC_PDB_2019 0x1417a9100  hkPadSpu<hknpSolverSumVelocity const*>::val
struct hkPadSpu
{
    void* ptr;                // 0x00
    void* val() const;
};

void* hkPadSpu::val() const
{
    return ptr;
}
}   // namespace ns_hkPadSpu_hknpSolverSumVelocity_val

// @f4 0x1417a9110
namespace ns_hkSimdFloat32_zeroIfTrue {
void hkSimdFloat32_zeroIfTrue(__m128* dst, const __m128* src)
{
    *dst = _mm_andnot_ps(*src, *dst);
}
}   // namespace ns_hkSimdFloat32_zeroIfTrue
