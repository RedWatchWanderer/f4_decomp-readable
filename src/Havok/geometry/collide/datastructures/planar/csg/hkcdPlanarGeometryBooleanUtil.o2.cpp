// Functions of Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarGeometryBooleanUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>
#include <new>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141fe97b0
namespace ns_hkMath_countBitsSet_hkcdPlanarGeometryBooleanUtil {
extern "C" const volatile __m128i xmm_0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f;
extern "C" const volatile __m128i xmm_33333333333333333333333333333333;
extern "C" const volatile __m128i xmm_55555555555555555555555555555555;

int hkMath_countBitsSet_hkcdPlanarGeometryBooleanUtil(unsigned int value) {
    __m128i m55 = _mm_load_si128((const __m128i*)&xmm_55555555555555555555555555555555);
    __m128i m33 = _mm_load_si128((const __m128i*)&xmm_33333333333333333333333333333333);
    __m128i m0f = _mm_load_si128((const __m128i*)&xmm_0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f);
    __m128i x = _mm_cvtsi32_si128((int)value);
    __m128i y = x;
    x = _mm_and_si128(x, m55);
    y = _mm_srli_epi16(y, 1);
    y = _mm_and_si128(y, m55);
    y = _mm_add_epi8(y, x);
    x = y;
    y = _mm_and_si128(y, m33);
    x = _mm_srli_epi16(x, 2);
    x = _mm_and_si128(x, m33);
    x = _mm_add_epi8(x, y);
    __m128i z = x;
    z = _mm_srli_epi16(z, 4);
    z = _mm_add_epi8(z, x);
    z = _mm_and_si128(z, m0f);
    __m128i zero = _mm_setzero_si128();
    z = _mm_sad_epu8(z, zero);
    x = _mm_shuffle_epi32(z, 0x4e);
    x = _mm_add_epi32(x, z);
    return _mm_cvtsi128_si32(x);
}
}   // namespace ns_hkMath_countBitsSet_hkcdPlanarGeometryBooleanUtil

// @f4 0x141fe98e0
namespace ns_hkcdPlanarGeometryBooleanUtil_mergeInPlace {
// src: PC_PDB_2019 0x141fe98e0

class hkcdConvexCellsTree3D
{
};

class hkcdPlanarCsgOperand
{
};

class hkcdPlanarGeometryBooleanUtil
{
public:
    enum Operation
    {
        OPERATION_NONE = 0
    };

    struct BooleanState;

    static void mergeInPlace(BooleanState* bState, hkcdPlanarCsgOperand const* operandToMergeWith,
                             Operation op, bool collapse);
};

// The boolean implementation: the tree-typed merge runs on the state object itself.
class hkcdBspBooleanImpl
{
protected:
    friend class hkcdPlanarGeometryBooleanUtil;

    template <class T>
    void mergeInPlace(T* pCellsTree, hkcdPlanarCsgOperand const* operand,
                      hkcdPlanarGeometryBooleanUtil::Operation op, bool collapse);
};

struct hkcdPlanarGeometryBooleanUtil::BooleanState : public hkcdBspBooleanImpl
{
    uint8_t m_reserved[8];
    hkcdConvexCellsTree3D* m_pCellsTree;
};

// src: PC_PDB_2019 0x141fe98e0
void hkcdPlanarGeometryBooleanUtil::mergeInPlace(BooleanState* bState,
                                                hkcdPlanarCsgOperand const* operandToMergeWith,
                                                Operation op, bool collapse)
{
    bState->mergeInPlace<hkcdConvexCellsTree3D>(bState->m_pCellsTree, operandToMergeWith, op, collapse);
}
}   // namespace ns_hkcdPlanarGeometryBooleanUtil_mergeInPlace

// @f4 0x141fe9910
namespace ns_hkcdPlanarGeometryBooleanUtil_finalizeInPlaceMerge {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkcdBspBooleanImpl_finalizeInPlaceMerge(void);
extern void hkcdBspBooleanImpl_dtor(uint64_t);

void hkcdPlanarGeometryBooleanUtil_finalizeInPlaceMerge(int64_t argument1)
{
  int64_t value1;

  hkcdBspBooleanImpl_finalizeInPlaceMerge();
  if (argument1 == 0) {
    return;
  }
  hkcdBspBooleanImpl_dtor((uint64_t)(argument1));
  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x30));
  return;
}
}   // namespace ns_hkcdPlanarGeometryBooleanUtil_finalizeInPlaceMerge
