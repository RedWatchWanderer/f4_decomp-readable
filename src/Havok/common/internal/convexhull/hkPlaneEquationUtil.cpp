// Functions of Havok/common/internal/convexhull/hkPlaneEquationUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <new>
#include <windows.h>

// @f4 0x141892670
namespace ns_hkPlaneEquationUtil_findTriPlaneIntersectionPoint {
class hkPlaneEquationUtil
{
public:
    struct IntersectionPoint
    {
        hkVector4f m_location;
        int m_planeA;
        int m_planeB;
        int m_planeC;
    };
    static hkResult findTriPlaneIntersectionPoint(
        const hkArray<hkVector4f, hkContainerHeapAllocator>& planeEquations,
        int planeAIndex, int planeBIndex, int planeCIndex,
        IntersectionPoint& intersectionPointOut);
};

// src: PC_PDB_2019 0x141892670
hkResult hkPlaneEquationUtil::findTriPlaneIntersectionPoint(
    const hkArray<hkVector4f, hkContainerHeapAllocator>& planeEquations,
    int planeAIndex, int planeBIndex, int planeCIndex,
    IntersectionPoint& intersectionPointOut)
{
    hkMatrix3f cofactors;
    cofactors.getColumn<0>().setCross(planeEquations[planeBIndex], planeEquations[planeCIndex]);
    cofactors.getColumn<1>().setCross(planeEquations[planeCIndex], planeEquations[planeAIndex]);
    cofactors.getColumn<2>().setCross(planeEquations[planeAIndex], planeEquations[planeBIndex]);

    const hkSimdFloat32 determinant = planeEquations[planeAIndex].dot<3>(cofactors.getColumn<0>());
    hkSimdFloat32 magnitude;
    magnitude.setAbs(determinant);
    const hkSimdFloat32 epsilon = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
    if (!magnitude.isGreaterEqual(epsilon))
        return hkResult(HK_FAILURE);

    hkVector4f weights;
    weights.set(planeEquations[planeAIndex].getW(),
                planeEquations[planeBIndex].getW(),
                planeEquations[planeCIndex].getW(),
                hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    weights.setNeg<3>(weights);
    cofactors.multiplyVector(weights, intersectionPointOut.m_location);
    intersectionPointOut.m_location.mul(determinant.reciprocal());

    intersectionPointOut.m_planeA = planeAIndex;
    intersectionPointOut.m_planeB = planeBIndex;
    intersectionPointOut.m_planeC = planeCIndex;
    if (planeAIndex > planeBIndex) {
        intersectionPointOut.m_planeA = planeBIndex;
        intersectionPointOut.m_planeB = planeAIndex;
    }
    return hkResult(HK_SUCCESS);
}
}   // namespace ns_hkPlaneEquationUtil_findTriPlaneIntersectionPoint

// @f4 0x141892800
#pragma push_macro("g_vectorfConstants")
namespace ns_hkPlaneEquationUtil_findPlanarIntersections {
#define g_vectorfConstants g_vectorfConstants_2

class hkPlaneEquationUtil {
  public:
    struct IntersectionPoint {
        hkVector4f m_location;
        int m_planeA, m_planeB, m_planeC;
    };
    static hkResult findTriPlaneIntersectionPoint(const hkArray<hkVector4f> &, int, int, int, IntersectionPoint &);
    static hkResult findPlanarIntersections(const hkVector4f &, const hkArray<hkVector4f> &, int, int,
                                            IntersectionPoint &, IntersectionPoint &);
};

// src: PC_PDB_2019 0x141892800
hkResult hkPlaneEquationUtil::findPlanarIntersections(const hkVector4f &intersectionLineDir,
        const hkArray<hkVector4f> &planeEquations, int planeAIndex, int planeBIndex,
        IntersectionPoint &upperPointOut, IntersectionPoint &lowerPointOut) {
    upperPointOut.m_planeC = upperPointOut.m_planeB = upperPointOut.m_planeA = -1;
    lowerPointOut.m_planeC = lowerPointOut.m_planeB = lowerPointOut.m_planeA = -1;
    bool initialized = false;
    for (int i = 0; i < planeEquations.getSize(); ++i) {
        if (i == planeAIndex || i == planeBIndex) continue;
        IntersectionPoint newPoint;
        if (findTriPlaneIntersectionPoint(planeEquations, planeAIndex, planeBIndex, i, newPoint) != HK_SUCCESS) continue;
        if (!initialized) {
            lowerPointOut.m_location.setAddMul(newPoint.m_location, intersectionLineDir, hkSimdFloat32::fromFloat(-100000.0f));
            upperPointOut.m_location.setNeg<4>(lowerPointOut.m_location);
            initialized = true;
        }
        hkVector4f delta;
        delta.setSub(lowerPointOut.m_location, newPoint.m_location);
        if (delta.dot<3>(planeEquations[i]) > -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())
            lowerPointOut = newPoint;
        delta.setSub(upperPointOut.m_location, newPoint.m_location);
        if (delta.dot<3>(planeEquations[i]) > -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())
            upperPointOut = newPoint;
    }
    if (upperPointOut.m_planeA == -1) {
        if (lowerPointOut.m_planeA != -1) {
            upperPointOut.m_planeA = lowerPointOut.m_planeA;
            upperPointOut.m_planeB = lowerPointOut.m_planeB;
            upperPointOut.m_planeC = lowerPointOut.m_planeC;
        } else {
            return HK_FAILURE;
        }
    }
    if (lowerPointOut.m_planeA == -1) {
        if (upperPointOut.m_planeA == -1) return HK_FAILURE;
        lowerPointOut.m_planeA = upperPointOut.m_planeA;
        lowerPointOut.m_planeB = upperPointOut.m_planeB;
        lowerPointOut.m_planeC = upperPointOut.m_planeC;
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkPlaneEquationUtil_findPlanarIntersections
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141892a40
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkPlaneEquationUtil_isNextIntersectionPoint {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define g_vectorfConstants g_vectorfConstants_2

class hkPlaneEquationUtil {
public:
  struct IntersectionPoint {
    hkVector4f m_location;
    int m_planeA, m_planeB, m_planeC;
    IntersectionPoint() {}
    IntersectionPoint(const IntersectionPoint &p) {
      const float *src = reinterpret_cast<const float *>(&p);
      float *dst = reinterpret_cast<float *>(this);
      const hkQuadFloat32 location = _mm_load_ps(src);
      const hkQuadFloat32 indices = _mm_load_ps(src + 4);
      _mm_store_ps(dst, location);
      _mm_store_ps(dst + 4, indices);
    }
  };
  static hkResult findTriPlaneIntersectionPoint(const hkArray<hkVector4f> &,
                                                int, int, int,
                                                IntersectionPoint &);
  static hkBool isNextIntersectionPoint(const hkVector4f &,
                                        const hkArray<hkVector4f> &, int, int,
                                        hkVector4f &,
                                        hkArray<IntersectionPoint> &);
};

// src: PC_PDB_2019 0x141892a40
hkBool hkPlaneEquationUtil::isNextIntersectionPoint(
    const hkVector4f &intersectionLineDir,
    const hkArray<hkVector4f> &planeEquations, int planeAIndex, int planeBIndex,
    hkVector4f &vertex, hkArray<IntersectionPoint> &pointsOut) {
  bool found = false;
  hkSimdFloat32 closest = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
  for (int i = 0; i < planeEquations.getSize(); ++i) {
    if (i == planeAIndex || i == planeBIndex)
      continue;
    hkSimdFloat32 dot = intersectionLineDir.dot<3>(planeEquations[i]);
    if (dot.isGreater(hkSimdFloat32::fromFloat(1e-8f))) {
      vertex.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
      hkSimdFloat32 absDot;
      absDot.setAbs(dot);
      hkSimdFloat32 t = planeEquations[i].dot<4>(vertex);
      t = -t;
      t.div(absDot);
      hkSimdFloat32 tolerance = hkSimdFloat32::fromFloat(0.0001f);
      if (t.isLess(closest + tolerance)) {
        IntersectionPoint p;
        if (findTriPlaneIntersectionPoint(planeEquations, planeAIndex,
                                          planeBIndex, i, p) == HK_SUCCESS) {
          found = true;
          hkSimdFloat32 difference;
          difference.setAbs(t - closest);
          if (difference.isLess(tolerance)) {
            pointsOut.pushBack(p);
          } else {
            pointsOut.clear();
            pointsOut.pushBack(p);
            closest = t;
          }
        }
      }
    }
  }
  return found;
}
}   // namespace ns_hkPlaneEquationUtil_isNextIntersectionPoint
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141892cd0
namespace ns_hkPlaneEquationUtil_calculateIntersectionLine {
class hkVector4fComparison {
public:
    __m128 m_mask;
};

class hkSimdFloat32 {
public:
    hkVector4fComparison greaterZero() const
    {
        hkVector4fComparison c;
        c.m_mask = _mm_cmpgt_ps(m_real, _mm_setzero_ps());
        return c;
    }

    __m128 m_real;
};

class hkVector4f {
public:
    void setCross(const hkVector4f& v1, const hkVector4f& v2)
    {
        const __m128 cross0 = _mm_mul_ps(v1.m_quad, _mm_shuffle_ps(v2.m_quad, v2.m_quad, _MM_SHUFFLE(3, 0, 2, 1)));
        const __m128 cross1 = _mm_mul_ps(v2.m_quad, _mm_shuffle_ps(v1.m_quad, v1.m_quad, _MM_SHUFFLE(3, 0, 2, 1)));
        const __m128 diff = _mm_sub_ps(cross0, cross1);
        m_quad = _mm_shuffle_ps(diff, diff, _MM_SHUFFLE(3, 0, 2, 1));
    }

    hkSimdFloat32 dot3(const hkVector4f& a) const
    {
        const __m128 x2 = _mm_mul_ps(m_quad, a.m_quad);
        hkSimdFloat32 r;
        r.m_real = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(x2, x2, _MM_SHUFFLE(0, 0, 0, 0)), _mm_shuffle_ps(x2, x2, _MM_SHUFFLE(1, 1, 1, 1))), _mm_shuffle_ps(x2, x2, _MM_SHUFFLE(2, 2, 2, 2)));
        return r;
    }

    void setFlipSign(const hkVector4f& v, const hkVector4fComparison& mask)
    {
        const __m128i maskS = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(mask.m_mask), 31), 31);
        m_quad = _mm_xor_ps(v.m_quad, _mm_castsi128_ps(maskS));
    }

