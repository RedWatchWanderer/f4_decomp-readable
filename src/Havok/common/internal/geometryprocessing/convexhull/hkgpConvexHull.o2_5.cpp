// Functions of Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>

// @f4 0x14181b090
namespace ns_hkgpConvexHull_fetchPositions {
extern unsigned char hkContainerHeapAllocator_s_alloc[];

extern "C" int hkArrayUtil_reserve(void* result, void* allocator, void* data, int needed, int itemSize);

// Vertex in the hull's used-vertex list. // src: reasoned
struct HullVertex
{
    HullVertex* m_next;      // 0x00
    char m_pad08[8];         // 0x08
    __m128 m_source;         // 0x10
    int m_coord[3];          // 0x20
};

// Private hull implementation. // src: reasoned
struct HullData
{
    char m_pad00[0x30];
    HullVertex* m_used;      // 0x30
    int m_numUsed;           // 0x38
    char m_pad3c[0xd4];
    __m128 m_origin;         // 0x110
    char m_pad120[0x10];
    __m128 m_scaleInv;       // 0x130
};

struct Hull
{
    char m_pad00[0x10];
    HullData* m_data;        // 0x10
};

struct PositionArray
{
    __m128* m_data;          // 0x00
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c
};

// src: PC_PDB_2019 0x14181b090
void hkgpConvexHull_fetchPositions(Hull* hull, int inputs, PositionArray* positions)
{
    HullData* data = hull->m_data;
    int numUsed = data->m_numUsed;
    int oldSize = positions->m_size;
    int capacity = positions->m_capacityAndFlags & 0x3fffffff;
    int required = oldSize + numUsed;
    int result;

    if (inputs == 0)
    {
        if (capacity < required)
        {
            int doubled = capacity + capacity;
            if (required < doubled)
                required = doubled;
            hkArrayUtil_reserve(&result, &hkContainerHeapAllocator_s_alloc, &positions->m_data, required, 16);
        }
        positions->m_size += numUsed;
        HullVertex* vertex = data->m_used;
        __m128* out = positions->m_data + oldSize;
        while (vertex != nullptr)
        {
            __m128* target = out;
            ++out;
            *target = vertex->m_source;
            vertex = vertex->m_next;
        }
    }
    else
    {
        if (capacity < required)
        {
            int doubled = capacity + capacity;
            if (required < doubled)
                required = doubled;
            hkArrayUtil_reserve(&result, &hkContainerHeapAllocator_s_alloc, &positions->m_data, required, 16);
        }
        positions->m_size += numUsed;
        HullVertex* vertex = data->m_used;
        __m128* out = positions->m_data + oldSize;
        int zero = 0;
        while (vertex != nullptr)
        {
            __m128i coords = _mm_set_epi32(zero, vertex->m_coord[2], vertex->m_coord[1], vertex->m_coord[0]);
            __m128* target = out;
            ++out;
            __m128 value = _mm_cvtepi32_ps(coords);
            value = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(value), 4), 4));
            value = _mm_add_ps(_mm_mul_ps(value, data->m_scaleInv), data->m_origin);
            *target = value;
            vertex = vertex->m_next;
        }
    }
}
}   // namespace ns_hkgpConvexHull_fetchPositions

// @f4 0x14181b1e0
namespace ns_hkgpConvexHull_fetchPlanes {
// Heap allocator instance the arrays grow from. // src: PDB 1.10.155 (hkContainerHeapAllocator::s_alloc)
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

// src: PC_PDB_2019 0x14181b1e0
class hkgpConvexHull
{
public:
    int getNumPlanes() const;
    const hkVector4f& getPlane(int index) const;
    void fetchPlanes(hkArray<hkVector4f, hkContainerHeapAllocator>& planes) const;
};

// Appends a copy of every plane of the hull to the given array.
// src: PDB 1.10.155 hkgpConvexHull::fetchPlanes
void hkgpConvexHull::fetchPlanes(hkArray<hkVector4f, hkContainerHeapAllocator>& planes) const
{
    hkVector4f* dst = planes._expandBy(hkContainerHeapAllocator_s_alloc, getNumPlanes());
    for (int i = 0, numPlanes = getNumPlanes(); i < numPlanes; ++i)
    {
        *dst++ = getPlane(i);
    }
}
}   // namespace ns_hkgpConvexHull_fetchPlanes

// @f4 0x14181b2b0
namespace ns_hkgpConvexHull_generateIndexedFaces_hkgpConvexHull {
// src: PC_PDB_2019 0x14181b2b0
// hkgpConvexHull::generateIndexedFaces: forward to the implementation object at +0x10.
struct hkBoolByte {
	char value;
};

struct hkgpConvexHullStub {
	char pad[0x10];
	void *impl;
};

int hkgpConvexHullImpl_generateIndexedFaces_unsigned_char_unsigned_short(void *impl, void *verticesPerFace, void *indices, bool a, bool b);

int hkgpConvexHull_generateIndexedFaces_hkgpConvexHull(const hkgpConvexHullStub *self, int inputs, void *verticesPerFace, void *indices, hkBoolByte maximizeArea)
{
	return hkgpConvexHullImpl_generateIndexedFaces_unsigned_char_unsigned_short(self->impl, verticesPerFace, indices, inputs == 0, maximizeArea.value != 0);
}
}   // namespace ns_hkgpConvexHull_generateIndexedFaces_hkgpConvexHull

