// Functions of Havok/common/geometryutilities/misc/hkGeometryUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <cstdint>
#include <new>

// @f4 0x141835140
namespace ns_hkGeometryUtils_Node_findEdge {
struct Item {
    int32_t key;
    uint8_t unk04[0x34];
};

struct ItemTable {
    uint8_t unk00[8];
    Item* items;
    int32_t count;
};

Item* hkGeometryUtils_Node_findEdge(ItemTable* table, int32_t key)
{
    int64_t count = table->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count > 0) {
        Item* item = table->items;
        do {
            if (item->key == key)
                return &table->items[index];
            ++i;
            ++index;
            item = (Item*)((uint8_t*)item + 0x38);
        } while (i < count);
    }
    return 0;
}
}   // namespace ns_hkGeometryUtils_Node_findEdge

// @f4 0x141835180
namespace ns_hkGeometryUtils_Node_checkForNonManifoldGeometry {
struct Object
{
    char unk00[0x30];
    uint8_t flag;
    char unk31[7];
};

struct Container
{
    char unk00[8];
    Object* entries;
    int count;
};

bool hkGeometryUtils_Node_checkForNonManifoldGeometry(Container* container)
{
    int64_t count = container->count;
    int64_t index = 0;
    if (count > 0) {
        Object* entry = container->entries;
        do {
            if (entry->flag != 0)
                return false;
            ++index;
            ++entry;
        } while (index < count);
    }
    return true;
}
}   // namespace ns_hkGeometryUtils_Node_checkForNonManifoldGeometry