    __m128 m_quad;
};

struct hkContainerHeapAllocator;

template <typename T>
class hkArrayBase {
public:
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
};

class hkPlaneEquationUtil {
public:
    static void calculateIntersectionLine(const hkArray<hkVector4f, hkContainerHeapAllocator>& planeEquations, int planeAIndex, int planeBIndex, int planeCIndex, hkVector4f& intersectionLineDir);
};

// src: PC_PDB_2019 0x141892cd0
void hkPlaneEquationUtil::calculateIntersectionLine(const hkArray<hkVector4f, hkContainerHeapAllocator>& planeEquations, int planeAIndex, int planeBIndex, int planeCIndex, hkVector4f& intersectionLineDir)
{
    intersectionLineDir.setCross(planeEquations[planeAIndex], planeEquations[planeBIndex]);
    const hkSimdFloat32 d = intersectionLineDir.dot3(planeEquations[planeCIndex]);
    intersectionLineDir.setFlipSign(intersectionLineDir, d.greaterZero());
}
}   // namespace ns_hkPlaneEquationUtil_calculateIntersectionLine

// @f4 0x141892fd0
namespace ns_hkPlaneEquationUtil_weldXsortedVertices {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

// src: PC_PDB_2019 0x141892fd0
class hkPlaneEquationUtil
{
private:
    static void weldXsortedVertices(float weldTolerance,
        hkArray<hkVector4f, hkContainerHeapAllocator>& verts, int& numVertices);
};

static inline __m128 DistanceSum(__m128 a, __m128 b)
{
    __m128 diff = _mm_sub_ps(a, b);
    __m128 squared = _mm_mul_ps(diff, diff);
    __m128 lane1 = _mm_shuffle_ps(squared, squared, 0x55);
    __m128 lane0 = _mm_shuffle_ps(squared, squared, 0x00);
    squared = _mm_shuffle_ps(squared, squared, 0xaa);
    __m128 sum = _mm_add_ps(lane1, lane0);
    return _mm_add_ps(sum, squared);
}

// src: PC_PDB_2019 0x141892fd0
void hkPlaneEquationUtil::weldXsortedVertices(float weldTolerance,
    hkArray<hkVector4f, hkContainerHeapAllocator>& verts, int& numVertices)
{
    hkVector4f* cur;
    hkVector4f* dest;
    hkVector4f* prev;
    hkVector4f* scan;
    hkVector4f* target;
    int remaining;
    int inner;
    __m128 tol;
    __m128 xTolPacked;
    __m128 currVec;
    __m128 scanVec;
    __m128 refVec;
    __m128 minX;
    __m128 scanX;
    __m128 dist;
    __m128 copiedValue;
    int newCount;
    int capacity;
    int doubled;
    int needed;
    float scratchForTolerance;


    remaining = verts.getSize() - 1;
    cur = verts.begin();
    tol = _mm_load_ss(&weldTolerance);
    tol = _mm_shuffle_ps(tol, tol, 0);
    dest = cur;
    if (remaining < 0)
        goto finish;

    prev = cur - 1;

loopTop:
    scan = prev;
    if (prev < verts.begin())
        goto copyVertex;
    currVec = cur->m_quad;
    scratchForTolerance = 0.01f;
    xTolPacked = _mm_load_ss(&scratchForTolerance);
    minX = _mm_sub_ps(_mm_shuffle_ps(currVec, currVec, 0),
                      _mm_shuffle_ps(xTolPacked, xTolPacked, 0));

checkScan:
    scanVec = scan->m_quad;
    scanX = _mm_shuffle_ps(scanVec, scanVec, 0);
    if (_mm_ucomilt_ss(scanX, minX))
        goto copyVertex;
    dist = DistanceSum(scanVec, currVec);
    if (_mm_ucomilt_ss(dist, tol))
        goto secondLoop;
    scan = scan - 1;
    if (scan >= verts.begin())
        goto checkScan;

copyVertex:
    copiedValue = cur->m_quad;
    target = dest;
    dest = dest + 1;
    target->m_quad = copiedValue;
    prev = prev + 1;
    cur = cur + 1;
    remaining = remaining - 1;
    if (remaining >= 0)
        goto loopTop;
    goto finish;

secondLoop:
    inner = remaining - 1;
    if (inner < 0)
        goto skipVertex;
    refVec = scan->m_quad;

scanLoop:
    dist = DistanceSum(refVec, (cur + 1)->m_quad);
    if (!_mm_ucomilt_ss(dist, tol))
        goto skipVertex;
    cur = cur + 1;
    remaining = remaining - 1;
    inner = inner - 1;
    if (inner >= 0)
        goto scanLoop;

skipVertex:
    cur = cur + 1;
    remaining = remaining - 1;
    if (remaining >= 0)
        goto loopTop;

finish:
    newCount = static_cast<int>(dest - verts.begin());
    numVertices = newCount;
    capacity = verts.getCapacity();
    if (capacity < newCount)
    {
        doubled = capacity + capacity;
        needed = newCount;
        if (newCount < doubled)
            needed = doubled;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, &verts, needed, 16);
    }
    verts.setSizeUnchecked(newCount);
}
}   // namespace ns_hkPlaneEquationUtil_weldXsortedVertices

