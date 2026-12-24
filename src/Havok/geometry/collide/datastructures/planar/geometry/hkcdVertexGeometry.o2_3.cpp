// Functions of Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141fe5070
namespace ns_hkAllocateStack_hkcdVertexGeometryImpl_VertexPlanePair {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141fe5070)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkcdVertexGeometryImpl_VertexPlanePair(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkcdVertexGeometryImpl_VertexPlanePair

// @f4 0x141fe50c0
namespace ns_hkDeallocateStack_hkcdVertexGeometryImpl_VertexPlanePair {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141fe50c0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc* self, void* ptr, int size);

void hkDeallocateStack_hkcdVertexGeometryImpl_VertexPlanePair(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkcdVertexGeometryImpl_VertexPlanePair

// @f4 0x141fe51b0
namespace ns_hkAlgorithm_quickSort_hkcdVertexGeometry {
extern void hkAlgorithm_quickSortRecursive_hkcdVertexGeometry(uint64_t, uint64_t, uint32_t, uint64_t);

void hkAlgorithm_quickSort_hkcdVertexGeometry(uint64_t argument1,int argument2,uint64_t *argument3)
{
  uint64_t frame28[3];

  if (1 < argument2) {
    frame28[0] = *argument3;
    frame28[1] = argument3[1];
    frame28[2] = argument3[2];
    hkAlgorithm_quickSortRecursive_hkcdVertexGeometry((uint64_t)(argument1), (uint64_t)(0), (uint32_t)(argument2 + -1), (uint64_t)(frame28));
  }
  return;
}
}   // namespace ns_hkAlgorithm_quickSort_hkcdVertexGeometry

// @f4 0x141fe51f0
namespace ns_hkAlgorithm_quickSortRecursive_hkcdVertexGeometry {
// src: PDB 1.10.155

struct __declspec(align(16)) Geom { __m128i v; };

void quickSortRecursive(
    Geom* pArr,
    int d,
    int h,
    uint32_t (*cmpLess)(const Geom&, const Geom&))
{
    int i, j;
    __declspec(align(16)) Geom str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                Geom zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkcdVertexGeometry

// @f4 0x141fe53b0
namespace ns_hkAlgorithm_quickSortRecursive_hkcdVertexGeometry_2 {
// src: PDB 1.10.155

struct __declspec(align(16)) Geom { __m128i v; };

void quickSortRecursive(
    Geom* pArr,
    int d,
    int h,
    uint32_t (*cmpLess)(const Geom&, const Geom&))
{
    int i, j;
    __declspec(align(16)) Geom str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                Geom zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkcdVertexGeometry_2

// @f4 0x141fe5570
namespace ns_hkAlgorithm_quickSortRecursive_hkcdVertexGeometry_3 {
// src: PDB 1.10.155

struct __declspec(align(16)) Vert { __m128 a; __m128 b; };

template <class T>
static __forceinline void hkSwapB(T& a, T& b) {
    __declspec(align(16)) T t = b;
    b = a;
    a = t;
}

void quickSortRecursive(
    Vert* pArr,
    int d,
    int h,
    uint32_t (*cmpLess)(const Vert&, const Vert&))
{
    int i, j;
    __declspec(align(16)) Vert str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                Vert& a = pArr[i];
                Vert& b = pArr[j];
                __declspec(align(16)) Vert t = a;
                a = b;
                b = t;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkcdVertexGeometry_3

// @f4 0x141fe5740
namespace ns_hkAlgorithm_quickSortRecursive_hkcdVertexGeometry_4 {
// src: PC_PDB_2019 0x141fe5740

class hkBool {
    char m_bool;
public:
    __forceinline hkBool() {}
    __forceinline hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    __forceinline operator bool() const { return m_bool != 0; }
};

template <typename TYPE, uint32_t INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
    __forceinline hkHandle() {}
    __forceinline hkHandle& operator=(hkHandle other) {
        m_value = other.m_value;
        return *this;
    }
};

struct __declspec(align(16)) hkVector4f {
    __m128 m_quad;
};

struct hkcdVertexGeometry { struct LineIdDiscriminant {}; };
namespace hkcdVertexGeometryImpl { struct VertexLinePair { int m_vtxId; hkHandle<uint32_t, 4294967295U, hkcdVertexGeometry::LineIdDiscriminant> m_lineId; }; }
typedef bool (*CmpFn)(const hkcdVertexGeometryImpl::VertexLinePair&, const hkcdVertexGeometryImpl::VertexLinePair&);

namespace hkAlgorithm {

template <typename T>
class less {
public:
    __forceinline int operator()(const T& a, const T& b) const {
        return (a < b);
    }
};

template <typename T, typename L>
void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

template <>
void quickSortRecursive<hkcdVertexGeometryImpl::VertexLinePair, CmpFn>(hkcdVertexGeometryImpl::VertexLinePair* pArr, int d, int h, CmpFn cmpLess) {
    int i, j;
    __declspec(align(16)) hkcdVertexGeometryImpl::VertexLinePair str;

begin:
    i = h;
    j = d;

    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) {
            j++;
        }
        while (cmpLess(str, pArr[i])) {
            i--;
        }
        if (i >= j) {
            if (i != j) {
                hkcdVertexGeometryImpl::VertexLinePair zal;
                zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}

} // namespace hkAlgorithm
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkcdVertexGeometry_4

// @f4 0x141fe58f0
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkAlgorithm_quickSortRecursive_hkcdVertexGeometry_5 {
// src: PC_PDB_2019 0x141fe58f0
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkcdPlanarGeometryPredicates[16 * 4]; }
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {
public:
    typedef hkcdPlanarGeometryPrimitives::Plane Plane;
    typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

    hkVector4f m_offsetAndScale;
    hkArray<Plane, hkContainerHeapAllocator> m_planes;
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;
    hkCriticalSection* m_criticalAccess;

    __forceinline void getPlane(PlaneId planeId, Plane& planeOut) const {
        const Plane& src = m_planes[planeId.value() & ~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG];
        if (planeId.value() & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG) {
            planeOut.setOpposite(src);
        } else {
            planeOut = src;
        }
    }
};

namespace hkcdVertexGeometryImpl {
struct VertexPlanePair {
    hkcdPlanarGeometryPrimitives::PlaneId m_planeId;
    int m_vertexIdx;
};
}

namespace hkcdVertexGeometryImpl {
struct VertexPlanePairLess {
    const hkcdPlanarGeometryPrimitives::Plane& m_edgePlane0;
    const hkcdPlanarGeometryPrimitives::Plane& m_edgePlane1;
    const hkcdPlanarGeometryPlanesCollection* m_geomPlanes;
    __forceinline VertexPlanePairLess(const VertexPlanePairLess& o)
        : m_edgePlane0(o.m_edgePlane0), m_edgePlane1(o.m_edgePlane1), m_geomPlanes(o.m_geomPlanes) {}

    __forceinline hkBool32 operator()(const VertexPlanePair& pairA, const VertexPlanePair& pairB) const {
        hkcdPlanarGeometryPrimitives::Plane planeA;
        m_geomPlanes->getPlane(pairA.m_planeId, planeA);
        hkcdPlanarGeometryPrimitives::Plane planeB;
        m_geomPlanes->getPlane(pairB.m_planeId, planeB);
        return (hkcdPlanarGeometryPredicates::orientation(m_edgePlane0, m_edgePlane1, planeA, planeB) &
                hkcdPlanarGeometryPredicates::ORIENTATION_MASK) == hkcdPlanarGeometryPredicates::BEHIND;
    }
};
}

namespace hkAlgorithm {
template <typename T, typename L>
void quickSortRecursive(T* pArr, int d, int h, L cmpLess);
}

template <>
void hkAlgorithm::quickSortRecursive<hkcdVertexGeometryImpl::VertexPlanePair, hkcdVertexGeometryImpl::VertexPlanePairLess>(
    hkcdVertexGeometryImpl::VertexPlanePair* pArr, int d, int h, hkcdVertexGeometryImpl::VertexPlanePairLess cmpLess) {
    int i, j;
    hkcdVertexGeometryImpl::VertexPlanePair str, zal;
begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do {
        while (cmpLess(pArr[j], str)) { j++; }
        while (cmpLess(str, pArr[i])) { i--; }
        if (i >= j) {
            if (i != j) {
                zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) { quickSortRecursive(pArr, d, i, cmpLess); }
    if (j < h) { d = j; goto begin; }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkcdVertexGeometry_5
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
