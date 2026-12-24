// Functions of Havok/geometry/collide/datastructures/planar/geometry/hkcdPlanarGeometry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <emmintrin.h>
#include <cstdint>
#include <new>
#include <string.h>

// @f4 0x141f0ba40
namespace ns_hkcdPlanarGeometry_removePolygons {
// src: PC_PDB_2019 0x141f0ba40
// hkcdPlanarGeometry::removePolygons: free the storage block of every given polygon, last one first.

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    const T* begin() const { return m_data; }
};

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hkReferencedObject
{
    void* m_vfptr;
    unsigned int m_memSizeAndRefCount;
};

namespace hkcdPlanarGeometryPrimitives
{
    template <int NBITS>
    class Collection : public hkReferencedObject
    {
    public:
        void blockFree(unsigned int blockAddr, unsigned int blockSize);

        hkArray<unsigned int> m_storage;
    };
}

class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct PolygonIdDiscriminant;
    typedef hkHandle<unsigned int, 0, PolygonIdDiscriminant> PolygonId;

    enum
    {
        END_PAYLOAD_FLAG = 0x20000000
    };

    // Number of words used by a polygon: its words up to and including the one marked with the end flag.
    unsigned int getPolygonSize(PolygonId polyId) const
    {
        const unsigned int polyAddr = polyId.value();
        const unsigned int* ptr = m_storage.begin() + polyAddr;
        unsigned int endAddr = polyAddr;
        unsigned int isLast;
        do
        {
            isLast = *ptr & END_PAYLOAD_FLAG;
            endAddr++;
            ptr++;
        } while (!isLast);
        return endAddr - polyAddr;
    }

    void destroyPolygon(PolygonId polyId) { blockFree(polyId.value(), getPolygonSize(polyId)); }
};

struct hkcdPlanarGeometryPlanesCollection;
struct hkContainerHeapAllocator;

class hkcdPlanarEntity : public hkReferencedObject
{
public:
    void* m_debugger;
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
    struct VertexStorage;

    void removePolygons(const hkArray<PolygonId>& polygonIds);

    hkcdPlanarGeometryPlanesCollection* m_planes;
    hkcdPlanarGeometryPolygonCollection* m_polys;
    VertexStorage* m_vertices;
};

void hkcdPlanarGeometry::removePolygons(const hkArray<PolygonId>& polygonIds)
{
    for (int k = polygonIds.getSize() - 1; k >= 0; k--)
    {
        m_polys->destroyPolygon(polygonIds[k]);
    }
}
}   // namespace ns_hkcdPlanarGeometry_removePolygons

// @f4 0x141f0bab0
namespace ns_hkcdPlanarGeometry_keepPolygons {
namespace hkcdPlanarGeometryPrimitives
{
template <int DataBits>
class Collection : public hkReferencedObject
{
public:
    void blockFree(hkUint32 index, hkUint32 size);

protected:
    enum : hkUint32
    {
        FREE_BLOCK = 0x80000000u,
        BLOCK_END = 0x40000000u,
        PAYLOAD_END = 0x20000000u
    };
    enum { SENTINEL_SIZE = 4 };
    __forceinline int getPrevAllocatedBlock(int index) const
    {
        do
        {
            const hkUint32 block = index;
            if (m_storage[block - 1] & FREE_BLOCK)
            {
                index -= m_storage[block - 2];
            }
            else
            {
                for (index -= 2; index >= 0 && !(m_storage[index] & BLOCK_END); --index)
                {
                }
                ++index;
            }
        } while (index > 0 && (m_storage[index] & FREE_BLOCK));
        return index;
    }

    __forceinline hkUint32 getPayloadSize(hkUint32 index) const
    {
        int end = index;
        const hkUint32* p = m_storage.begin() + index;
        do
        {
            ++end;
        } while (!(*p++ & PAYLOAD_END));
        return static_cast<hkUint32>(end - index);
    }

    hkArray<hkUint32, hkContainerHeapAllocator> m_storage;
};
}

class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct PolygonIdDiscriminant;
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;

    __forceinline PolygonId getLastPolygon() const
    {
        return PolygonId(getPrevAllocatedBlock(m_storage.getSize() - SENTINEL_SIZE));
    }

    __forceinline PolygonId getPrevPolygon(PolygonId polygon) const
    {
        return PolygonId(getPrevAllocatedBlock(polygon.value()));
    }

    __forceinline void freePolygon(PolygonId polygon)
    {
        const hkUint32 index = polygon.value();
        blockFree(index, getPayloadSize(index));
    }
};

class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarEntity : public hkReferencedObject
{
protected:
    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
    void keepPolygons(const hkArray<PolygonId, hkContainerHeapAllocator>& polygonsToKeep);

private:
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polygons;
};

// src: PC_PDB_2019 0x141f0bab0
void hkcdPlanarGeometry::keepPolygons(const hkArray<PolygonId, hkContainerHeapAllocator>& polygonsToKeep)
{
    PolygonId polygon = m_polygons->getLastPolygon();
    int keepIndex = polygonsToKeep.getSize() - 1;
    while (keepIndex >= 0)
    {
        if (!polygon.isValid())
        {
            return;
        }

        const PolygonId keep = polygonsToKeep[keepIndex];
        if (keep > polygon)
        {
            --keepIndex;
        }
        else if (keep == polygon)
        {
            --keepIndex;
            polygon = m_polygons->getPrevPolygon(polygon);
        }
        else
        {
            const PolygonId removed = polygon;
            polygon = m_polygons->getPrevPolygon(polygon);
            m_polygons->freePolygon(removed);
        }
    }

    while (polygon.isValid())
    {
        const PolygonId removed = polygon;
        polygon = m_polygons->getPrevPolygon(polygon);
        m_polygons->freePolygon(removed);
    }
}
}   // namespace ns_hkcdPlanarGeometry_keepPolygons

// @f4 0x141f10cf0
namespace ns_hkcdPlanarGeometry_computePolygonApproxVertices {
class hkcdPlanarEntityDebugger;

// Planar entity base: keeps a debugger reference.
// src: PDB 1.10.155
struct hkcdPlanarEntity : public hkReferencedObject
{
	hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

struct hkcdPlanarGeometryPlanesCollection;

// Polygons are kept in one int array: a fixed header, then the boundary planes
// with the approx vertex computed for each corner next to them.
// src: PDB 1.10.155
struct hkcdPlanarGeometryPolygonCollection : public hkReferencedObject
{
	struct PolygonIdDiscriminant {};
	struct VertexIdDiscriminant {};

	typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
	typedef hkHandle<hkUint32, 0x1FFFFFFF, VertexIdDiscriminant> VertexId;

	struct Polygon
	{
		enum
		{
			POSITIVE_CELL_ID_OFFSET = 1,
			NEGATIVE_CELL_ID_OFFSET = 2,
			SUPPORT_PLANE_ID_OFFSET = 3,
			BOUNDARY_PLANES_OFFSET  = 4,
		};

		// Set in the vertex id slot that follows the last boundary plane.
		enum { END_OF_POLYGON_FLAG = 0x20000000 };