// @f4 0x141893290
namespace ns_hkArray_dtor_IntersectionPoint {
// src: PC_PDB_2019 0x140060630 (twin 0x141893290)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_IntersectionPoint

// @f4 0x1418932f0
namespace ns_hkArray_dtor_hkpPlaneEqnIndexPair {
// src: PC_PDB_2019 0x140060630 (twin 0x1418932f0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hkpPlaneEqnIndexPair

// @f4 0x141893370
namespace ns_hkInplaceArray_dtor_hkPlaneEquationUtil {
// src: PC_PDB_2019 0x140060630 (twin 0x141893370)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkInplaceArray_dtor_hkPlaneEquationUtil

// @f4 0x141893450
namespace ns_hkArrayBase_hkPlaneEquationUtil_IntersectionPoint_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141893450)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkPlaneEquationUtil_IntersectionPoint_clearAndDeallocate

// @f4 0x1418934b0
namespace ns_hkArrayBase_hkPlaneEquationUtil_hkpPlaneEqnIndexPair_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_hkPlaneEquationUtil_hkpPlaneEqnIndexPair_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkPlaneEquationUtil_hkpPlaneEqnIndexPair_clearAndDeallocate

// @f4 0x141893510
namespace ns_hkArrayBase_hkPlaneEquationUtil_IntersectionPoint_pushBack {
// addr: 0x1418a6030
// src: reasoned from the exported symbol name and instruction flow

class hkMemoryAllocator;

struct hkArrayUtilBase {};
struct hkArrayUtil : hkArrayUtilBase {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

struct Entry
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray
{
    Entry* data;
    int32_t size;
    uint32_t sizeAndFlags;
};

void hkArrayBase_hkPlaneEquationUtil_IntersectionPoint_pushBack(EntryArray* array, hkMemoryAllocator& allocator, const Entry* entry)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(allocator, array, 0x20);

