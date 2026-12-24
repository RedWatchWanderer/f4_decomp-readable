// Functions of Havok/physics/internal/collide/shape/composite/compound/static/hknpStaticCompoundShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141543450
namespace ns_hknpStaticCompoundShape_getClosestPointsImpl {
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;

        __forceinline void setTime() { m_time0 = static_cast<hkUint32>(__rdtsc()); }
    };

    __forceinline static hkMonitorStream& getInstance();
    __forceinline hkBool32 memoryAvailable() const { return m_end < m_capacityMinusEpsilon; }
    __forceinline char* getEnd() const { return m_end; }
    __forceinline void setEnd(char* end) { m_end = end; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinusEpsilon;
};

extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;   // per-thread monitor stream

__forceinline hkMonitorStream& hkMonitorStream::getInstance() { return *hkMonitorStream_m_instance.getData(); }

namespace hknpShapeType { enum Enum : int; }
class hkRefCountedProperties;
class hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCollisionFilter;
struct hknpBody;

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};

template <class T>
struct hknpSparseCompactMap
{
    hkUint32 m_secondaryKeyMask;
    hkUint32 m_secondaryKeyBits;
    hkArray<hkUint16> m_primaryKeyToIndex;
    hkArray<T> m_valueAndSecondaryKeys;
};

class hknpCompositeShape : public hknpShape
{
public:
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
    hkUint32 m_shapeTagCodecInfo;
};

struct hknpShapeInstance;
struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

template <class T, class Id, int BlockSize, class Operations>
class hkFreeListArray
{
public:
    hkArray<T> m_elements;
    int m_firstFree;
};

struct hknpShapeSignals
{
    void* m_shapeMutated;
    void* m_shapeDestroyed;
};

class hknpCompoundShape : public hknpCompositeShape
{
public:
    hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance> m_instances;
    hkAabb m_aabb;
    hkBool m_isMutable;
    hknpShapeSignals m_mutationSignals;
};

namespace hkcdStaticTree { struct DynamicStorage5; }
struct hknpStaticCompoundShapeTree
{
    hkArray<hkUint8> m_nodes;
};

class hknpStaticCompoundShapeData : public hkReferencedObject
{
public:
    hknpStaticCompoundShapeTree m_aabbTree;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpMaterialIdDiscriminant;
struct hknpQueryFilterData
{
    hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpCollisionQuery
{
    const hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpStaticCompoundShape : public hknpCompoundShape
{
public:
    static void getClosestPointsImpl(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpStaticCompoundShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

    hknpStaticCompoundShapeData* m_boundingVolumeData;
};

class hknpStaticCompoundShapeInternals;
template <class Internals>
struct hknpCompoundShapeInternals
{
    template <int UseMask>
    struct ClosestPointsToConvexQuery
    {
        const hknpStaticCompoundShape* m_shape;
        const hknpShapeKeyMask* m_shapeKeyMask;
        hknpCollisionQueryContext* m_queryContext;
        const hknpClosestPointsQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_shapeTagCodec;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hkTransformf m_queryToTarget;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector* m_collector;
    };

    template <int UseMask>
    static void getClosestPointsImpl(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpStaticCompoundShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);
};

namespace hkcdTreeQueriesStacks { struct Dynamic; }
template <class Stack, int StackSize, int Flags>
struct hkcdTreeQueries
{
    template <class Tree, class Query>
    static hkSimdFloat32 closest(const Tree& tree, const hkAabb& aabb, Query& query, const hkSimdFloat32& maxDistanceSquared);
};

template <class Internals>
template <int UseMask>
__forceinline void hknpCompoundShapeInternals<Internals>::getClosestPointsImpl(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpStaticCompoundShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hkMonitorStream& mStream = hkMonitorStream::getInstance();
    if (mStream.memoryAvailable())
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
        h->m_commandAndMonitor = "TtCompoundGetClosestPoints";
        h->setTime();
        mStream.setEnd(reinterpret_cast<char*>(h + 1));
    }

    ClosestPointsToConvexQuery<UseMask> visitor;
    visitor.m_shape = targetShape;
    visitor.m_shapeKeyMask = targetShapeInfo.m_shapeKeyMask;
    visitor.m_queryContext = queryContext;
    visitor.m_query = &query;
    visitor.m_queryShapeInfo = &queryShapeInfo;
    visitor.m_targetShapeInfo = &targetShapeInfo;
    visitor.m_shapeTagCodec = queryContext->m_shapeTagCodec;
    visitor.m_targetShapeFilterData = &targetShapeFilterData;
    visitor.m_queryToTarget = queryToTarget;
    visitor.m_queryAndTargetSwapped = queryAndTargetSwapped;
    visitor.m_collector = collector;

    const hkVector4f& scale = queryShapeInfo.m_shapeScale;
    hkTransformf scaledQueryToTarget;
    scaledQueryToTarget.getColumn(0).setMul(scale.getComponent<0>(), visitor.m_queryToTarget.getColumn(0));
    scaledQueryToTarget.getColumn(1).setMul(scale.getComponent<1>(), visitor.m_queryToTarget.getColumn(1));
    scaledQueryToTarget.getColumn(2).setMul(scale.getComponent<2>(), visitor.m_queryToTarget.getColumn(2));
    scaledQueryToTarget.getTranslation().setAdd(queryShapeInfo.m_shapeScaleOffset, visitor.m_queryToTarget.getTranslation());

    hkAabb queryAabb;
    query.m_shape->calcAabb(scaledQueryToTarget, queryAabb);

    hkSimdFloat32 maxDistance;
    maxDistance.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), collector->m_earlyOutThreshold);
    hkSimdFloat32 maxDistanceSquared;
    maxDistanceSquared.setMul(maxDistance, maxDistance);

    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::closest(
        targetShape->m_boundingVolumeData->m_aabbTree, queryAabb, visitor, maxDistanceSquared);

    if (mStream.memoryAvailable())
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
        h->m_commandAndMonitor = "Et";
        h->setTime();
        mStream.setEnd(reinterpret_cast<char*>(h + 1));
    }
}