		hkcdPlanarGeometryPrimitives::PlaneId getSupportPlaneId() const
		{
			return hkcdPlanarGeometryPrimitives::PlaneId((int)(m_supportId & hkcdPlanarGeometryPrimitives::PLANE_ID_MASK));
		}

		hkcdPlanarGeometryPrimitives::PlaneId getBoundaryPlaneId(int i) const
		{
			return hkcdPlanarGeometryPrimitives::PlaneId((int)((&m_supportId)[2 * i + 1] & hkcdPlanarGeometryPrimitives::PLANE_ID_MASK));
		}

		VertexId getVertexId(int i) const
		{
			return VertexId((int)((&m_supportId)[2 * i + 2] & hkcdPlanarGeometryPrimitives::PLANE_ID_MASK));
		}

		void setVertexId(int i, VertexId vertexId)
		{
			hkUint32& slot = (&m_supportId)[2 * i + 2];
			slot = (slot & ~(hkUint32)hkcdPlanarGeometryPrimitives::PLANE_ID_MASK) | (vertexId.m_value & hkcdPlanarGeometryPrimitives::PLANE_ID_MASK);
		}

		hkUint32 m_materialId;
		hkUint32 m_posCellId;
		hkUint32 m_negCellId;
		hkUint32 m_supportId;
	};

	hkArray<int, hkContainerHeapAllocator> m_storage;
};

// src: PDB 1.10.155
struct hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
	// Returns the plane of the given id, negated when the id has the flipped bit set.
	__forceinline void getPlane(hkcdPlanarGeometryPrimitives::PlaneId planeId, hkcdPlanarGeometryPrimitives::Plane& planeOut) const
	{
		const hkcdPlanarGeometryPrimitives::Plane& plane = m_planes[(int)planeId.m_value & ~(int)hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG];
		if (planeId.m_value & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG)
		{
			planeOut.setOpposite(plane);
		}
		else
		{
			planeOut = plane;
		}
	}

	hkVector4f m_offsetAndScale;
	hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator> m_planes;
	hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;
	void* m_criticalAccess;
};

// src: PDB 1.10.155
struct hkcdPlanarGeometry : public hkcdPlanarEntity
{
	typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
	typedef hkcdPlanarGeometryPolygonCollection::VertexId VertexId;
	typedef hkcdPlanarGeometryPolygonCollection::Polygon Polygon;
	typedef hkcdPlanarGeometryPrimitives::Plane Plane;
	typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

	struct VertexStorage : public hkReferencedObject, public hkArray<hkVector4d, hkContainerHeapAllocator>
	{
	};

	// Fills in the approx position of every corner of the given polygon.
	void computePolygonApproxVertices(const PolygonId& polyId);

	hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
	hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
	hkRefPtr<VertexStorage> m_vertices;
};

// src: PC_PDB_2019 0x141f10cf0
void hkcdPlanarGeometry::computePolygonApproxVertices(const PolygonId& polyId)
{
	Plane planes[3];

	int* const storage = m_polys.val()->m_storage.begin();
	Polygon* const poly = (Polygon*)(storage + (int)polyId.m_value);

	// Each corner of the polygon has its boundary plane id followed by the id of
	// the approx vertex computed for it; the flag in a vertex id slot ends the list.
	// Q14: the slot counter runs in ints and is halved afterwards.
	const int* vertexSlot = storage + ((int)polyId.m_value + Polygon::SUPPORT_PLANE_ID_OFFSET);
	int numBounds = 0;
	while ((*vertexSlot & Polygon::END_OF_POLYGON_FLAG) == 0)
	{
		vertexSlot += 2;
		numBounds += 2;
	}
	numBounds >>= 1;

	const hkcdPlanarGeometryPlanesCollection* const planeCollection = m_planes.val();
	const PlaneId supportPlaneId = poly->getSupportPlaneId();

	// The corner of the last boundary is shared with the first one.
	PlaneId prevPlaneId = poly->getBoundaryPlaneId(numBounds - 1);

	planeCollection->getPlane(supportPlaneId, planes[0]);

	for (int bound = 0; bound < numBounds; ++bound)
	{
		const PlaneId planeId = poly->getBoundaryPlaneId(bound);
		if (poly->getVertexId(bound).m_value == VertexId::InvalidValue)
		{
			planeCollection->getPlane(prevPlaneId, planes[1]);
			planeCollection->getPlane(planeId, planes[2]);

			hkVector4d& approxVertex = m_vertices.val()->expandOne();
			hkcdPlanarGeometryPredicates::approximateIntersectionFast(planes, approxVertex);

			poly->setVertexId(bound, VertexId(m_vertices.val()->getSize() - 1));
		}
		prevPlaneId = planeId;
	}
}
}   // namespace ns_hkcdPlanarGeometry_computePolygonApproxVertices

// @f4 0x141f132d0
namespace ns_hkcdPlanarGeometry_copyVerticesCacheFrom {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct Object;
struct Object2;
struct Object3;
struct hkcdPlanarGeometry;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual Object3* vf1(int);
};

struct Object3
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    unsigned int m1c; // +0x1c
};

struct hkcdPlanarGeometry
{
    void copyVerticesCacheFrom(Object5* other);
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

struct Object5
{
    uint8_t pad0[0x28];
    Object6* m28; // +0x28
};

struct Object6
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object7
{
    void* m0; // +0x0
    int m8; // +0x8
};


extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkcdPlanarGeometry_VertexStorage_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayBase_hkVector4d_append(void*, void*, void*, int);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

// src: PC_PDB_2019 0x141f132d0
void hkcdPlanarGeometry::copyVerticesCacheFrom(Object5* other)
{
    Object* result = (Object*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Object3* result2 = (Object3*)result->m58->vf1(0x20);
    Object3* value4;
    if (result2 != 0)
    {
        result2->m8 = 0xffff0001;
        result2->m10 = 0;
        result2->m18 = 0;
        result2->m1c = 0x80000000;
        result2->m0 = hkcdPlanarGeometry_VertexStorage_vftable;
        value4 = result2;
    }
    else
    {
        value4 = 0;
    }
    if (this->m28 != 0 && (void*)this->m28 != (void*)value4)
    {
        HkRemoveReference(this->m28);
    }
    this->m28 = value4;
    Object7* value5 = 0;
    if (other->m28 != 0)
    {
        value5 = (Object7*)&other->m28->m10;
    }
    hkArrayBase_hkVector4d_append(&value4->m10, hkContainerHeapAllocator_s_alloc, value5->m0, value5->m8);
}
}   // namespace ns_hkcdPlanarGeometry_copyVerticesCacheFrom

// @f4 0x141f133d0
namespace ns_hkMemoryAllocator_bufAlloc_hkcdPlanarGeometry {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* hkMemoryAllocator_bufAlloc_hkcdPlanarGeometry(Object* object, int& value)
{
    int scaled = value * 4;
    void* result = object->unknown018(&scaled);
    value = scaled / 4;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkcdPlanarGeometry

// @f4 0x141f134f0
namespace ns_hkMath_countLeadingZeros_unsigned_int64 {
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;

// 0x55 / 0x33 / 0x0f in every byte (hkMath's popcount masks)
extern __declspec(align(16)) const hkUint32 xmm_55555555555555555555555555555555[4];
extern __declspec(align(16)) const hkUint32 xmm_33333333333333333333333333333333[4];
extern __declspec(align(16)) const hkUint32 xmm_0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f[4];

namespace hkMath
{
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline int countBitsSet(hkUint32 x)
    {
        const __m128i m1 = *reinterpret_cast<const __m128i*>(xmm_55555555555555555555555555555555);
        const __m128i m2 = *reinterpret_cast<const __m128i*>(xmm_33333333333333333333333333333333);
        __m128i x0 = _mm_cvtsi32_si128(int(x));
        __m128i y = _mm_srli_epi16(x0, 1);
        x0 = _mm_and_si128(x0, m1);
        y = _mm_and_si128(y, m1);
        x0 = _mm_add_epi8(y, x0);
        y = _mm_srli_epi16(x0, 2);
        x0 = _mm_and_si128(x0, m2);
        y = _mm_and_si128(y, m2);
        x0 = _mm_add_epi8(y, x0);
        y = _mm_srli_epi16(x0, 4);
        x0 = _mm_add_epi8(y, x0);
        x0 = _mm_and_si128(x0, *reinterpret_cast<const __m128i*>(xmm_0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f));
        x0 = _mm_sad_epu8(x0, _mm_setzero_si128());
        __m128i v = _mm_add_epi32(_mm_shuffle_epi32(x0, 0x4e), x0);
        return _mm_cvtsi128_si32(v);
    }