    Entry* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace ns_hkArrayBase_hkPlaneEquationUtil_IntersectionPoint_pushBack

// @f4 0x141893570
namespace ns_hkArrayBase_hkPlaneEquationUtil_VisitedEdge_pushBack {
// addr: 0x1418a6030
// src: reasoned from the exported symbol name and instruction flow

class hkMemoryAllocator;

struct hkArrayUtilBase {};
struct hkArrayUtil : hkArrayUtilBase {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

struct Entry
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray
{
    Entry* data;
    int32_t size;
    uint32_t sizeAndFlags;
};

void hkArrayBase_hkPlaneEquationUtil_VisitedEdge_pushBack(EntryArray* array, hkMemoryAllocator& allocator, const Entry* entry)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(allocator, array, 0x20);

    Entry* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace ns_hkArrayBase_hkPlaneEquationUtil_VisitedEdge_pushBack

// @f4 0x1418935d0
namespace ns_hkArrayBase_hkPlaneEquationUtil_hkpPlaneEqnIndexPair_pushBack {
struct PtrArray {
    void** items;
    int32_t size;
    uint32_t sizeAndFlags;
};

void hkArrayUtil_reserveMore(void* lock, PtrArray* array, int32_t itemSize);

void hkArrayBase_hkPlaneEquationUtil_hkpPlaneEqnIndexPair_pushBack(PtrArray* array, void* lock, void** value)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 8);