// src: PC_PDB_2019 0x141543450
void hknpStaticCompoundShape::getClosestPointsImpl(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpStaticCompoundShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (targetShapeInfo.m_shapeKeyMask)
    {
        hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::getClosestPointsImpl<1>(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData,
            targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    }
    else
    {
        hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::getClosestPointsImpl<0>(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData,
            targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    }
}
}   // namespace ns_hknpStaticCompoundShape_getClosestPointsImpl

// @f4 0x141543e80
namespace ns_hknpClosestPointFuncs_convexVsConvex_hknpStaticCompoundShape {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void initEmpty()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void FreeScaledVerts(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f g_vectorfConstants_2_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_38_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_3_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_33_m128_f32_0;
extern "C" const float real_3fb33333;

extern "C" const __m128 hkMath_hkSse_floatThree;
extern "C" const __m128 hkMath_hkSse_floatHalf;

static __forceinline void Dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}


struct hknpCollisionQueryContext;

namespace anon {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x141543e80
void convexVsConvex(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexB = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexB->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexB->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_38_m128_f32_0);
        hkVector4f hi; hi.setXYZ_W(g_vectorfConstants_3_m128_f32_0, g_vectorfConstants_33_m128_f32_0);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        Dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; Dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; Dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f q0; q0.setSubMul(d0, e0, t.getComponent<0>());
            hkVector4f q1; q1.setSubMul(d1, e1, t.getComponent<1>());
            hkVector4f q2; q2.setSubMul(d2, e2, t.getComponent<2>());

            hkSimdFloat32 l1 = q1.dot<3>(q1);
            hkSimdFloat32 l0 = q0.dot<3>(q0);
            hkVector4f q01; q01.setSelect(l0.less(l1), q0, q1);
            hkSimdFloat32 lb = q01.dot<3>(q01);
            hkSimdFloat32 l2 = q2.dot<3>(q2);
            q01.setSelect(lb.less(l2), q01, q2);
            closest.m_quad = _mm_sub_ps((&p.m_quad)[0], q01.m_quad);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(hkMath_hkSse_floatThree, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = real_3fb33333;
        input.m_coreCollisionTolerance.m_real = g_vectorfConstants_33_m128_f32_0.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.initEmpty();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon
}   // namespace ns_hknpClosestPointFuncs_convexVsConvex_hknpStaticCompoundShape

// @f4 0x141549550
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpStaticCompoundShape {
// src: PC_PDB_2019 0x141549550
// hkcdTreeQueries<Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0>>
// ::processChildren, reached through IfProcessChildren<...>::call / ::Member::call (all forced inline).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

struct hknpStaticCompoundShapeInternals;

// Private stand-in: a bit field whose word storage pointer sits at +0x20.
struct hknpInstanceFilterStandIn
{
    __forceinline int get(int index) const
    {
        return (m_words[index / 32] >> (index % 32)) & 1;
    }

    hkUint8 m_pad0[0x20];
    hkUint32* m_words;
};
template <typename T>
struct hknpCompoundShapeInternals
{
    // Private stand-in: only the collector pointer (+0x48) is read here.
    // Private stand-in: the optional instance filter (+0x08) and the collector pointer (+0x48) are read here.
    template <int N>
    struct ShapeCast
    {
        hkUint8 m_pad0[0x8];
        const hknpInstanceFilterStandIn* m_instanceFilter;
        hkUint8 m_pad10[0x38];
        hknpCollisionQueryCollector* m_collector;
    };
};

// Private stand-in: the ray-vs-AABB slab test of the AABB cast (entry clamped at 0, exit at the early-out fraction).
__forceinline bool hkcdIntersectRayAabbStandIn(const hkcdRay& ray, const hkAabb& aabb, const hkSimdReal& earlyOutHitFraction,
    hkSimdReal& entryOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    hkVector4 tMax; tMax.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
    hkSimdReal exit; exit.setMin(tMax.horizontalMin<3>(), earlyOutHitFraction);
    return entryOut.isLessEqual(exit);
}

// Private stand-in: a null filter enables every instance.
template <typename Q, typename NC>
__forceinline hkBool32 hknpIsInstanceEnabledStandIn(const Q& q, const NC& c)
{
    return !q.m_instanceFilter || q.m_instanceFilter->get(c.m_instanceId);
}

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis6;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
    };

    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes, the node AABB first).
        struct Slot
        {
            hkAabb m_aabb;
            int m_instanceId;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };
};

struct hkcdStaticMeshTreeBase
{
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
    };
};

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
{
};

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children) const
        {
            const NODE_CONTEXT& c0 = children[0];
            const NODE_CONTEXT& c1 = children[1];
            hkAabb aabbs[2];
            aabbs[0].m_min.setSub(c0.m_aabb.m_min, m_halfExtent);
            aabbs[0].m_max.setAdd(c0.m_aabb.m_max, m_halfExtent);
            aabbs[1].m_min.setSub(c1.m_aabb.m_min, m_halfExtent);
            aabbs[1].m_max.setAdd(c1.m_aabb.m_max, m_halfExtent);

            hkSimdReal entry0, entry1;
            const int hit0 = hkcdIntersectRayAabbStandIn(m_ray, aabbs[0], this->m_query->m_collector->m_earlyOutHitFraction, entry0) ? (hknpIsInstanceEnabledStandIn(*this->m_query, c0) ? 1 : 0) : 0;
            const int hit1 = hkcdIntersectRayAabbStandIn(m_ray, aabbs[1], this->m_query->m_collector->m_earlyOutHitFraction, entry1) ? (hknpIsInstanceEnabledStandIn(*this->m_query, c1) ? 2 : 0) : 0;
            const int result = hit0 | hit1;
            if (result == 3)
            {
                m_selectResult = (bool)entry1.isLess(entry0);
            }
            return result;
        }

        hkcdRay m_ray;
        hkVector4 m_halfExtent;
        mutable int m_selectResult;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<1>> AabbCastWrapperFiltered;