// @f4 0x14181b2f0
namespace ns_hkgpConvexHull_generateIndexedFaces_hkgpConvexHull_2 {
// src: PC_PDB_2019 0x14181b2f0
// hkgpConvexHull::generateIndexedFaces: forward to the implementation object at +0x10.
struct hkBoolByte {
	char value;
};

struct hkgpConvexHullStub {
	char pad[0x10];
	void *impl;
};

int hkgpConvexHullImpl_generateIndexedFaces_int_int(void *impl, void *verticesPerFace, void *indices, bool a, bool b);

int hkgpConvexHull_generateIndexedFaces_hkgpConvexHull_2(const hkgpConvexHullStub *self, int inputs, void *verticesPerFace, void *indices, hkBoolByte maximizeArea)
{
	return hkgpConvexHullImpl_generateIndexedFaces_int_int(self->impl, verticesPerFace, indices, inputs == 0, maximizeArea.value != 0);
}
}   // namespace ns_hkgpConvexHull_generateIndexedFaces_hkgpConvexHull_2

// @f4 0x14181b820
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_intersectLineSphere {
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree
#undef hkSse_floatHalf
#undef hkSse_floatThree


namespace {

// src: PC_PDB_2019 0x14181b820
bool _intersectLineSphere(const hkVector4& dirOfLine, const hkVector4& pointOnLine,
                          const hkVector4& sphere, hkSimdReal& tMinOut, hkSimdReal& tMaxOut)
{
    hkVector4 offset;
    offset.setSub(pointOnLine, sphere);
    const hkSimdReal radius = sphere.getComponent<3>();
    const hkSimdReal center = -dirOfLine.dot<3>(offset);
    hkVector4 closest;
    closest.setAddMul(offset, dirOfLine, center);
    const hkSimdReal discriminant = radius * radius - closest.dot<3>(closest);
    if (!discriminant.isGreaterEqualZero())
        return false;

    hkSimdReal extent = discriminant;
    extent.mul(hkSimdReal::convert(hkMath::quadReciprocalSquareRoot(discriminant.m_real)));
    extent.zeroIfTrue(discriminant.lessEqualZero());

    tMinOut = center - extent;
    tMaxOut = center + extent;
    return true;
}
}
}   // namespace ns_intersectLineSphere
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14181b900
namespace ns_intersectDiscDisc {
static __forceinline bool clipLineToSphere(const hkVector4f& sphere, const hkVector4f& origin,
                                         const hkVector4f& direction,
                                         hkSimdFloat32& lo, hkSimdFloat32& hi) {
  hkSimdFloat32 zero;
  zero.setZero();
  hkVector4f offset;
  offset.setSub(origin, sphere);
  const hkSimdFloat32 t = zero - offset.dot<3>(direction);
  hkVector4f projected;
  projected.setAddMul(offset, direction, t);
  const hkSimdFloat32 radius = sphere.getComponent<3>();
  hkSimdFloat32 disc;
  disc.setSub(radius * radius, projected.lengthSquared<3>());
  if (disc.isGreaterEqual(zero)) {
    const hkSimdFloat32 halfWidth = disc.sqrt();
    lo = t - halfWidth;
    hi = t + halfWidth;
    return true;
  }
  return false;
}

// src: PC_PDB_2019 0x14181b900
bool _intersectDiscDisc(const hkVector4f& sphereA, const hkVector4f& normalA,
                        const hkVector4f& sphereB, const hkVector4f& normalB) {
  hkSimdFloat32 zero;
  zero.setZero();
  const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
  const hkSimdFloat32 cosAngle = zero - normalA.dot<3>(normalB);
  const hkSimdFloat32 det = one - cosAngle * cosAngle;
  if (!det.isGreater(zero))
    return false;

  hkSimdFloat32 invDet;
  invDet.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(det);
  const hkSimdFloat32 planeA = sphereA.dot<3>(normalA);
  const hkSimdFloat32 planeB = sphereB.dot<3>(normalB);
  hkVector4f origin;
  origin.setMul(normalA, planeA + cosAngle * planeB);
  origin.addMul(normalB, planeB + cosAngle * planeA);

  hkVector4f direction;
  direction.setCross(normalA, normalB);
  direction.mul(invDet.sqrt());
  origin.mul(invDet);

  hkSimdFloat32 loA, hiA, loB, hiB;
  if (clipLineToSphere(sphereA, origin, direction, loA, hiA) &&
      clipLineToSphere(sphereB, origin, direction, loB, hiB)) {
    return !(loA > hiB || loB > hiA);
  }
  return false;
}
}   // namespace ns_intersectDiscDisc