    template<typename T>
    int countLeadingZeros(T x);

    template<>
    __forceinline int countLeadingZeros<hkUint32>(hkUint32 x)
    {
        x |= x >> 1;
        x |= x >> 2;
        x |= x >> 4;
        x |= x >> 8;
        x |= x >> 16;
        return 32 - countBitsSet(x);
    }

    // Number of leading zero bits of a 64-bit value (64 for zero).
    // src: PC_PDB_2019 0x141f134f0
    template<>
    int countLeadingZeros<hkUint64>(hkUint64 x)
    {
        const int lo = countLeadingZeros<hkUint32>(hkUint32(x));
        const int hi = countLeadingZeros<hkUint32>(hkUint32(x >> 32));
        return (hi < 32) ? hi : 32 + lo;
    }
}
}   // namespace ns_hkMath_countLeadingZeros_unsigned_int64

// @f4 0x141f13670
namespace ns_hkcdMathErrorBoundsCalculator_Vector_dot_3 {
// src: PC_PDB_2019 0x141f13670
void hkcdMathErrorBoundsCalculator_Vector_dot3(const hkcdMathErrorBoundsCalculator::Vector& vA, const hkcdMathErrorBoundsCalculator::Vector& vB, hkcdMathErrorBoundsCalculator::Scalar& dotAB)
{
	hkcdMathErrorBoundsCalculator::Vector mAB;
	mAB.setMul(vA, vB);
	hkcdMathErrorBoundsCalculator::Scalar d;

	mAB.getComponent<0>(dotAB);
	mAB.getComponent<1>(d);
	dotAB.setAdd(d, dotAB);
	mAB.getComponent<2>(d);
	dotAB.setAdd(d, dotAB);
}
}   // namespace ns_hkcdMathErrorBoundsCalculator_Vector_dot_3

// @f4 0x141f13880
namespace ns_hkInt128Vector4_dot_3_hkInt128Vector4 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

void hkSimdInt_256_setAdd(void*, void*, void*);
void hkSimdInt_256_setMul_hkSimdInt_128_hkSimdInt_128(void*, void*, void*);

void* hkInt128Vector4_dot_3_hkInt128Vector4(Object2* apArg1, void* apArg2, Object* apArg3)
{
    unsigned char tmp[32];
    hkSimdInt_256_setMul_hkSimdInt_128_hkSimdInt_128(apArg2, apArg1, apArg3);
    hkSimdInt_256_setMul_hkSimdInt_128_hkSimdInt_128(tmp, &apArg1->m10, &apArg3->m10);
    hkSimdInt_256_setAdd(apArg2, apArg2, tmp);
    hkSimdInt_256_setMul_hkSimdInt_128_hkSimdInt_128(tmp, &apArg1->m20, &apArg3->m20);
    hkSimdInt_256_setAdd(apArg2, apArg2, tmp);
    return apArg2;
}
}   // namespace ns_hkInt128Vector4_dot_3_hkInt128Vector4

// @f4 0x141f13900
namespace ns_hkInt128Vector4_dot_3_hkInt64Vector4 {
extern void hkSimdInt_256_setAdd(uint64_t, uint64_t, uint64_t);
extern void hkSimdInt_256_setMul_hkSimdInt_128_int64(uint64_t, uint64_t, uint64_t);

uint64_t hkInt128Vector4_dot_3_hkInt64Vector4(int64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  uint8_t buffer48 [32];
  uint8_t buffer28 [32];

  hkSimdInt_256_setMul_hkSimdInt_128_int64((uint64_t)(argument2), (uint64_t)(argument1), (uint64_t)(*argument3));
  hkSimdInt_256_setMul_hkSimdInt_128_int64((uint64_t)(buffer48), (uint64_t)(argument1 + 0x10), (uint64_t)(argument3[1]));
  hkSimdInt_256_setMul_hkSimdInt_128_int64((uint64_t)(buffer28), (uint64_t)(argument1 + 0x20), (uint64_t)(argument3[2]));
  hkSimdInt_256_setAdd((uint64_t)(argument2), (uint64_t)(argument2), (uint64_t)(buffer48));
  hkSimdInt_256_setAdd((uint64_t)(argument2), (uint64_t)(argument2), (uint64_t)(buffer28));
  return argument2;
}
}   // namespace ns_hkInt128Vector4_dot_3_hkInt64Vector4

// @f4 0x141f13ad0
namespace ns_hkAllocateStack_hkcdPlanarGeometry {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter TLS slot
class hkLifoAllocator {
public:
    virtual ~hkLifoAllocator();
    void fastBlockFree(void* p, int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (static_cast<char*>(p) + numBytes == m_cur) && (m_firstNonLifoEnd != p))
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        void* cur = m_cur;
        void* next = static_cast<char*>(cur) + numBytes;
        if (numBytes <= m_slabSize && next <= m_end) {
            m_cur = next;
            return cur;
        }
        return allocateFromNewSlab(numBytes);
    }
protected:
    void slowBlockFree(void* p, int numBytes);
    void* allocateFromNewSlab(int nbytes);
public:
    void* m_impl;              // 08
    int m_slabSize;            // 10
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;
};
template <typename T>
T* hkAllocateStack(int n, const char* what = 0) {
    (void)what;
    hkLifoAllocator& a = hkMemoryRouter::getInstance().stack();
    return static_cast<T*>(a.fastBlockAlloc((n * static_cast<int>(sizeof(T)) + 127) & ~127));
}
class hkcdPlanarGeometryPolygonCollection { public: struct VertexIdDiscriminant; };
template <class T, T INVALID, class D> struct hkHandle { T m_value; };
typedef hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> VertexId;

// src: PC_PDB_2019 0x141f13ad0
template VertexId* hkAllocateStack<VertexId>(int n, const char* what);
}   // namespace ns_hkAllocateStack_hkcdPlanarGeometry

// @f4 0x141f13b20
namespace ns_hkAllocateStack_hkcdPlanarGeometry_2 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141f13b20)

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

