// Functions of Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1415bcfb0
namespace ns_hkAlgorithm_quickSortRecursive_hknpCompressedMeshShape_4 {
// src: PDB 1.10.155

struct Quad {
    float a;
    float b;
    float score;
};
struct LessQuad {
    __forceinline bool operator()(const Quad& a, const Quad& b) const {
        return a.score < b.score;
    }
};

void quickSortRecursive(Quad* pArr, int d, int h, LessQuad cmpLess) {
    int i, j;
    __declspec(align(16)) Quad str;
begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;
        if (i >= j) {
            if (i != j) {
                Quad& a = pArr[i];
                Quad& b = pArr[j];
                __declspec(align(16)) Quad t = a;
                a = b;
                b = t;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) quickSortRecursive(pArr, d, i, cmpLess);
    if (j < h) { d = j; goto begin; }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hknpCompressedMeshShape_4