// @f4 0x14181bbd0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_intersectPlanes_hkgpConvexHull {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define g_vectorfConstants g_vectorfConstants_2

extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

// src: PC_PDB_2019 0x14181bbd0
void _intersectPlanes(const hkVector4f *planes, int indexA, int indexB,
                      int indexC, const hkVector4f &crossBC,
                      const hkVector4f &crossCA, const hkVector4f &crossAB,
                      int numPlanes, const hkSimdFloat32 &distanceTolerance,
                      hkArrayBase<hkVector4f> &pointsOut) {
  hkSimdFloat32 det = crossAB.dot<3>(planes[indexC]);
  hkSimdFloat32 magnitude;
  magnitude.setAbs(det);
  if (magnitude.isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
    const hkSimdFloat32 invDet = det.reciprocal();
    hkVector4f termA = crossBC;
    termA.mul(planes[indexA].getComponent<3>());
    hkVector4f termB = crossCA;
    termB.mul(planes[indexB].getComponent<3>());
    hkVector4f termC;
    termC.setMul(planes[indexC].getComponent<3>(), crossAB);
    hkVector4f point;
    point.setAdd(termA, termB);
    point.add(termC);
    point.mul(-invDet);
    int i = 0;
    for (; i < indexA; ++i)
      if (planes[i].dot4xyz1(point).isGreater(distanceTolerance))
        return;
    for (++i; i < indexB; ++i)
      if (planes[i].dot4xyz1(point).isGreater(distanceTolerance))
        return;
    for (++i; i < indexC; ++i)
      if (planes[i].dot4xyz1(point).isGreater(distanceTolerance))
        return;
    for (++i; i < numPlanes; ++i)
      if (planes[i].dot4xyz1(point).isGreater(distanceTolerance))
        return;
    pointsOut._pushBack(hkContainerTempAllocator_s_alloc, point);
  }
}
}   // namespace ns_intersectPlanes_hkgpConvexHull
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14181be60
namespace ns_addUniqueEdge_0 {
struct hkgpConvexHull;
struct hkgpConvexHull_Triangle;
struct hkgpConvexHull_Vertex;

struct hkgpConvexHull_TriangleData {
    uint64_t pad00[2];
    hkgpConvexHull_Vertex* vertices[2];
    uint64_t pad20;
    uint64_t pad28;
};

struct hkgpConvexHull_EdgeList {
    uint32_t* data;
    int32_t count;
};

extern "C" int32_t hkgpConvexHull_getPlaneIndex(hkgpConvexHull* hull, const hkgpConvexHull_Triangle* triangle);
extern "C" int32_t hkgpConvexHull_getIndex(hkgpConvexHull* hull, const hkgpConvexHull_Vertex* vertex);

// src: PC_PDB_2019 0x14181be60
void addUniqueEdge_0(hkgpConvexHull* hull, const hkgpConvexHull_Triangle* triangle, hkgpConvexHull_EdgeList* edgesOut)
{
    const hkgpConvexHull_TriangleData* tri = (const hkgpConvexHull_TriangleData*)triangle;
    int32_t planeA = hkgpConvexHull_getPlaneIndex(hull, (const hkgpConvexHull_Triangle*)((uint64_t)tri->pad28 & 0xfffffffffffffffcULL));
    int32_t planeB = hkgpConvexHull_getPlaneIndex(hull, triangle);
    if (planeB == planeA)
        return;

    int32_t indexA = hkgpConvexHull_getIndex(hull, tri->vertices[0]);
    int32_t indexB = hkgpConvexHull_getIndex(hull, tri->vertices[1]);
    uint32_t edge;
    if ((uint32_t)indexA < (uint32_t)indexB)
        edge = ((uint32_t)indexA << 16) | (uint16_t)indexB;
    else
        edge = ((uint32_t)indexB << 16) | (uint16_t)indexA;

    int32_t count = edgesOut->count;
    int32_t seen = 0;
    int64_t index = 0;
    if (count > 0) {
        uint32_t* item = edgesOut->data;
        while (index < count) {
            if (*item == edge) {
                if (seen != -1)
                    return;
                break;
            }
            ++index;
            ++seen;
            ++item;
        }
    }
    edgesOut->data[count] = edge;
    ++edgesOut->count;
}
}   // namespace ns_addUniqueEdge_0