void* hkAllocateStack_hkcdPlanarGeometry(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 4 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkcdPlanarGeometry_2

// @f4 0x141f13b70
namespace ns_hkAllocateStack_hkcdPlanarGeometryPredicates_Orientation {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141f13b70)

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

void* hkAllocateStack_hkcdPlanarGeometryPredicates_Orientation(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 4 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkcdPlanarGeometryPredicates_Orientation

// @f4 0x141f13bc0
namespace ns_hkDeallocateStack_hkcdPlanarGeometry {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141f13bc0)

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

void hkDeallocateStack_hkcdPlanarGeometry(void* ptr, int n) {
    int sz = (n * 4 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkcdPlanarGeometry

// @f4 0x141f13c30
namespace ns_hkDeallocateStack_hkcdPlanarGeometry_2 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141f13c30)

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

void hkDeallocateStack_hkcdPlanarGeometry_2(void* ptr, int n) {
    int sz = (n * 4 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkcdPlanarGeometry_2

// @f4 0x141f13ca0
namespace ns_hkDeallocateStack_hkcdPlanarGeometryPredicates_Orientation {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141f13ca0)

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

void hkDeallocateStack_hkcdPlanarGeometryPredicates_Orientation(void* ptr, int n) {
    int sz = (n * 4 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkcdPlanarGeometryPredicates_Orientation

// @f4 0x141f16430
namespace ns_hkInt128Vector4_setSub_3 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

void hkSimdInt_128_setSub(void*, void*, void*);

void hkInt128Vector4_setSub_3(Object3* apArg1, Object2* apArg2, Object* apArg3)
{
    hkSimdInt_128_setSub(apArg1, apArg2, apArg3);
    hkSimdInt_128_setSub(&apArg1->m10, &apArg2->m10, &apArg3->m10);
    hkSimdInt_128_setSub(&apArg1->m20, &apArg2->m20, &apArg3->m20);
}
}   // namespace ns_hkInt128Vector4_setSub_3

// @f4 0x141f16480
namespace ns_hkInt64Vector4_setUnsignedMul_128_2 {
// The low 32 bits of each 64-bit lane.
static inline __m128i lowHalves(__m128i v)
{
    return _mm_srli_epi64(_mm_slli_epi64(v, 32), 32);
}

// Full 128-bit products of the unsigned 64-bit lanes 1 and 3 of origA and origB: lane 3 goes to zw, lane 1 to xy,
// each as (high, low).
// hkInt64Vector4::setUnsignedMul_128<2> (PC_PDB_2019): hkInt64Vector4 is only declared in the shared header, so the
// vectors are taken as their hkQuadUlong storage.
void hkInt64Vector4_setUnsignedMul_128_2(hkQuadUlong* result, const hkQuadUlong& origA, const hkQuadUlong& origB)
{
    const __m128i a = _mm_castpd_si128(_mm_unpackhi_pd(_mm_castsi128_pd(origA.zw), _mm_castsi128_pd(origA.xy)));
    const __m128i b = _mm_castpd_si128(_mm_unpackhi_pd(_mm_castsi128_pd(origB.zw), _mm_castsi128_pd(origB.xy)));

    const __m128i ll = _mm_mul_epu32(b, a);
    const __m128i aHi = _mm_srli_epi64(a, 32);
    const __m128i bHi = _mm_srli_epi64(b, 32);
    const __m128i hh = _mm_mul_epu32(bHi, aHi);
    const __m128i hl = _mm_mul_epu32(aHi, b);
    const __m128i lh = _mm_mul_epu32(bHi, a);

    const __m128i mid = _mm_add_epi64(_mm_add_epi64(lowHalves(lh), lowHalves(hl)), _mm_srli_epi64(ll, 32));
    const __m128i high = _mm_add_epi64(_mm_add_epi64(_mm_add_epi64(hh, _mm_srli_epi64(hl, 32)), _mm_srli_epi64(lh, 32)),
                                       _mm_srli_epi64(mid, 32));
    const __m128i low = _mm_or_si128(lowHalves(ll), _mm_slli_epi64(mid, 32));

    result->xy = _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(high), _mm_castsi128_ps(low), 0xee));
    result->zw = _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(high), _mm_castsi128_ps(low), 0x44));
}
}   // namespace ns_hkInt64Vector4_setUnsignedMul_128_2

// @f4 0x141f16620
namespace ns_hkInt128Vector4_subMul_3 {
extern void hkSimdInt_128_setMul(uint64_t, uint64_t, uint64_t);
extern void hkSimdInt_128_setSub(uint64_t, uint64_t, uint64_t);

void hkInt128Vector4_subMul_3(int64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  uint8_t buffer48 [16];
  uint8_t buffer38 [16];
  uint8_t buffer28 [32];

  hkSimdInt_128_setMul((uint64_t)(buffer48), (uint64_t)(argument2), (uint64_t)(*argument3));
  hkSimdInt_128_setMul((uint64_t)(buffer38), (uint64_t)(argument2), (uint64_t)(argument3[1]));
  hkSimdInt_128_setMul((uint64_t)(buffer28), (uint64_t)(argument2), (uint64_t)(argument3[2]));
  hkSimdInt_128_setSub((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(buffer48));
  hkSimdInt_128_setSub((uint64_t)(argument1 + 0x10), (uint64_t)(argument1 + 0x10), (uint64_t)(buffer38));
  hkSimdInt_128_setSub((uint64_t)(argument1 + 0x20), (uint64_t)(argument1 + 0x20), (uint64_t)(buffer28));
  return;
}
}   // namespace ns_hkInt128Vector4_subMul_3

// @f4 0x141f166e0
namespace ns_hkcdPlanarGeometryPredicates_OrientationCacheBase_12_ctor {
class Allocator;
struct HashSlot;
struct HashTable;

struct Scratch
{
    __m128i* data;
    int count;
    union {
        uint32_t initFlags;
        int flags;
    };
    __m128i unk10;
    void* unk20;
};

extern __m128i xmm_03204b2f04f9ffb70127409f0466f45d;
extern __m128i xmm_ffffffffffffffffffffffffffffffff;
extern Allocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

Scratch* hkcdPlanarGeometryPredicates_OrientationCacheBase_12_ctor(Scratch* scratch)
{
    uint32_t local;
    __m128i initialValue = xmm_03204b2f04f9ffb70127409f0466f45d;
    scratch->initFlags = 0x80000000;
    (&scratch->data)[0] = 0;
    scratch->count = 0;
    scratch->unk20 = 0;
    __m128i pattern = xmm_ffffffffffffffffffffffffffffffff;
    scratch->unk10 = initialValue;

    int masked = scratch->flags & 0x3fffffff;
    if (masked < 0x1000)
    {
        int doubled = masked + masked;
        int capacity = doubled > 0x1000 ? doubled : 0x1000;
        hkArrayUtil_reserve((HashSlot*)&local, reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc), (HashTable*)scratch, capacity, 16);
    }

    int index = scratch->count;
    int remaining = 0x1000 - index;
    __m128i* p = scratch->data + index;
    int64_t n = remaining;
    if (remaining > 0)
    {
        do
        {
            if (p)
                *p = pattern;
            ++p;
            --n;
        } while (n != 0);
    }
    scratch->count = 0x1000;
    return scratch;
}
}   // namespace ns_hkcdPlanarGeometryPredicates_OrientationCacheBase_12_ctor

// @f4 0x141f167c0
namespace ns_hkArray_ctor_hkcdPlanarGeometry {
// The heap every buffer's block comes from.
class Allocator;

extern Allocator hkContainerHeapAllocator_s_alloc;

// The heap's interface as this function uses it: a virtual buffer request that
// takes the wanted byte count and writes back the byte count it handed out.
class BufferHeap {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int& byteCount);
};

// A block of 32-bit items with its item count and its capacity, whose top bit
// says the block is not the array's to free.
struct ItemArray {
    enum { kNotOwned = 0x80000000 };

    // Requests room for count items; count comes back as the room really given.
    static uint32_t* Allocate(BufferHeap& heap, int& count)
    {
        int byteCount = count * static_cast<int>(sizeof(uint32_t));
        uint32_t* block = static_cast<uint32_t*>(heap.unk18(byteCount));
        count = byteCount / static_cast<int>(sizeof(uint32_t));
        return block;
    }

    uint32_t* data;
    int size;
    int capacityAndFlags;
};

// Builds an array of count items in a block from the heap and returns it.
ItemArray* hkArray_ctor_hkcdPlanarGeometry(ItemArray* array, int count)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = static_cast<int>(ItemArray::kNotOwned);
    int size = count;
    uint32_t* block = count != 0
        ? ItemArray::Allocate(*reinterpret_cast<BufferHeap*>(&hkContainerHeapAllocator_s_alloc), count)
        : 0;
    array->size = size;
    array->data = block;
    array->capacityAndFlags = count != 0 ? count : static_cast<int>(ItemArray::kNotOwned);
    return array;
}
}   // namespace ns_hkArray_ctor_hkcdPlanarGeometry

