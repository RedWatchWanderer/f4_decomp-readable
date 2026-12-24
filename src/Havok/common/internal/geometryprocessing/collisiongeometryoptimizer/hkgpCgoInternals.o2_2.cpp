// Functions of Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x1419f4270
namespace ns_hkcdPointSegmentDistanceSquared_hkgpCgoInternals {
// Same point-segment projection as the verified Havok twin.
hkSimdFloat32 hkcdPointSegmentDistanceSquared_hkgpCgoInternals(hkVector4fParameter point, hkVector4fParameter lineStart,
    hkVector4fParameter lineEnd, hkVector4f* projectionOut)
{
    hkVector4f projectionOnLine;
    projectionOnLine.setSub(lineStart, lineEnd);
    hkVector4f delta;
    delta.setSub(lineStart, point);

    hkSimdFloat32 fraction = delta.dot<3>(projectionOnLine) / projectionOnLine.lengthSquared<3>();
    fraction.setClampedZeroOne(fraction);

    hkVector4f projection;
    projection.setSubMul(delta, projectionOnLine, fraction);

    hkSimdFloat32 distSq = projection.lengthSquared<3>();
    if (projectionOut)
    {
        hkVector4f closest;
        closest.setAdd(point, projection);
        projectionOut->setXYZ_W(closest, fraction);
    }
    return distSq;
}
}   // namespace ns_hkcdPointSegmentDistanceSquared_hkgpCgoInternals

// @f4 0x1419f43f0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_computePlaneSafe {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// src: PC_PDB_2019 0x1419f43f0
void computePlaneSafe(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c,
                      bool invert, hkVector4f& plane)
{
    hkVector4f edgeAB;
    edgeAB.setSub(b, a);
    hkVector4f edgeAC;
    edgeAC.setSub(c, a);

    hkVector4f normal;
    normal.setCross(edgeAB, edgeAC);
    normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
    plane.setXYZ_W(normal, -a.dot<3>(normal));
    if (invert)
        plane.setNeg<4>(plane);
}
}   // namespace ns_computePlaneSafe
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419f45e0
namespace ns_projectOnPlanes {
extern __m128 g_vectorfConstants_2_m128_f32_0;

struct Vector4List
{
    __m128* data;
    int32_t count;
};

void projectOnPlanes_hkgpCgoInternals(Vector4List* list, const __m128* input, __m128* output)
{
    __m128 acc = *input;
    int64_t count = list->count;
    if (count > 0)
    {
        __m128* data = list->data;
        __m128 limit = g_vectorfConstants_2_m128_f32_0;
        do
        {
            __m128 v = *data;
            data++;

            __m128 product = _mm_mul_ps(v, acc);
            __m128 swapped = _mm_unpackhi_ps(product, v);
            product = _mm_shuffle_ps(product, swapped, 0xc4);

            __m128 half = _mm_shuffle_ps(product, product, 0x4e);
            half = _mm_add_ps(half, product);
            __m128 quarter = _mm_shuffle_ps(half, half, 0xb1);
            quarter = _mm_add_ps(quarter, half);

            __m128 clamped = _mm_min_ps(limit, quarter);
            acc = _mm_sub_ps(acc, _mm_mul_ps(clamped, v));

            --count;
        } while (count != 0);
    }
    *output = acc;
}
}   // namespace ns_projectOnPlanes

// @f4 0x1419f4650
namespace ns_hkMath_min2_int_int_hkgpCgoInternals {
int hkMath_min2_int_int_hkgpCgoInternals(int apArg1, int apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}
}   // namespace ns_hkMath_min2_int_int_hkgpCgoInternals

// @f4 0x1419f4660
namespace ns_computeUnionOfSortedArray_hkgpCgoInternal_HTriangle {
// src: PC_PDB_2019 0x1419f4660

struct hkResult {
    int m_value;

    hkResult() {}
    hkResult(const hkResult& other) : m_value(other.m_value) {}
};

class hkMemoryAllocator {
public:
    int m_unused;
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& allocator, void* data, int capacity, int alignment);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

namespace hkgpCgoInternal {

struct HTriangle {
    int m_data[4];
};

struct SortedArray {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct ArrayCollector {
    SortedArray* m_output;

    ArrayCollector(SortedArray& output) : m_output(&output) {}
};

} // namespace hkgpCgoInternal

using hkgpCgoInternal::SortedArray;
using hkgpCgoInternal::ArrayCollector;

void computeUnionOfSortedArray_hkgpCgoInternals(const SortedArray& a, const SortedArray& b, ArrayCollector& collector);

void computeUnionOfSortedArray_hkgpCgoInternal_HTriangle(const SortedArray& a, const SortedArray& b, SortedArray& output)
{
    int capacity = output.m_capacityAndFlags & 0x3fffffff;
    output.m_size = 0;
    int total = a.m_size + b.m_size;
    if (capacity < total) {
        int newCapacity = total;
        int grown = capacity + capacity;
        if (newCapacity < grown) {
            newCapacity = grown;
        }
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, &output.m_data, newCapacity, 8);
    }
    computeUnionOfSortedArray_hkgpCgoInternals(a, b, ArrayCollector(output));
}
}   // namespace ns_computeUnionOfSortedArray_hkgpCgoInternal_HTriangle