// @f4 0x14181bf20
namespace ns_addUniqueEdge_1 {
class hkgpConvexHull {
public:
    struct Vertex;
    struct Triangle {
        uintptr_t bookkeeping[3];
        Vertex* vertices[3];
        uintptr_t adjacent[3];
    };
    int getIndex(const Vertex*) const;
    int getPlaneIndex(const Triangle*) const;
};

void addUniqueEdge_1(const hkgpConvexHull* hull, const hkgpConvexHull::Triangle* triangle, hkArray<uint32_t>* edges) {
    typedef hkgpConvexHull::Triangle Triangle;
    const Triangle* adjacent = reinterpret_cast<const Triangle*>(triangle->adjacent[0] & ~uintptr_t(3));
    const int otherPlane = hull->getPlaneIndex(adjacent);
    if (hull->getPlaneIndex(triangle) == otherPlane)
        return;
    uint32_t a = hull->getIndex(triangle->vertices[0]);
    uint32_t b = hull->getIndex(triangle->vertices[1]);
    uint32_t key = a < b ? (a << 16) | uint16_t(b) : (b << 16) | uint16_t(a);
    if (edges->indexOf(key) == -1)
        edges->pushBackUnchecked(key);
}
}   // namespace ns_addUniqueEdge_1

// @f4 0x14181bfe0
namespace ns_addUniqueEdge_2 {
struct Hull;
struct Vertex;

struct Triangle {
    void* unk00;
    void* unk08;
    Vertex* vertexA;
    void* unk18;
    Vertex* vertexB;
    void* unk28;
    void* unk30;
    void* unk38;
};

struct EdgeList {
    int* edges;
    int count;
    int indexOf(const int& t, int startIdx = 0, int endIdx = -1) const
    {
        if (endIdx < 0) endIdx = count;
        for (int i = startIdx; i < endIdx; ++i)
            if (edges[i] == t) return i;
        return -1;
    }
    void pushBackUnchecked(const int& e) { edges[count] = e; count++; }
};

int hkgpConvexHull_getPlaneIndex(const Hull* hull, const Triangle* triangle);
int hkgpConvexHull_getIndex(const Hull* hull, const Vertex* vertex);

// src: PC_PDB_2019 0x14181bfe0
void addUniqueEdge_2(const Hull* hull, const Triangle* triangle, EdgeList* edgesOut)
{
    const Triangle* linkedTriangle = (const Triangle*)((uintptr_t)triangle->unk38 & ~(uintptr_t)3);
    int linkedPlane = hkgpConvexHull_getPlaneIndex(hull, linkedTriangle);
    int ownPlane = hkgpConvexHull_getPlaneIndex(hull, triangle);
    if (ownPlane == linkedPlane)
        return;

    int firstIndex = hkgpConvexHull_getIndex(hull, triangle->vertexB);
    int secondIndex = hkgpConvexHull_getIndex(hull, triangle->vertexA);
    int edge = (unsigned)firstIndex < (unsigned)secondIndex ? ((firstIndex << 16) | (secondIndex & 0xffff)) : ((secondIndex << 16) | (firstIndex & 0xffff));

    if (edgesOut->indexOf(edge) == -1)
        edgesOut->pushBackUnchecked(edge);
}
}   // namespace ns_addUniqueEdge_2

// @f4 0x14181d1a0
namespace ns_hkMemoryAllocator_bufAlloc_EdgeCollapseData {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* hkMemoryAllocator_bufAlloc_EdgeCollapseData(Object* object, uint32_t& value)
{
    int scaled = value << 5;
    void* result = object->unknown018(&scaled);
    value = scaled / 32;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_EdgeCollapseData

// @f4 0x14181d1e0
namespace ns_hkMemoryAllocator_bufAlloc_hkArray_hkVector4f_hkContainerHeapAllocator {
struct hkVector4f { float v[4]; };
struct hkContainerHeapAllocator;
template <class T, class A> class hkArray { public: T* m_data; int m_size; int m_capacityAndFlags; };

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void* bufAlloc(int& reqNumBytesInOut);  // 18