// @f4 0x141f16a60
namespace ns_hkLocalBuffer_ctor_hkcdPlanarGeometry {
// src: PC_PDB_2019 0x141f16a60
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkLifoAllocator {
public:
  char pad[0x10];
  int m_slabSize;
  char* m_cur;
  char* m_end;
  void* callSlab(int size) { return allocateFromNewSlab(size); }
protected:
  void* allocateFromNewSlab(int size);
};
struct hkLocalBuffer { void* m_data; int m_size; };
hkLocalBuffer* hkLocalBuffer_ctor_hkcdPlanarGeometry(hkLocalBuffer* self, int capacity, const char* what)
{
  hkLifoAllocator* a = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  int sz = (capacity * 4 + 0x7f) & 0xffffff80;
  char* cur = a->m_cur;
  char* next = cur + sz;
  void* p;
  if (sz > a->m_slabSize || next > a->m_end)
    p = a->callSlab(sz);
  else {
    a->m_cur = next;
    p = cur;
  }
  self->m_data = p;
  self->m_size = capacity;
  return self;
}
}   // namespace ns_hkLocalBuffer_ctor_hkcdPlanarGeometry

// @f4 0x141f16ac0
namespace ns_hkLocalBuffer_ctor_hkcdPlanarGeometry_2 {
// src: PC_PDB_2019 0x141f16ac0
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkLifoAllocator {
public:
  char pad[0x10];
  int m_slabSize;
  char* m_cur;
  char* m_end;
  void* callSlab(int size) { return allocateFromNewSlab(size); }
protected:
  void* allocateFromNewSlab(int size);
};
struct hkLocalBuffer { void* m_data; int m_size; };
hkLocalBuffer* hkLocalBuffer_ctor_hkcdPlanarGeometry_2(hkLocalBuffer* self, int capacity, const char* what)
{
  hkLifoAllocator* a = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  int sz = (capacity * 4 + 0x7f) & 0xffffff80;
  char* cur = a->m_cur;
  char* next = cur + sz;
  void* p;
  if (sz > a->m_slabSize || next > a->m_end)
    p = a->callSlab(sz);
  else {
    a->m_cur = next;
    p = cur;
  }
  self->m_data = p;
  self->m_size = capacity;
  return self;
}
}   // namespace ns_hkLocalBuffer_ctor_hkcdPlanarGeometry_2

// @f4 0x141f16b20
namespace ns_hkLocalBuffer_hkcdPlanarGeometryPredicates_Orientation_ctor {
// src: PC_PDB_2019 0x141f16b20
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkLifoAllocator {
public:
  char pad[0x10];
  int m_slabSize;
  char* m_cur;
  char* m_end;
  void* callSlab(int size) { return allocateFromNewSlab(size); }
protected:
  void* allocateFromNewSlab(int size);
};
struct hkLocalBuffer { void* m_data; int m_size; };
hkLocalBuffer* hkLocalBuffer_hkcdPlanarGeometryPredicates_Orientation_ctor(hkLocalBuffer* self, int capacity, const char* what)
{
  hkLifoAllocator* a = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  int sz = (capacity * 4 + 0x7f) & 0xffffff80;
  char* cur = a->m_cur;
  char* next = cur + sz;
  void* p;
  if (sz > a->m_slabSize || next > a->m_end)
    p = a->callSlab(sz);
  else {
    a->m_cur = next;
    p = cur;
  }
  self->m_data = p;
  self->m_size = capacity;
  return self;
}
}   // namespace ns_hkLocalBuffer_hkcdPlanarGeometryPredicates_Orientation_ctor

// @f4 0x141f16ef0
namespace ns_hkArray_dtor_hkcdPlanarGeometry {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkArray_dtor_hkcdPlanarGeometry(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_dtor_hkcdPlanarGeometry

// @f4 0x141f16f50
namespace ns_hkArray_hkFindUniquePositionsUtil_Entry_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141f16f50)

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
}   // namespace ns_hkArray_hkFindUniquePositionsUtil_Entry_hkContainerHeapAllocator_dtor

// @f4 0x141f16fb0
namespace ns_hkArray_hkIntVector_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141f16fb0)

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
}   // namespace ns_hkArray_hkIntVector_hkContainerHeapAllocator_dtor

