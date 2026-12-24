// Functions of Havok/common/internal/geometryprocessing/hkGeometryProcessing in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stddef.h>
#include <string.h>
#include <emmintrin.h>
#include <cstdint>
#include <new>
#include "BSTArray.h"

// @f4 0x141804000
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkGeometryProcessing_squaredDistanceFromPointToLine_hkVector4f_hkVector4f_hkVector4f_hkVector4f_float {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo

class hkGeometryProcessing
{
public:
    static hkSimdFloat32 squaredDistanceFromPointToLine(const hkVector4f& point,
                                                       const hkVector4f& start, const hkVector4f& end,
                                                       hkVector4f& displacementOut, float* fractionOut);
};

// src: PC_PDB_2019 0x141804000
hkSimdFloat32 hkGeometryProcessing::squaredDistanceFromPointToLine(const hkVector4f& point,
                                                                  const hkVector4f& start,
                                                                  const hkVector4f& end,
                                                                  hkVector4f& displacementOut,
                                                                  float* fractionOut)
{
    hkVector4f startOffset;
    startOffset.setSub(start, point);
    hkVector4f direction;
    direction.setSub(end, start);
    const hkSimdFloat32 unclampedFraction = -startOffset.dot<3>(direction) / direction.lengthSquared<3>();
    hkSimdFloat32 fraction;
    fraction.setClampedZeroOne(unclampedFraction);

    hkVector4f closestOffset;
    closestOffset.setAddMul(startOffset, direction, fraction);
    displacementOut.setNeg<4>(closestOffset);
    if (fractionOut)
        fraction.store<1>(fractionOut);
    return closestOffset.lengthSquared<3>();
}
}   // namespace ns_hkGeometryProcessing_squaredDistanceFromPointToLine_hkVector4f_hkVector4f_hkVector4f_hkVector4f_float
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141804840
namespace ns_hkGeometryProcessing_checkPointInsideTriangle {
// src: PC_PDB_2019 0x141804840
class hkGeometryProcessing
{
public:
	static bool checkPointInsideTriangle(const hkVector4f& p, const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkSimdFloat32& epsilon);
};

// True when p lies on the inner side of all three edges of triangle abc (within epsilon).
bool hkGeometryProcessing::checkPointInsideTriangle(const hkVector4f& p, const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkSimdFloat32& epsilon)
{
	hkVector4f ac; ac.setSub(c, a);
	hkVector4f ab; ab.setSub(b, a);
	hkVector4f normal; normal.setCross(ab, ac);

	{
		hkVector4f pa; pa.setSub(a, p);
		hkVector4f pb; pb.setSub(b, p);
		hkVector4f n; n.setCross(pa, pb);
		if (n.dot<3>(normal) < epsilon) return false;
	}
	{
		hkVector4f pb; pb.setSub(b, p);
		hkVector4f pc; pc.setSub(c, p);
		hkVector4f n; n.setCross(pb, pc);
		if (n.dot<3>(normal) < epsilon) return false;
	}
	{
		hkVector4f pc; pc.setSub(c, p);
		hkVector4f pa; pa.setSub(a, p);
		hkVector4f n; n.setCross(pc, pa);
		return n.dot<3>(normal) >= epsilon;
	}
}
}   // namespace ns_hkGeometryProcessing_checkPointInsideTriangle

// @f4 0x141804960
namespace ns_hkGeometryProcessing_buildTransposedArray {
class hkFourTransposedPointsf
{
public:
    hkVector4f m_vertices[3];
};

struct hkGeometryProcessing
{
    static void buildTransposedArray(const hkArray<hkVector4f, hkContainerHeapAllocator>& vertices,
                                     hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>& output);
};

// src: PC_PDB_2019 0x141804960
void hkGeometryProcessing::buildTransposedArray(
    const hkArray<hkVector4f, hkContainerHeapAllocator>& vertices,
    hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>& output)
{
    hkVector4f packet[4];
    for (int i = 0; i < 4; ++i)
        memcpy(&packet[i], &hkVector4f::getZero(), sizeof(packet[i]));  // Q14: copy the zero vector with aligned integer stores
    const int packetCount = (vertices.getSize() + 3) >> 2;
    int slot = 0;
    hkFourTransposedPointsf* out = output.expandBy(packetCount);

    const int vertexCount = vertices.getSize();
    for (int i = 0; i < vertexCount; ++i)
    {
        packet[slot++] = vertices[i];
        if (slot == 4)
        {
            slot = 0;  // Q14: reset the slot before advancing the output pointer
            hkFourTransposedPointsf* next = out + 1;  // Q14: keep the advanced output pointer in the packet loop
            const __m128 abXY = _mm_shuffle_ps(packet[0].m_quad, packet[1].m_quad, _MM_SHUFFLE(1, 0, 1, 0));
            const __m128 cdXY = _mm_shuffle_ps(packet[2].m_quad, packet[3].m_quad, _MM_SHUFFLE(1, 0, 1, 0));
            out->m_vertices[0].m_quad = _mm_shuffle_ps(abXY, cdXY, _MM_SHUFFLE(2, 0, 2, 0));
            out->m_vertices[1].m_quad = _mm_shuffle_ps(abXY, cdXY, _MM_SHUFFLE(3, 1, 3, 1));
            const __m128 abZW = _mm_shuffle_ps(packet[0].m_quad, packet[1].m_quad, _MM_SHUFFLE(3, 2, 3, 2));
            const __m128 cdZW = _mm_shuffle_ps(packet[2].m_quad, packet[3].m_quad, _MM_SHUFFLE(3, 2, 3, 2));
            out->m_vertices[2].m_quad = _mm_shuffle_ps(abZW, cdZW, _MM_SHUFFLE(2, 0, 2, 0));
            out = next;  // Q14: preserve the advanced pointer across groups
        }
    }

    if (slot != 0)
    {
        for (ptrdiff_t i = slot; i < 4;)  // Q14: keep the tail index at pointer width
            _mm_store_ps(packet[i++].m_quad.m128_f32, _mm_load_ps(packet[0].m_quad.m128_f32));  // Q14: use aligned float-vector loads and stores

        const __m128 abXY = _mm_shuffle_ps(packet[0].m_quad, packet[1].m_quad, _MM_SHUFFLE(1, 0, 1, 0));
        const __m128 cdXY = _mm_shuffle_ps(packet[2].m_quad, packet[3].m_quad, _MM_SHUFFLE(1, 0, 1, 0));
        out->m_vertices[0].m_quad = _mm_shuffle_ps(abXY, cdXY, _MM_SHUFFLE(2, 0, 2, 0));
        out->m_vertices[1].m_quad = _mm_shuffle_ps(abXY, cdXY, _MM_SHUFFLE(3, 1, 3, 1));
        const __m128 abZW = _mm_shuffle_ps(packet[0].m_quad, packet[1].m_quad, _MM_SHUFFLE(3, 2, 3, 2));
        const __m128 cdZW = _mm_shuffle_ps(packet[2].m_quad, packet[3].m_quad, _MM_SHUFFLE(3, 2, 3, 2));
        out->m_vertices[2].m_quad = _mm_shuffle_ps(abZW, cdZW, _MM_SHUFFLE(2, 0, 2, 0));
    }
}
}   // namespace ns_hkGeometryProcessing_buildTransposedArray