	template <class TYPE> TYPE* _bufAlloc(int& reqNumInOut);
};

// src: PC_PDB_2019 0x14181d1e0
template <>
hkArray<hkVector4f, hkContainerHeapAllocator>* hkMemoryAllocator::_bufAlloc<hkArray<hkVector4f, hkContainerHeapAllocator> >(int& reqNumInOut)
{
	const int SIZE_ELEM = sizeof(hkArray<hkVector4f, hkContainerHeapAllocator>);
	int n = reqNumInOut * SIZE_ELEM;
	void* p = bufAlloc(n);
	reqNumInOut = n / SIZE_ELEM;
	return static_cast<hkArray<hkVector4f, hkContainerHeapAllocator>*>(p);
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkArray_hkVector4f_hkContainerHeapAllocator

// @f4 0x14181d220
namespace ns_hkMemoryAllocator_bufAlloc_hkSphere {
// src: PC_PDB_2019 0x14181d220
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
hkSphere* hkMemoryAllocator_bufAlloc_hkSphere(hkMemoryAllocator& alloc, int& count)
{
    int bytes = count * static_cast<int>(sizeof(hkSphere));
    void* pBuffer = alloc.Alloc(&bytes);
    count = bytes / static_cast<int>(sizeof(hkSphere));
    return static_cast<hkSphere*>(pBuffer);
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkSphere

// @f4 0x14181d260
namespace ns_hkAlgorithm_explicitStackQuickSort_hkgpConvexHull {
// src: PC_PDB_2019 0x14181d260

void __cdecl f4_14181d260(uint32_t* arr, int count) {
    if (count <= 1) {
        return;
    }
    uint32_t* loStack[64];
    uint32_t* hiStack[64];
    int sp = 0;
    loStack[0] = arr;
    hiStack[0] = arr + (count - 1);

    do {
        uint32_t* lo = loStack[sp];
        uint32_t* hi = hiStack[sp];
        for (;;) {
            uint32_t* i = lo;
            uint32_t* j = hi;
            uint32_t pivot = lo[(hi - lo) >> 1];
            do {
                while (*i < pivot) {
                    ++i;
                }
                while (pivot < *j) {
                    --j;
                }
                if (j >= i) {
                    if (j != i) {
                        uint32_t tmp = *j;
                        *j = *i;
                        *i = tmp;
                    }
                    --j;
                    ++i;
                }
            } while (i <= j);

            if (lo < j) {
                if (i < hi) {
                    if ((hi - i) > (j - lo)) {
                        loStack[sp] = i;
                        hiStack[sp] = hi;
                        ++sp;
                        hi = j;
                    } else {
                        loStack[sp] = lo;
                        hiStack[sp] = j;
                        ++sp;
                        lo = i;
                    }
                    continue;
                }
                hi = j;
                continue;
            }
            if (i < hi) {
                lo = i;
                continue;
            }
            break;
        }
        --sp;
    } while (sp >= 0);
}
}   // namespace ns_hkAlgorithm_explicitStackQuickSort_hkgpConvexHull

// @f4 0x14181d650
namespace ns_hkgpTopology_Edge_applyFan_hkgpConvexHull {
class hkFourTransposedPointsf;

class hkGeometryProcessing {
public:
  static __forceinline hkSimdFloat32 tetrahedronVolume6(const hkVector4f &a, const hkVector4f &b,
                                                        const hkVector4f &c, const hkVector4f &d) {
    hkMatrix3f m;
    m.getColumn<0>().setSub(b, a);
    m.getColumn<1>().setSub(c, a);
    m.getColumn<2>().setSub(d, a);
    return m.getDeterminant();
  }
};

namespace hkgpTopology {
template <class Derived, class Vertex, class Triangle, class VertexRef> struct Edge {
  Triangle *m_triangle;
  unsigned m_index;
  int index() const { return static_cast<int>(m_index); }
  static unsigned nextIndex(unsigned i) { return (9 >> (2 * i)) & 3; }
  static unsigned prevIndex(unsigned i) { return (18 >> (2 * i)) & 3; }
  VertexRef start() const { return m_triangle->vertex(index()); }
  VertexRef end() const { return m_triangle->vertex(nextIndex(m_index)); }
  VertexRef apex() const { return m_triangle->vertex(prevIndex(m_index)); }
  Derived previous() const { return Derived(m_triangle, prevIndex(m_index)); }
  Derived next() const { return Derived(m_triangle, nextIndex(m_index)); }
  hkUlong packedLink() const { return m_triangle->m_links[index()]; }
  Derived across() const { return Derived(packedLink()); }
  Derived self() const { return Derived(m_triangle, m_index); }
  hkUlong id() const { return hkUlong(m_triangle) + m_index; }
  template <class Action> bool applyFan(Action &action) const;
};
} // namespace hkgpTopology

class hkgpConvexHullImpl {
public:
  struct Vertex {
    Vertex *m_next;
    Vertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
  };
  struct Triangle {
    Triangle *m_next;
    Triangle *m_prev;
    Vertex *m_vertices[3];
    Vertex *vertex(int i) const { return m_vertices[i]; }
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      int m_index;
    } m_plane;
  };
  struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *> {
    Edge(Triangle *face, unsigned corner) {
      m_triangle = face;
      m_index = corner;
    }
    explicit Edge(hkUlong packed) {
      m_index = unsigned(packed & 3);
      m_triangle = reinterpret_cast<Triangle *>(packed & ~hkUlong(3));
    }
  };
  struct PositionAsTransform {};
  template <class Transform> struct FanVolume;
  struct {
    hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties, m_sortInputs,
        m_internalInputs, m_checkForDegeneratedMassProperties, m_ensurePlaneEnclosing;
  } m_config;
  void *m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      Vertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      Triangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<Vertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  __forceinline hkVector4f worldPosition(const Vertex &v) const {
    hkIntVector i;
    i.load<3>(reinterpret_cast<const unsigned *>(v.m_x));
    hkVector4f point;
    i.convertS32ToF32(point);
    point.zeroComponent<3>();
    hkVector4f pos;
    pos.setAddMul(m_origin, point, m_scaleInv);
    return pos;
  }
};

template <class Transform> struct hkgpConvexHullImpl::FanVolume {
  hkgpConvexHullImpl *m_hull;
  float m_volume;

  __forceinline bool operator()(Edge edge) {
    const hkVector4f origin = m_hull->worldPosition(*edge.end());
    const hkVector4f start = m_hull->worldPosition(*edge.start());
    const hkVector4f apex = m_hull->worldPosition(*edge.apex());
    const hkVector4f oppositeApex = m_hull->worldPosition(*edge.across().apex());
    const hkSimdFloat32 volume =
        hkGeometryProcessing::tetrahedronVolume6(origin, start, apex, oppositeApex);
    m_volume += volume.getReal();
    return true;
  }
};

typedef hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex,
                           hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *>
    HullEdge;
typedef hkgpConvexHullImpl::FanVolume<hkgpConvexHullImpl::PositionAsTransform> HullFanVolume;

// src: PC_PDB_2019 0x14181d650
template <> template <> bool HullEdge::applyFan<HullFanVolume>(HullFanVolume &action) const {
  const auto start = self();
  auto edge = start;
  do {
    if (!action(edge))
      return false;
    const hkUlong link = edge.previous().packedLink();
    const unsigned corner = unsigned(link) & 3;
    const auto face = reinterpret_cast<hkgpConvexHullImpl::Triangle *>(link & ~hkUlong(3));
    edge = hkgpConvexHullImpl::Edge(face, corner);
    if (!face)
      break;
    if (hkUlong(face) + corner == start.id())
      return true;
  } while (true);

  // At a boundary, visit the remaining triangles from the other direction.
  edge = start.across().next();
  while (edge.m_triangle) {
    if (!action(edge))
      return false;
    edge = edge.across().next();
  }
  return true;
}
}   // namespace ns_hkgpTopology_Edge_applyFan_hkgpConvexHull

// @f4 0x14181da80
namespace ns_hkgpTopology_Edge_applyFan_hkgpConvexHullImpl_FanIncrementAndCheck {
// src: Havok 2014.1.0 SDK
class hkgpTopology {
public:
    typedef uintptr_t Uid;
    template<class T> static void unpackUid(Uid id, T*& triangle, unsigned& index) {
        index = unsigned(id & 3);
        triangle = reinterpret_cast<T*>(id & ~Uid(3));
    }
    template<class EDGE, class VERTEX, class TRIANGLE, class VERTEX_MEMBER>
    struct Edge {
        TRIANGLE* m_triangle;
        unsigned m_index;

        Edge(TRIANGLE* t, unsigned i) : m_triangle(t), m_index(i) {}
        Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        static unsigned ip1mod3(unsigned i) { return (9 >> (i << 1)) & 3; }
        static unsigned ip2mod3(unsigned i) { return (18 >> (i << 1)) & 3; }
        EDGE self() const { return EDGE(m_triangle, m_index); }
        EDGE next() const { return EDGE(m_triangle, ip1mod3(m_index)); }
        EDGE prev() const { return EDGE(m_triangle, ip2mod3(m_index)); }
        EDGE link() const { return EDGE(m_triangle->link(m_index)); }
        EDGE turnCw() const { return prev().link(); }
        EDGE turnCcw() const { return link().next(); }
        VERTEX_MEMBER& end() const { return m_triangle->vertex(ip1mod3(m_index)); }
        Uid uid() const { return reinterpret_cast<Uid>(m_triangle) + m_index; }
        bool isValid() const { return m_triangle != 0; }
        bool operator!=(const EDGE& e) const { return uid() != e.uid(); }
        template<class FNC> bool applyFan(FNC& fnc) const;
    };
};

class hkgpConvexHullImpl {
public:
    struct Vertex {
        Vertex* m_next;
        Vertex* m_prev;
        float m_source[4];
        float m_position[4];
    };

    // src: Havok 2014.1.0 SDK
    struct Triangle {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        hkgpTopology::Uid m_links[3];
        Vertex*& vertex(int i) { return m_vertices[i]; }
        hkgpTopology::Uid& link(int i) { return m_links[i]; }
    };

    struct Edge;
    typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> EdgeBase;
    struct Edge : EdgeBase {
        Edge(Triangle* t, unsigned i) : EdgeBase(t, i) {}
        Edge(const hkgpTopology::Uid& id) : EdgeBase(id) {}
    };

    struct FanIncrementAndCheck {
        bool m_visited;
        bool operator()(const Edge& edge) {
            float& count = edge.end()->m_position[3];
            count += 1.0f;
            if (count > 1.0f)
                m_visited = true;
            return true;
        }
    };
};

// src: PC_PDB_2019 0x14181da80
// src: Havok 2014.1.0 SDK
template<> template<>
bool hkgpConvexHullImpl::EdgeBase::applyFan(hkgpConvexHullImpl::FanIncrementAndCheck& fnc) const {
    hkgpConvexHullImpl::Edge base(self());
    hkgpConvexHullImpl::Edge curr(base);
    do {
        if (!fnc(curr))
            return false;
        curr = curr.turnCw();
    } while (curr.isValid() && curr != base);
    if (!curr.isValid()) {
        curr = base.turnCcw();
        while (curr.isValid()) {
            if (!fnc(curr))
                return false;
            curr = curr.turnCcw();
        }
    }
    return true;
}
}   // namespace ns_hkgpTopology_Edge_applyFan_hkgpConvexHullImpl_FanIncrementAndCheck

// @f4 0x1418200f0
namespace ns_hkgpConvexHullImpl_fetchWorldPositions_hkgpConvexHull {
class hkgpConvexHullImpl // src: PC_PDB_2019 0x1418200f0
{
public:
    struct PositionAsSource {}; // src: PC_PDB_2019 0x1418200f0

    struct HullVertex // src: PDB 1.10.155
    {
        HullVertex* m_next; // src: PDB 1.10.155
        void* m_pad08;
        hkVector4f m_source; // src: PDB 1.10.155
    };

    struct VertexList
    {
        void* m_allocator;
        HullVertex* m_used; // src: PDB 1.10.155
        int m_numUsed; // src: PDB 1.10.155
        unsigned int m_uid;
    };

    struct AbstractMesh
    {
        char m_pad00[0x10];
        VertexList m_vertices; // src: PDB 1.10.155
    };

    char m_pad00[0x18];
    AbstractMesh m_mesh; // src: PDB 1.10.155

    template <typename T>
    void fetchWorldPositions(hkArray<hkVector4f, hkContainerHeapAllocator>& positions) const;
};

// src: PC_PDB_2019 0x1418200f0
template <>
void hkgpConvexHullImpl::fetchWorldPositions<hkgpConvexHullImpl::PositionAsSource>(
    hkArray<hkVector4f, hkContainerHeapAllocator>& positions) const
{
    int count = m_mesh.m_vertices.m_numUsed;
    hkVector4f* dest = positions.expandBy(count);
    for (const HullVertex* vertex = m_mesh.m_vertices.m_used; vertex != 0; vertex = vertex->m_next)
    {
        *dest++ = vertex->m_source;
    }
}
}   // namespace ns_hkgpConvexHullImpl_fetchWorldPositions_hkgpConvexHull

// @f4 0x141820190
namespace ns_hkgpConvexHullImpl_fetchWorldPositions_hkgpConvexHull_2 {
// hkgpConvexHullImpl::fetchWorldPositions<PositionAsTransform>: appends every hull vertex, transformed back to world space.
// src: PC_PDB_2019 0x141820190

struct hkgpConvexHullImpl
{
    struct HullVertex
    {
        HullVertex* m_next;                 // 00
        char m_pad08[0x18];
        int m_pos[3];                   // 20
    };
    struct PositionAsTransform {};

    template <typename T> __forceinline void fetchWorldPositions(hkArray<hkVector4f, hkContainerHeapAllocator>& positions) const;

    char m_pad00[0x18];
    char m_pad18[0x18];
    HullVertex* m_vertexList;               // 30 (mesh vertex list)
    int m_numVertices;                  // 38
    char m_pad3c[0xd4];
    hkVector4f m_origin;                // 110
    hkVector4f m_scale;                 // 120
    hkVector4f m_scaleInv;              // 130
};

template <>
__forceinline void hkgpConvexHullImpl::fetchWorldPositions<hkgpConvexHullImpl::PositionAsTransform>(hkArray<hkVector4f, hkContainerHeapAllocator>& positions) const
{
    hkVector4f* out = positions.expandBy(m_numVertices);
    for (const HullVertex* v = m_vertexList; v; v = v->m_next)
    {
        hkIntVector iv;
        iv.set(v->m_pos[0], v->m_pos[1], v->m_pos[2], 0);
        hkVector4f p;
        iv.convertS32ToF32(p);
        p.zeroComponent<3>();
        p.mul(m_scaleInv);
        p.add(m_origin);
        *out++ = p;
    }
}

void hkgpConvexHullImpl_fetchWorldPositions(const hkgpConvexHullImpl* self, hkArray<hkVector4f, hkContainerHeapAllocator>& positions)
{
    self->fetchWorldPositions<hkgpConvexHullImpl::PositionAsTransform>(positions);
}
}   // namespace ns_hkgpConvexHullImpl_fetchWorldPositions_hkgpConvexHull_2

// @f4 0x14182bdd0
namespace ns_hkgpConvexHullImpl_makePlane {
// src: PC_PDB_2019 0x14182bdd0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and method names and layouts of the stand-in types below); the class is in
// a source file the Havok 2014.1.0 SDK does not ship

// src: PDB 1.10.155 (class with its nested Vertex and Plane, makePlane)
class hkgpConvexHullImpl
{
public:
    // an integer point of the hull
    struct Vertex
    {
        unsigned char unknown000[0x20];
        int m_x[3];
        unsigned char unknown02c[0x14];
    };

    // an integer plane: the normal and the offset
    struct Plane
    {
        int m_c[3];
        unsigned char unknown00c[4];
        hkInt64 m_d;
        unsigned char unknown018[8];
    };

    static bool makePlane(const Vertex& a, const Vertex& b, const Vertex& c, Plane& p);
};

// the plane through three points; false when they are on one line
bool hkgpConvexHullImpl::makePlane(const Vertex& a, const Vertex& b, const Vertex& c, Plane& p)
{
    const int ab[3] = { b.m_x[0] - a.m_x[0], b.m_x[1] - a.m_x[1], b.m_x[2] - a.m_x[2] };
    const int ac[3] = { c.m_x[0] - a.m_x[0], c.m_x[1] - a.m_x[1], c.m_x[2] - a.m_x[2] };

    p.m_c[0] = ab[1] * ac[2] - ab[2] * ac[1];
    p.m_c[1] = ab[2] * ac[0] - ab[0] * ac[2];
    p.m_c[2] = ab[0] * ac[1] - ab[1] * ac[0];
    p.m_d = 0;

    if ((p.m_c[0] | p.m_c[1] | p.m_c[2]) != 0)
    {
        p.m_d = -(static_cast<hkInt64>(a.m_x[0]) * p.m_c[0] + static_cast<hkInt64>(a.m_x[1]) * p.m_c[1] +
                  static_cast<hkInt64>(a.m_x[2]) * p.m_c[2]);
        return true;
    }
    return false;
}
}   // namespace ns_hkgpConvexHullImpl_makePlane

// @f4 0x14182beb0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkgpConvexHullImpl_maxDistance {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree


class hkFourTransposedPointsf;

class hkgpConvexHullImpl {
public:
  struct HullVertex {
    HullVertex *m_next;
    HullVertex *m_prev;
    hkVector4f m_source;
  };
  struct HullTriangle {
    HullTriangle *m_next;
    HullTriangle *m_prev;
    HullVertex *m_vertices[3];
  };
  struct TriangleIterator {
    const HullTriangle *triangle;
    TriangleIterator(const HullTriangle *t) : triangle(t) {}
    operator const void *() const { return triangle ? this : 0; }
    void operator++() { triangle = triangle->m_next; }
    const HullTriangle *operator->() const { return triangle; }
  };
  hkSimdFloat32 maxDistance(const hkArray<hkVector4f> &points,
                            hkVector4f &planeOut) const;
  char m_config[16];
  void *m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      HullVertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      HullTriangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<HullVertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  hkTransformf m_localTransform;
  hkVector4f m_inertia;
  hkMatrix3f m_inertiaMatrix;
  hkSimdFloat32 m_volume, m_surface;
  int m_dimensions;
};

// src: PC_PDB_2019 0x14182beb0
hkSimdFloat32 hkgpConvexHullImpl::maxDistance(const hkArray<hkVector4f> &points,
                                              hkVector4f &planeOut) const {
  hkSimdFloat32 distance;
  distance = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>();
  switch (m_dimensions) {
  case 2: {
    const HullVertex *last = m_mesh.vertices.first;
    if (!last)
      return distance;
    while (last->m_next)
      last = last->m_next;
    for (const HullVertex *current = m_mesh.vertices.first; current;
         current = current->m_next) {
      hkVector4f edge, plane;
      edge.setSub(current->m_source, last->m_source);
      plane.setCross(m_projectionPlane, edge);
      if (plane.normalizeIfNotZero<3>()) {
        plane.setW(-plane.dot<3>(last->m_source));
        for (int i = 0; i < points.getSize(); ++i) {
          hkSimdFloat32 d = plane.dot4xyz1(points[i]);
          hkVector4fComparison further = distance.less(d);
          distance.setSelect(further, d, distance);
          planeOut.setSelect(further, plane, planeOut);
        }
      }
      last = current;
    }
    break;
  }
  case 3: {
    for (TriangleIterator tri = m_mesh.triangles.first; tri; ++tri) {
      const hkVector4f &a = tri->m_vertices[0]->m_source;
      hkVector4f ab, ac, plane;
      ab.setSub(tri->m_vertices[1]->m_source, a);
      ac.setSub(tri->m_vertices[2]->m_source, a);
      plane.setCross(ab, ac);
      hkVector4f normal = plane;
      plane.setMul(normal, normal.lengthInverse<3>());
      plane.setW(-plane.dot<3>(a));
      for (int i = 0; i < points.getSize(); ++i) {
        hkSimdFloat32 d = plane.dot4xyz1(points[i]);
        hkVector4fComparison further = distance.less(d);
        distance.setSelect(further, d, distance);
        planeOut.setSelect(further, plane, planeOut);
      }
    }
    break;
  }
  }
  return distance;
}
}   // namespace ns_hkgpConvexHullImpl_maxDistance
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