// @f4 0x141f18010
namespace ns_hkArrayBase_hkIntVector_setSize_hkMemoryAllocator_int_hkIntVector {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copy-constructs n elements from tcopy (the non-POD path).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // src: PC_PDB_2019 0x141f18010
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hkIntVector
{
public:
    __m128i m_quad;
};

template void hkArrayBase<hkIntVector>::_setSize(hkMemoryAllocator& alloc, int n, hkIntVector const& fill);
}   // namespace ns_hkArrayBase_hkIntVector_setSize_hkMemoryAllocator_int_hkIntVector

// @f4 0x141f180a0
namespace ns_hkArrayBase_hkVector4d_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f180a0
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkVector4d_setSize

// @f4 0x141f18100
namespace ns_hkArrayBase_hkcdPlanarGeometryPredicates_Orientation_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f18100
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkcdPlanarGeometryPredicates_Orientation_setSize

// @f4 0x141f18160
namespace ns_hkVector4d_setTransformedPos {
// src: PC_PDB_2019 0x141f18160
void _setTransformedPos(hkVector4d& out, const hkTransformd& t, const hkVector4d& v)
{
    out._setTransformedPos(t,v);
}
}   // namespace ns_hkVector4d_setTransformedPos

// @f4 0x141f18240
namespace ns_hkSimdInt_256_addMul {
extern void hkSimdInt_256_setAdd(uint64_t, uint64_t, uint64_t);
extern void hkSimdInt_256_setMul_hkSimdInt_128_hkSimdInt_128(uint64_t);

void hkSimdInt_256_addMul(uint64_t argument1)
{
  uint8_t buffer28 [32];

  hkSimdInt_256_setMul_hkSimdInt_128_hkSimdInt_128((uint64_t)(buffer28));
  hkSimdInt_256_setAdd((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(buffer28));
  return;
}
}   // namespace ns_hkSimdInt_256_addMul

// @f4 0x141f18270
namespace ns_hkcdPlanarGeometryPlanesCollection_addPlane {
class hkMemoryAllocator { public: virtual void Slot0(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator singleton

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};


template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        T* p = m_data + m_size;
        if (p) *p = t;
        m_size++;
    }
};

template <typename T, int N, typename D>
struct hkHandle
{
    T m_value;
};

namespace hkcdPlanarGeometryPrimitives
{
    struct PlaneIdDiscriminant;
    __declspec(align(16)) struct Plane
    {
        __declspec(align(16)) __int64 m_iEqn[4];
        __declspec(align(16)) double m_dEqn[4];
    };
}

class hkcdPlanarGeometryPlanesCollection
{
public:
    hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>
        addPlane(const hkcdPlanarGeometryPrimitives::Plane& plane);

    char pad[0x20];
    hkArray<hkcdPlanarGeometryPrimitives::Plane> m_planes;
};

// src: PC_PDB_2019 0x141f18270
hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>
hkcdPlanarGeometryPlanesCollection::addPlane(const hkcdPlanarGeometryPrimitives::Plane& plane)
{
    hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> id;
    id.m_value = (unsigned int)m_planes.m_size;
    m_planes.pushBack(plane);
    return id;
}
}   // namespace ns_hkcdPlanarGeometryPlanesCollection_addPlane

// @f4 0x141f18530
namespace ns_hkcdPlanarGeometryPredicates_approximateIntersection {
template <int N> class hkSimdInt;

template <>
class hkSimdInt<256>
{
public:
    static int computeDiv32(const hkSimdInt<256>& num, const hkSimdInt<256>& den);

    __m128i m_hi;
    __m128i m_lo;
};

class hkIntVector
{
public:
    __m128i m_quad;
};

struct hkcdPlanarGeometryPrimitives
{
    struct Plane
    {
        __m128i m_quad;
    };
};

class hkcdPlanarGeometryPredicates
{
public:
    static void approximateIntersection(const hkcdPlanarGeometryPrimitives::Plane (&planes)[3], hkIntVector& intersectionOut);
    static void computeIntersectionDeterminants(const hkcdPlanarGeometryPrimitives::Plane (&planes)[3],
        hkSimdInt<256>* detX, hkSimdInt<256>* detY, hkSimdInt<256>* detZ, hkSimdInt<256>* detW);
};

// src: PC_PDB_2019 0x141f18530
void hkcdPlanarGeometryPredicates::approximateIntersection(const hkcdPlanarGeometryPrimitives::Plane (&planes)[3], hkIntVector& intersectionOut)
{
    hkSimdInt<256> detX, detW, detZ, detY;
    computeIntersectionDeterminants(planes, &detX, &detY, &detZ, &detW);
    const int z = hkSimdInt<256>::computeDiv32(detZ, detW);
    const int x = hkSimdInt<256>::computeDiv32(detX, detW);
    const int y = hkSimdInt<256>::computeDiv32(detY, detW);
    intersectionOut.m_quad = _mm_set_epi32(z, z, y, x);
}
}   // namespace ns_hkcdPlanarGeometryPredicates_approximateIntersection

// @f4 0x141f18890
namespace ns_hkcdPlanarGeometryPredicates_approximateOrientation {
// src: PC_PDB_2019 0x141f18890

extern "C" const __m128d g_vectordConstants_3_xy_m128d_f64_0;

class __declspec(align(32)) hkSimdDouble64 {
public:
    __m128d m_real;
    inline hkSimdDouble64() {}
    inline hkSimdDouble64(__m128d x) : m_real(x) {}
};

struct __declspec(align(32)) hkQuadDouble64 {
    __m128d m_quad[2];
};

class __declspec(align(32)) hkVector4d {
public:
    hkQuadDouble64 m_quad;
};

namespace hkcdPlanarGeometryPrimitives {
    typedef struct {
        char m_iEqn[32];
        hkVector4d m_dEqn;
    } Plane;
}

typedef struct {
    enum Orientation {
        ORIENTATION_ON_PLANE = 0,
        ORIENTATION_FRONT = 1,
        ORIENTATION_BACK = 2
    };

    static Orientation approximateOrientation(hkVector4d const& p, hkcdPlanarGeometryPrimitives::Plane const& plane);
} hkcdPlanarGeometryPredicates;

hkcdPlanarGeometryPredicates::Orientation hkcdPlanarGeometryPredicates::approximateOrientation(
    hkVector4d const& p,
    hkcdPlanarGeometryPrimitives::Plane const& plane)
{
    hkQuadDouble64 q;
    q.m_quad[0] = p.m_quad.m_quad[0];
    q.m_quad[1] = _mm_move_sd(g_vectordConstants_3_xy_m128d_f64_0, p.m_quad.m_quad[1]);
    __m128d r1 = _mm_mul_pd(plane.m_dEqn.m_quad.m_quad[1], q.m_quad[1]);
    __m128d r0 = _mm_mul_pd(plane.m_dEqn.m_quad.m_quad[0], q.m_quad[0]);
    __m128d sum = _mm_add_pd(r1, r0);
    hkSimdDouble64 d = _mm_add_pd(_mm_shuffle_pd(sum, sum, 1), sum);
    __m128d zero = _mm_setzero_pd();
    if (_mm_ucomilt_sd(d.m_real, zero)) return ORIENTATION_BACK;
    if (_mm_ucomineq_sd(d.m_real, zero)) return ORIENTATION_FRONT;
    return ORIENTATION_ON_PLANE;
}
}   // namespace ns_hkcdPlanarGeometryPredicates_approximateOrientation

