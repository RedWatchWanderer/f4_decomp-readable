// Functions of Havok/physics/internal/classes/reflections/InternalhknpCompoundShapeInternalsReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141996b60
namespace ns_finishLoadedObjecthknpCompoundShapeInternalsKeyMask {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hknpCompoundShapeInternalsKeyMask_vftable;

void finishLoadedObjecthknpCompoundShapeInternalsKeyMask(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpCompoundShapeInternalsKeyMask_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthknpCompoundShapeInternalsKeyMask

// @f4 0x141996b80
namespace ns_cleanupLoadedObjecthknpCompoundShapeInternalsKeyMask {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpCompoundShapeInternalsKeyMask(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpCompoundShapeInternalsKeyMask

// @f4 0x141996b90
namespace ns_getVtablehknpCompoundShapeInternalsKeyMask {
extern unsigned char hknpCompoundShapeInternalsKeyMask_vftable[];

void* getVtablehknpCompoundShapeInternalsKeyMask()
{
    return hknpCompoundShapeInternalsKeyMask_vftable;
}
}   // namespace ns_getVtablehknpCompoundShapeInternalsKeyMask

// @f4 0x141996ba0
namespace ns_finishLoadedObjecthknpDynamicCompoundShapeData {
extern uint8_t hknpDynamicCompoundShapeData_vftable;

void finishLoadedObjecthknpDynamicCompoundShapeData(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpDynamicCompoundShapeData_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthknpDynamicCompoundShapeData

// @f4 0x141996bc0
namespace ns_cleanupLoadedObjecthknpDynamicCompoundShapeData {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpDynamicCompoundShapeData(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpDynamicCompoundShapeData

// @f4 0x141996bd0
namespace ns_getVtablehknpDynamicCompoundShapeData {
extern unsigned char hknpDynamicCompoundShapeData_vftable[];

void* getVtablehknpDynamicCompoundShapeData()
{
    return hknpDynamicCompoundShapeData_vftable;
}
}   // namespace ns_getVtablehknpDynamicCompoundShapeData

// @f4 0x141996be0
namespace ns_finishLoadedObjecthknpDynamicCompoundShapeTree {
// A minimal reflection helper for the compound-shape tree. The finish hook is a virtual
// override: it has no work to do once the object's vtable is set up.
class hknpDynamicCompoundShapeTreeReflection {
public:
    virtual void finishLoadedObjecthknpDynamicCompoundShapeTree();
};

// src: PC_PDB_2019 0x141996be0
void hknpDynamicCompoundShapeTreeReflection::finishLoadedObjecthknpDynamicCompoundShapeTree() {}
}   // namespace ns_finishLoadedObjecthknpDynamicCompoundShapeTree

// @f4 0x141996bf0
namespace ns_cleanupLoadedObjecthknpDynamicCompoundShapeTree {
// src: PC_PDB_2019 0x140060630 (twin 0x141996bf0)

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
}   // namespace ns_cleanupLoadedObjecthknpDynamicCompoundShapeTree

// @f4 0x141996c60
namespace ns_finishLoadedObjecthknpStaticCompoundShapeData {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hknpStaticCompoundShapeData_vftable;

void finishLoadedObjecthknpStaticCompoundShapeData(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpStaticCompoundShapeData_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthknpStaticCompoundShapeData

// @f4 0x141996c80
namespace ns_cleanupLoadedObjecthknpStaticCompoundShapeData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpStaticCompoundShapeData(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpStaticCompoundShapeData

// @f4 0x141996c90
namespace ns_getVtablehknpStaticCompoundShapeData {
extern unsigned char hknpStaticCompoundShapeData_vftable[];

void* getVtablehknpStaticCompoundShapeData()
{
    return hknpStaticCompoundShapeData_vftable;
}
}   // namespace ns_getVtablehknpStaticCompoundShapeData

// @f4 0x141996ca0
namespace ns_finishLoadedObjecthknpStaticCompoundShapeTree {
// Nothing to finish for a static compound shape tree.
// src: PC_PDB_2019 0x141996ca0
void finishLoadedObjecthknpStaticCompoundShapeTree()
{
}
}   // namespace ns_finishLoadedObjecthknpStaticCompoundShapeTree

// @f4 0x141996cb0
namespace ns_cleanupLoadedObjecthknpStaticCompoundShapeTree {
// src: PC_PDB_2019 0x141996cb0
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

struct Elem
{
	char m_pad[6];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141996cb0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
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

template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_cleanupLoadedObjecthknpStaticCompoundShapeTree

// @f4 0x141996d10
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_InternalhknpCompoundShapeInternalsReflec {
// src: PC_PDB_2019 0x141996d10

class hkVector4f {
public:
    __m128 m_quad;
    hkVector4f() {}
    hkVector4f(const hkVector4f& o) : m_quad(o.m_quad) {}
    hkVector4f& operator=(const hkVector4f& o) { m_quad = o.m_quad; return *this; }
};

class hkSimdFloat32 {
public:
    __m128 m_real;
    hkSimdFloat32() {}
    hkSimdFloat32(const hkSimdFloat32& o) : m_real(o.m_real) {}
    hkSimdFloat32& operator=(const hkSimdFloat32& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkTransformf {
public:
    hkMatrix3f m_rotation;
    hkVector4f m_translation;

    void setInverse(const hkTransformf& t) {
        __m128i z = _mm_setzero_si128();
        __m128i s = _mm_insert_epi16(z, 0x8000, 1);
        __m128 c0 = t.m_rotation.m_col0.m_quad;
        __m128 c1 = t.m_rotation.m_col1.m_quad;
        __m128 c2 = t.m_rotation.m_col2.m_quad;
        __m128 r2 = _mm_unpackhi_ps(c0, c1);
        __m128 r0 = _mm_unpacklo_ps(c0, c1);
        __m128 row2 = _mm_shuffle_ps(r2, c2, _MM_SHUFFLE(3, 2, 1, 0));
        m_rotation.m_col2.m_quad = row2;
        __m128 row0 = _mm_movelh_ps(r0, c2);
        __m128 row1 = _mm_shuffle_ps(_mm_movehl_ps(row0, r0), c2, _MM_SHUFFLE(3, 1, 1, 0));
        m_rotation.m_col0.m_quad = row0;
        m_rotation.m_col1.m_quad = row1;
        __m128 negT = _mm_xor_ps(_mm_castsi128_ps(_mm_shuffle_epi32(s, 0)), t.m_translation.m_quad);
        __m128 tx = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 ty = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 tz = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(2, 2, 2, 2));
        m_translation.m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(ty, row1), _mm_mul_ps(tx, row0)), _mm_mul_ps(tz, row2));
    }
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint16_t unk02;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery {
    void* m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
    uint8_t unk19[7];
};

class hknpShape;
class hknpBody;
class hknpTriangleShape;

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    const hknpShape* m_shape;
    float m_maxDistance;
    uint32_t unk2c;
    const hknpBody* m_body;
};

struct hknpShapeQueryInfo {
    uint8_t unk00[0x60];
};

struct hknpCollisionQueryContext {
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

extern "C" hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector {
public:
    virtual void vf00();
    int32_t m_hints;
    uint32_t unk0c;
    hkSimdFloat32 m_earlyOutThreshold;

    hknpCollisionQueryCollector() {
        m_hints = 0;
        m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
    }
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    virtual void vf00();
    hknpCollisionQueryCollector* m_childCollector;

    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child)
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }
};

extern "C" void hknpClosestPointFuncs_compoundVsShape_InternalhknpCompoundShapeInternalsReflec(
    hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector);

template <typename T>
static inline void hkSwap(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

void hknpClosestPointFuncs_getClosestPointsFlipped_InternalhknpCompoundShapeInternalsReflec(
    hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkTransformf queryToTarget;
    queryToTarget.setInverse(targetToQuery);

    hknpClosestPointsQuery flippedQuery(query);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
    flippedQuery.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    flippedQuery.m_filterData.m_userData = targetShapeFilterData.m_userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hknpTriangleShape* tmp = queryContext->m_queryTriangle;
    queryContext->m_queryTriangle = queryContext->m_targetTriangle;
    queryContext->m_targetTriangle = tmp;

    hknpClosestPointFuncs_compoundVsShape_InternalhknpCompoundShapeInternalsReflec(
        queryContext,
        flippedQuery,
        targetShapeInfo,
        query.m_shape,
        query.m_filterData,
        queryShapeInfo,
        queryToTarget,
        !queryAndTargetSwapped,
        &flippedCollector);

    hkSwap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_InternalhknpCompoundShapeInternalsReflec