// @f4 0x141804cf0
namespace ns_hkGeometryProcessing_generateRandomDistribution {
struct hkGeometry;
class hkVector4f;
struct hkContainerHeapAllocator;

template <class T, class A>
class hkArray;

class hkGeometryProcessing
{
public:
    template <class T, class F>
    struct IFunction;

    static bool generateUniformDistribution(const hkGeometry& geometry, int detail,
                                            hkArray<hkVector4f, hkContainerHeapAllocator>& points,
                                            int seed, int flags,
                                            const IFunction<hkVector4f, float>* function);
};

bool hkGeometryProcessing_generateRandomDistribution(const hkGeometry& geometry, int detail,
                   hkArray<hkVector4f, hkContainerHeapAllocator>& points, int seed)
{
    return hkGeometryProcessing::generateUniformDistribution(geometry, detail, points, seed, 0, nullptr);
}
}   // namespace ns_hkGeometryProcessing_generateRandomDistribution

// @f4 0x141805a80
namespace ns_hkGeometryProcessing_normalizeAspectRatio {
class hkGeometryProcessing
{
public:
    static void normalizeAspectRatio(hkAabb& aabb);
};

extern const __m128 g_vectorfConstants_18_m128_f32_0;

// src: PC_PDB_2019 0x141805a80
void hkGeometryProcessing::normalizeAspectRatio(hkAabb& aabb)
{
    const hkSimdFloat32 half = hkSimdFloat32::convert(g_vectorfConstants_18_m128_f32_0);
    hkVector4f center;
    center.setAdd(aabb.m_min, aabb.m_max);
    center.mul(half);

    hkVector4f halfExtents;
    halfExtents.setSub(aabb.m_max, aabb.m_min);
    halfExtents.mul(half);
    halfExtents.setAbs(halfExtents);

    hkVector4f cubeExtent;
    cubeExtent.setAll(halfExtents.horizontalMax<3>());
    cubeExtent.zeroComponent<3>();
    aabb.m_min.setSub(center, cubeExtent);
    aabb.m_max.setAdd(center, cubeExtent);
}
}   // namespace ns_hkGeometryProcessing_normalizeAspectRatio

// @f4 0x141805ae0
namespace ns_hkGeometryProcessing_sampleAabb {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


struct hkVector4f
{
    __m128 value;
};

struct hkAabb
{
    hkVector4f min;
    hkVector4f max;
};

hkVector4f hkGeometryProcessing_sampleAabb(const hkAabb& aabb, const hkVector4f& weights)
{
    hkVector4f result;
    result.value = _mm_add_ps(
        _mm_mul_ps(
            _mm_sub_ps(aabb.max.value, aabb.min.value),
            weights.value),
        aabb.min.value);
    return result;
}
}   // namespace ns_hkGeometryProcessing_sampleAabb

// @f4 0x141805b00
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_DP1")
#pragma push_macro("hkSse_DP2")
#pragma push_macro("hkSse_DP3")
#pragma push_macro("hkSse_cosCoeff0")
#pragma push_macro("hkSse_cosCoeff1")
#pragma push_macro("hkSse_cosCoeff2")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#pragma push_macro("hkSse_fourOverPi")
#pragma push_macro("hkSse_intOne")
#pragma push_macro("hkSse_signMask")
#pragma push_macro("hkSse_sinCoeff0")
#pragma push_macro("hkSse_sinCoeff1")
#pragma push_macro("hkSse_sinCoeff2")
namespace ns_hkGeometryProcessing_octahedronToNormal {
// Bind the shared inline math to this unit's constant tables.
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_sinCoeff0 hkMath_hkSse_sinCoeff0
#define hkSse_sinCoeff1 hkMath_hkSse_sinCoeff1
#define hkSse_sinCoeff2 hkMath_hkSse_sinCoeff2
#define hkSse_cosCoeff0 hkMath_hkSse_cosCoeff0
#define hkSse_cosCoeff1 hkMath_hkSse_cosCoeff1
#define hkSse_cosCoeff2 hkMath_hkSse_cosCoeff2
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_fourOverPi hkMath_hkSse_fourOverPi
#define hkSse_DP1 hkMath_hkSse_DP1
#define hkSse_DP2 hkMath_hkSse_DP2
#define hkSse_DP3 hkMath_hkSse_DP3
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_intOne hkMath_hkSse_intOne

class hkGeometryProcessing {
public:
    static void octahedronToNormal(const hkVector4f& octahedron, hkVector4f& normal);
};

// src: PC_PDB_2019 0x141805b00
void hkGeometryProcessing::octahedronToNormal(const hkVector4f& octahedron, hkVector4f& normal)
{
    const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    const hkSimdFloat32 minusOne = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>();
    const hkSimdFloat32 two = hkSimdFloat32::getConstant<HK_QUADREAL_2>();
    const hkSimdFloat32 three = hkSimdFloat32::getConstant<HK_QUADREAL_3>();
    const hkSimdFloat32 piOverTwo = hkSimdFloat32::getConstant<HK_QUADREAL_PI_HALF>();
    const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();

    const hkSimdFloat32 x = octahedron.getComponent<0>() * two - one;
    const hkSimdFloat32 y = octahedron.getComponent<1>() * two - one;
    const hkSimdFloat32 sum = y + x;
    const hkSimdFloat32 difference = y - x;
    hkSimdFloat32 radius, elevationSign, sector;

    // The inner diamond and the folded corners represent opposite hemispheres.
    if (y.isGreaterEqualZero()) {
        if (x.isGreaterEqualZero()) {
            const hkVector4fComparison upper = sum.lessEqual(one);
            radius.setSelect(upper, sum, two - sum);
            elevationSign.setSelect(upper, one, minusOne);
            sector.setSelect(upper, y, one - x);
            sector.div(radius);
        } else {
            const hkVector4fComparison upper = difference.lessEqual(one);
            radius.setSelect(upper, difference, two - difference);
            elevationSign.setSelect(upper, one, minusOne);
            sector.setSelect(upper, x, one - y);
            sector.div(radius);
            sector.setSelect(upper, one - sector, sector + one);
        }
    } else {
        if (x.isLessZero()) {
            const hkVector4fComparison upper = sum.greaterEqual(minusOne);
            radius.setSelect(upper, -sum, sum + two);
            elevationSign.setSelect(upper, one, minusOne);
            sector.setSelect(upper, y, x + one);
            sector.div(radius);
            sector.setSelect(upper, two - sector, sector + two);
        } else {
            const hkVector4fComparison upper = difference.greaterEqual(minusOne);
            radius.setSelect(upper, -difference, difference + two);
            elevationSign.setSelect(upper, one, minusOne);
            sector.setSelect(upper, x, y + one);
            sector.div(radius);
            sector.add(three);
        }
    }

    // At a pole the azimuth is undefined; use zero before evaluating sine and cosine.
    sector.mul(piOverTwo);
    sector.zeroIfTrue(radius.equalZero());
    const hkSimdFloat32 radiusSquared = radius * radius;
    const hkSimdFloat32 horizontal = radius * (two - radiusSquared).sqrt();
    hkSimdFloat32 sine, cosine;
    hkVector4Util::sinCos(sector, sine, cosine);
    normal.set(cosine * horizontal, sine * horizontal, (one - radiusSquared) * elevationSign, zero);
}
}   // namespace ns_hkGeometryProcessing_octahedronToNormal
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_DP1")
#pragma pop_macro("hkSse_DP2")
#pragma pop_macro("hkSse_DP3")
#pragma pop_macro("hkSse_cosCoeff0")
#pragma pop_macro("hkSse_cosCoeff1")
#pragma pop_macro("hkSse_cosCoeff2")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
#pragma pop_macro("hkSse_fourOverPi")
#pragma pop_macro("hkSse_intOne")
#pragma pop_macro("hkSse_signMask")
#pragma pop_macro("hkSse_sinCoeff0")
#pragma pop_macro("hkSse_sinCoeff1")
#pragma pop_macro("hkSse_sinCoeff2")