// @f4 0x141f19900
namespace ns_hkArray_clearAndDeallocate_hkcdPlanarGeometry {
// src: PC_PDB_2019 0x140060630 (twin 0x141f19900)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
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
}   // namespace ns_hkArray_clearAndDeallocate_hkcdPlanarGeometry

// @f4 0x141f19960
namespace ns_hkArray_clearAndDeallocate_hkcdPlanarGeometry_2 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// Heap allocator instance used by hkContainerHeapAllocator.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkFindUniquePositionsUtil {
    struct Entry {
        int m_positionIndex;
        int m_nextEntryIndex;
    };
};

template <class T> class hkArrayBase {
public:
    T* m_data;              // +0x00
    int m_size;             // +0x08
    int m_capacityAndFlags; // +0x0C
};

struct hkContainerHeapAllocator {};

template <class T, class Allocator> class hkArray : public hkArrayBase<T> {
public:
    void clearAndDeallocate();
};

// Empties the array and frees its buffer unless the storage is not owned.
template <>
void hkArray<hkFindUniquePositionsUtil::Entry, hkContainerHeapAllocator>::clearAndDeallocate()
// src: PC_PDB_2019 0x141f19960
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(hkFindUniquePositionsUtil::Entry)));
    }
    m_data = 0;
    m_capacityAndFlags = static_cast<int>(0x80000000);
}
}   // namespace ns_hkArray_clearAndDeallocate_hkcdPlanarGeometry_2

// @f4 0x141f199c0
namespace ns_hkArray_hkIntVector_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141f199c0)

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
}   // namespace ns_hkArray_hkIntVector_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141f19a20
namespace ns_hkArray_hkVector4d_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141f19a20)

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
}   // namespace ns_hkArray_hkVector4d_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141f19a80
namespace ns_hkArray_clearAndDeallocate_hkcdPlanarGeometry_3 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f19a80)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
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
}   // namespace ns_hkArray_clearAndDeallocate_hkcdPlanarGeometry_3

// @f4 0x141f19af0
namespace ns_hkcdPlanarGeometryPredicates_computeApproxDet3 {
// An out-of-line copy of the prelude's inline hkcdPlanarGeometryPredicates::computeApproxDet3 (the real name already
// belongs to the inline in the shared header).
// src: PC_PDB_2019 0x141f19af0
hkBool32 hkcdPlanarGeometryPredicates_computeApproxDet3(const hkcdPlanarGeometryPrimitives::Plane& planeA, const hkcdPlanarGeometryPrimitives::Plane& planeB,
                       const hkcdPlanarGeometryPrimitives::Plane& planeC, hkVector4dComparison& det3LessZero,
                       hkVector4dComparison& det3EqualZero)
{
    hkVector4d nBC;             nBC.setCross(planeB.getApproxEquation(), planeC.getApproxEquation());
    const hkSimdDouble64 det3   = nBC.dot<3>(planeA.getApproxEquation());
    hkSimdDouble64 absDet3;     absDet3.setAbs(det3);

    det3LessZero    = det3.lessZero();
    det3EqualZero.set<hkVector4ComparisonMask::MASK_NONE>();
    return absDet3.isGreaterEqual(hkSimdDouble64::fromFloat((19.0f * 0.000000059604644775390625f)));
}
}   // namespace ns_hkcdPlanarGeometryPredicates_computeApproxDet3

// @f4 0x141f1cf70
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkVector4d_distanceTo {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// src: PC_PDB_2019 0x141f1cf70
hkSimdDouble64& hkVector4dDistanceTo(const hkVector4d& point, hkSimdDouble64& result, const hkVector4d& other)
{
    result = point.distanceTo(other);
    return result;
}
}   // namespace ns_hkVector4d_distanceTo
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f1d000
namespace ns_hkVector4d_distanceToSquared {
class hkQuadDouble64
{
public:
    __m128d m_lo;
    __m128d m_hi;
};

class hkSimdDouble64
{
public:
    hkSimdDouble64() {}
    hkSimdDouble64(__m128d real) : m_real(real) {}
    __m128d m_real;
};

class hkVector4d
{
public:
    hkQuadDouble64 m_quad;

    hkSimdDouble64 distanceToSquared(const hkVector4d& p) const;
};

// src: PC_PDB_2019 0x141f1d000
hkSimdDouble64 hkVector4d::distanceToSquared(const hkVector4d& p) const
{
    __declspec(align(32)) double w[4];
    w[0] = 0.0;
    w[1] = 0.0;
    w[2] = 0.0;
    w[3] = 0.0;
    __m128d lo = _mm_sub_pd(m_quad.m_lo, p.m_quad.m_lo);
    __m128d hi = _mm_sub_pd(m_quad.m_hi, p.m_quad.m_hi);
    lo = _mm_mul_pd(lo, lo);
    hi = _mm_mul_pd(hi, hi);
    __m128d r = _mm_unpacklo_pd(lo, lo);
    __m128d y = _mm_unpackhi_pd(lo, lo);
    __m128d z = _mm_unpacklo_pd(hi, hi);
    r = _mm_add_pd(r, y);
    r = _mm_add_pd(r, z);
    return hkSimdDouble64(r);
}
}   // namespace ns_hkVector4d_distanceToSquared

// @f4 0x141f1d150
namespace ns_hkArray_expandBy_hkcdPlanarGeometry {
// src: placeholder name hkArray_expandBy_hkcdPlanarGeometry (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkElemStub { char bytes[4]; };
struct hkArrayStub {
    hkElemStub *data; int size; int capacityAndFlags;
    hkElemStub *hkArray_expandBy_hkcdPlanarGeometry(int n);
};
hkElemStub *hkArrayStub::hkArray_expandBy_hkcdPlanarGeometry(int n)
{
    int oldSize = size;
    int newSize = oldSize + n;
    int cap = capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int want = cap * 2;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newSize < want ? want : newSize, 4);
    }
    hkElemStub *p = data + oldSize;
    size += n;
    return p;
}
}   // namespace ns_hkArray_expandBy_hkcdPlanarGeometry

// @f4 0x141f1d1c0
namespace ns_hkArray_hkVector4d_hkContainerHeapAllocator_expandOne {
struct Entry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct EntryArray
{
    Entry* data;
    int32_t size;
    uint32_t flags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, EntryArray* array, uint32_t count);

Entry* hkArray_hkVector4d_hkContainerHeapAllocator_expandOne(EntryArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x20);

    return array->data + array->size++;
}
}   // namespace ns_hkArray_hkVector4d_hkContainerHeapAllocator_expandOne