template <>
template <>
template <>
int hkcdDynamicQueries64::IfProcessChildren<AabbCastWrapperFiltered, hknpStaticCompoundShapeTree>::Member::call<hknpStaticCompoundShapeTree::NodeContext>(
    AabbCastWrapperFiltered& q, const hknpStaticCompoundShapeTree::NodeContext* c)
{
    return q.processChildren<hknpStaticCompoundShapeTree>(c);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpStaticCompoundShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141549730
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpStaticCompoundShape_2 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> >,hknpStaticCompoundShapeTree>::Member::call<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext> (0x141549730, 328 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ??$call@UNodeContext@?$Tree@VDynamicStorage6@hkcdStaticTree@@@hkcdStaticTree@@@Member@?$IfProcessChildren@U?$AabbCastWrapperExternal@U?$ShapeCast@$0A@@?$hknpCompoundShapeInternals@VhknpStaticCompoundShapeInternals@@@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@UhknpStaticCompoundShapeTree@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@SAHAEAU?$AabbCastWrapperExternal@U?$ShapeCast@$0A@@?$hknpCompoundShapeInternals@VhknpStaticCompoundShapeInternals@@@@@2@PEBUNodeContext@?$Tree@VDynamicStorage6@hkcdStaticTree@@@hkcdStaticTree@@@Z
// signature:  public: static int __cdecl hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<struct hknpCompoundShapeInternals<class hknpStaticCompoundShapeInternals>::ShapeCast<0> >,struct hknpStaticCompoundShapeTree>::Member::call<struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage6>::NodeContext>(struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<struct hknpCompoundShapeInternals<class hknpStaticCompoundShapeInternals>::ShapeCast<0> > &,struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage6>::NodeContext const *)
// params:     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> > & q, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const * children
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    processChildren
// lines:      1 statement groups from the dev PDB line table (1.10.155 rva 0x1549720, relocations only)
//   +0x00..+0x147 hkcdtreequeriesinternals.inl:133  88 ins  INLINED from hkcdtreequeriesinternals.inl
//   statement order: 133
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hknpStaticCompoundShape.obj  (module hknpStaticCompoundShape.obj, compiler 17.0.61219.0, build_diff relocations only, tier high)
// source:     Havok/Physics/Physics/Collide/Shape/Composite/Compound/Static/hknpStaticCompoundShape.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_PHYSICS_BUILD HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_DISABLE_OLD_VECTOR4_INTERFACE _UNICODE UNICODE
// class hdr:  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133
// types:      51 defined here, 8 forward-declared, 3 enums
// enums:      hknpCollisionDispatchType::Enum, hknpShape::FlagsEnum, hknpShapeTagCodec::Type (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries;
template<class T0> class hknpSparseCompactMap;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkSignal1;
template<class T0, class T1, int V2> class hkPtrAndInt;
namespace hkcdStaticTree {
    template<class T0> struct DynamicStorage;
}
namespace hkcdStaticTree {
    template<class T0> class Tree;
}
template<class T0> struct hknpCompoundShapeInternals;
template<class T0> struct hkFreeListArrayElement;
class hkRefCountedProperties;
struct hkSignal;
struct hkSignal0;
struct hkSlot;
struct hkcdRay;
namespace hkcdStaticTree {
    struct Codec3Axis;
}
namespace hkcdStaticTree {
    struct Codec3Axis6;
}
namespace hkcdStaticTree {
    class DefaultTreeStorage6;
}
namespace hkcdStaticTree {
    class DynamicStorage6;
}
struct hkcdTreeQueriesStacks;
class hknpBody;
struct hknpCollisionDispatchType;
class hknpCollisionFilter;
struct hknpCollisionQuery;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCompositeShape;
class hknpCompoundShape;
struct hknpCompoundShapeInternalsKeyMask;
struct hknpCompoundShapeKeyMask;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeCastQuery;
struct hknpShapeInstance;
struct hknpShapeInstanceIdDiscriminant;
struct hknpShapeKeyMask;
struct hknpShapeKeyPath;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpStaticCompoundShape;
struct hknpStaticCompoundShapeData;
class hknpStaticCompoundShapeInternals;
struct hknpStaticCompoundShapeTree;
class hknpTriangleShape;
// havok/source/geometry/internal/types/hkcdray.h:26  (size 0x30)
struct hkcdRay
{
    hkVector4f m_origin;   // 0x0
    hkVector4f m_direction;   // 0x10
    hkVector4f m_invDirection;   // 0x20
};
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:32  (size 0x3)
    struct Codec3Axis
    {
        unsigned char m_xyz[3];   // 0x0
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:247  (size 0x6)
    struct Codec3Axis6 : public hkcdStaticTree::Codec3Axis
    {
        unsigned char m_hiData;   // 0x3
        unsigned short m_loData;   // 0x4
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:26  (size 0x10)
    template<> struct DynamicStorage<hkcdStaticTree::Codec3Axis6>
    {
        hkArray<hkcdStaticTree::Codec3Axis6,hkContainerHeapAllocator> m_nodes;   // 0x0
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:101  (size 0x10)
    class DynamicStorage6 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6>
    {
    public:
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:39  (size 0x30)
    template<> class Tree<hkcdStaticTree::DynamicStorage6> : public hkcdStaticTree::DynamicStorage6
    {
    public:
        struct NodeContext;
        struct Slot;
        // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:177  (size 0x30)
        struct Slot
        {
            hkAabb m_aabb;   // 0x0
            hkPadSpu<int> m_index;   // 0x20
        };
        // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:188  (size 0x40)
        struct NodeContext : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot
        {
            const hkcdStaticTree::Codec3Axis6* m_node;   // 0x30
        };
        hkAabb m_domain;   // 0x10
    };
}
// Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesstacks.inl:14  (size 0x1)
struct hkcdTreeQueriesStacks
{
    template<int V0, class T1> struct Dynamic;   // member template (instances are only named here)
};
// havok/source/common/base/container/freelistarray/hkfreelistarray.h:63  (size 0x18)
template<> struct hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance>
{
    hkArray<hkFreeListArrayElement<hknpShapeInstance>,hkContainerHeapAllocator> m_elements;   // 0x0
    int m_firstFree;   // 0x10
};
// havok/source/physics/physics/collide/shape/hknpshapetype.h:62  (size 0x1)
struct hknpCollisionDispatchType
{
    enum Enum {};   // enumerators are not in the PDB facts
};
// havok/source/physics/physics/collide/shape/hknpshape.h:45  (size 0x30)
class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum {};   // enumerators are not in the PDB facts
    hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;   // 0x10
    unsigned char m_numShapeKeyBits;   // 0x12
    hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;   // 0x13
    float m_convexRadius;   // 0x14
    unsigned __int64 m_userData;   // 0x18
    hkRefCountedProperties* m_properties;   // 0x20
    unsigned char pad_0028[0x8];
};
// havok/source/physics/physics/collide/shape/composite/hknpsparsecompactmap.h:32  (size 0x28)
template<> class hknpSparseCompactMap<unsigned short>
{
public:
    unsigned int m_secondaryKeyMask;   // 0x0
    unsigned int m_sencondaryKeyBits;   // 0x4
    hkArray<unsigned short,hkContainerHeapAllocator> m_primaryKeyToIndex;   // 0x8
    hkArray<unsigned short,hkContainerHeapAllocator> m_valueAndSecondaryKeys;   // 0x18
};
// havok/source/physics/physics/collide/shape/composite/hknpcompositeshape.h:20  (size 0x60)
class hknpCompositeShape : public hknpShape
{
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;   // 0x30
    unsigned int m_shapeTagCodecInfo;   // 0x58
};
// havok/source/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h:17  (size 0x80)
struct hknpShapeInstance
{
    hkTransformf m_transform;   // 0x0
    hkVector4f m_scale;   // 0x40
    hkRefPtr<hknpShape const > m_shape;   // 0x50
    unsigned short m_shapeTag;   // 0x58
    unsigned short m_destructionTag;   // 0x5a
    unsigned char m_padding[30];   // 0x5c
};
// havok/source/common/base/types/hkptrandint.h:14  (size 0x8)
template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
    unsigned __int64 m_ptrAndInt;   // 0x0
};
// havok/source/common/base/types/hksignalslots.h:37  (size 0x18)
struct hkSlot
{
    virtual ~hkSlot();   // the vptr at 0 (declared only)
    hkPtrAndInt<hkSlot,unsigned int,3> m_next;   // 0x8
    void* m_object;   // 0x10
};
// havok/source/common/base/types/hksignalslots.h:63  (size 0x8)
struct hkSignal
{
    hkPtrAndInt<hkSlot,unsigned int,3> m_slots;   // 0x0
};
// havok/source/common/base/types/hksignalslots.hxx:10  (size 0x8)
struct hkSignal0 : public hkSignal
{
};
// havok/source/common/base/types/hksignalslots.hxx:10  (size 0x8)
template<> struct hkSignal1<unsigned char> : public hkSignal
{
};
// havok/source/physics/physics/collide/shape/hknpshapesignals.h:17  (size 0x10)
class hknpShapeSignals
{
public:
    struct ShapeDestroyedSignal;
    struct ShapeMutatedSignal;
    // havok/source/physics/physics/collide/shape/hknpshapesignals.h:39  (size 0x8)
    struct ShapeMutatedSignal : public hkSignal1<unsigned char>
    {
    };
    // havok/source/physics/physics/collide/shape/hknpshapesignals.h:40  (size 0x8)
    struct ShapeDestroyedSignal : public hkSignal0
    {
    };
    hknpShapeSignals::ShapeMutatedSignal m_shapeMutated;   // 0x0
    hknpShapeSignals::ShapeDestroyedSignal m_shapeDestroyed;   // 0x8
};
// havok/source/physics/physics/collide/shape/composite/compound/hknpcompoundshape.h:65  (size 0xc0)
class hknpCompoundShape : public hknpCompositeShape
{
public:
    hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance> m_instances;   // 0x60
    hkAabb m_aabb;   // 0x80
    hkBool m_isMutable;   // 0xa0
    hknpShapeSignals m_mutationSignals;   // 0xa8
};
// havok/source/physics/physics/collide/shape/composite/compound/static/hknpstaticcompoundshape.h:22  (size 0xd0)
class hknpStaticCompoundShape : public hknpCompoundShape
{
public:
    hknpStaticCompoundShapeData* m_boundingVolumeData;   // 0xc0
};
// Havok/physics/internal/collide/shape/composite/compound/static/hknpstaticcompoundshapeinternals.h:18  (size 0xd0)
class hknpStaticCompoundShapeInternals : public hknpStaticCompoundShape
{
public:
};
// Havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h:338  (size 0xd0)
template<> struct hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals> : public hknpStaticCompoundShapeInternals
{
    // generic: one definition for 1 instance(s) here (hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::Accessor<0>)
    // Havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h:488  (size 0x10)
    template<int V0> struct Accessor
    {
        const hknpStaticCompoundShape* m_targetShape;   // 0x0
        const hknpCompoundShapeInternalsKeyMask* m_mask;   // 0x8
    };
    // generic: one definition for 1 instance(s) here (hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0>)
    // Havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h:814  (size 0x58)
    template<int V0> struct ShapeCast : public hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::Accessor<0>
    {
        hknpCollisionQueryContext* m_queryContext;   // 0x10
        const hknpShapeCastQuery* m_query;   // 0x18
        const hknpShapeQueryInfo* m_queryShapeInfo;   // 0x20
        const hknpQueryFilterData* m_targetShapeFilterData;   // 0x28
        const hknpShapeQueryInfo* m_targetShapeInfo;   // 0x30
        const hknpShapeTagCodec* m_targetShapeTagCodec;   // 0x38
        bool m_queryAndTargetSwapped;   // 0x40
        hknpCollisionQueryCollector* m_collector;   // 0x48
        hknpCollisionQueryCollector* m_startCollector;   // 0x50
    };
};
// Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.h:68  (size 0x1)
template<> struct hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>
{
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> >,hknpStaticCompoundShapeTree>)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:121  (size 0x1)
    template<class T0, class T1> struct IfProcessChildren
    {
        struct Member;
        // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133  (size 0x1)
        struct Member
        {
            // the target is a member template instance: static int call<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>(T0 & q, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const * children)
            template<class N> static int call(T0 & q, N const * children);
        };
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:485  (size 0x8)
    template<class T0> struct BaseWrapper
    {
        T0& m_query;   // 0x0
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:1108  (size 0x60)
    template<class T0> struct AabbCastWrapperExternal : public hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<T0 >
    {
        hkcdRay m_ray;   // 0x10
        hkVector4f m_halfExtent;   // 0x40
        int m_selectResult;   // 0x50
    };
};
// havok/source/common/base/types/properties/hkrefcountedproperties.h:19  (size 0x10)
class hkRefCountedProperties
{
public:
    struct Entry;
    hkArray<hkRefCountedProperties::Entry,hkContainerHeapAllocator> m_entries;   // 0x0
};
// havok/source/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h:142  (size 0x1)
struct hknpShapeInstanceIdDiscriminant
{
};
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:300  (size 0x30)
    class DefaultTreeStorage6 : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
    {
    public:
    };
}
// Havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h:27  (size 0x30)
struct hknpStaticCompoundShapeTree : public hkcdStaticTree::DefaultTreeStorage6
{
};
// Havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h:53  (size 0x40)
struct hknpStaticCompoundShapeData : public hkReferencedObject
{
    hknpStaticCompoundShapeTree m_aabbTree;   // 0x10
};
// havok/source/physics/physics/collide/shape/hknpshapekeymask.h:16  (size 0x8)
struct hknpShapeKeyMask : public hkBaseObject
{
};
// havok/source/physics/physics/collide/shape/composite/compound/hknpcompoundshape.h:203  (size 0x8)
struct hknpCompoundShapeKeyMask : public hknpShapeKeyMask
{
};
// Havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h:218  (size 0x30)
struct hknpCompoundShapeInternalsKeyMask : public hknpCompoundShapeKeyMask
{
    const hknpCompoundShape* m_shape;   // 0x8
    hkArray<hknpShapeKeyMask *,hkContainerHeapAllocator> m_instanceMasks;   // 0x10
    hkArray<unsigned int,hkContainerHeapAllocator> m_filter;   // 0x20
};
// havok/source/physics/physics/collide/query/hknpcollisionquery.h:65  (size 0x28)
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;   // 0x0
    const hknpShapeTagCodec* m_shapeTagCodec;   // 0x8
    hknpTriangleShape* m_queryTriangle;   // 0x10
    hknpTriangleShape* m_targetTriangle;   // 0x18
    unsigned int m_externallyAllocatedTriangles;   // 0x20
};
// havok/source/physics/physics/dynamics/material/hknpmaterialid.h:18  (size 0x2)
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
    hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/physics/hknptypes.h:397  (size 0x10)
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;   // 0x0
    hkPadSpu<unsigned int> m_collisionFilterInfo;   // 0x4
    hkPadSpu<unsigned __int64> m_userData;   // 0x8
};
// havok/source/physics/physics/collide/query/hknpcollisionquery.h:160  (size 0x20)
struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter *> m_filter;   // 0x0
    hknpQueryFilterData m_filterData;   // 0x8
    unsigned char m_levelOfDetail;   // 0x18
};
// havok/source/physics/physics/collide/query/hknpcollisionquery.h:213  (size 0x80)
struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<hknpShape const *> m_shape;   // 0x20
    hkcdRay m_ray;   // 0x30
    hkPadSpu<float> m_accuracy;   // 0x60
    hkPadSpu<float> m_startTolerance;   // 0x64
    hkPadSpu<float> m_hitTolerance;   // 0x68
    hkPadSpu<hknpBody const *> m_body;   // 0x70
};
// havok/source/physics/physics/hknptypes.h:138  (size 0x8)
struct hknpShapeKeyPath
{
    unsigned int m_key;   // 0x0
    int m_size;   // 0x4
};
// havok/source/physics/physics/collide/query/hknpcollisionquery.h:111  (size 0x60)
struct hknpShapeQueryInfo
{
    hkPadSpu<hknpBody const *> m_body;   // 0x0
    hkPadSpu<hknpShape const *> m_rootShape;   // 0x8
    hkPadSpu<hknpShape const *> m_parentShape;   // 0x10
    hknpShapeKeyPath m_shapeKeyPath;   // 0x18
    hkPadSpu<hkTransformf const *> m_shapeToWorld;   // 0x20
    hkPadSpu<hknpShapeKeyMask const *> m_shapeKeyMask;   // 0x28
    hkPadSpu<float> m_shapeConvexRadius;   // 0x30
    hkPadSpu<unsigned int> m_shapeIsScaled;   // 0x34
    hkPadSpu<unsigned int> m_shapeScaleMode;   // 0x38
    hkVector4f m_shapeScale;   // 0x40
    hkVector4f m_shapeScaleOffset;   // 0x50
};
// havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h:24  (size 0x18)
class hknpShapeTagCodec : public hkReferencedObject
{
public:
    enum Type {};   // enumerators are not in the PDB facts
    hkEnum<hknpShapeTagCodec::Type,unsigned char> m_type;   // 0x10
};
// havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h:17  (size 0x20)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    int m_hints;   // 0x8
    hkSimdFloat32 m_earlyOutThreshold;   // 0x10
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> >,hknpStaticCompoundShapeTree>::Member hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> >,hknpStaticCompoundShapeTree> hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0> hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 1 ? 1 : -1];
typedef hkcdTreeQueriesStacks hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 1 ? 1 : -1];
typedef hknpStaticCompoundShapeInternals hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 208 ? 1 : -1];
typedef hknpStaticCompoundShape hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 208 ? 1 : -1];
typedef char hkl_off5_m_boundingVolumeData[offsetof(hkl_t5, m_boundingVolumeData) == 192 ? 1 : -1];
typedef hknpCompoundShape hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 192 ? 1 : -1];
typedef char hkl_off6_m_instances[offsetof(hkl_t6, m_instances) == 96 ? 1 : -1];
typedef char hkl_off6_m_aabb[offsetof(hkl_t6, m_aabb) == 128 ? 1 : -1];
typedef char hkl_off6_m_isMutable[offsetof(hkl_t6, m_isMutable) == 160 ? 1 : -1];
typedef char hkl_off6_m_mutationSignals[offsetof(hkl_t6, m_mutationSignals) == 168 ? 1 : -1];
typedef hknpCompositeShape hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 96 ? 1 : -1];
typedef char hkl_off7_m_edgeWeldingMap[offsetof(hkl_t7, m_edgeWeldingMap) == 48 ? 1 : -1];
typedef char hkl_off7_m_shapeTagCodecInfo[offsetof(hkl_t7, m_shapeTagCodecInfo) == 88 ? 1 : -1];
typedef hknpShape hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 48 ? 1 : -1];
typedef char hkl_off8_m_flags[offsetof(hkl_t8, m_flags) == 16 ? 1 : -1];
typedef char hkl_off8_m_numShapeKeyBits[offsetof(hkl_t8, m_numShapeKeyBits) == 18 ? 1 : -1];
typedef char hkl_off8_m_dispatchType[offsetof(hkl_t8, m_dispatchType) == 19 ? 1 : -1];
typedef char hkl_off8_m_convexRadius[offsetof(hkl_t8, m_convexRadius) == 20 ? 1 : -1];
typedef char hkl_off8_m_userData[offsetof(hkl_t8, m_userData) == 24 ? 1 : -1];
typedef char hkl_off8_m_properties[offsetof(hkl_t8, m_properties) == 32 ? 1 : -1];
typedef hknpCollisionDispatchType hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 1 ? 1 : -1];
typedef hkRefCountedProperties hkl_t10;
typedef char hkl_size10[sizeof(hkl_t10) == 16 ? 1 : -1];
typedef char hkl_off10_m_entries[offsetof(hkl_t10, m_entries) == 0 ? 1 : -1];
typedef hknpSparseCompactMap<unsigned short> hkl_t11;
typedef char hkl_size11[sizeof(hkl_t11) == 40 ? 1 : -1];
typedef char hkl_off11_m_secondaryKeyMask[offsetof(hkl_t11, m_secondaryKeyMask) == 0 ? 1 : -1];
typedef char hkl_off11_m_sencondaryKeyBits[offsetof(hkl_t11, m_sencondaryKeyBits) == 4 ? 1 : -1];
typedef char hkl_off11_m_primaryKeyToIndex[offsetof(hkl_t11, m_primaryKeyToIndex) == 8 ? 1 : -1];
typedef char hkl_off11_m_valueAndSecondaryKeys[offsetof(hkl_t11, m_valueAndSecondaryKeys) == 24 ? 1 : -1];
typedef hknpShapeInstance hkl_t12;
typedef char hkl_size12[sizeof(hkl_t12) == 128 ? 1 : -1];
typedef char hkl_off12_m_transform[offsetof(hkl_t12, m_transform) == 0 ? 1 : -1];
typedef char hkl_off12_m_scale[offsetof(hkl_t12, m_scale) == 64 ? 1 : -1];
typedef char hkl_off12_m_shape[offsetof(hkl_t12, m_shape) == 80 ? 1 : -1];
typedef char hkl_off12_m_shapeTag[offsetof(hkl_t12, m_shapeTag) == 88 ? 1 : -1];
typedef char hkl_off12_m_destructionTag[offsetof(hkl_t12, m_destructionTag) == 90 ? 1 : -1];
typedef char hkl_off12_m_padding[offsetof(hkl_t12, m_padding) == 92 ? 1 : -1];
typedef hknpShapeInstanceIdDiscriminant hkl_t13;
typedef char hkl_size13[sizeof(hkl_t13) == 1 ? 1 : -1];
typedef hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance> hkl_t14;
typedef char hkl_size14[sizeof(hkl_t14) == 24 ? 1 : -1];
typedef char hkl_off14_m_elements[offsetof(hkl_t14, m_elements) == 0 ? 1 : -1];
typedef char hkl_off14_m_firstFree[offsetof(hkl_t14, m_firstFree) == 16 ? 1 : -1];
typedef hknpShapeSignals hkl_t15;
typedef char hkl_size15[sizeof(hkl_t15) == 16 ? 1 : -1];
typedef char hkl_off15_m_shapeMutated[offsetof(hkl_t15, m_shapeMutated) == 0 ? 1 : -1];
typedef char hkl_off15_m_shapeDestroyed[offsetof(hkl_t15, m_shapeDestroyed) == 8 ? 1 : -1];
typedef hknpShapeSignals::ShapeMutatedSignal hkl_t16;
typedef char hkl_size16[sizeof(hkl_t16) == 8 ? 1 : -1];
typedef hkSignal1<unsigned char> hkl_t17;
typedef char hkl_size17[sizeof(hkl_t17) == 8 ? 1 : -1];
typedef hkSignal hkl_t18;
typedef char hkl_size18[sizeof(hkl_t18) == 8 ? 1 : -1];
typedef char hkl_off18_m_slots[offsetof(hkl_t18, m_slots) == 0 ? 1 : -1];
typedef hkSlot hkl_t19;
typedef char hkl_size19[sizeof(hkl_t19) == 24 ? 1 : -1];
typedef char hkl_off19_m_next[offsetof(hkl_t19, m_next) == 8 ? 1 : -1];
typedef char hkl_off19_m_object[offsetof(hkl_t19, m_object) == 16 ? 1 : -1];
typedef hkPtrAndInt<hkSlot,unsigned int,3> hkl_t20;
typedef char hkl_size20[sizeof(hkl_t20) == 8 ? 1 : -1];
typedef char hkl_off20_m_ptrAndInt[offsetof(hkl_t20, m_ptrAndInt) == 0 ? 1 : -1];
typedef hknpShapeSignals::ShapeDestroyedSignal hkl_t21;
typedef char hkl_size21[sizeof(hkl_t21) == 8 ? 1 : -1];
typedef hkSignal0 hkl_t22;
typedef char hkl_size22[sizeof(hkl_t22) == 8 ? 1 : -1];
typedef hknpStaticCompoundShapeData hkl_t23;
typedef char hkl_size23[sizeof(hkl_t23) == 64 ? 1 : -1];
typedef char hkl_off23_m_aabbTree[offsetof(hkl_t23, m_aabbTree) == 16 ? 1 : -1];
typedef hknpStaticCompoundShapeTree hkl_t24;
typedef char hkl_size24[sizeof(hkl_t24) == 48 ? 1 : -1];
typedef hkcdStaticTree::DefaultTreeStorage6 hkl_t25;
typedef char hkl_size25[sizeof(hkl_t25) == 48 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage6 hkl_t26;
typedef char hkl_size26[sizeof(hkl_t26) == 16 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis6 hkl_t27;
typedef char hkl_size27[sizeof(hkl_t27) == 6 ? 1 : -1];
typedef char hkl_off27_m_hiData[offsetof(hkl_t27, m_hiData) == 3 ? 1 : -1];
typedef char hkl_off27_m_loData[offsetof(hkl_t27, m_loData) == 4 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis hkl_t28;
typedef char hkl_size28[sizeof(hkl_t28) == 3 ? 1 : -1];
typedef char hkl_off28_m_xyz[offsetof(hkl_t28, m_xyz) == 0 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6> hkl_t29;
typedef char hkl_size29[sizeof(hkl_t29) == 16 ? 1 : -1];
typedef char hkl_off29_m_nodes[offsetof(hkl_t29, m_nodes) == 0 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> hkl_t30;
typedef char hkl_size30[sizeof(hkl_t30) == 48 ? 1 : -1];
typedef char hkl_off30_m_domain[offsetof(hkl_t30, m_domain) == 16 ? 1 : -1];
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> hkl_t31;
typedef char hkl_size31[sizeof(hkl_t31) == 88 ? 1 : -1];
typedef char hkl_off31_m_queryContext[offsetof(hkl_t31, m_queryContext) == 16 ? 1 : -1];
typedef char hkl_off31_m_query[offsetof(hkl_t31, m_query) == 24 ? 1 : -1];
typedef char hkl_off31_m_queryShapeInfo[offsetof(hkl_t31, m_queryShapeInfo) == 32 ? 1 : -1];
typedef char hkl_off31_m_targetShapeFilterData[offsetof(hkl_t31, m_targetShapeFilterData) == 40 ? 1 : -1];
typedef char hkl_off31_m_targetShapeInfo[offsetof(hkl_t31, m_targetShapeInfo) == 48 ? 1 : -1];
typedef char hkl_off31_m_targetShapeTagCodec[offsetof(hkl_t31, m_targetShapeTagCodec) == 56 ? 1 : -1];
typedef char hkl_off31_m_queryAndTargetSwapped[offsetof(hkl_t31, m_queryAndTargetSwapped) == 64 ? 1 : -1];
typedef char hkl_off31_m_collector[offsetof(hkl_t31, m_collector) == 72 ? 1 : -1];
typedef char hkl_off31_m_startCollector[offsetof(hkl_t31, m_startCollector) == 80 ? 1 : -1];
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals> hkl_t32;
typedef char hkl_size32[sizeof(hkl_t32) == 208 ? 1 : -1];
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::Accessor<0> hkl_t33;
typedef char hkl_size33[sizeof(hkl_t33) == 16 ? 1 : -1];
typedef char hkl_off33_m_targetShape[offsetof(hkl_t33, m_targetShape) == 0 ? 1 : -1];
typedef char hkl_off33_m_mask[offsetof(hkl_t33, m_mask) == 8 ? 1 : -1];
typedef hknpCompoundShapeInternalsKeyMask hkl_t34;
typedef char hkl_size34[sizeof(hkl_t34) == 48 ? 1 : -1];
typedef char hkl_off34_m_shape[offsetof(hkl_t34, m_shape) == 8 ? 1 : -1];
typedef char hkl_off34_m_instanceMasks[offsetof(hkl_t34, m_instanceMasks) == 16 ? 1 : -1];
typedef char hkl_off34_m_filter[offsetof(hkl_t34, m_filter) == 32 ? 1 : -1];
typedef hknpCompoundShapeKeyMask hkl_t35;
typedef char hkl_size35[sizeof(hkl_t35) == 8 ? 1 : -1];
typedef hknpShapeKeyMask hkl_t36;
typedef char hkl_size36[sizeof(hkl_t36) == 8 ? 1 : -1];
typedef hknpCollisionQueryContext hkl_t37;
typedef char hkl_size37[sizeof(hkl_t37) == 40 ? 1 : -1];
typedef char hkl_off37_m_dispatcher[offsetof(hkl_t37, m_dispatcher) == 0 ? 1 : -1];
typedef char hkl_off37_m_shapeTagCodec[offsetof(hkl_t37, m_shapeTagCodec) == 8 ? 1 : -1];
typedef char hkl_off37_m_queryTriangle[offsetof(hkl_t37, m_queryTriangle) == 16 ? 1 : -1];
typedef char hkl_off37_m_targetTriangle[offsetof(hkl_t37, m_targetTriangle) == 24 ? 1 : -1];
typedef char hkl_off37_m_externallyAllocatedTriangles[offsetof(hkl_t37, m_externallyAllocatedTriangles) == 32 ? 1 : -1];
typedef hknpShapeCastQuery hkl_t38;
typedef char hkl_size38[sizeof(hkl_t38) == 128 ? 1 : -1];
typedef char hkl_off38_m_shape[offsetof(hkl_t38, m_shape) == 32 ? 1 : -1];
typedef char hkl_off38_m_ray[offsetof(hkl_t38, m_ray) == 48 ? 1 : -1];
typedef char hkl_off38_m_accuracy[offsetof(hkl_t38, m_accuracy) == 96 ? 1 : -1];
typedef char hkl_off38_m_startTolerance[offsetof(hkl_t38, m_startTolerance) == 100 ? 1 : -1];
typedef char hkl_off38_m_hitTolerance[offsetof(hkl_t38, m_hitTolerance) == 104 ? 1 : -1];
typedef char hkl_off38_m_body[offsetof(hkl_t38, m_body) == 112 ? 1 : -1];
typedef hknpCollisionQuery hkl_t39;
typedef char hkl_size39[sizeof(hkl_t39) == 32 ? 1 : -1];
typedef char hkl_off39_m_filter[offsetof(hkl_t39, m_filter) == 0 ? 1 : -1];
typedef char hkl_off39_m_filterData[offsetof(hkl_t39, m_filterData) == 8 ? 1 : -1];
typedef char hkl_off39_m_levelOfDetail[offsetof(hkl_t39, m_levelOfDetail) == 24 ? 1 : -1];
typedef hknpQueryFilterData hkl_t40;
typedef char hkl_size40[sizeof(hkl_t40) == 16 ? 1 : -1];
typedef char hkl_off40_m_materialId[offsetof(hkl_t40, m_materialId) == 0 ? 1 : -1];
typedef char hkl_off40_m_collisionFilterInfo[offsetof(hkl_t40, m_collisionFilterInfo) == 4 ? 1 : -1];
typedef char hkl_off40_m_userData[offsetof(hkl_t40, m_userData) == 8 ? 1 : -1];
typedef hknpMaterialId hkl_t41;
typedef char hkl_size41[sizeof(hkl_t41) == 2 ? 1 : -1];
typedef hkcdRay hkl_t42;
typedef char hkl_size42[sizeof(hkl_t42) == 48 ? 1 : -1];
typedef char hkl_off42_m_origin[offsetof(hkl_t42, m_origin) == 0 ? 1 : -1];
typedef char hkl_off42_m_direction[offsetof(hkl_t42, m_direction) == 16 ? 1 : -1];
typedef char hkl_off42_m_invDirection[offsetof(hkl_t42, m_invDirection) == 32 ? 1 : -1];
typedef hknpShapeQueryInfo hkl_t43;
typedef char hkl_size43[sizeof(hkl_t43) == 96 ? 1 : -1];
typedef char hkl_off43_m_body[offsetof(hkl_t43, m_body) == 0 ? 1 : -1];
typedef char hkl_off43_m_rootShape[offsetof(hkl_t43, m_rootShape) == 8 ? 1 : -1];
typedef char hkl_off43_m_parentShape[offsetof(hkl_t43, m_parentShape) == 16 ? 1 : -1];
typedef char hkl_off43_m_shapeKeyPath[offsetof(hkl_t43, m_shapeKeyPath) == 24 ? 1 : -1];
typedef char hkl_off43_m_shapeToWorld[offsetof(hkl_t43, m_shapeToWorld) == 32 ? 1 : -1];
typedef char hkl_off43_m_shapeKeyMask[offsetof(hkl_t43, m_shapeKeyMask) == 40 ? 1 : -1];
typedef char hkl_off43_m_shapeConvexRadius[offsetof(hkl_t43, m_shapeConvexRadius) == 48 ? 1 : -1];
typedef char hkl_off43_m_shapeIsScaled[offsetof(hkl_t43, m_shapeIsScaled) == 52 ? 1 : -1];
typedef char hkl_off43_m_shapeScaleMode[offsetof(hkl_t43, m_shapeScaleMode) == 56 ? 1 : -1];
typedef char hkl_off43_m_shapeScale[offsetof(hkl_t43, m_shapeScale) == 64 ? 1 : -1];
typedef char hkl_off43_m_shapeScaleOffset[offsetof(hkl_t43, m_shapeScaleOffset) == 80 ? 1 : -1];
typedef hknpShapeKeyPath hkl_t44;
typedef char hkl_size44[sizeof(hkl_t44) == 8 ? 1 : -1];
typedef char hkl_off44_m_key[offsetof(hkl_t44, m_key) == 0 ? 1 : -1];
typedef char hkl_off44_m_size[offsetof(hkl_t44, m_size) == 4 ? 1 : -1];
typedef hknpShapeTagCodec hkl_t45;
typedef char hkl_size45[sizeof(hkl_t45) == 24 ? 1 : -1];
typedef char hkl_off45_m_type[offsetof(hkl_t45, m_type) == 16 ? 1 : -1];
typedef hknpCollisionQueryCollector hkl_t46;
typedef char hkl_size46[sizeof(hkl_t46) == 32 ? 1 : -1];
typedef char hkl_off46_m_hints[offsetof(hkl_t46, m_hints) == 8 ? 1 : -1];
typedef char hkl_off46_m_earlyOutThreshold[offsetof(hkl_t46, m_earlyOutThreshold) == 16 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> > hkl_t47;
typedef char hkl_size47[sizeof(hkl_t47) == 96 ? 1 : -1];
typedef char hkl_off47_m_ray[offsetof(hkl_t47, m_ray) == 16 ? 1 : -1];
typedef char hkl_off47_m_halfExtent[offsetof(hkl_t47, m_halfExtent) == 64 ? 1 : -1];
typedef char hkl_off47_m_selectResult[offsetof(hkl_t47, m_selectResult) == 80 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> > hkl_t48;
typedef char hkl_size48[sizeof(hkl_t48) == 8 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext hkl_t49;
typedef char hkl_size49[sizeof(hkl_t49) == 64 ? 1 : -1];
typedef char hkl_off49_m_node[offsetof(hkl_t49, m_node) == 48 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot hkl_t50;
typedef char hkl_size50[sizeof(hkl_t50) == 48 ? 1 : -1];
typedef char hkl_off50_m_aabb[offsetof(hkl_t50, m_aabb) == 0 ? 1 : -1];
typedef char hkl_off50_m_index[offsetof(hkl_t50, m_index) == 32 ? 1 : -1];

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> > AabbCastQuery;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext StaticNodeContext;

// src: Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-39 (hkcdRayDirectionAabbIntersect), :59-75 (hkcdIntersectRayAabb); copied as plain inline (SDK marks them HK_FORCE_INLINE; not forced here, no SDK #include)
inline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4Parameter rayInvDirection, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkVector4f dNearTemp;  dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4f dFarTemp;   dFarTemp.setMul(aabb.m_max, rayInvDirection);
    hkVector4f dNear;  dNear.setMin(dNearTemp, dFarTemp);
    hkVector4f dFar;   dFar.setMax(dNearTemp, dFarTemp);
    const hkSimdFloat32 fraction = *fractionInOut;
    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin  = dFar.horizontalMin<3>();
    nearMax.setMax(nearMax, (hkSimdFloat32::getConstant<HK_QUADREAL_0>()));
    farMin.setMin(farMin, fraction);
    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

inline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

template<> template<>
int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<AabbCastQuery,hknpStaticCompoundShapeTree>::Member::call<StaticNodeContext>(AabbCastQuery& q, const StaticNodeContext* children)
{
    hkAabb e0, e1;
    e0.m_min.setSub(children[0].m_aabb.m_min, q.m_halfExtent);
    e0.m_max.setAdd(children[0].m_aabb.m_max, q.m_halfExtent);
    e1.m_min.setSub(children[1].m_aabb.m_min, q.m_halfExtent);
    e1.m_max.setAdd(children[1].m_aabb.m_max, q.m_halfExtent);
    hkSimdFloat32 fraction0 = q.m_query.m_collector->m_earlyOutThreshold;
    hkSimdFloat32 fraction1 = q.m_query.m_collector->m_earlyOutThreshold;
    int h0 = hkcdIntersectRayAabb(q.m_ray, e0, &fraction0) ? 1 : 0;
    int ret = 0;
    if (hkcdIntersectRayAabb(q.m_ray, e1, &fraction1)) ret = 2;
    ret |= h0;
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpStaticCompoundShape_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141549880
namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpStaticCompoundShape_3 {
struct hknpShapeKeyMask;
class hknpStaticCompoundShape;
class hknpStaticCompoundShapeInternals;
struct hknpStaticCompoundShapeTree;

struct hknpStaticCompoundShapeKeyMask
{
    virtual ~hknpStaticCompoundShapeKeyMask();

    const hknpStaticCompoundShape* m_shape;
    hkArray<hknpShapeKeyMask*, hkContainerHeapAllocator> m_childMasks;
    hkArray<hkUint32, hkContainerHeapAllocator> m_enabledNodes;

    __forceinline hkBool32 isNodeEnabled(int nodeIndex) const
    {
        return ((m_enabledNodes[nodeIndex / 32] >> (nodeIndex % 32)) & 1) != 0;
    }

    static __forceinline hkBool32 isNodeEnabled(const hknpStaticCompoundShapeKeyMask* mask, int nodeIndex)
    {
        if (mask && !mask->isNodeEnabled(nodeIndex)) {
            return 0;
        }
        return 1;
    }
};

template <class Internals>
struct hknpCompoundShapeInternals
{
    template <bool IsStatic>
    struct ClosestPointsToConvexQuery
    {
        const hknpStaticCompoundShape* m_shape;
        const hknpStaticCompoundShapeKeyMask* m_shapeKeyMask;

        __forceinline const hknpStaticCompoundShapeKeyMask* getShapeKeyMask() const
        {
            return m_shapeKeyMask;
        }
    };
};

namespace hkcdStaticTree
{
    class DynamicStorage6;

    template <class Storage>
    struct Tree
    {
        struct NodeContext
        {
            struct Child
            {
                hkAabb m_bounds;
                int m_nodeIndex;
                char m_nodeData[28];
            };
            Child m_children[2];
        };
    };
}

namespace hkcdTreeQueriesStacks
{
    struct Dynamic;
}

template <class Stack, int StackSize, int Flags>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult { NONE, FIRST, SECOND, BOTH };

    template <class Query>
    struct ClosestFromAabbWrapper
    {
        hkPadSpu<Query*> m_query;
        char m_queryData[0x28];
        hkVector4f m_center;
        hkVector4f m_halfExtents;
        hkSimdFloat32 m_maxDistanceSquared;
        int m_closerChild;

        __forceinline hkSimdFloat32 distanceSquared(const hkAabb& bounds) const
        {
            hkVector4f minimum, maximum, nearest, separation;
            minimum.setSub(bounds.m_min, m_halfExtents);
            maximum.setAdd(bounds.m_max, m_halfExtents);
            nearest.setMax(minimum, m_center);
            nearest.setMin(maximum, nearest);
            separation.setSub(m_center, nearest);
            return separation.lengthSquared<3>();
        }
    };

    template <class Wrapper, class Tree>
    struct IfProcessChildren
    {
        struct Member
        {
            template <class NodeContext>
            static int call(Wrapper& wrapper, const NodeContext* node);
        };
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> CompoundTreeQueries;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<true> CompoundQuery;
typedef CompoundTreeQueries::ClosestFromAabbWrapper<CompoundQuery> ClosestWrapper;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext StaticNodeContext;

// src: PC_PDB_2019
template <class Stack, int StackSize, int Flags>
template <class Wrapper, class Tree>
template <class NodeContext>
int
hkcdTreeQueries<Stack, StackSize, Flags>::IfProcessChildren<Wrapper, Tree>::Member::call(Wrapper& wrapper,
                                                                             const NodeContext* node)
{
    const hkSimdFloat32 firstDistance = wrapper.distanceSquared(node->m_children[0].m_bounds);
    const hkSimdFloat32 secondDistance = wrapper.distanceSquared(node->m_children[1].m_bounds);
    const int first = !firstDistance.isGreater(wrapper.m_maxDistanceSquared)
        ? (hknpStaticCompoundShapeKeyMask::isNodeEnabled(wrapper.m_query->getShapeKeyMask(),
                                                        node->m_children[0].m_nodeIndex) ? FIRST : NONE)
        : NONE;
    const int second = !secondDistance.isGreater(wrapper.m_maxDistanceSquared)
        ? (hknpStaticCompoundShapeKeyMask::isNodeEnabled(wrapper.m_query->getShapeKeyMask(),
                                                        node->m_children[1].m_nodeIndex) ? SECOND : NONE)
        : NONE;
    const int result = first | second;
    if (result == BOTH) {
        wrapper.m_closerChild = secondDistance.isLess(firstDistance) != 0;
    }
    return result;
}

template int
CompoundTreeQueries::IfProcessChildren<ClosestWrapper, hknpStaticCompoundShapeTree>::Member::call<StaticNodeContext>(
    ClosestWrapper&, const StaticNodeContext*);
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpStaticCompoundShape_3

// @f4 0x141549c00
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpStaticCompoundShape_5 {
// src: PC_PDB_2019 0x141549c00
// hkcdTreeQueries<Dynamic,64,0>::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0>>
// ::processChildren, reached through IfProcessChildren<...>::call / ::Member::call (all forced inline).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

class hknpStaticCompoundShapeInternals;
template <typename T>
struct hknpCompoundShapeInternals
{
    // Private stand-in: only the collector pointer (+0x38) is read here.
    template <int N>
    struct RayCast
    {
        hkUint8 m_pad0[0x38];
        hknpCollisionQueryCollector* m_collector;
    };
};

// Private stand-in: the ray-vs-AABB slab test (entry fraction clamped at 0; the exit slabs are returned so the
// caller can clamp them at the early-out fraction).
__forceinline void hkcdRayAabbEntryStandIn(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal& entryOut, hkVector4& tMaxOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    tMaxOut.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
}

// Private stand-in for the body of RayCastWrapperExternal::processChildren: slab-test the ray against both child
// AABBs (bit i of the result: child i hit) and remember which child is nearer when both are hit.
template <typename WRAPPER, typename NODE_CONTEXT>
__forceinline int hkcdRayCastProcessChildrenStandIn(const WRAPPER& w, const NODE_CONTEXT* children)
{
    const hkSimdReal& earlyOut = w.m_query->m_collector->m_earlyOutHitFraction;
    hkSimdReal entry0, entry1;
    hkVector4 tMax0, tMax1;
    hkcdRayAabbEntryStandIn(w.m_ray, children[0].m_aabb, entry0, tMax0);
    hkcdRayAabbEntryStandIn(w.m_ray, children[1].m_aabb, entry1, tMax1);
    hkSimdReal ex[2];
    ex[1].setMin(tMax1.horizontalMin<3>(), earlyOut);
    ex[0].setMin(tMax0.horizontalMin<3>(), earlyOut);
    const bool hit0 = entry0.isLessEqual(ex[0]);
    const bool hit1 = entry1.isLessEqual(ex[1]);
    const int result = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
    if (result == 3)
    {
    w.m_selectResult = (bool)entry1.isLess(entry0);
    }
    return result;
    }

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class Codec3Axis6;

    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
    };


    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes, the node AABB first).
        struct Slot
        {
            hkAabb m_aabb;
            hkUint8 m_pad20[0x10];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };

};

class hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
{
};

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct RayCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children) const
        {
            return hkcdRayCastProcessChildrenStandIn(*this, children);
        }

        hkcdRay m_ray;
        mutable int m_selectResult;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<0>> RayCastWrapperExt;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContext6;

template <>
template <>
template <>
int hkcdDynamicQueries64::IfProcessChildren<RayCastWrapperExt, hknpStaticCompoundShapeTree>::Member::call<NodeContext6>(
    RayCastWrapperExt& q, const NodeContext6* children)
{
    return q.processChildren<hknpStaticCompoundShapeTree>(children);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpStaticCompoundShape_5
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14154d030
namespace ns_hkcdTreeQueries_ClosestFromAabbWrapper_processChildren {
struct hknpStaticCompoundShapeTree;
class hknpStaticCompoundShapeInternals;
class hknpCompoundShape;

// src: RTTI
struct hknpShapeKeyMask
{
    virtual ~hknpShapeKeyMask();
};

// src: RTTI; member names describe the compound instance mask.
struct hknpCompoundShapeKeyMask : hknpShapeKeyMask
{
    const hknpCompoundShape* m_shape;
    hkArray<hknpShapeKeyMask*> m_childMasks;
    hkArray<unsigned int> m_instanceBits;
};

// src: PC_PDB_2019 0x14154d030
template <class Internals>
struct hknpCompoundShapeInternals
{
    template <int FilterShapeKeys>
    struct ClosestPointsToConvexQuery
    {
        const hknpCompoundShape* m_shape;
        const hknpCompoundShapeKeyMask* m_shapeKeyMask;

        template <class Tree, class Node>
        hkBool32 filterNode(const Node& node) const
        {
            return !m_shapeKeyMask ||
                   ((m_shapeKeyMask->m_instanceBits[node.m_index / 32] >> (node.m_index % 32)) & 1);
        }
    };
};

// src: PC_PDB_2019 0x14154d030
namespace hkcdStaticTree
{
class DynamicStorage6;
struct Codec3Axis6;

template <class Storage>
class Tree
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : Slot
    {
        const Codec3Axis6* m_node;
    };
};
}

// src: PC_PDB_2019 0x14154d030
namespace hkcdTreeQueriesStacks
{
struct Dynamic;
}

// src: PC_PDB_2019 0x14154d030
template <class Stack, int StackCapacity, int Flags>
struct hkcdTreeQueries
{
    template <class Query>
    struct BaseWrapper
    {
        Query& m_query;
    };

    template <class Query>
    struct ClosestFromAabbWrapper : BaseWrapper<Query>
    {
        hkAabb m_aabb;
        hkVector4f m_center;
        hkVector4f m_extents;
        hkSimdFloat32 m_distanceSquared;
        int m_selectResult;

        template <class Tree, class Node>
        int processChildren(const Node* nodes);
    };
};

// src: PC_PDB_2019 0x14154d030
inline hkSimdFloat32 AabbAabbDistanceSquared(const hkAabb& aabb, const hkVector4f& center,
                                            const hkVector4f& extents)
{
    hkVector4f min, max, closest, delta;
    min.setSub(aabb.m_min, extents);
    max.setAdd(aabb.m_max, extents);
    closest.setMax(min, center);
    closest.setMin(max, closest);
    delta.setSub(center, closest);
    return delta.lengthSquared<3>();
}

typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext CompoundNodeContext;

// src: PC_PDB_2019 0x14154d030
template <>
template <>
template <>
int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromAabbWrapper<
    hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<1> >::
    processChildren<hknpStaticCompoundShapeTree, CompoundNodeContext>(const CompoundNodeContext* nodes)
{
    const hkSimdFloat32 d0 = AabbAabbDistanceSquared(nodes[0].m_aabb, m_center, m_extents);
    const hkSimdFloat32 d1 = AabbAabbDistanceSquared(nodes[1].m_aabb, m_center, m_extents);

    const int rt =
        (d0.isLessEqual(m_distanceSquared) ? (m_query.filterNode<hknpStaticCompoundShapeTree>(nodes[0]) != 0) : 0) |
        (d1.isLessEqual(m_distanceSquared) ? (m_query.filterNode<hknpStaticCompoundShapeTree>(nodes[1]) ? 2 : 0) : 0);
    if (rt == 3)
        m_selectResult = static_cast<bool>(d1 < d0);
    return rt;
}
}   // namespace ns_hkcdTreeQueries_ClosestFromAabbWrapper_processChildren

// @f4 0x14154d3b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_RayCastWrapperExternal_processChildren_hknpStaticCompoundShape_2 {
// src: PC_PDB_2019 0x14154d3b0
// hkcdTreeQueries<Dynamic,64,0>::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<0>>
// ::processChildren<hknpStaticCompoundShapeTree> (out of line).
// Havok 2014.1 unit (hknpStaticCompoundShape): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

class hknpStaticCompoundShapeInternals;
template <typename T>
struct hknpCompoundShapeInternals
{
    // Private stand-in: only the collector pointer (+0x38) is read here.
    template <int N>
    struct RayCast
    {
        hkUint8 m_pad0[0x38];
        hknpCollisionQueryCollector* m_collector;
    };
};

// Private stand-in: the ray-vs-AABB slab test (entry fraction clamped at 0; the exit slabs are returned so the
// caller can clamp them at the early-out fraction).
__forceinline void hkcdRayAabbEntryStandIn(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal& entryOut, hkVector4& tMaxOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    tMaxOut.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
}

// Private stand-in for the body of RayCastWrapperExternal::processChildren: slab-test the ray against both child
// AABBs (bit i of the result: child i hit) and remember which child is nearer when both are hit.
template <typename WRAPPER, typename NODE_CONTEXT>
__forceinline int hkcdRayCastProcessChildrenStandIn(const WRAPPER& w, const NODE_CONTEXT* children)
{
    const hkSimdReal& earlyOut = w.m_query->m_collector->m_earlyOutHitFraction;
    hkSimdReal entry0, entry1;
    hkVector4 tMax0, tMax1;
    hkcdRayAabbEntryStandIn(w.m_ray, children[0].m_aabb, entry0, tMax0);
    hkcdRayAabbEntryStandIn(w.m_ray, children[1].m_aabb, entry1, tMax1);
    hkSimdReal exit0; exit0.setMin(tMax0.horizontalMin<3>(), earlyOut);
    hkSimdReal exit1; exit1.setMin(tMax1.horizontalMin<3>(), earlyOut);
    const bool hit0 = entry0.isLessEqual(exit0);
    const bool hit1 = entry1.isLessEqual(exit1);
    const int result = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
    if (result == 3)
    {
    w.m_selectResult = (bool)entry1.isLess(entry0);
    }
    return result;
    }

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class Codec3Axis6;

    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
    };


    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes, the node AABB first).
        struct Slot
        {
            hkAabb m_aabb;
            hkUint8 m_pad20[0x10];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };

};

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
{
};

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct RayCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children) const
        {
            return hkcdRayCastProcessChildrenStandIn(*this, children);
        }

        hkcdRay m_ray;
        mutable int m_selectResult;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<0>> RayCastWrapperExt;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContext6;

template <>
template <>
template <>
int RayCastWrapperExt::processChildren<hknpStaticCompoundShapeTree, NodeContext6>(const NodeContext6* children) const
{
    return hkcdRayCastProcessChildrenStandIn(*this, children);
}
}   // namespace ns_hkcdTreeQueries_RayCastWrapperExternal_processChildren_hknpStaticCompoundShape_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
