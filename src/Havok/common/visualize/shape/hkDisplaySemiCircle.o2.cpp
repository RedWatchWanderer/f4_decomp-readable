// Functions of Havok/common/visualize/shape/hkDisplaySemiCircle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <windows.h>

// @f4 0x141aaa450
namespace ns_hkDisplaySemiCircle_generatePoints {
// src: PC_PDB_2019 0x141aaa450

extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];

struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};

class hkMemoryAllocator {};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

struct hkContainerHeapAllocator {};

class hkVector4f {
public:
    __m128 m_quad;
    void setRotatedDir(const class hkMatrix3f& r, const hkVector4f& v);
};

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

extern "C" void hkRotationf_setAxisAngle_float(hkMatrix3f* mat, const hkVector4f& axis, float angle);

template <typename T, typename Alloc = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkDisplaySemiCircle {
protected:
    void generatePoints(hkArray<hkVector4f, hkContainerHeapAllocator>& pointsOut);

    unsigned char m_f00[0x70];
    hkVector4f m_normal;
    hkVector4f m_perp;
    hkVector4f m_center;
    float m_thetaMin;
    float m_thetaMax;
    float m_radius;
    int m_numSteps;
};

void hkDisplaySemiCircle::generatePoints(hkArray<hkVector4f, hkContainerHeapAllocator>& pointsOut) {
    float step = (m_thetaMax - m_thetaMin) / (float)m_numSteps;
    hkMatrix3f mat;
    hkRotationf_setAxisAngle_float(&mat, m_normal, m_thetaMin);

    hkVector4f cur;
    __m128 rad = _mm_set1_ps(m_radius);
    cur.m_quad = _mm_mul_ps(rad, m_perp.m_quad);
    cur.setRotatedDir(mat, cur);
    cur.m_quad = _mm_add_ps(cur.m_quad, m_center.m_quad);

    hkRotationf_setAxisAngle_float(&mat, m_normal, step);

    int n = m_numSteps + 2;
    int cap = pointsOut.m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int newCap = n;
        if (n < cap * 2) {
            newCap = cap * 2;
        }
        hkArrayUtil::_reserve(*(hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc, &pointsOut, newCap, 0x10);
    }
    pointsOut.m_size = n;
    pointsOut.m_data[0].m_quad = cur.m_quad;

    for (int i = 0; i <= m_numSteps; ++i) {
        hkVector4f tmp;
        tmp.m_quad = _mm_sub_ps(cur.m_quad, m_center.m_quad);
        tmp.setRotatedDir(mat, tmp);
        tmp.m_quad = _mm_add_ps(tmp.m_quad, m_center.m_quad);
        pointsOut.m_data[i + 1].m_quad = tmp.m_quad;
        cur.m_quad = tmp.m_quad;
    }
}
}   // namespace ns_hkDisplaySemiCircle_generatePoints