// @f4 0x141f1d680
namespace ns_hkcdPlanarGeometryPolygonCollection_freePolygon {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace hkcdPlanarGeometryPrimitives {
template <int NumBits>
class Collection : public hkReferencedObject {
public:
    void blockFree(unsigned index, unsigned count);

protected:
    enum { EndOfBlock = 0x20000000 };
    hkArray<unsigned, hkContainerHeapAllocator> m_storage;
};
}

class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<28> {
public:
    struct CellIdDiscriminant;
    typedef hkHandle<unsigned, 0, CellIdDiscriminant> CellId;
    void freeCell(CellId cell);
};

// src: PC_PDB_2019 0x141f1d680
void hkcdConvexCellsCollection::freeCell(CellId cell)
{
    const unsigned first = cell.value();
    unsigned end = first;
    const unsigned* words = m_storage.begin() + first;
    unsigned flags;
    do {
        flags = *words++ & EndOfBlock;
        ++end;
    } while (!flags);
    blockFree(first, end - first);
}
}   // namespace ns_hkcdPlanarGeometryPolygonCollection_freePolygon

// @f4 0x141f1db20
namespace ns_hkcdPlanarGeometryPlanesCollection_getPlane {
// src: Havok 2014.1 SDK (hk2014_1_0_r1), Source/Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPlanesCollection.inl:13
// getPlane. Types from the shared hkPlanarPrelude.h; the collection class is not in any shared header, so only what getPlane
// touches is declared here, at the offsets the game uses: the planes array at +0x20 (the game's `add rax, [rcx + 0x20]`).
// Written as a free function taking the object pointer: the same call a const member makes (this in rcx, the plane id in edx,
// the output reference in r8), and it keeps the target out of line, which the game's copy is.

typedef hkcdPlanarGeometryPrimitives::Plane Plane;

class hkcdPlanarGeometryPlanesCollection
{
public:
    typedef hkHandle<hkUint32, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

    char m_pad[0x20];          // hkReferencedObject (0x10) and m_offsetAndScale (0x10), untouched by getPlane
    hkArray<Plane> m_planes;   // +0x20
};

void hkcdPlanarGeometryPlanesCollection_getPlane(const hkcdPlanarGeometryPlanesCollection* self, hkcdPlanarGeometryPlanesCollection::PlaneId planeId,
                   Plane& planeOut)
{
    const int idx = planeId.value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
    const Plane& p = self->m_planes[idx];

    if (planeId.value() & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG)
    {
        planeOut.setOpposite(p);
    }
    else
    {
        planeOut = p;
    }
}
}   // namespace ns_hkcdPlanarGeometryPlanesCollection_getPlane

// @f4 0x141f1dfc0
namespace ns_hkSimdInt_128_increment {
extern const __m128i xmm_80000000800000008000000080000000;

void hkSimdInt_128_increment(__m128i* value)
{
    __m128i sign = xmm_80000000800000008000000080000000;
    __m128i v = *value;

    __m128i carry = _mm_srli_si128(sign, 12);
    carry = _mm_srli_epi32(carry, 31);
    carry = _mm_add_epi64(carry, v);

    __m128i xored = _mm_xor_si128(v, sign);
    __m128i carryXor = _mm_xor_si128(carry, sign);

    __m128i gt1 = _mm_cmpgt_epi32(xored, carryXor);
    __m128i gt2 = _mm_cmpgt_epi32(carryXor, xored);

    __m128i shuffled2 = _mm_shuffle_epi32(gt2, 0xf5);
    __m128i shuffled1 = _mm_shuffle_epi32(gt1, 0xb1);
    __m128i combined = _mm_or_si128(shuffled1, gt1);
    __m128i masked = _mm_andnot_si128(shuffled2, combined);

    __m128i shifted = _mm_srli_epi64(masked, 0x3f);
    shifted = _mm_slli_si128(shifted, 8);
    __m128i result = _mm_add_epi64(shifted, carry);

    *value = result;
}
}   // namespace ns_hkSimdInt_128_increment

// @f4 0x141f1e460
namespace ns_hkArray_pushBack_hkcdPlanarGeometryPrimitives_Plane {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

namespace hkcdPlanarGeometryPrimitives
{
    __declspec(align(16)) struct Plane
    {
        unsigned char m_data[64];
    };
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void pushBack(const Element& e);
};

// src: PC_PDB_2019 0x141f1e460
template <>
void hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator>::pushBack(const hkcdPlanarGeometryPrimitives::Plane& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkcdPlanarGeometryPrimitives::Plane));
    }
    new (m_data + m_size) hkcdPlanarGeometryPrimitives::Plane(e);
    ++m_size;
}
}   // namespace ns_hkArray_pushBack_hkcdPlanarGeometryPrimitives_Plane

// @f4 0x141f1e570
namespace ns_hkArray_hkVector4d_hkContainerHeapAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141f1e570 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141f1e570
template <>
hkResult hkArray<Elem, Alloc_141f1e570>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_141f1e570::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_hkVector4d_hkContainerHeapAllocator_reserve

// @f4 0x141f1ef30
namespace ns_hkcdMathErrorBoundsCalculator_Scalar_setAdd {
struct hkcdMathErrorBoundsCalculator {
    struct Scalar {
        __m128d m_val;
        __m128d m_err;
        void setAdd(Scalar const& vA, Scalar const& vB);
    };
};

// src: PC_PDB_2019 0x141f1ef30
void hkcdMathErrorBoundsCalculator::Scalar::setAdd(hkcdMathErrorBoundsCalculator::Scalar const& vA, hkcdMathErrorBoundsCalculator::Scalar const& vB)
{
    __m128d sum = _mm_add_pd(vA.m_val, vB.m_val);
    this->m_val = sum;

    __declspec(align(32)) double buf[2];
    _mm_store_sd(buf, sum);
    uint64_t mag;
    memcpy(&mag, buf, sizeof(mag));
    mag &= 0x7ff0000000000000ULL;
    mag -= 0x340000000000000ULL;
    if ((int64_t)mag < 0) mag = 0;
    memcpy(buf, &mag, sizeof(mag));
    __m128d err = _mm_shuffle_pd(_mm_load_sd(buf), _mm_load_sd(buf), 0);
    this->m_err = err;
    this->m_err = _mm_add_pd(vA.m_err, this->m_err);
    this->m_err = _mm_add_pd(vB.m_err, this->m_err);
}
}   // namespace ns_hkcdMathErrorBoundsCalculator_Scalar_setAdd

// @f4 0x141f1efb0
namespace ns_hkcdMathErrorBoundsCalculator_Vector_setAdd {
// src: PC_PDB_2019 0x141f1efb0

// hkcdMathErrorBoundsCalculator::Vector::setAdd
void hkcdMathErrorBoundsCalculator_Vector_setAdd(hkcdMathErrorBoundsCalculator::Vector& result,
                   const hkcdMathErrorBoundsCalculator::Vector& vA,
                   const hkcdMathErrorBoundsCalculator::Vector& vB)
{
	result.m_val.setAdd(vA.m_val, vB.m_val);
	hkcdMathErrorBoundsCalculator::ulp(result.m_val, result.m_err);
	result.m_err.add(vA.m_err);
	result.m_err.add(vB.m_err);
}
}   // namespace ns_hkcdMathErrorBoundsCalculator_Vector_setAdd