// @f4 0x141805f50
namespace ns_hkGeometryProcessing_normalToOctahedron {
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h (normalToOctahedron declaration)
struct hkGeometryProcessing
{
    static void normalToOctahedron(const hkVector4f& normal, hkVector4f& uv);
};

// src: PC_PDB_2019 0x141805f50
void hkGeometryProcessing::normalToOctahedron(const hkVector4f& normal, hkVector4f& uv)
{
    const hkSimdReal two = hkSimdReal::getConstant<HK_QUADREAL_2>();
    const hkSimdReal minusOne = hkSimdReal::getConstant<HK_QUADREAL_MINUS1>();
    const hkSimdReal angle = hkVector4Util::atan2(normal.getComponent<1>(), normal.getComponent<0>()) * two / hkSimdReal::getConstant<HK_QUADREAL_PI>();
    const hkSimdReal one = hkSimdReal::getConstant<HK_QUADREAL_1>();
    hkSimdReal zero;
    zero.setZero();

    hkSimdReal u;
    hkSimdReal v;
    if (normal.getComponent<2>().isLessZero())
    {
        const hkSimdReal sq = (one + normal.getComponent<2>()).sqrt();
        if (!angle.isLessZero())
        {
            u.setSelect(angle.lessEqual(one), one - angle * sq, (two - angle) * sq - one);
            v.setSelect(angle.lessEqual(one), two - sq - u, two - sq + u);
        }
        else
        {
            u.setSelect(minusOne.lessEqual(angle), one + angle * sq, (angle + two) * sq - one);
            v.setSelect(minusOne.lessEqual(angle), sq - two + u, sq - two - u);
        }
    }
    else
    {
        const hkSimdReal sq = (one - normal.getComponent<2>()).sqrt();
        if (!angle.isLessZero())
        {
            v.setSelect(angle.less(one), angle * sq, (two - angle) * sq);
            u.setSelect(angle.less(one), sq - v, v - sq);
        }
        else
        {
            v.setSelect(minusOne.less(angle), angle * sq, (angle + two) * -sq);
            u.setSelect(minusOne.less(angle), v + sq, -(v + sq));
        }
    }

    uv.set(u + one, v + one, zero, zero);
    uv.mul(hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
}
}   // namespace ns_hkGeometryProcessing_normalToOctahedron

// @f4 0x14180e090
namespace ns_hkGeometryProcessing_HashTable_clear_hkGeometryProcessing {
class MemoryAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct ItemList {
    void* data;
    uint32_t size;
    uint32_t capacity;
};

struct ListArray {
    ItemList* data;
    uint32_t size;
    uint32_t unk0c;
    uint32_t unk10;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator* Allocator()
{
    return reinterpret_cast<MemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkGeometryProcessing_HashTable_clear_hkGeometryProcessing(ListArray* array)
{
    ItemList* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator()->unk20(entry.data, (capacity & 0x3fffffff) * 12);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t* sizeSlot = &array->size;
    *sizeSlot = 0;
    array->unk10 = 0;
}
}   // namespace ns_hkGeometryProcessing_HashTable_clear_hkGeometryProcessing

// @f4 0x14180e130
namespace ns_hkGeometryProcessing_PoolAllocator_clear_hkGeometryProcessing {
// src: PC_PDB_2019 0x14180e130
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct PoolBlock
{
	char m_data[0xe08];
	PoolBlock* m_pPrev;
	PoolBlock* m_pNext;
	char m_tail[8];
};

class PoolD
{
public:
	PoolBlock* m_pFreeList;