// @f4 0x1419f46f0
namespace ns_computeUnionOfSortedArray_int {
struct HashSlot;
struct HashTable;

struct Counter
{
    int unk00;
    int unk04;
    int value;
};

struct Table
{
    int unk00;
    int unk04;
    int unk08;
    int count;
};

struct Slot
{
    Table* table;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);
void* computeUnionOfSortedArray_int_hkgpCgoInternal_ArrayCollector_int(Counter* first, Counter* second, Slot* slot);

void* computeUnionOfSortedArray_int(Counter* first, Counter* second, Table* table)
{
    int count = table->count;
    table->unk08 = 0;
    int capacity = first->value + second->value;
    count &= 0x3fffffff;

    Slot slot;
    if (count < capacity)
    {
        int doubled = count + count;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot*)&slot, &hkContainerHeapAllocator_s_alloc, (HashTable*)table, capacity, 4);
    }

    slot.table = table;
    return computeUnionOfSortedArray_int_hkgpCgoInternal_ArrayCollector_int(first, second, &slot);
}
}   // namespace ns_computeUnionOfSortedArray_int

// @f4 0x1419f4780
namespace ns_computeUnionOfSortedArray {
namespace hkgpIndexedMeshDefinitions {
struct Triangle {
  char topology[64];
  hkUlong m_index;
};
} // namespace hkgpIndexedMeshDefinitions
namespace hkgpCgoInternal {
struct HTriangle {
  hkgpIndexedMeshDefinitions::Triangle *m_triangle;
};
template <class T> struct ArrayCollector {
  hkArray<T> &m_items;
  void operator()(const T &item) const { m_items.pushBack(item); }
};
} // namespace hkgpCgoInternal
using namespace hkgpCgoInternal;
template <class T, class C>
void computeUnionOfSortedArray(const hkArray<T> &a, const hkArray<T> &b,
                               C &collector);
// src: PC_PDB_2019 0x1419f4780
template <>
void computeUnionOfSortedArray(const hkArray<HTriangle> &a,
                               const hkArray<HTriangle> &b,
                               ArrayCollector<HTriangle> &collector) {
  int i = 0, j = 0;
  const int nb = b.getSize();
  const int na = a.getSize();
  while (i < na && j < nb) {
    const HTriangle &lhs = a[i];
    const HTriangle &rhs = b[j];
    const hkUlong aIndex = lhs.m_triangle->m_index;
    const hkUlong bIndex = rhs.m_triangle->m_index;
    if (aIndex < bIndex) {
      collector(lhs);
      ++i;
    } else if (bIndex < aIndex) {
      collector(rhs);
      ++j;
    } else {
      collector(lhs);
      ++i;
      ++j;
    }
  }
  while (i < na)
    collector(a[i++]);
  while (j < nb)
    collector(b[j++]);
}
}   // namespace ns_computeUnionOfSortedArray

// @f4 0x1419f49e0
namespace ns_computeUnionOfSortedArray_int_hkgpCgoInternal_ArrayCollector_int {
namespace hkgpCgoInternal
{
template <typename T>
struct ArrayCollector
{
    hkArray<T>* m_array;

    __forceinline void operator()(const T& value)
    {
        m_array->pushBack(value);
    }
};
}

template <typename T, typename Collector>
void computeUnionOfSortedArray(const hkArray<T>& a, const hkArray<T>& b, Collector& collector);

// src: PC_PDB_2019 0x1419f49e0
template <>
void computeUnionOfSortedArray<int, hkgpCgoInternal::ArrayCollector<int> >(
    const hkArray<int>& a, const hkArray<int>& b, hkgpCgoInternal::ArrayCollector<int>& collector)
{
    const int aSize = a.getSize();
    const int bSize = b.getSize();
    int i = 0;
    int j = 0;
    while (i < aSize && j < bSize)
    {
        if (a[i] < b[j])
        {
            collector(a[i]);
            ++i;
        }
        else if (b[j] < a[i])
        {
            collector(b[j]);
            ++j;
        }
        else
        {
            collector(a[i]);
            ++i;
            ++j;
        }
    }

    for (; i < aSize; ++i)
        collector(a[i]);
    for (; j < bSize; ++j)
        collector(b[j]);
}
}   // namespace ns_computeUnionOfSortedArray_int_hkgpCgoInternal_ArrayCollector_int

// @f4 0x1419f4de0
namespace ns_hkAlgorithm_quickSort_int_hkAlgorithm_less_int {
namespace hkAlgorithm
{
    template <class T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) const { return a < b; }
    };

    template <class T, class L>
    void quickSort(T* pArr, int iSize, L cmpLess);
}