    void** slot = &array->items[array->size];
    if (slot != 0)
        *slot = *value;
    ++array->size;
}
}   // namespace ns_hkArrayBase_hkPlaneEquationUtil_hkpPlaneEqnIndexPair_pushBack

// @f4 0x141893650
namespace ns_hkArray_clearAndDeallocate_IntersectionPoint {
// src: PC_PDB_2019 0x140060630 (twin 0x141893650)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_IntersectionPoint

// @f4 0x1418936b0
namespace ns_hkArray_clearAndDeallocate_hkpPlaneEqnIndexPair {
// src: PC_PDB_2019 0x140060630 (twin 0x1418936b0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkpPlaneEqnIndexPair

// @f4 0x141893750
namespace ns_hkArrayBase_hkPlaneEquationUtil_VisitedEdge_indexOf {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct VisitedEdge
{
    uint32_t first;
    uint32_t second;
    uint8_t unknown008[0x18];
};

struct hkArrayBase
{
    VisitedEdge* data;
    int32_t size;
    int32_t capacity;
};

int hkArrayBase_hkPlaneEquationUtil_VisitedEdge_indexOf(const hkArrayBase* object, const VisitedEdge& edge, int startIndex, int searchFrom)
{
    if (searchFrom < 0)
        searchFrom = object->size;
    int64_t limit = searchFrom;
    int index = startIndex;
    int64_t position = startIndex;
    if (index >= limit)
        return -1;
    uint32_t first = edge.first;
    const VisitedEdge* element = object->data + index;
    while (position < limit)
    {
        if ((element->first == first && element->second == edge.second) ||
            (element->second == first && element->first == edge.second))
            return index;
        ++position;
        ++index;
        ++element;
    }
    return -1;
}
}   // namespace ns_hkArrayBase_hkPlaneEquationUtil_VisitedEdge_indexOf

// @f4 0x141893810
namespace ns_hkArray_pushBack_IntersectionPoint {
// addr: 0x1418a60a0
// src: reasoned from Havok hkArray pushBack of a 32-byte element

struct Entry
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray
{
    Entry* data;
    int32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, void*, int);

void hkArray_pushBack_IntersectionPoint(EntryArray* array, const Entry* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x20);

    Entry* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace ns_hkArray_pushBack_IntersectionPoint

// @f4 0x141893870
namespace ns_hkArray_pushBack_VisitedEdge {
// addr: 0x1418a60a0
// src: reasoned from Havok hkArray pushBack of a 32-byte element

struct Entry
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray
{
    Entry* data;
    int32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, void*, int);

void hkArray_pushBack_VisitedEdge(EntryArray* array, const Entry* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x20);

    Entry* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace ns_hkArray_pushBack_VisitedEdge

// @f4 0x1418938d0
namespace ns_hkArray_pushBack_hkpPlaneEqnIndexPair {
// addr: 0x1418938d0
// src: reasoned name (hkArray pushBack for an 8-byte element)

struct hkMemoryAllocator;

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

struct hkArray8 {
    uint64_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_pushBack_hkpPlaneEqnIndexPair(hkArray8* array, const uint64_t* value)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, 8);
    new (array->m_data + array->m_size) uint64_t(*value);
    array->m_size++;
}
}   // namespace ns_hkArray_pushBack_hkpPlaneEqnIndexPair