	~PoolD();
};

// src: PC_PDB_2019 0x14180e130
PoolD::~PoolD()
{
	while (m_pFreeList)
	{
		PoolBlock* p = m_pFreeList;
		if (p->m_pPrev)
			p->m_pPrev->m_pNext = p->m_pNext;
		else
			m_pFreeList = p->m_pNext;
		if (p->m_pNext)
			p->m_pNext->m_pPrev = p->m_pPrev;
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(p, sizeof(PoolBlock));
	}
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_clear_hkGeometryProcessing

// @f4 0x14180e1a0
namespace ns_hkGeometryProcessing_PoolAllocator_clear_hkGeometryProcessing_2 {
// src: PC_PDB_2019 0x14180e1a0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct PoolBlock
{
	char m_data[0x608];
	PoolBlock* m_pPrev;
	PoolBlock* m_pNext;
	char m_tail[8];
};

class Pool
{
public:
	PoolBlock* m_pFreeList;

	void clear();
};

// src: PC_PDB_2019 0x14180e1a0
void Pool::clear()
{
	while (m_pFreeList)
	{
		PoolBlock* p = m_pFreeList;
		if (p->m_pPrev)
			p->m_pPrev->m_pNext = p->m_pNext;
		else
			m_pFreeList = p->m_pNext;
		if (p->m_pNext)
			p->m_pNext->m_pPrev = p->m_pPrev;
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(p, sizeof(PoolBlock));
	}
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_clear_hkGeometryProcessing_2

// @f4 0x14180e250
namespace ns_hkArrayBase_hkgpIndexedMesh_SetInfos_clear {
// src: PC_PDB_2019 0x14180e250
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

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct CellLike
{
	hkArray<int, hkContainerHeapAllocator> m_items;
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x14180e250
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<CellLike>;
}   // namespace ns_hkArrayBase_hkgpIndexedMesh_SetInfos_clear

// @f4 0x14180e2f0
namespace ns_hkArrayBase_clear_hkGeometryProcessing {
// src: PC_PDB_2019 0x14180e2f0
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

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Edge
{
	char m_pad[16];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x14180e2f0
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<hkArray<Edge, hkContainerHeapAllocator> >;
}   // namespace ns_hkArrayBase_clear_hkGeometryProcessing

// @f4 0x14180e390
namespace ns_hkArrayBase_clear_hkGeometryProcessing_2 {
// src: PC_PDB_2019 0x14180e390
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct HashedEdgeValue
{
	char m_pad[12];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x14180e390
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<hkArray<HashedEdgeValue, hkContainerHeapAllocator> >;
}   // namespace ns_hkArrayBase_clear_hkGeometryProcessing_2

// @f4 0x14180e430
namespace ns_hkSortedTree_clear_hkGeometryProcessing {
namespace hkGeometryProcessingInternals
{
struct ClusterQueueNode
{
    ClusterQueueNode() : clusterIndex(0), cost(0.0f) {}
    int clusterIndex;
    float cost;
};
}

struct hkSortedTreeBase
{
    struct CompareValues {};
    struct Prng
    {
        void reset()
        {
            x = 123456789;
            y = 234567891;
            z = 345678912;
            w = 456789123;
            carry = 0;
        }
        unsigned int x, y, z, w, carry;
    };
};

template <class Value, class Compare, class Index, int BlockSize>
struct hkSortedTree : hkSortedTreeBase
{
    struct Node
    {
        Value value;
        Index parent;
        Index children[2];
    };
    void clear(int numNodes);
    void preAllocateNodes(int numNodes);
    hkArray<Node, hkContainerHeapAllocator> m_nodes;
    int m_size;
    Index m_root;
    Index m_free;
    Prng m_prng;
};

// src: PC_PDB_2019 0x14180e430
template <>
void hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode,
    hkSortedTreeBase::CompareValues, int, 16>::clear(int numNodes)
{
    m_root = 0;
    m_free = 0;
    m_size = 0;
    m_prng.reset();
    m_nodes.clearAndDeallocate();
    m_nodes.expandOne();
    preAllocateNodes(numNodes);
}
}   // namespace ns_hkSortedTree_clear_hkGeometryProcessing

// @f4 0x14180e4f0
namespace ns_hkArray_clearAndDeallocate_hkGeometryProcessing {
// src: PC_PDB_2019 0x140060630 (twin 0x14180e4f0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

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
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkGeometryProcessing

// @f4 0x14180e550
namespace ns_hkArray_clearAndDeallocate_hkGeometryProcessing_2 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14180e550)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[3];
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
}   // namespace ns_hkArray_clearAndDeallocate_hkGeometryProcessing_2

// @f4 0x14180e5b0
namespace ns_hkArray_clearAndDeallocate_hkGeometryProcessing_3 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14180e5b0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[5];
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
}   // namespace ns_hkArray_clearAndDeallocate_hkGeometryProcessing_3

// @f4 0x14180e610
namespace ns_hkArray_clearAndDeallocate_hkGeometryProcessing_4 {
// src: PC_PDB_2019 0x141572400 (twin 0x14180e610)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;


    ~InnerArr() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray {
    InnerArr* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray();
};

hkArray::~hkArray() {
    InnerArr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkGeometryProcessing_4

// @f4 0x14180e6d0
namespace ns_hkArray_clearAndDeallocate_hkGeometryProcessing_5 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator* Allocator()
{
    return reinterpret_cast<MemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_clearAndDeallocate_hkGeometryProcessing(ListArray* array)
{
    ItemList* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkGeometryProcessing_5

// @f4 0x14180e790
namespace ns_hkArray_clearAndDeallocate_hkGeometryProcessing_6 {
// src: PC_PDB_2019 0x1415d7ad0 (twin 0x14180e790)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~InnerArr() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 12);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray {
    InnerArr* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray();
};

hkArray::~hkArray() {
    InnerArr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkGeometryProcessing_6

// @f4 0x14180e850
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_collectLeaves {
struct TreeNode_80e850 {
    char pad[0x20];
    hkUint32 m_parent;
    hkUint32 m_left;
    hkUint32 m_right;
    hkUint32 m_pad2c;
};

struct Tree {
    TreeNode_80e850* m_nodes;

    hkUint32 nextNode(hkUint32 root, hkUint32 cur) const {
        if (!cur) return 0;
        if (m_nodes[cur].m_left != 0) {
            return m_nodes[cur].m_left;
        }
        hkUint32 p = m_nodes[cur].m_parent;
        hkUint32 c = cur;
        while (p != root && m_nodes[p].m_right == c) {
            c = p;
            p = m_nodes[p].m_parent;
        }
        hkUint32 next = p ? m_nodes[p].m_right : c;
        if (p == root && next == c) {
            return 0;
        }
        return next;
    }

    void hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_collectLeaves(hkUint32 root, hkArray<hkUint32>& out) const;
};

void Tree::hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_collectLeaves(hkUint32 root, hkArray<hkUint32>& out) const {
    if (!root) {
        return;
    }
    if (m_nodes[root].m_left != 0) {
        hkUint32 cur = m_nodes[root].m_left;
        while (cur) {
            if (m_nodes[cur].m_left == 0) {
                out.pushBack(cur);
            }
            cur = nextNode(root, cur);
        }
    } else {
        out.pushBack(root);
    }
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_collectLeaves

// @f4 0x14180e9e0
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_countLeaves {
namespace hkcdDynamicTree {
struct Node {
    float m_aabb[8];            // bounds
    unsigned int m_parent;
    unsigned int m_children0;
    unsigned int m_children1;
    unsigned int m_data;
};
struct DynamicStorage32 {
    Node* m_nodes;
    unsigned int m_pad[4];
};
template <typename S> struct Tree : S {
    unsigned int m_numLeaves;
    unsigned int m_path;
    unsigned int m_root;
    int countLeaves(unsigned int node) const;
};


// Next node in a depth-first walk below root; 0 when the walk is finished.
static inline unsigned int nextLeafStep(const Node* nodes, unsigned int root, unsigned int cur)
{
    unsigned int p = nodes[cur].m_parent;
    unsigned int prev = cur;
    while (p != root && nodes[p].m_children1 == prev) {
        prev = p;
        p = nodes[p].m_parent;
    }
    unsigned int sib = p ? nodes[p].m_children1 : prev;
    if (p == root && sib == prev) return 0;
    return sib;
}

// src: PC_PDB_2019 0x14180e9e0
template <>
int Tree<DynamicStorage32>::countLeaves(unsigned int node) const
{
    int count = 0;
    if (node != 0) {
        const Node* nodes = m_nodes;
        unsigned int cur = nodes[node].m_children0;
        if (cur != 0) {
            do {
                unsigned int child = nodes[cur].m_children0;
                count += (child == 0);
                cur = child ? child : nextLeafStep(nodes, node, cur);
            } while (cur != 0);
        } else {
            return 1;
        }
    }
    return count;
}
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_countLeaves

// @f4 0x14180eaf0
namespace ns_hkGeometryProcessing_ConstFunction_evaluate {
struct Record
{
    unsigned __int64 unk00;
    float value;
};
float hkGeometryProcessing_ConstFunction_evaluate(const Record* record)
{
    return record->value;
}
}   // namespace ns_hkGeometryProcessing_ConstFunction_evaluate

// @f4 0x14180eb00
namespace ns_hkcdTreeQueries_unaryStackless_evaluate_hkGeometryProcessing {
// Real name (PC_PDB_2019): hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unaryStackless<0,hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy> >::evaluate
// Original source file: Havok/Common/Internal/GeometryProcessing/hkGeometryProcessing.cpp
// src: PC_PDB_2019 0x14180eb00

namespace hkcdTreeQueriesStacks
{
    struct Dynamic {};
}

namespace hkcdDynamicTree
{
    struct DynamicStoragePtr {};

    template <class TStorage>
    struct Tree
    {
    public:
        struct NodeContext {};
    };
}

namespace hkGeometryProcessingInternals
{
    struct NearestFeaturePolicy {};
}

template <class TStacks, int a, int b>
class hkcdTreeQueries
{
public:
    template <class TPolicy> struct BaseWrapper {};
    template <class TPolicy> struct ClosestFromPointWrapper : public BaseWrapper<TPolicy> {};

    template <int N, class TTree, class TWrapper>
    class unaryStackless
    {
    public:
        static void evaluate(TTree const&, typename TTree::NodeContext const&, TWrapper&);
    };
};

template <class TStacks, int a, int b>
template <int N, class TTree, class TWrapper>
void hkcdTreeQueries<TStacks, a, b>::unaryStackless<N, TTree, TWrapper>::evaluate(TTree const&, typename TTree::NodeContext const&, TWrapper&)
{
}

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unaryStackless<0,
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>
>::evaluate(
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> const&,
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext const&,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>&);
}   // namespace ns_hkcdTreeQueries_unaryStackless_evaluate_hkGeometryProcessing

// @f4 0x14180eb10
namespace ns_hkcdTreeQueries_unaryStackless_evaluate_hkGeometryProcessing_2 {
void hkcdTreeQueries_unaryStackless_evaluate()
{
}
}   // namespace ns_hkcdTreeQueries_unaryStackless_evaluate_hkGeometryProcessing_2

// @f4 0x14180eb20
namespace ns_hkArray_expandBy_hkGeometryProcessing {
// src: PC_PDB_2019 0x14180eb20
// Grows the node array of a sorted tree by n nodes: it makes room for them,
// gives every new node an empty sort key and returns the first new node.
//
// Havok stand-in declarations (Havok/Common/Base/Container/Array/hkArray.h and
// Havok/Common/Internal/GeometryProcessing/hkGeometryProcessing.cpp).


struct hkResult
{
	int m_enum;
	hkResult( int e ) : m_enum( e ) {}
};

class hkMemoryAllocator
{
public:
	virtual void* blockAlloc( int numBytes );
	virtual void  blockFree( void* p, int numBytes );
	virtual void* bufAlloc( int numBytes );
	virtual void  bufFree( void* p, int numBytes );
	virtual void* blockRealloc( void* p, int oldNumBytes, int& newNumBytes );
	virtual int   getAllocatedSize( const void* p );
};

// The array utilities work on the raw storage of any hkArray.
struct hkArrayUtil
{
	static hkResult _reserve( hkMemoryAllocator& alloc, void* array, int numElements, int sizeElem );
};

// The allocator the container heap allocator hands out.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& getInstance() { return hkContainerHeapAllocator_s_alloc; }
};

namespace hkGeometryProcessingInternals
{
#pragma pack(push, 4)
	// Sort key of a queued cluster: the sort value and the cluster index.
	struct ClusterQueueNode
	{
		union
		{
			struct Key
			{
				float m_value;      // 0x00
				int   m_index;      // 0x04
			} m_key;
			unsigned long long m_bits;   // the key as one value
		};
	};
#pragma pack(pop)
}

struct hkSortedTreeBase
{
	// Orders two queue nodes: the larger value comes first.
	struct CompareValues
	{
	};
};

template <typename VALUE, typename COMPARE, typename KEY, int N>
struct hkSortedTree
{
	struct Node
	{
		VALUE m_value;         // 0x00
		int   m_children[2];   // 0x08
		int   m_parent;        // 0x10

		Node() : m_value() {}
	};
};

template <typename T>
struct hkArrayBase
{
	T*  m_data;              // 0x00
	int m_size;              // 0x08
	int m_capacityAndFlags;  // 0x0c

	static const int CAPACITY_MASK = 0x3fffffff;
};

template <typename T, typename ALLOCATOR>
struct hkArray : public hkArrayBase<T>
{
	T* expandBy( int n );
};

typedef hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode,
                     hkSortedTreeBase::CompareValues, int, 16>::Node ClusterQueueTreeNode;

template <typename T, typename ALLOCATOR>
T* hkArray<T, ALLOCATOR>::expandBy( int n )
{
	const int size = this->m_size;
	if ( ( this->m_capacityAndFlags & CAPACITY_MASK ) < size + n )
	{
		// At least double, so that repeated growth stays linear.
		const int newCapacity = ( this->m_capacityAndFlags & CAPACITY_MASK ) * 2;
		const int newSize = size + n < newCapacity ? newCapacity : size + n;
		hkArrayUtil::_reserve( ALLOCATOR::getInstance(), this, newSize, (int)sizeof(T) );
	}

	T* p = &this->m_data[this->m_size];
	for ( long long i = 0; i < n; ++i )
	{
		if ( p )
		{
			p->m_value.m_bits = 0;
		}
		++p;
	}
	this->m_size += n;
	return &this->m_data[size];
}

template struct hkArray<ClusterQueueTreeNode, hkContainerHeapAllocator>;
}   // namespace ns_hkArray_expandBy_hkGeometryProcessing

// @f4 0x14180ebc0
namespace ns_hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_expandBy {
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
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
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
    void clearAndDeallocate();
    T* expandBy(int n);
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
class hkGeometry { public: struct Triangle { int m_a, m_b, m_c, m_material; }; };

// src: PC_PDB_2019 0x14180ebc0
template <>
hkGeometry::Triangle* hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::expandBy(int n) {
    int oldsize = this->m_size;
    reserve(oldsize + n);
    this->m_size += n;
    return this->m_data + oldsize;
}
}   // namespace ns_hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_expandBy

// @f4 0x14180ec30
namespace ns_hkArray_expandOne_hkGeometryProcessing {
struct QwordArray {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* lockBase, QwordArray* array, uint32_t itemSize);

uint64_t* hkArray_expandOne_hkGeometryProcessing(QwordArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(reinterpret_cast<uint32_t*>(hkContainerHeapAllocator_s_alloc), array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkArray_expandOne_hkGeometryProcessing

// @f4 0x14180ec80
namespace ns_hkArray_expandOne_hkGeometryProcessing_2 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometryProcessingInternals
{
    // An edge hash entry; all fields start invalid (-1).
    struct HashedEdgeValue
    {
        HashedEdgeValue() : m_a(-1), m_b(-1), m_value(-1) {}

        int m_a;
        int m_b;
        int m_value;
    };
}

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x14180ec80
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }
};

template hkGeometryProcessingInternals::HashedEdgeValue& hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>::expandOne();
}   // namespace ns_hkArray_expandOne_hkGeometryProcessing_2

// @f4 0x14180ecf0
namespace ns_hkArray_expandOne_hkGeometryProcessing_3 {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometryProcessingInternals
{
    // A cluster-merge candidate (8 bytes, zeroed on construction).
    struct ClusterQueueNode
    {
        ClusterQueueNode() : m_cost(0), m_index(0) {}

        int m_cost;
        int m_index;
    };
}

struct hkSortedTreeBase
{
    struct CompareValues;
};

template<typename T, typename COMP, typename INDEX, int GROWTH>
struct hkSortedTree
{
    struct Node
    {
        T     m_value;
        INDEX m_children[2];
        INDEX m_parent;
    };
};

typedef hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node ClusterTreeNode;
struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x14180ecf0
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }
};

template ClusterTreeNode& hkArray<ClusterTreeNode, hkContainerHeapAllocator>::expandOne();
}   // namespace ns_hkArray_expandOne_hkGeometryProcessing_3

// @f4 0x14180ee20
namespace ns_hkGeometryProcessing_HashTable_find_int_hkGeometryProcessingInternals_HashedEdgeValue {
struct hkContainerHeapAllocator {};

template <class T, class A>
class hkArray
{
public:
    int indexOf(const T& t) const
    {
        for (int i = 0; i < m_size; ++i)
        {
            if (t == m_data[i])
                return i;
        }
        return -1;
    }

    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometryProcessingInternals {
struct HashedEdgeValue
{
    bool operator==(const HashedEdgeValue& o) const { return m_a == o.m_a && m_b == o.m_b; }
    int m_a;
    int m_b;
    int m_c;
};
}

namespace hkGeometryProcessing {
template <class T, class A>
class HashTable
{
public:
    T* find(int hash, const T& value);

    hkArray<hkArray<T, A>, A> m_buckets;
    int m_numItems;
};

// src: PC_PDB_2019 0x14180ee20
template <class T, class A>
T* HashTable<T, A>::find(int hash, const T& value)
{
    hkArray<T, A>& bucket = m_buckets[(unsigned)hash % (unsigned)m_buckets.m_size];
    int index = bucket.indexOf(value);
    if (index == -1)
        return 0;
    return &bucket[index];
}

template class HashTable<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>;
}
}   // namespace ns_hkGeometryProcessing_HashTable_find_int_hkGeometryProcessingInternals_HashedEdgeValue

// @f4 0x14180ef10
namespace ns_hkgpAbstractMesh_getEdgeIterator_hkGeometryProcessing {
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h and hkgpAbstractMesh.inl (EdgeIterator, getEdgeIterator), Topology/hkgpTopology.h, IndexedMesh/hkgpIndexedMesh.h (hkgpIndexedMeshDefinitions)

class hkgpTopology
{
public:
    static __forceinline hkUlong uid2ulong(void* t, hkUint32 i) { return (*(const hkUlong*)&t) + (hkUlong)i; }
    template <typename T>
    static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i)
    {
        i = (hkUint32)(uid & 3);
        uid = hkClearBits(uid, 3);
        t = *(T**)&uid;
    }

    typedef hkUlong Uid;

    static __forceinline Uid packUid(void* t, hkUint32 i) { return uid2ulong(t, i); }
    template <typename T>
    static __forceinline void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

    protected:
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        static __forceinline unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }

    public:
        __forceinline Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        __forceinline EDGE next() const { return (EDGE(m_triangle, ip1mod3(m_index))); }
        __forceinline EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline int index() const { return ((int)m_index); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }
        __forceinline bool isNaked() const { return (!link().isValid()); }
        __forceinline bool isMaster() const { return (tVertex::isOrdered(start(), end()) || isNaked()); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

struct hkGeometryProcessing
{
    template <typename T, const int PoolSize, typename ItemAlloc = hkContainerHeapAllocator>
    struct PoolAllocator
    {
        struct Pool;

    private:
        Pool* m_firstPool;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkgpTopology::Uid Uid;

    template <typename T, typename BASE, typename ListAlloc = hkGeometryProcessing::PoolAllocator<T, 32> >
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };

        __forceinline T* getFirst() const { return (m_used); }

    private:
        ListAlloc m_allocator;
        T* m_used;
        int m_numUsed;
        hkUint32 m_uid;
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
        static __forceinline bool isOrdered(const VERTEX* a, const VERTEX* b)
        {
            const int c((*a).compare(*b));
            if (c < 0) return (true);
            if (c > 0) return (false);
            return (true);
        }
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

        __forceinline VERTEX vertex(int i) const { return (m_vertices[i]); }
        __forceinline VERTEX& vertex(int i) { return (m_vertices[i]); }
        __forceinline Uid link(int i) const { return (m_links[i]); }
        __forceinline Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename MeshAlloc = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef TRIANGLE Triangle;
    typedef VERTEX Vertex;
    typedef EDGE Edge;

    typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, MeshAlloc> VertexPoolAllocator;
    typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, MeshAlloc> TrianglePoolAllocator;

    typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
    typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase, TrianglePoolAllocator> TriangleList;

    /// Edge iterator
    /// \note Only iterate over master edges
    struct EdgeIterator
    {
    private:
        friend class hkgpAbstractMesh;
        EdgeIterator() {}
        EdgeIterator(Edge first) : m_edge(first) { if (m_edge.isValid() && !m_edge.isMaster()) next(); }
        Edge m_edge;

    private:
        void next();
    };

    EdgeIterator getEdgeIterator() const;

    VertexList m_vertices;
    TriangleList m_triangles;
};

struct hkgpIndexedMeshDefinitions
{
    struct VertexBase
    {
    };
    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBase>
    {
        __forceinline int compare(const Vertex& other) const { return m_index < other.m_index ? -1 : (m_index > other.m_index ? +1 : 0); }
        hkUlong m_index;
        hkInt32 m_lidx;
        hkInt32 m_numRefs;
    };

    struct BaseTriangle
    {
    };
    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex*>
    {
        hkUlong m_index;
        hkInt32 m_set;
        hkInt32 m_material;
        hkInt32 m_flags;
        hkInt32 m_lidx;
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle>
    {
        Edge() : hkgpTopology::Edge<Edge, Vertex, Triangle>() {}
        Edge(Triangle* t, unsigned e) : hkgpTopology::Edge<Edge, Vertex, Triangle>(t, e) {}
        Edge(hkgpTopology::Uid id) : hkgpTopology::Edge<Edge, Vertex, Triangle>(id) {}
    };
};

typedef hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle> IndexedMeshBase;

template <>
IndexedMeshBase::EdgeIterator IndexedMeshBase::getEdgeIterator() const
{
    return (EdgeIterator(Edge(m_triangles.getFirst(), 0)));
}
}   // namespace ns_hkgpAbstractMesh_getEdgeIterator_hkGeometryProcessing

// @f4 0x14180f7b0
namespace ns_hkGeometryProcessing_HashTable_insert_hkGeometryProcessingInternals_HashedEdgeValue {
// src: PC_PDB_2019 0x14180f7b0
// Havok/Common/Internal/GeometryProcessing/hkGeometryProcessing.cpp

class hkMemoryAllocator {};
extern "C" { extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc; }

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int size);
};

struct hkContainerHeapAllocator {};

namespace hkGeometryProcessingInternals {
struct HashedEdgeValue { int m_a; int m_b; int m_c; };
}

namespace hkGeometryProcessing {

template <typename T, typename A>
struct hkArray { void* m_data; int m_size; int m_capacityAndFlags; };

template <typename T, typename A>
class HashTable {
public:
    hkArray<T, A> m_buckets;
    int m_numItems;
    T* insert(T const& value);
};

template <typename T, typename A>
T* HashTable<T, A>::insert(T const& value)
{
    unsigned int hash = ((unsigned int)value.m_b * 0x1b96a1u) ^ ((unsigned int)value.m_a * 0x6753du);
    ++this->m_numItems;
    hash &= 0x7fffffffu;
    int idx = (int)(hash % (unsigned int)this->m_buckets.m_size);
    hkArray<T, A>* bucket = &((hkArray<T, A>*)this->m_buckets.m_data)[idx];

    if (bucket->m_size == (bucket->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, bucket, sizeof(T));

    T* data = (T*)bucket->m_data;
    T* p = &data[bucket->m_size];
    if (p) { p->m_a = -1; p->m_b = -1; p->m_c = -1; }
    T* result = &((T*)bucket->m_data)[bucket->m_size];
    ++bucket->m_size;
    result->m_a = value.m_a;
    result->m_b = value.m_b;
    result->m_c = value.m_c;
    return &((T*)bucket->m_data)[bucket->m_size - 1];
}

template hkGeometryProcessingInternals::HashedEdgeValue*
HashTable<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>::insert(
    hkGeometryProcessingInternals::HashedEdgeValue const&);

}
}   // namespace ns_hkGeometryProcessing_HashTable_insert_hkGeometryProcessingInternals_HashedEdgeValue

// @f4 0x14180f880
namespace ns_hkGeometryProcessing_HashTable_insert_int_hkGeometryProcessingInternals_HashedEdgeValue {
struct QwordArray;

struct Object {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Bucket {
    Object* items;
    int32_t size;
    uint32_t sizeAndFlags;
};

struct Map {
    Bucket* buckets;
    uint32_t bucketCount;
    uint32_t unk08;
    uint32_t count;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, QwordArray*, uint32_t);

Object* hkGeometryProcessing_HashTable_insert_int_hkGeometryProcessingInternals_HashedEdgeValue(Map* map, uint32_t key, const Object* entry)
{
    ++map->count;
    uint32_t index = key % map->bucketCount;
    Bucket* bucket = &map->buckets[(int32_t)index];

    if (bucket->size == (int32_t)(bucket->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(reinterpret_cast<uint8_t*>(hkContainerHeapAllocator_s_alloc), reinterpret_cast<QwordArray*>(bucket), 0xc);

    Object* slot = &bucket->items[bucket->size];
    if (slot != 0)
    {
        slot->unk00 = 0xffffffff;
        slot->unk04 = 0xffffffff;
        slot->unk08 = 0xffffffff;
    }

    int32_t newIndex = bucket->size;
    Object* dest = &bucket->items[newIndex];
    bucket->size = newIndex + 1;

    dest->unk00 = entry->unk00;
    dest->unk04 = entry->unk04;
    dest->unk08 = entry->unk08;

    return &bucket->items[bucket->size - 1];
}
}   // namespace ns_hkGeometryProcessing_HashTable_insert_int_hkGeometryProcessingInternals_HashedEdgeValue

// @f4 0x14180f930
namespace ns_hkSortedTree_insert_hkGeometryProcessingInternals_ClusterQueueNode {
namespace hkGeometryProcessingInternals
{
    // Entry of the cluster merging queue: the cluster it stands for and the cost it was queued with.
    struct ClusterQueueNode
    {
        unsigned int m_index;   // +0, the cluster
        int          m_value;   // +4, the sort key
    };
}

template <typename T>
class hkContainerHeapAllocator
{
};

template <typename T, typename ALLOCATOR>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    T& operator[](int index) { return m_data[index]; }
};

class hkSortedTreeBase
{
public:
    // Pseudo random number source used to pick a replacement leaf.
    struct Prng
    {
        unsigned int m_seed;
        unsigned int m_state;
        unsigned int m_counter;
        unsigned int m_unknown0;
        unsigned int m_unknown1;
    };

    // Three way comparison of two keys: negative, zero or positive.
    struct CompareValues
    {
        static int compare(const int& a, const int& b)
        {
            if (a < b) return -1;
            if (b < a) return 1;
            return 0;
        }
    };
};

// Binary search tree over node indices, stored inside one array of fixed size nodes.
template <typename VALUE, typename COMPARE, typename INDEX, int NODE_SIZE>
class hkSortedTree : public hkSortedTreeBase
{
public:
    struct Node
    {
        VALUE m_value;        // +0
        INDEX m_children[2];  // +8
        INDEX m_parent;       // +16
    };

    hkArray<Node, hkContainerHeapAllocator<Node> > m_nodes;   // +0
    int m_size;                                              // +16
    INDEX m_root;                                            // +20
    INDEX m_free;                                            // +24
    hkSortedTreeBase::Prng m_prng;                            // +28

    int insert(const VALUE& value);
    void preAllocateNodes(int numNodes);
};

// src: PC_PDB_2019 0x14180f930
template <>
int hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::insert(
    const hkGeometryProcessingInternals::ClusterQueueNode& value)
{
    typedef hkGeometryProcessingInternals::ClusterQueueNode VALUE;
    typedef hkSortedTreeBase::CompareValues COMPARE;
    typedef int INDEX;
    enum { NODE_SIZE = 16 };

    // The free list is a stack of unused node indices, linked through m_parent.
    if (m_free == 0)
    {
        preAllocateNodes(NODE_SIZE);
    }

    // Pop the first free node and give it the new key.
    const INDEX nodeIndex = m_free;
    m_free = m_nodes[m_free].m_parent;
    m_nodes[nodeIndex].m_value = value;

    Node& node = m_nodes[nodeIndex];
    INDEX current = m_root;
    if (current != 0)
    {
        // Walk down from the root to the leaf slot the key belongs in.
        for (;;)
        {
            int compareResult = COMPARE::compare(node.m_value.m_value, m_nodes[current].m_value.m_value);
            INDEX child = (compareResult >= 0);
            Node& currentNode = m_nodes[current];
            INDEX next = currentNode.m_children[child];
            if (next == 0)
            {
                // Empty slot: hang the node there.
                currentNode.m_children[child] = nodeIndex;
                node.m_parent = current;
                break;
            }
            current = next;
        }
    }
    else
    {
        // Empty tree: the node becomes the root.
        m_root = nodeIndex;
        node.m_parent = 0;
    }

    node.m_children[0] = 0;
    node.m_children[1] = 0;
    ++m_size;
    return nodeIndex;
}
}   // namespace ns_hkSortedTree_insert_hkGeometryProcessingInternals_ClusterQueueNode

// @f4 0x14180fa20
namespace ns_hkSortedTree_insertNode_hkGeometryProcessing {
namespace hkGeometryProcessingInternals
{
    // Entry of the cluster merging queue: the cost it was queued with and the cluster it stands for.
    struct ClusterQueueNode
    {
        float m_cost;    // +0
        int   m_index;   // +4, the sort key
    };
}

template <typename T>
class hkContainerHeapAllocator
{
};

template <typename T, typename ALLOCATOR>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    T& operator[](int index) { return m_data[index]; }
};

class hkSortedTreeBase
{
public:
    // Pseudo random number source used to pick a replacement leaf.
    struct Prng
    {
        unsigned int m_seed;
        unsigned int m_state;
        unsigned int m_counter;
        unsigned int m_unknown0;
        unsigned int m_unknown1;
    };

    // Three way comparison of two keys: negative, zero or positive.
    struct CompareValues
    {
        static int compare(const int& a, const int& b)
        {
            if (a < b) return -1;
            if (b < a) return 1;
            return 0;
        }
    };
};

// Binary search tree over node indices, stored inside one array of fixed size nodes.
template <typename VALUE, typename COMPARE, typename INDEX, int NODE_SIZE>
class hkSortedTree : public hkSortedTreeBase
{
public:
    struct Node
    {
        VALUE m_value;        // +0
        INDEX m_children[2];  // +8
        INDEX m_parent;       // +16
    };

    hkArray<Node, hkContainerHeapAllocator<Node> > m_nodes;   // +0
    int m_size;                                              // +16
    INDEX m_root;                                            // +20
    INDEX m_free;                                            // +24
    hkSortedTreeBase::Prng m_prng;                            // +28

    void insertNode(INDEX nodeIndex);
};

// src: PC_PDB_2019 0x14180fa20
template <typename VALUE, typename COMPARE, typename INDEX, int NODE_SIZE>
void hkSortedTree<VALUE, COMPARE, INDEX, NODE_SIZE>::insertNode(INDEX nodeIndex)
{
    Node& node = m_nodes[nodeIndex];
    INDEX current = m_root;
    // Walk down from the root to the leaf slot the key belongs in.
    while (current != 0)
    {
        int compareResult = COMPARE::compare(node.m_value.m_index, m_nodes[current].m_value.m_index);
        INDEX child = (compareResult >= 0);
        Node& currentNode = m_nodes[current];
        INDEX next = currentNode.m_children[child];
        if (next == 0)
        {
            // Empty slot: hang the node there and give it no children of its own.
            currentNode.m_children[child] = nodeIndex;
            node.m_parent = current;
            node.m_children[0] = 0;
            node.m_children[1] = 0;
            return;
        }
        current = next;
    }

    // Empty tree: the node becomes the root and starts unlinked.
    m_root = nodeIndex;
    Node& root = m_nodes[nodeIndex];
    root.m_parent = 0;
    root.m_children[0] = 0;
    root.m_children[1] = 0;
}

template class hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>;
}   // namespace ns_hkSortedTree_insertNode_hkGeometryProcessing

// @f4 0x14180ff80
namespace ns_hkgpAbstractMesh_EdgeIterator_next_hkGeometryProcessing {
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h and hkgpAbstractMesh.inl (EdgeIterator, getEdgeIterator), Topology/hkgpTopology.h, IndexedMesh/hkgpIndexedMesh.h (hkgpIndexedMeshDefinitions)

class hkgpTopology
{
public:
    static __forceinline hkUlong uid2ulong(void* t, hkUint32 i) { return (*(const hkUlong*)&t) + (hkUlong)i; }
    template <typename T>
    static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i)
    {
        i = (hkUint32)(uid & 3);
        uid = hkClearBits(uid, 3);
        t = *(T**)&uid;
    }

    typedef hkUlong Uid;

    static __forceinline Uid packUid(void* t, hkUint32 i) { return uid2ulong(t, i); }
    template <typename T>
    static __forceinline void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

    protected:
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        static __forceinline unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }

    public:
        __forceinline Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        __forceinline EDGE next() const { return (EDGE(m_triangle, ip1mod3(m_index))); }
        __forceinline EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline int index() const { return ((int)m_index); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }
        __forceinline bool isNaked() const { return (!link().isValid()); }
        __forceinline bool isMaster() const { return (tVertex::isOrdered(start(), end()) || isNaked()); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

struct hkGeometryProcessing
{
    template <typename T, const int PoolSize, typename ItemAlloc = hkContainerHeapAllocator>
    struct PoolAllocator
    {
        struct Pool;

    private:
        Pool* m_firstPool;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkgpTopology::Uid Uid;

    template <typename T, typename BASE, typename ListAlloc = hkGeometryProcessing::PoolAllocator<T, 32> >
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };

        __forceinline T* getFirst() const { return (m_used); }

    private:
        ListAlloc m_allocator;
        T* m_used;
        int m_numUsed;
        hkUint32 m_uid;
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
        static __forceinline bool isOrdered(const VERTEX* a, const VERTEX* b)
        {
            const int c((*a).compare(*b));
            if (c < 0) return (true);
            if (c > 0) return (false);
            return (true);
        }
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

        __forceinline VERTEX vertex(int i) const { return (m_vertices[i]); }
        __forceinline VERTEX& vertex(int i) { return (m_vertices[i]); }
        __forceinline Uid link(int i) const { return (m_links[i]); }
        __forceinline Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename MeshAlloc = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef TRIANGLE Triangle;
    typedef VERTEX Vertex;
    typedef EDGE Edge;

    typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, MeshAlloc> VertexPoolAllocator;
    typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, MeshAlloc> TrianglePoolAllocator;

    typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
    typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase, TrianglePoolAllocator> TriangleList;

    /// Edge iterator
    /// \note Only iterate over master edges
    struct EdgeIterator
    {
    private:
        friend class hkgpAbstractMesh;
        EdgeIterator() {}
        EdgeIterator(Edge first) : m_edge(first) { if (m_edge.isValid() && !m_edge.isMaster()) next(); }
        Edge m_edge;

    private:
        void next();
    };

    __forceinline EdgeIterator getEdgeIterator() const { return (EdgeIterator(EDGE(m_triangles.getFirst(), 0))); }

    VertexList m_vertices;
    TriangleList m_triangles;
};

struct hkgpIndexedMeshDefinitions
{
    struct VertexBase
    {
    };
    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBase>
    {
        __forceinline int compare(const Vertex& other) const { return m_index < other.m_index ? -1 : (m_index > other.m_index ? +1 : 0); }
        hkUlong m_index;
        hkInt32 m_lidx;
        hkInt32 m_numRefs;
    };

    struct BaseTriangle
    {
    };
    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex*>
    {
        hkUlong m_index;
        hkInt32 m_set;
        hkInt32 m_material;
        hkInt32 m_flags;
        hkInt32 m_lidx;
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle>
    {
        Edge() : hkgpTopology::Edge<Edge, Vertex, Triangle>() {}
        Edge(Triangle* t, unsigned e) : hkgpTopology::Edge<Edge, Vertex, Triangle>(t, e) {}
        Edge(hkgpTopology::Uid id) : hkgpTopology::Edge<Edge, Vertex, Triangle>(id) {}
    };
};

typedef hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle> IndexedMeshBase;

template <>
void IndexedMeshBase::EdgeIterator::next()
{
    for (; m_edge.isValid();)
    {
        do
        {
            m_edge = m_edge.next();
        } while (m_edge.index() && !m_edge.isMaster());
        if (m_edge.index() == 0 || !m_edge.isMaster())
        {
            m_edge = Edge(m_edge.triangle()->next(), 0);
            if (m_edge.isValid() && m_edge.isMaster()) break;
        }
        else break;
    }
}
}   // namespace ns_hkgpAbstractMesh_EdgeIterator_next_hkGeometryProcessing

// @f4 0x142bfcac0
namespace ns_atexit_hkGeometryProcessing_generateUniformDistribution_unityFunction {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char hkGeometryProcessing_IFunction_hkVector4f_float_vftable;
extern void* unityFunction;

void atexit_hkGeometryProcessing_generateUniformDistribution_unityFunction()
{
    unityFunction = &hkGeometryProcessing_IFunction_hkVector4f_float_vftable;
}
}   // namespace ns_atexit_hkGeometryProcessing_generateUniformDistribution_unityFunction