// The float instantiation of the recursive sort (shares its code with the int one).
void hkAlgorithm_quickSortRecursive_int_hkAlgorithm_less_int(float* pArr, int lo, int hi, hkAlgorithm::less<float> cmpLess);

// src: PC_PDB_2019 0x1419f4de0
template <>
void hkAlgorithm::quickSort<float, hkAlgorithm::less<float> >(float* pArr, int iSize, hkAlgorithm::less<float> cmpLess)
{
    if (iSize > 1)
    {
        hkAlgorithm_quickSortRecursive_int_hkAlgorithm_less_int(pArr, 0, iSize - 1, cmpLess);
    }
}
}   // namespace ns_hkAlgorithm_quickSort_int_hkAlgorithm_less_int

// @f4 0x1419f4e20
namespace ns_hkAlgorithm_quickSort_float_hkAlgorithm_less_float {
// The one-byte ordering predicate the range sort is given.
struct BSSortLess
{
    unsigned char m_value;   // 0x00
};

// The recursive worker of the range sort (a template instantiation).
void hkAlgorithm_quickSortRecursive_float_hkAlgorithm_less_float(void* apData, int start, int end, BSSortLess less);

// src: PC_PDB_2019 0x1419f4e20
void hkAlgorithm_quickSort_float_hkAlgorithm_less_float(void* apData, int count, BSSortLess less)
{
    if (count > 1)
        hkAlgorithm_quickSortRecursive_float_hkAlgorithm_less_float(apData, 0, count - 1, less);
}
}   // namespace ns_hkAlgorithm_quickSort_float_hkAlgorithm_less_float

// @f4 0x1419f4e60
namespace ns_hkAlgorithm_quickSort_hkgpCgo_ClusterData_int_hkAlgorithm_less_hkgpCgo_ClusterData {
// src: PC_PDB_2019 0x1419f4e60

// The element the sort orders.
struct HTriangle;

// The comparison functor the sort carries along.
struct Less
{
    unsigned char m_pad; // 0x00
};

// The engine's recursive sorter, called by its original address.
extern void hkAlgorithm_quickSortRecursive_hkgpCgoInternals(HTriangle* pArr, int lo, int hi, Less cmpLess);

// Sorts the array through the recursive sorter.
void hkAlgorithm_quickSort_hkgpCgo_ClusterData_int_hkAlgorithm_less_hkgpCgo_ClusterData(HTriangle* pArr, int iSize, Less cmpLess)
{
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive_hkgpCgoInternals(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSort_hkgpCgo_ClusterData_int_hkAlgorithm_less_hkgpCgo_ClusterData

// @f4 0x1419f4ea0
namespace ns_hkAlgorithm_quickSort_hkgpCgoInternals {
// src: PC_PDB_2019 0x1419f4ea0

class HTriangle {
public:
    void* m_triangle;
};

class Less {
};

extern void hkAlgorithm_quickSortRecursive_hkgpCgoInternals_2(HTriangle* pArr, int iFirst, int iLast, Less cmpLess);

void hkAlgorithm_quickSort_hkgpCgoInternals(HTriangle* pArr, int iSize, Less cmpLess) {
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive_hkgpCgoInternals_2(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSort_hkgpCgoInternals

// @f4 0x1419f4ec0
namespace ns_hkAlgorithm_quickSort_hkgpCgoInternals_2 {
// src: PC_PDB_2019 0x1419f4ec0
// hkAlgorithm::quickSort<hkgpCgoInternal::Set, hkAlgorithm::greater<hkgpCgoInternal::Set>>
// Sorts the array with the given comparison.

namespace hkAlgorithm
{

template <class T>
class less
{
};

template <class T>
class greater
{
};

template <class T, class LESS>
void quickSortRecursive(T* pArr, int iLeft, int iRight, LESS cmpLess);

template <class T, class LESS>
void quickSort(T* pArr, int iSize, LESS cmpLess)
{
	if (iSize > 1)
	{
		quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
	}
}

}   // namespace hkAlgorithm

class hkgpCgoInternal
{
public:
	struct Set
	{
	};
};

template void hkAlgorithm::quickSort<hkgpCgoInternal::Set, hkAlgorithm::greater<hkgpCgoInternal::Set>>(hkgpCgoInternal::Set* pArr, int iSize, hkAlgorithm::greater<hkgpCgoInternal::Set> cmpLess);
}   // namespace ns_hkAlgorithm_quickSort_hkgpCgoInternals_2

// @f4 0x1419f4ee0
namespace ns_hkAlgorithm_quickSortRecursive_int_hkAlgorithm_less_int {
namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x1419f4ee0
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        i = d;
        j = h;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    template void quickSortRecursive<int, less<int> >(int* pArr, int d, int h, less<int> cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_int_hkAlgorithm_less_int
