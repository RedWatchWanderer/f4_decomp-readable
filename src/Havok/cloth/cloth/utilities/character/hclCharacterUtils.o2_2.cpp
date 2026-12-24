// Functions of Havok/cloth/cloth/utilities/character/hclCharacterUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>

// @f4 0x141ddf130
namespace ns_hkBitFieldImpl_inplaceBitwiseOp_hclCharacterUtils {
// src: reasoned name. Combines two int arrays element by element through a binary function, in place, last
// element first: a[i] = op(a[i], b[i]) for every index of b (Havok-style array: data pointer, then int size).

struct IntArray
{
    int* m_data;
    int m_size;
    int m_capacityAndFlags;
};

typedef int (*IntBinaryOp)(int lhs, int rhs);

void CombineIntArrays(IntArray& a, const IntArray& b, IntBinaryOp op)
{
    int* dst = a.m_data;
    const int* src = b.m_data;
    int i = b.m_size;
    while (i != 0) {
        i--;
        dst[i] = op(dst[i], src[i]);
    }
}
}   // namespace ns_hkBitFieldImpl_inplaceBitwiseOp_hclCharacterUtils