// @f4 0x1418351b0
namespace ns_hkGeometryUtils_Node_warnAboutInconsistentWinding {
extern uint8_t string_3[];
extern uint8_t string_60[];
extern uint8_t string_1516[];
extern void hkError_messageWarning(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkErrStream_ctor(uint64_t, uint64_t, uint64_t);
extern void hkErrStream_dtor(uint64_t);
extern uint64_t hkOstream_operator_shl_hkOStream_2(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_u_int(uint64_t, uint64_t);

void hkGeometryUtils_Node_warnAboutInconsistentWinding(uint32_t *argument1,int argument2)
{
  uint32_t *value1;
  uint64_t value2;
  uint32_t *value3;
  uint8_t buffer228 [32];
  uint8_t buffer208 [512];

  value3 = (uint32_t *)((int64_t)argument2 * 0x38 + *(int64_t *)(argument1 + 2));
  if ((*(char *)((int64_t)value3 + 0x31) != '\0') && (1 < (int)value3[4])) {
    hkErrStream_ctor((uint64_t)(buffer228), (uint64_t)(buffer208), (uint64_t)(0x200));
    value1 = *(uint32_t **)(value3 + 6);
    value2 = hkOstream_operator_shl_hkOStream_2((uint64_t)(buffer228), (uint64_t)("Edge ("));
    value2 = hkOstream_operator_shl_u_int((uint64_t)(value2), (uint64_t)(*value3));
    value2 = hkOstream_operator_shl_hkOStream_2((uint64_t)(value2), (uint64_t)(string_60));
    value2 = hkOstream_operator_shl_u_int((uint64_t)(value2), (uint64_t)(*argument1));
    value2 = hkOstream_operator_shl_hkOStream_2((uint64_t)(value2), (uint64_t)(") has inconsistent winding in triangles "));
    value2 = hkOstream_operator_shl_u_int((uint64_t)(value2), (uint64_t)(*value1));
    value2 = hkOstream_operator_shl_hkOStream_2((uint64_t)(value2), (uint64_t)(string_1516));
    value2 = hkOstream_operator_shl_u_int((uint64_t)(value2), (uint64_t)(value1[1]));
    hkOstream_operator_shl_hkOStream_2((uint64_t)(value2), (uint64_t)(string_3));
    hkError_messageWarning((uint64_t)(0xabba1daf), (uint64_t)(buffer208), (uint64_t)("Misc\\hkGeometryUtils.cpp"), (uint64_t)(0xfe));
    hkErrStream_dtor((uint64_t)(buffer228));
  }
  return;
}
}   // namespace ns_hkGeometryUtils_Node_warnAboutInconsistentWinding

// @f4 0x141835570
namespace ns_hkTriangle_isDegenerate {
class hkGeometry
{
public:
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };
};

namespace
{
    // A triangle is degenerate when any two of its vertex indices are the same.
    // src: PC_PDB_2019 0x141835570
    bool hkTriangle_isDegenerate(const hkGeometry::Triangle& a)
    {
        return a.m_a == a.m_b || a.m_a == a.m_c || a.m_b == a.m_c;
    }
}
}   // namespace ns_hkTriangle_isDegenerate

// @f4 0x1418355a0
namespace ns_sameTriangleConsideringWinding {
struct Object {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

bool sameTriangleConsideringWinding(const Object* lhs, const Object* rhs)
{
    uint32_t lhsA = lhs->a;
    uint32_t rhsA = rhs->a;
    bool result;

    if (lhsA == rhsA
        && lhs->b == rhs->b
        && lhs->c == rhs->c)
    {
        result = true;
    }
    else
    {
        uint32_t rhsB = rhs->b;
        if (lhsA == rhsB
            && lhs->b == rhs->c
            && lhs->c == rhsA)
        {
            result = true;
        }
        else if (lhsA == rhs->c
            && lhs->b == rhsA
            && lhs->c == rhsB)
        {
            result = true;
        }
        else
        {
            result = false;
        }
    }

    return result;
}
}   // namespace ns_sameTriangleConsideringWinding

// @f4 0x1418355f0
namespace ns_hashTriangle {
namespace hkGeometry {
struct Triangle {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};
}

// src: PC_PDB_2019 0x1418355f0
unsigned __int64 hashTriangle(const hkGeometry::Triangle& t1)
{
    return (((unsigned __int64)(t1.a & 0x1fffff) << 21) | (t1.b & 0x1fffff)) << 21 | (t1.c & 0x1fffff);
}
}   // namespace ns_hashTriangle

// @f4 0x141835620
namespace ns_determinant3x3 {
struct Object
{
    __m128 v;
};

__m128* determinant3x3(__m128* output, const Object* factor, const Object* a, const Object* b)
{
    __m128* result = output;
    __m128 x = a->v;
    __m128 y = b->v;
    __m128 s = _mm_mul_ps(_mm_shuffle_ps(x, x, 0xc9), y);
    y = _mm_mul_ps(_mm_shuffle_ps(y, y, 0xc9), x);
    __m128 d = _mm_shuffle_ps(_mm_sub_ps(y, s), _mm_sub_ps(y, s), 0xc9);
    d = _mm_mul_ps(d, factor->v);
    __m128 r = _mm_shuffle_ps(d, d, 0x55);
    r = _mm_add_ps(r, _mm_shuffle_ps(d, d, 0));
    r = _mm_add_ps(r, _mm_shuffle_ps(d, d, 0xaa));
    *result = r;
    return result;
}
}   // namespace ns_determinant3x3

// @f4 0x141835670
namespace ns_hkMemoryAllocator_bufAlloc_hk1AxisSweep_AabbInt {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* hkMemoryAllocator_bufAlloc_hk1AxisSweep_AabbInt(Object* object, uint32_t& value)
{
    int scaled = value << 5;
    void* result = object->unknown018(&scaled);
    value = scaled / 32;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hk1AxisSweep_AabbInt

// @f4 0x1418356b0
namespace ns_hkMemoryAllocator_bufAlloc_hkRadixSort_SortData32 {
struct Allocator {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_hkRadixSort_SortData32(Allocator* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkRadixSort_SortData32

// @f4 0x1418356f0
namespace ns_hkMemoryAllocator_bufAlloc_weldVerticesVirtualNs_VertexRef {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* hkMemoryAllocator_bufAlloc_weldVerticesVirtualNs_VertexRef(Object* object, uint32_t& value)
{
    int scaled = value << 5;
    void* result = object->unknown018(&scaled);
    value = scaled / 32;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_weldVerticesVirtualNs_VertexRef

// @f4 0x141835730
namespace ns_hkMemoryAllocator_bufAlloc_triInfo {
// src: PC_PDB_2019 0x141835730
// The 2019 PDB name for this address is hkMemoryAllocator::_bufAlloc<hkSphere>.

// The sphere the allocation is made for.
struct hkSphere
{
    float m_values[4]; // 0x00
};

// The engine's allocator, whose vtable entry takes a size request.
class hkMemoryAllocator
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void* Alloc(int* pBytes); // slot 3
};

// Allocates room for count spheres and corrects count to the number of
// spheres the allocator actually granted.
hkSphere* hkMemoryAllocator_bufAlloc_triInfo(hkMemoryAllocator& alloc, int& count)
{
    int bytes = count * static_cast<int>(sizeof(hkSphere));
    void* pBuffer = alloc.Alloc(&bytes);
    count = bytes / static_cast<int>(sizeof(hkSphere));
    return static_cast<hkSphere*>(pBuffer);
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_triInfo

// @f4 0x141835870
namespace ns_hkArrayUtil_constructWithCopy_hkGeometryUtils_Node_Edge {
void hkGeometryUtils_Node_Edge_ctor(void* item, void* arg);

struct Item56
{
    uint8_t unk00[0x38];
};

void hkArrayUtil_constructWithCopy_hkGeometryUtils_Node_Edge(Item56* items, int count, void* arg)
{
    Item56* item = items;
    for (int i = 0; i < count; ++i) {
        if (item != 0) {
            hkGeometryUtils_Node_Edge_ctor(item, arg);
        }
        ++item;
    }
}
}   // namespace ns_hkArrayUtil_constructWithCopy_hkGeometryUtils_Node_Edge

// @f4 0x1418358c0
namespace ns_hkArrayUtil_constructWithCopy_hkGeometryUtils_Node {
extern void hkGeometryUtils_Node_ctor(uint64_t, uint64_t);

void hkArrayUtil_constructWithCopy_hkGeometryUtils_Node(int64_t argument1,uint32_t argument2,uint64_t argument3)
{
  uint64_t value1;

  if (0 < (int)argument2) {
    value1 = (uint64_t)argument2;
    do {
      if (argument1 != 0) {
        hkGeometryUtils_Node_ctor((uint64_t)(argument1), (uint64_t)(argument3));
      }
      argument1 = argument1 + 0x18;
      value1 = value1 - 1;
    } while (value1 != 0);
  }
  return;
}
}   // namespace ns_hkArrayUtil_constructWithCopy_hkGeometryUtils_Node

// @f4 0x1418359a0
namespace ns_hkArrayUtil_destruct_hkGeometryUtils_Node_Edge {
// src: PC_PDB_2019 0x1418359a0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct Inner24
{
	char m_pad[24];
};

class ArrInner
{
public:
	Inner24* m_data;
	int m_size;
	int m_capacityAndFlags;

	~ArrInner() throw()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(Inner24));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

class ArrInt
{
public:
	int* m_data;
	int m_size;
	int m_capacityAndFlags;

	~ArrInt() throw()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(int));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Elem
{
	char m_pad0[8];
	ArrInner m_inner;
	ArrInt m_ints;
	char m_pad1[0x10];
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x1418359a0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

template void hkArrayUtil::destruct<Elem>(Elem* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkGeometryUtils_Node_Edge

// @f4 0x141835a60
namespace ns_hkArrayUtil_destruct_hkGeometryUtils_Node {
void hkGeometryUtils_Node_dtor(void* entry);

struct Object {
    char unk00[0x18];
};

struct Table {
    Object entries[1];
};

void hkArrayUtil_destruct_hkGeometryUtils_Node(Table* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        hkGeometryUtils_Node_dtor(&table->entries[index]);
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkGeometryUtils_Node

// @f4 0x141835b30
namespace ns_hkAlgorithm_quickSort_hkGeometryUtils {
// The one-byte ordering predicate the range sort is given.
struct BSSortLess
{
    unsigned char m_value;   // 0x00
};

// The recursive worker of the range sort (a template instantiation).
void hkAlgorithm_quickSortRecursive_hkGeometryUtils(void* apData, int start, int end, BSSortLess less);

// src: PC_PDB_2019 0x141835b30
void hkAlgorithm_quickSort_hkGeometryUtils(void* apData, int count, BSSortLess less)
{
    if (count > 1)
        hkAlgorithm_quickSortRecursive_hkGeometryUtils(apData, 0, count - 1, less);
}
}   // namespace ns_hkAlgorithm_quickSort_hkGeometryUtils

// @f4 0x141835b50
namespace ns_hkAlgorithm_quickSort_triInfo_sortByIndex {
// src: PC_PDB_2019 0x141835b50

struct triInfo
{
};

struct sortByIndex
{
};

namespace hkAlgorithm
{

template<class T, class Cmp>
void quickSortRecursive(T *pArr, int iLow, int iHigh, Cmp cmpLess);

template<class T, class Cmp>
void quickSort(T *pArr, int iSize, Cmp cmpLess)
{
    if (iSize > 1)
        quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
}

template void quickSort<triInfo, sortByIndex>(triInfo *pArr, int iSize, sortByIndex cmpLess);

}   // namespace hkAlgorithm
}   // namespace ns_hkAlgorithm_quickSort_triInfo_sortByIndex

// @f4 0x141835b70
namespace ns_hkAlgorithm_quickSort_triInfo_sortByKey {
// src: PC_PDB_2019 0x141835b70
// hkAlgorithm::quickSort<triInfo, sortByKey>
// Sorts the array with the given comparison.

namespace hkAlgorithm
{

template <class T>
class less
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

struct triInfo
{
};

struct sortByKey
{
};

template void hkAlgorithm::quickSort<triInfo, sortByKey>(triInfo* pArr, int iSize, sortByKey cmpLess);
}   // namespace ns_hkAlgorithm_quickSort_triInfo_sortByKey

// @f4 0x141835b90
namespace ns_hkAlgorithm_quickSortRecursive_hkGeometryUtils {
// src: PDB 1.10.155

struct __declspec(align(16)) VertexRef {
    __m128 pos;
    uint32_t idx;
    __forceinline VertexRef() {}
    __forceinline VertexRef(const VertexRef& o) : pos(o.pos), idx(o.idx) {}
    __forceinline VertexRef& operator=(const VertexRef& o) { pos = o.pos; idx = o.idx; return *this; }
};
struct LessVRef {
    __forceinline bool operator()(const VertexRef& a, const VertexRef& b) const {
        return _mm_ucomilt_ss(a.pos, b.pos) != 0;
    }
};

void quickSortRecursive(
    VertexRef* pArr,
    int d,
    int h,
    LessVRef cmpLess)
{
    int i, j;
    __declspec(align(16)) VertexRef str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                VertexRef& a = pArr[i];
                VertexRef& b = pArr[j];
                __declspec(align(16)) VertexRef t = a;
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
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkGeometryUtils

// @f4 0x141835cc0
namespace ns_hkAlgorithm_quickSortRecursive_triInfo_sortByIndex {
// src: PDB 1.10.155

struct TriInfo {
    uint64_t key;
    int32_t index;
    uint32_t pad;
};
struct SortByIndex {
    __forceinline bool operator()(const TriInfo& a, const TriInfo& b) const {
        return a.index < b.index;
    }
};

void quickSortRecursive(
    TriInfo* pArr,
    int d,
    int h,
    SortByIndex cmpLess)
{
    int i, j;
    __declspec(align(16)) TriInfo str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                TriInfo& a = pArr[i];
                TriInfo& b = pArr[j];
                __declspec(align(16)) TriInfo t = a;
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
}   // namespace ns_hkAlgorithm_quickSortRecursive_triInfo_sortByIndex

// @f4 0x141835de0
namespace ns_hkAlgorithm_quickSortRecursive_triInfo_sortByKey {
// src: PDB 1.10.155

struct TriInfo {
    uint64_t key;
    int32_t index;
    uint32_t pad;
};
struct SortByKey {
    __forceinline bool operator()(const TriInfo& a, const TriInfo& b) const {
        return (a.key < b.key) || (a.key == b.key && a.index < b.index);
    }
};

void quickSortRecursive(
    TriInfo* pArr,
    int d,
    int h,
    SortByKey cmpLess)
{
    int i, j;
    __declspec(align(16)) TriInfo str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                TriInfo& a = pArr[i];
                TriInfo& b = pArr[j];
                __declspec(align(16)) TriInfo t = a;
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
}   // namespace ns_hkAlgorithm_quickSortRecursive_triInfo_sortByKey

// @f4 0x141835f10
namespace ns_hkArray_hk1AxisSweep_AabbInt_hkContainerHeapAllocator_ctor {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // hkContainerHeapAllocator::s_alloc

inline hkMemoryAllocator& getAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    char bytes[0x20];
};

struct Array {
    Element* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x141835f10 (hkArray<hk1AxisSweep::AabbInt,hkContainerHeapAllocator>::hkArray<hk1AxisSweep::AabbInt,hkContainerHeapAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array* hkArray_hk1AxisSweep_AabbInt_hkContainerHeapAllocator_ctor(Array* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    Element* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(Element);
        data = (Element*)getAllocator().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(Element);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace ns_hkArray_hk1AxisSweep_AabbInt_hkContainerHeapAllocator_ctor

// @f4 0x141837020
namespace ns_hkArrayBase_hkGeometry_Triangle_pushBack {
namespace hkGeometry
{
// One triangle: four 32-bit indices/ids. // src: PDB 1.10.155
struct Triangle
{
    int m_a;
    int m_b;
    int m_c;
    int m_material;
};
}

// An allocator object; its first member is the vtable pointer. // src: PDB 1.10.155
struct hkMemoryAllocator
{
    void* vtable;
};

// hkArrayUtil::_reserveMore // src: PDB 1.10.155
void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, const void** data, int elementSize);

template <typename T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _pushBack(hkMemoryAllocator& alloc, const T& t);
};

// hkArrayBase<hkGeometry::Triangle>::_pushBack  // src: PC_PDB_2019 0x141837020
template <>
void hkArrayBase<hkGeometry::Triangle>::_pushBack(hkMemoryAllocator& alloc, const hkGeometry::Triangle& t)
{
    if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
        hkArrayUtil_reserveMore(alloc, (const void**)&m_data, sizeof(hkGeometry::Triangle));

    hkGeometry::Triangle* slot = &m_data[m_size];
    slot->m_a = t.m_a;
    slot->m_b = t.m_b;
    slot->m_c = t.m_c;
    slot->m_material = t.m_material;
    ++m_size;
}
}   // namespace ns_hkArrayBase_hkGeometry_Triangle_pushBack

// @f4 0x141837080
namespace ns_hkArrayBase_hkGeometryUtils_Node_Edge_reserve {
struct HashSlot_141837080
{
    uint32_t value;
};

struct HashTable_141837080
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_141837080* slot, void* key, HashTable_141837080* table, int capacity, int mode);

HashSlot_141837080* hkArrayBase_hkGeometryUtils_Node_Edge_reserve(HashTable_141837080* table, HashSlot_141837080* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x38);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkGeometryUtils_Node_Edge_reserve

// @f4 0x1418370d0
namespace ns_hkArrayBase_hkGeometryUtils_Node_Triangle_reserve {
struct HashSlot_141837080;
struct HashTable_141837080;

struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141837080*,void*,HashTable_141837080*,int,int);

HashSlot* hkArrayBase_hkGeometryUtils_Node_Triangle_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141837080*)slot, key, (HashTable_141837080*)table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkGeometryUtils_Node_Triangle_reserve

// @f4 0x141837390
namespace ns_hkArrayBase_hkGeometryUtils_Node_clear {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h, hkArray.inl, hkArrayUtil.h and hkArrayUtil.inl
// src: PC_PDB_2019 0x141837390 (hkArrayBase<hkGeometryUtils::Node>::clear), 0x141836620 (Node's destructor)
// src: PDB 1.10.155 (the layout of hkArrayBase)
namespace hkGeometryUtils
{
    struct Node
    {
        ~Node();

        uint8_t unknown000[0x18];
    };
}

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    template <typename T>
    static void destruct(T* t, int n, hkTrait::TypeIsClass)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size, hkTrait::TypeIsClass());
        m_size = 0;
    }

    T* m_data;
    int m_size;
};

template void hkArrayBase<hkGeometryUtils::Node>::clear();
}   // namespace ns_hkArrayBase_hkGeometryUtils_Node_clear

// @f4 0x141837410
namespace ns_hkArray_hk1AxisSweep_AabbInt_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141837410)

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
}   // namespace ns_hkArray_hk1AxisSweep_AabbInt_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141837470
namespace ns_hkArray_clearAndDeallocate_hkGeometryUtils {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

template <typename T>
struct hkArrayBase
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename A>
struct hkArray : hkArrayBase<T>
{
    ~hkArray() throw()
    {
        this->m_size = 0;
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(this->m_data, (this->m_capacityAndFlags & hkArrayBase<T>::CAPACITY_MASK) * sizeof(T));
        }
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
    void clearAndDeallocate();
};

namespace hkGeometryUtils {
struct Node {
    struct Edge {
        char data[8];
        hkArray<char[24], hkContainerHeapAllocator> first;
        hkArray<int, hkContainerHeapAllocator> second;
        char tail[16];
    };
};
}

// src: PC_PDB_2019 0x141837470
template <>
void hkArray<hkGeometryUtils::Node::Edge, hkContainerHeapAllocator>::clearAndDeallocate()
{
    hkGeometryUtils::Node::Edge* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~Edge();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkGeometryUtils::Node::Edge));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkGeometryUtils

// @f4 0x141837570
namespace ns_hkArray_hkGeometryUtils_Node_hkContainerTempAllocator_clearAndDeallocate {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
class hkStringPtr { public: ~hkStringPtr(); const char* m_stringAndFlag; };
template <typename T, typename Allocator>
class hkArray {
public:
    void clearAndDeallocate();
    void clear() {
        T* p = m_data;
        for (int i = m_size - 1; i >= 0; --i)
            p[i].~T();
        m_size = 0;
    }
    void releaseMemory() {
        if ((m_capacityAndFlags & 0x80000000) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
namespace hkGeometryUtils { struct Node { ~Node(); uint64_t m_a, m_b, m_c; }; }

// src: PC_PDB_2019 0x141837570
template <>
void hkArray<hkGeometryUtils::Node, hkContainerTempAllocator>::clearAndDeallocate() {
    clear();
    releaseMemory();
}
}   // namespace ns_hkArray_hkGeometryUtils_Node_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x1418375f0
namespace ns_hkArray_clearAndDeallocate_hkGeometryUtils_2 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418375f0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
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
}   // namespace ns_hkArray_clearAndDeallocate_hkGeometryUtils_2

// @f4 0x141837650
namespace ns_hkArray_clearAndDeallocate_hkGeometryUtils_3 {
// src: PC_PDB_2019 0x140060630 (twin 0x141837650)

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
}   // namespace ns_hkArray_clearAndDeallocate_hkGeometryUtils_3

// @f4 0x1418376b0
namespace ns_hkArray_triInfo_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1418376b0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_triInfo_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x141837710
namespace ns_hkArrayBase_hkGeometryUtils_Node_Edge_copy {
// addr: 0x141837710
// src: reasoned from callee symbol (element copy-assignment loop)

struct Edge
{
    uint8_t unk00[0x38];
};

void hkGeometryUtils_Node_Edge_operator_assign(Edge* dst, const Edge* src);

void hkArrayBase_hkGeometryUtils_Node_Edge_copy(Edge* dst, const Edge* src, int n)
{
    for (int i = 0; i < n; i++)
    {
        hkGeometryUtils_Node_Edge_operator_assign(&dst[i], &src[i]);
    }
}
}   // namespace ns_hkArrayBase_hkGeometryUtils_Node_Edge_copy

// @f4 0x141837930
namespace ns_hkArrayBase_hkGeometryUtils_Node_Triangle_copyFromArray {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int32_t numBytes) = 0;
    virtual void blockFree(void* p, int32_t numBytes) = 0;
    virtual void* bufAlloc(int32_t& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int32_t numBytes) = 0;
};

struct hkResult {
    int32_t m_enum;
    hkResult() {}
};

struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& other);
};

namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<true>);
};

struct hkGeometryUtils {
    struct Node {
        struct Triangle {
            uint32_t unk00;
            uint32_t unk04;
            uint32_t unk08;
            uint32_t unk0c;
            uint32_t unk10;
            uint32_t unk14;
        };
    };
};

// src: PC_PDB_2019 0x141837930
template <>
hkArrayBase<hkGeometryUtils::Node::Triangle>&
hkArrayBase<hkGeometryUtils::Node::Triangle>::copyFromArray(
    hkMemoryAllocator& a,
    const hkArrayBase<hkGeometryUtils::Node::Triangle>& other,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(a, this, nextCap, sizeof(hkGeometryUtils::Node::Triangle));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, other.m_data, common);
    construct(m_data + common, other.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkGeometryUtils_Node_Triangle_copyFromArray

// @f4 0x141837b90
namespace ns_hkArray_hkGeometryUtils_Node_Edge_hkContainerHeapAllocator_pushBack {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, Object*, int);
void hkGeometryUtils_Node_Edge_ctor(void*, void*);

void hkArray_hkGeometryUtils_Node_Edge_hkContainerHeapAllocator_pushBack(Object* apArg1, void* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg1, 0x38);
    }
    if (((uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 0x38)) != 0)
    {
        hkGeometryUtils_Node_Edge_ctor((uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 0x38), apArg2);
    }
    ++apArg1->m8;
}
}   // namespace ns_hkArray_hkGeometryUtils_Node_Edge_hkContainerHeapAllocator_pushBack

// @f4 0x141837bf0
namespace ns_hkArray_hkGeometryUtils_Node_hkContainerTempAllocator_pushBack {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

extern unsigned char hkContainerTempAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, Object*, int);
void hkGeometryUtils_Node_ctor(void*, void*);

void hkArray_hkGeometryUtils_Node_hkContainerTempAllocator_pushBack(Object* apArg1, void* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerTempAllocator_s_alloc, apArg1, 0x18);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24) != 0)
    {
        hkGeometryUtils_Node_ctor((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24, apArg2);
    }
    ++apArg1->m8;
}
}   // namespace ns_hkArray_hkGeometryUtils_Node_hkContainerTempAllocator_pushBack

// @f4 0x141837c50
namespace ns_hkArray_hkGeometryUtils_Node_Triangle_hkContainerHeapAllocator_pushBack {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void pushBack(const T& e) {
        if (this->m_size == this->getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        ::new (this->m_data + this->m_size) T(e);
        this->m_size++;
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
namespace hkGeometryUtils { struct Node { struct Triangle { int m_a, m_b, m_c, m_d, m_e, m_f; }; }; }
typedef hkGeometryUtils::Node::Triangle GTri;

// src: PC_PDB_2019 0x141837c50
template void hkArray<GTri, hkContainerHeapAllocator>::pushBack(const GTri& e);
}   // namespace ns_hkArray_hkGeometryUtils_Node_Triangle_hkContainerHeapAllocator_pushBack

// @f4 0x141837cd0
namespace ns_hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_pushBack {
struct Item
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

struct ItemArray
{
    Item* data;
    int32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, ItemArray*, int);

void hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_pushBack(ItemArray* array, const Item* item)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x10);

    Item* slot = array->data + array->size;
    slot->unk00 = item->unk00;
    slot->unk04 = item->unk04;
    slot->unk08 = item->unk08;
    slot->unk0c = item->unk0c;

    ++array->size;
}
}   // namespace ns_hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_pushBack

// @f4 0x141837dd0
namespace ns_hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_swap {
void hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_swap(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace ns_hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_swap

// @f4 0x141837e00
namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_swap {
void hkArray_hkVector4f_hkContainerHeapAllocator_swap(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_swap
