// Functions of Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x14165e4e0
namespace ns_hknpExternMeshShape_castRayImpl {
struct hknpExternMeshShape;
struct hknpCollisionQueryContext;
struct Object3;
struct Object4;
struct Object5;
struct hknpCollisionQueryCollector;

struct hknpExternMeshShape
{
    uint8_t pad0[0x68];
    Object3* m_boundingVolumeData; // +0x68
};

struct hknpCollisionQueryContext
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x2f];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    Object5* m48; // +0x48
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    uint8_t pad0[0x70];
    __m128 m70; // +0x70
    __m128 m80; // +0x80
};

struct hknpCollisionQueryCollector
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
};


void hkcdSimdTree_rayCast_hknpExternMeshShapeInternals_RayCastQuery(void*, void*, void*, uint8_t, int);
void hkcdTreeQueries_rayCastExternal_hknpExternMeshShape(void*, void*, void*, void*);

void hknpExternMeshShape_castRayImpl(hknpExternMeshShape* apThis, hknpCollisionQueryContext* queryContext, Object4* query, void* targetShapeFilterData, void* targetShapeInfo, hknpCollisionQueryCollector* collector)
{
    StackObj30 tmp;
    tmp.m0 = apThis;
    Object3* value = apThis->m_boundingVolumeData;
    tmp.m20 = targetShapeInfo;
    void* value2 = queryContext->m8;
    tmp.m28 = targetShapeFilterData;
    tmp.m10 = query;
    tmp.m8 = queryContext;
    tmp.m18 = value2;
    tmp.m30 = collector;
    __m128 value3 = _mm_cmple_ps(value->m48->m70, value->m48->m80);
    if (_mm_movemask_ps(value3) != 0)
    {
        hkcdSimdTree_rayCast_hknpExternMeshShapeInternals_RayCastQuery(&value->m40, &query->m20, &tmp, collector->m8 & 1, 1);
        return;
    }
    hkcdTreeQueries_rayCastExternal_hknpExternMeshShape(&value->m10, &query->m20, &tmp, collector);
}
}   // namespace ns_hknpExternMeshShape_castRayImpl

// @f4 0x14165ec10
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpExternMeshShape_getAabb {
#define g_vectorfConstants g_vectorfConstants_2

class hknpShape : public hkReferencedObject {
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    // Shape state following the key width.
    hkUint8 m_shapeState[0x1d];
};

class hknpCompositeShape : public hknpShape {
    // Composite shape state preceding the geometry reference.
    hkUint8 m_compositeShapeState[0x30];
};

class hkcdSimdTree : public hkBaseObject {
public:
    struct Node {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkUint32 m_data[4];

        __forceinline void getAabb(hkAabb& aabb) const
        {
            aabb.m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(),
                           hkSimdFloat32::getConstant<HK_QUADREAL_0>());
            aabb.m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(),
                           hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        }
    };

    hkArray<Node> m_nodes;
};

namespace hkcdStaticTree {
    class DefaultTreeStorage6;
}

struct hknpExternMeshShapeData : hkReferencedObject {
    hkArray<hkUint32> m_shapeTags;
    hkAabb m_aabb;
    hkcdSimdTree m_simdTree;
    hkcdStaticTree::DefaultTreeStorage6* m_tree;
};

class hknpExternMeshShapeGeometry;
class hknpExternMeshShape : public hknpCompositeShape {
protected:
    void getAabb(hkAabb* __restrict aabb) const;

private:
    const hknpExternMeshShapeGeometry* m_geometry;
    const hknpExternMeshShapeData* m_data;
};

// src: PC_PDB_2019 0x14165ec10
void hknpExternMeshShape::getAabb(hkAabb* __restrict aabb) const
{
    if (m_data->m_tree)
        m_data->m_simdTree.m_nodes[1].getAabb(*aabb);
    else
        *aabb = m_data->m_aabb;
}
}   // namespace ns_hknpExternMeshShape_getAabb
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14165ed20
namespace ns_notImplementedClosestPoints_hknpExternMeshShape {
struct hknpCollisionQueryContext;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

void notImplementedClosestPoints_hknpExternMeshShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
{
}
}   // namespace ns_notImplementedClosestPoints_hknpExternMeshShape

// @f4 0x14165ed30
namespace ns_nopClosestPoints_hknpExternMeshShape {
struct hknpCollisionQueryContext;
struct hknpClosestPointsQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

void nopClosestPoints_hknpExternMeshShape(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
}
}   // namespace ns_nopClosestPoints_hknpExternMeshShape

// @f4 0x14165ed40
namespace ns_notImplementedShapeCast_hknpExternMeshShape {
// A shape cast that does nothing.
// src: PC_PDB_2019 0x14165ed40
extern "C" void notImplementedShapeCast_hknpExternMeshShape()
{
}
}   // namespace ns_notImplementedShapeCast_hknpExternMeshShape

// @f4 0x14165ed50
namespace ns_nopShapeCast_hknpExternMeshShape {
// A shape cast that does nothing.
// src: PC_PDB_2019 0x14165ed50
extern "C" void nopShapeCast_hknpExternMeshShape()
{
}
}   // namespace ns_nopShapeCast_hknpExternMeshShape

// @f4 0x14165ed60
namespace ns_hknpClosestPointFuncs_convexVsConvex_hknpExternMeshShape {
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

// src: PC_PDB_2019 0x14165ed60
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
}   // namespace ns_hknpClosestPointFuncs_convexVsConvex_hknpExternMeshShape

// @f4 0x14167a690
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpExternMeshShape {
// src: PC_PDB_2019 0x14167a690
// ref: Havok 2014.1 treequeries (hkcdtreequeriesinternals.inl AabbCastWrapperExternal::processChildren), hkcdIntersectRayAabb
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpCollisionQueryCollector_
{
    void* vfptr;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

struct ShapeCastQueryUnscaled
{
    unsigned char pad[0x88];
    hknpCollisionQueryCollector_* m_collector;
};

struct AabbCastWrapperExternal
{
    ShapeCastQueryUnscaled* m_query;
    hkcdRay m_ray;
    hkVector4f m_halfExtent;
    int m_selectResult;
};

struct NodeContext
{
    hkAabb m_aabb;
    int m_index;
    int pad[3];
    const void* m_node;
};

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

int hkcdTreeQueries_IfProcessChildren_call_hknpExternMeshShape(AabbCastWrapperExternal& q, const NodeContext* c)
{
    hkAabb e0, e1;
    e0.m_min.setSub(c[0].m_aabb.m_min, q.m_halfExtent);
    e0.m_max.setAdd(c[0].m_aabb.m_max, q.m_halfExtent);
    e1.m_min.setSub(c[1].m_aabb.m_min, q.m_halfExtent);
    e1.m_max.setAdd(c[1].m_aabb.m_max, q.m_halfExtent);

    hkSimdFloat32 fraction0 = q.m_query->m_collector->m_earlyOutThreshold;
    hkSimdFloat32 fraction1 = q.m_query->m_collector->m_earlyOutThreshold;
    int h0 = hkcdIntersectRayAabb(q.m_ray, e0, &fraction0) ? 1 : 0;
    int ret = 0;
    if (hkcdIntersectRayAabb(q.m_ray, e1, &fraction1)) ret = 2;
    ret |= h0;
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpExternMeshShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14167a7e0
namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpExternMeshShape_2 {
struct NodeCtx {
    hkAabb child0;
    hkVector4f pad20;
    hkVector4f pad30;
    hkAabb child1;
};

struct Query {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    int Call(const NodeCtx& ctx);
};

// src: PC_PDB_2019 0x14167a7e0
int Query::Call(const NodeCtx& ctx) {
    hkBool32 h0 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child0, smallestNonHitAabb);
    hkBool32 h1 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child1, smallestNonHitAabb);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpExternMeshShape_2

// @f4 0x14167a8d0
namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpExternMeshShape_3 {
struct NodeCtx {
    hkAabb child0;
    hkVector4f pad20;
    hkVector4f pad30;
    hkAabb child1;
};

struct Query {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    int Call(const NodeCtx& ctx);
};

// src: PC_PDB_2019 0x14167a8d0
int Query::Call(const NodeCtx& ctx) {
    hkBool32 h0 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child0, smallestNonHitAabb);
    hkBool32 h1 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child1, smallestNonHitAabb);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpExternMeshShape_3

// @f4 0x14167aeb0
namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpExternMeshShape {
struct NodeCtx {
    hkAabb child0;
    hkVector4f pad20;
    hkVector4f pad30;
    hkAabb child1;
};

struct Query {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    hkBool32 Check(const hkAabb& box) {
        return queryAabb.overlapsUpdateSmallestNonExtraHitAabb(box, smallestNonHitAabb);
    }

    int Call(NodeCtx& ctx);
};

// src: PC_PDB_2019 0x14167aeb0
int Query::Call(NodeCtx& ctx) {
    hkBool32 h0 = Check(ctx.child0);
    hkBool32 h1 = Check(ctx.child1);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpExternMeshShape

// @f4 0x14167af90
namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpExternMeshShape_2 {
struct NodeCtx {
    hkAabb child0;
    hkVector4f pad20;
    hkVector4f pad30;
    hkAabb child1;
};

struct Query {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    hkBool32 Check(const hkAabb& box) {
        return queryAabb.overlapsUpdateSmallestNonExtraHitAabb(box, smallestNonHitAabb);
    }

    int Call(NodeCtx& ctx);
};

// src: PC_PDB_2019 0x14167af90
int Query::Call(NodeCtx& ctx) {
    hkBool32 h0 = Check(ctx.child0);
    hkBool32 h1 = Check(ctx.child1);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Default_call_hknpExternMeshShape_2

// @f4 0x14167b1e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpExternMeshShape {
// twin propagate: copied from matched 0x14167a690 (byte-identical normalised body), references renamed positionally
// src: PC_PDB_2019 0x14167a690
// ref: Havok 2014.1 treequeries (hkcdtreequeriesinternals.inl AabbCastWrapperExternal::processChildren), hkcdIntersectRayAabb
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpCollisionQueryCollector_
{
    void* vfptr;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

struct ShapeCastQueryUnscaled
{
    unsigned char pad[0x88];
    hknpCollisionQueryCollector_* m_collector;
};

struct AabbCastWrapperExternal
{
    ShapeCastQueryUnscaled* m_query;
    hkcdRay m_ray;
    hkVector4f m_halfExtent;
    int m_selectResult;
};

struct NodeContext
{
    hkAabb m_aabb;
    int m_index;
    int pad[3];
    const void* m_node;
};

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

int hkcdTreeQueries_IfProcessChildren_Member_call_hknpExternMeshShape(AabbCastWrapperExternal& q, const NodeContext* c)
{
    hkAabb e0, e1;
    e0.m_min.setSub(c[0].m_aabb.m_min, q.m_halfExtent);
    e0.m_max.setAdd(c[0].m_aabb.m_max, q.m_halfExtent);
    e1.m_min.setSub(c[1].m_aabb.m_min, q.m_halfExtent);
    e1.m_max.setAdd(c[1].m_aabb.m_max, q.m_halfExtent);

    hkSimdFloat32 fraction0 = q.m_query->m_collector->m_earlyOutThreshold;
    hkSimdFloat32 fraction1 = q.m_query->m_collector->m_earlyOutThreshold;
    int h0 = hkcdIntersectRayAabb(q.m_ray, e0, &fraction0) ? 1 : 0;
    int ret = 0;
    if (hkcdIntersectRayAabb(q.m_ray, e1, &fraction1)) ret = 2;
    ret |= h0;
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpExternMeshShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14167b330
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpExternMeshShape_2 {
// src: PC_PDB_2019 0x14167b330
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

namespace hknpExternMeshShapeInternals
{
    // Private stand-in: only the collector pointer (+0x30) is read here.
    struct RayCastQuery
    {
        hkUint8 m_pad0[0x30];
        hknpCollisionQueryCollector* m_collector;
    };
}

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

    class DefaultTreeStorage6 : public Tree<DynamicStorage6>
    {
    };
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
            const hkSimdReal& earlyOut = this->m_query->m_collector->m_earlyOutHitFraction;
            hkSimdReal entry0, entry1;
            hkVector4 tMax0, tMax1;
            hkcdRayAabbEntryStandIn(m_ray, children[0].m_aabb, entry0, tMax0);
            hkcdRayAabbEntryStandIn(m_ray, children[1].m_aabb, entry1, tMax1);
            hkSimdReal ex[2];
            ex[1].setMin(tMax1.horizontalMin<3>(), earlyOut);
            ex[0].setMin(tMax0.horizontalMin<3>(), earlyOut);
            const bool hit0 = entry0.isLessEqual(ex[0]);
            const bool hit1 = entry1.isLessEqual(ex[1]);
            const int result = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
            if (result == 3)
            {
                m_selectResult = (bool)entry1.isLess(entry0);
            }
            return result;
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
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpExternMeshShapeInternals::RayCastQuery> RayCastWrapperExt;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContext6;

template <>
template <>
template <>
int hkcdDynamicQueries64::IfProcessChildren<RayCastWrapperExt, hkcdStaticTree::DefaultTreeStorage6>::Member::call<NodeContext6>(
    RayCastWrapperExt& q, const NodeContext6* c)
{
    return q.processChildren<hkcdStaticTree::DefaultTreeStorage6>(c);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpExternMeshShape_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14167f510
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_AabbCastWrapperExternal_processChildren_hknpExternMeshShape {
// twin propagate: copied from matched 0x14167a690 (byte-identical normalised body), references renamed positionally
// src: PC_PDB_2019 0x14167a690
// ref: Havok 2014.1 treequeries (hkcdtreequeriesinternals.inl AabbCastWrapperExternal::processChildren), hkcdIntersectRayAabb
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpCollisionQueryCollector_
{
    void* vfptr;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

struct ShapeCastQueryUnscaled
{
    unsigned char pad[0x88];
    hknpCollisionQueryCollector_* m_collector;
};

struct AabbCastWrapperExternal
{
    ShapeCastQueryUnscaled* m_query;
    hkcdRay m_ray;
    hkVector4f m_halfExtent;
    int m_selectResult;
};

struct NodeContext
{
    hkAabb m_aabb;
    int m_index;
    int pad[3];
    const void* m_node;
};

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

int hkcdTreeQueries_AabbCastWrapperExternal_processChildren_hknpExternMeshShape(AabbCastWrapperExternal& q, const NodeContext* c)
{
    hkAabb e0, e1;
    e0.m_min.setSub(c[0].m_aabb.m_min, q.m_halfExtent);
    e0.m_max.setAdd(c[0].m_aabb.m_max, q.m_halfExtent);
    e1.m_min.setSub(c[1].m_aabb.m_min, q.m_halfExtent);
    e1.m_max.setAdd(c[1].m_aabb.m_max, q.m_halfExtent);

    hkSimdFloat32 fraction0 = q.m_query->m_collector->m_earlyOutThreshold;
    hkSimdFloat32 fraction1 = q.m_query->m_collector->m_earlyOutThreshold;
    int h0 = hkcdIntersectRayAabb(q.m_ray, e0, &fraction0) ? 1 : 0;
    int ret = 0;
    if (hkcdIntersectRayAabb(q.m_ray, e1, &fraction1)) ret = 2;
    ret |= h0;
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace ns_hkcdTreeQueries_AabbCastWrapperExternal_processChildren_hknpExternMeshShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14167f660
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_RayCastWrapperExternal_processChildren_hknpExternMeshShape {
// src: PC_PDB_2019 0x14167f660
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

namespace hknpExternMeshShapeInternals
{
    // Private stand-in: only the collector pointer (+0x30) is read here.
    struct RayCastQuery
    {
        hkUint8 m_pad0[0x30];
        hknpCollisionQueryCollector* m_collector;
    };
}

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

    class DefaultTreeStorage6 : public Tree<DynamicStorage6>
    {
    };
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
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpExternMeshShapeInternals::RayCastQuery> RayCastWrapperExt;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContext6;

template <>
template <>
template <>
int RayCastWrapperExt::processChildren<hkcdStaticTree::DefaultTreeStorage6, NodeContext6>(const NodeContext6* children) const
{
    return hkcdRayCastProcessChildrenStandIn(*this, children);
}
}   // namespace ns_hkcdTreeQueries_RayCastWrapperExternal_processChildren_hknpExternMeshShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14167f900
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkcdStaticTree_Tree_processLeaf_hknpExternMeshShape {
// hkMath::hkSse_floatThree and hkMath::hkSse_floatHalf are not bound in the shared map yet. Their 16-byte constants
// (3.0f x4 and 0.5f x4) sit at 0x142db9ea0 and 0x142db9eb0, right after hkMath::hkSse_floatTwo (0x142db9e90),
// so the prelude's declarations are named by placeholder here.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hkcdVertex : public hkVector4f
{
};

template <typename T>
struct hkRelArray
{
    __forceinline T* begin() const { return (T*)(hkUlong(this) + m_offset); }
    __forceinline int getSize() const { return m_size; }

    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpConvexShape : public hknpShape
{
public:
    __forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 m_reserved[3];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face
    {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices;
        hkUint8 m_minHalfAngle;
    };

    __forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    __forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
    {
        hkcdVertex* vertices = getVertices();
        hkVector4f* planes = getPlanes();
        hkVector4f plane;
        calcPlane(a, b, c, plane);
        vertices[0] = (const hkcdVertex&)a;
        vertices[1] = (const hkcdVertex&)b;
        vertices[2] = (const hkcdVertex&)c;
        vertices[3] = (const hkcdVertex&)a;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(0);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }

    static __forceinline void calcPlane(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c,
        hkVector4f& planeOut)
    {
        hkVector4f ac;
        ac.setSub(c, a);
        hkVector4f ab;
        ab.setSub(b, a);
        hkVector4f normal;
        normal.setCross(ab, ac);
        const hkSimdFloat32 invLength = normal.lengthInverse<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        normal.setW(-normal.dot<3>(a));
        normal.mul(invLength);
        planeOut = normal;
    }
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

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

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST
    };
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector) const;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
struct ShapeCastQueryUnscaled
{
    __forceinline void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        const hkUint32 triangleIndex = leaf.m_node->getData();
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hkVector4f vertices[3];
        m_shape->m_mesh->getTriangleVertices(triangleIndex, vertices);
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);

        hknpTriangleShape* targetTriangleShape = m_queryContext->m_targetTriangle;
        targetTriangleShape->_setVertices(vertices[0], vertices[1], vertices[2]);
        targetTriangleShape->m_convexRadius = m_shape->m_convexRadius;

        hknpShapeQueryInfo targetChildShapeInfo(*m_targetShapeInfo);
        targetChildShapeInfo.m_parentShape = m_shape;
        targetChildShapeInfo.m_shapeKeyPath.appendSubKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;

        if (m_queryContext->m_shapeTagCodec)
        {
            const hkUint16 targetShapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::SHAPE_CAST,
                m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_shape, shapeKey, targetTriangleShape,
                &targetChildShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = m_query->m_shape;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = targetTriangleShape;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return;
                }
            }
        }

        m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, targetTriangleShape,
            targetChildShapeFilterData, targetChildShapeInfo, m_queryToTarget, m_queryAndTargetSwapped, m_collector,
            m_startCollector);
    }

    const hknpExternMeshShape* m_shape;
    void* m_pad08;
    hkTransformf m_queryToTarget;
    hknpCollisionQueryContext* m_queryContext;
    const hknpShapeCastQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector* m_collector;
    hknpCollisionQueryCollector* m_startCollector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkcdRay m_ray;
        hkVector4f m_halfExtent;
        int m_selectResult;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

// src: PC_PDB_2019 0x14167f900
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<
//     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpExternMeshShapeInternals::ShapeCastQueryUnscaled> >
void hkcdStaticTree_Tree_processLeaf_hknpExternMeshShape(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>* tree,
    hkcdTreeQueriesDynamic64::AabbCastWrapperExternal<hknpExternMeshShapeInternals::ShapeCastQueryUnscaled>& q,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    tree->processLeaf(q, leaf);
}
}   // namespace ns_hkcdStaticTree_Tree_processLeaf_hknpExternMeshShape
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14167fd20
namespace ns_hkcdStaticTree_Tree_processLeaf_hknpExternMeshShape_2 {
// src: PC_PDB_2019 0x14167fd20

extern "C" const unsigned int hknpShapeKeyPath_usedBitsMaskTable[];
class hkMemoryAllocator;
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

template <typename T, typename Allocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void push_back(const T& val) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        }
        m_data[m_size++] = val;
    }
};

struct hkContainerHeapAllocator {};

namespace hkcdStaticTree {
    struct Codec3Axis6 {
        uint8_t pad[3];
        uint8_t m_keyHi;
        uint16_t m_keyLo;
    };

    class DynamicStorage6;

    template <typename Storage>
    class Tree;

    template <>
    class Tree<DynamicStorage6> {
    public:
        struct NodeContext {
            char pad[48];
            const Codec3Axis6* m_node;
        };

        template <typename Query>
        void processLeaf(Query& q, const NodeContext& leaf) const;
    };
}

class hknpExternMeshShapeGeometry {
public:
    virtual ~hknpExternMeshShapeGeometry();
    virtual void __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();
    virtual void unk1();
    virtual int getNumTriangles() const;
    virtual void getTriangleVertices(int triangleIndex, void* verticesOut) const;
    virtual unsigned short getTriangleShapeTag(int triangleIndex) const;
};

class hknpShape {
public:
    char pad[0x12];
    uint8_t m_numShapeKeyBits;
    char pad2[0x60 - 0x13];
    const hknpExternMeshShapeGeometry* m_geometry;
};

struct hknpBody;

struct hknpShapeQueryInfo {
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    char pad[0x18 - 0x10];
    uint32_t m_parentShapeKey;
    int32_t m_parentShapeKeyNumBits;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;

    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
};

class hknpShapeTagCodec {
public:
    virtual ~hknpShapeTagCodec();
    virtual void __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();
    virtual void unk1();
    virtual void overrideInitialFilterData();
    virtual void decode(
        unsigned short shapeTag,
        int queryType,
        const hknpBody* body,
        const hknpShape* rootShape,
        const hknpShape* shape,
        unsigned int shapeKey,
        const hknpShape* parentShape,
        hknpQueryFilterData* filterDataInOut) const;
};

class hknpCollisionFilter {
public:
    struct FilterInput {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_shape;
        unsigned int m_shapeKey;
        int pad;
        const hknpShape* m_parentShape;
    };

    virtual ~hknpCollisionFilter();
    virtual void __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();
    virtual void unk1();
    virtual void unk2();
    virtual bool isCollisionEnabled(
        int queryType,
        bool isQuery,
        const FilterInput& queryInput,
        const FilterInput& targetInput) const;
};

struct FilterHolder {
    const hknpCollisionFilter* m_collisionFilter;
    hknpQueryFilterData m_filterData;
};

struct QueryInputHolder {
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_shape;
    unsigned int m_shapeKey;
};

struct ExternMeshShapeData {
    char pad[8];
    const void* m_shapeTagCodecInfo;
};

namespace hknpExternMeshShapeInternals {
    template <typename OutputArray>
    struct AabbOverlaps {
        const hknpShape* m_shape;
        const ExternMeshShapeData* m_shapeData;
        const FilterHolder* m_filterHolder;
        const QueryInputHolder* m_queryInput;
        const hknpShapeQueryInfo* m_queryInfo;
        const hknpShapeTagCodec* m_shapeTagCodec;
        const hknpQueryFilterData* m_filterData;
        OutputArray* m_hits;
    };
}

namespace hkcdTreeQueriesStacks {
    struct Dynamic;
}

template <typename Stack, int A, int B>
struct hkcdTreeQueries {
    template <typename Child>
    struct AabbOverlapsNearMissAabbWrapper {
        Child* m_query;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNearMissAabbWrapper<
    hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> >
> QueryType;

template <>
void hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<QueryType>(
    QueryType& q, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf) const
{
    auto query = q.m_query;
    unsigned int primitiveKey = ((unsigned int)leaf.m_node->m_keyHi << 16) | leaf.m_node->m_keyLo;
    int parentBits = query->m_queryInfo->m_parentShapeKeyNumBits;
    int rawSum = query->m_shape->m_numShapeKeyBits + parentBits;
    struct Bits { unsigned int lo : 8; }; Bits b; b.lo = rawSum;
    unsigned short shift = 32 - b.lo;
    unsigned int shapeKey = (((primitiveKey + 1) << shift) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[parentBits] & (query->m_queryInfo->m_parentShapeKey | (rawSum & 0)));

    if (query->m_shapeData->m_shapeTagCodecInfo != 0) {
        hknpQueryFilterData filterData = *query->m_filterData;
        unsigned short shapeTag = query->m_shape->m_geometry->getTriangleShapeTag(primitiveKey);
        query->m_shapeTagCodec->decode(shapeTag, 5, query->m_queryInfo->m_body, query->m_queryInfo->m_rootShape, query->m_shape, shapeKey, nullptr, &filterData);

        if (query->m_filterHolder->m_collisionFilter != 0) {
            hknpCollisionFilter::FilterInput queryInput;
            queryInput.m_filterData.m_materialId = query->m_filterHolder->m_filterData.m_materialId;
            queryInput.m_filterData.m_collisionFilterInfo = query->m_filterHolder->m_filterData.m_collisionFilterInfo;
            queryInput.m_filterData.m_userData = query->m_filterHolder->m_filterData.m_userData;
            queryInput.m_body = query->m_queryInput->m_body;
            queryInput.m_rootShape = query->m_queryInput->m_rootShape;
            queryInput.m_shape = query->m_queryInput->m_shape;
            queryInput.m_shapeKey = query->m_queryInput->m_shapeKey;
            queryInput.m_parentShape = nullptr;

            hknpCollisionFilter::FilterInput targetInput;
            targetInput.m_filterData.m_materialId = filterData.m_materialId;
            targetInput.m_filterData.m_collisionFilterInfo = filterData.m_collisionFilterInfo;
            targetInput.m_filterData.m_userData = filterData.m_userData;
            targetInput.m_body = query->m_queryInfo->m_body;
            targetInput.m_rootShape = query->m_queryInfo->m_rootShape;
            targetInput.m_shape = query->m_shape;
            targetInput.m_shapeKey = shapeKey;
            targetInput.m_parentShape = nullptr;

            if (!query->m_filterHolder->m_collisionFilter->isCollisionEnabled(5, true, queryInput, targetInput)) {
                return;
            }
        }
        query->m_hits->push_back(shapeKey);
    } else {
        query->m_hits->push_back(shapeKey);
    }
}
}   // namespace ns_hkcdStaticTree_Tree_processLeaf_hknpExternMeshShape_2

// @f4 0x14167ff30
namespace ns_hkcdStaticTree_Tree_processLeaf_hknpExternMeshShape_3 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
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

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    // The game keeps both filter inputs on 16-byte slots (HK_ALIGN16).
    struct __declspec(align(16)) FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
template <typename COLLECTOR>
struct AabbOverlaps
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    __forceinline hkUint32 processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return 1;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_query->m_filterData,
                targetShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_collector);
        }
        return 1;
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

// src: PC_PDB_2019 0x14167ff30
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<
//     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> > >
void hkcdStaticTree_Tree_processLeaf_hknpExternMeshShape_2(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>* tree,
    hkcdTreeQueriesDynamic64::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >& q,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    tree->processLeaf(q, leaf);
}
}   // namespace ns_hkcdStaticTree_Tree_processLeaf_hknpExternMeshShape_3

// @f4 0x1416823e0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape {
// hkMath::hkSse_floatThree and hkMath::hkSse_floatHalf are not bound in the shared map yet. Their 16-byte constants
// (3.0f x4 and 0.5f x4) sit at 0x142db9ea0 and 0x142db9eb0, right after hkMath::hkSse_floatTwo (0x142db9e90),
// so the prelude's declarations are named by placeholder here.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hkcdVertex : public hkVector4f
{
};

template <typename T>
struct hkRelArray
{
    __forceinline T* begin() const { return (T*)(hkUlong(this) + m_offset); }
    __forceinline int getSize() const { return m_size; }

    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpConvexShape : public hknpShape
{
public:
    __forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 m_reserved[3];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face
    {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices;
        hkUint8 m_minHalfAngle;
    };

    __forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    __forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
    {
        hkcdVertex* vertices = getVertices();
        hkVector4f* planes = getPlanes();
        hkVector4f plane;
        calcPlane(a, b, c, plane);
        vertices[0] = (const hkcdVertex&)a;
        vertices[1] = (const hkcdVertex&)b;
        vertices[2] = (const hkcdVertex&)c;
        vertices[3] = (const hkcdVertex&)a;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(0);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }

    static __forceinline void calcPlane(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c,
        hkVector4f& planeOut)
    {
        hkVector4f ab;
        ab.setSub(b, a);
        hkVector4f ac;
        ac.setSub(c, a);
        // normal.setCross(ab, ac), written out: the original's scheduling here takes the second product first
        hkVector4f normal;
        const __m128 cross1 = _mm_mul_ps(ac.m_quad, _mm_shuffle_ps(ab.m_quad, ab.m_quad, _MM_SHUFFLE(3, 0, 2, 1)));
        const __m128 cross0 = _mm_mul_ps(ab.m_quad, _mm_shuffle_ps(ac.m_quad, ac.m_quad, _MM_SHUFFLE(3, 0, 2, 1)));
        const __m128 diff = _mm_sub_ps(cross0, cross1);
        normal.m_quad = _mm_shuffle_ps(diff, diff, _MM_SHUFFLE(3, 0, 2, 1));
        const hkSimdFloat32 invLength = normal.lengthInverse<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        normal.setW(-normal.dot<3>(a));
        normal.mul(invLength);
        planeOut = normal;
    }
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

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

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST
    };
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector) const;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
struct ShapeCastQueryUnscaled
{
    __forceinline void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        const hkUint32 triangleIndex = leaf.m_node->getData();
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hkVector4f vertices[3];
        m_shape->m_mesh->getTriangleVertices(triangleIndex, vertices);
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);

        hknpTriangleShape* targetTriangleShape = m_queryContext->m_targetTriangle;
        targetTriangleShape->_setVertices(vertices[0], vertices[1], vertices[2]);
        targetTriangleShape->m_convexRadius = m_shape->m_convexRadius;

        hknpShapeQueryInfo targetChildShapeInfo(*m_targetShapeInfo);
        targetChildShapeInfo.m_parentShape = m_shape;
        targetChildShapeInfo.m_shapeKeyPath.appendSubKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;

        if (m_queryContext->m_shapeTagCodec)
        {
            const hkUint16 targetShapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::SHAPE_CAST,
                m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_shape, shapeKey, targetTriangleShape,
                &targetChildShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = m_query->m_shape;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = targetTriangleShape;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return;
                }
            }
        }

        m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, targetTriangleShape,
            targetChildShapeFilterData, targetChildShapeInfo, m_queryToTarget, m_queryAndTargetSwapped, m_collector,
            m_startCollector);
    }

    const hknpExternMeshShape* m_shape;
    void* m_pad08;
    hkTransformf m_queryToTarget;
    hknpCollisionQueryContext* m_queryContext;
    const hknpShapeCastQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector* m_collector;
    hknpCollisionQueryCollector* m_startCollector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkcdRay m_ray;
        hkVector4f m_halfExtent;
        int m_selectResult;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

namespace hkcdStaticTree
{
class DefaultTreeStorage6 : public Tree<DynamicStorage6>
{
};
}

// src: PC_PDB_2019 0x1416823e0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>
//     ::processLeaf<hkcdStaticTree::DefaultTreeStorage6, hkcdTreeQueriesStacks::Dynamic<64,Tree<DynamicStorage6>::Slot>,
//     AabbCastWrapperExternal<hknpExternMeshShapeInternals::ShapeCastQueryUnscaled> >
void hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape(const hkcdStaticTree::DefaultTreeStorage6& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>& stack,
    hkcdTreeQueriesDynamic64::AabbCastWrapperExternal<hknpExternMeshShapeInternals::ShapeCastQueryUnscaled>& query, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    query.processLeaf(leaf);
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141682800
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape_2 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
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

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
template <typename COLLECTOR>
struct AabbOverlaps
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    __forceinline hkUint32 processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return 1;
                }
            }

            m_collector->pushBack(shapeKey);
        }
        else
        {
            m_collector->pushBack(shapeKey);
        }
        return 1;
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

namespace hkcdStaticTree
{
class DefaultTreeStorage6 : public Tree<DynamicStorage6>
{
};
}

// src: PC_PDB_2019 0x141682800
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<
//     hkcdStaticTree::DefaultTreeStorage6, hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>,
//     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hkArray<hkUint32, hkContainerHeapAllocator> > > >
void hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape_2(const hkcdStaticTree::DefaultTreeStorage6& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>& stack,
    hkcdTreeQueriesDynamic64::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hkArray<hkUint32, hkContainerHeapAllocator> > >& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& context)
{
    query.processLeaf(context);
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape_2

// @f4 0x141682a10
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape_3 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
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

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    // The game keeps both filter inputs on 16-byte slots (HK_ALIGN16).
    struct __declspec(align(16)) FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
template <typename COLLECTOR>
struct AabbOverlaps
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    __forceinline hkUint32 processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return 1;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_query->m_filterData,
                targetShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_collector);
        }
        return 1;
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

namespace hkcdStaticTree
{
class DefaultTreeStorage6 : public Tree<DynamicStorage6>
{
};
}

// src: PC_PDB_2019 0x141682a10
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<
//     hkcdStaticTree::DefaultTreeStorage6, hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>,
//     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> > >
void hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape_3(const hkcdStaticTree::DefaultTreeStorage6& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>& stack,
    hkcdTreeQueriesDynamic64::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& context)
{
    query.processLeaf(context);
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape_3

// @f4 0x141682d40
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape_4 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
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

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
template <typename COLLECTOR>
struct AabbOverlaps
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    __forceinline hkUint32 processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return 1;
                }
            }

            m_collector->pushBack(shapeKey);
        }
        else
        {
            m_collector->pushBack(shapeKey);
        }
        return 1;
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

namespace hkcdStaticTree
{
class DefaultTreeStorage6 : public Tree<DynamicStorage6>
{
};
}

// src: PC_PDB_2019 0x141682d40
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<
//     hkcdStaticTree::DefaultTreeStorage6, hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>,
//     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hkArray<hkUint32, hkContainerHeapAllocator> > > >
void hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape_4(const hkcdStaticTree::DefaultTreeStorage6& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>& stack,
    hkcdTreeQueriesDynamic64::AabbOverlapsNoEarlyExitWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hkArray<hkUint32, hkContainerHeapAllocator> > >& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& context)
{
    query.processLeaf(context);
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape_4

// @f4 0x141682f50
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape_5 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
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

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    // The game keeps both filter inputs on 16-byte slots (HK_ALIGN16).
    struct __declspec(align(16)) FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
template <typename COLLECTOR>
struct AabbOverlaps
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    __forceinline hkUint32 processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return 1;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_query->m_filterData,
                targetShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_collector);
        }
        return 1;
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

namespace hkcdStaticTree
{
class DefaultTreeStorage6 : public Tree<DynamicStorage6>
{
};
}

// src: PC_PDB_2019 0x141682f50
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<
//     hkcdStaticTree::DefaultTreeStorage6, hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>,
//     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> > >
void hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape_5(const hkcdStaticTree::DefaultTreeStorage6& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>& stack,
    hkcdTreeQueriesDynamic64::AabbOverlapsNoEarlyExitWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& context)
{
    query.processLeaf(context);
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpExternMeshShape_5

// @f4 0x141688270
namespace ns_hkcdTreeQueries_unary_hknpExternMeshShape_13 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot { uint8_t data[48]; };

struct DynamicStack {
    Slot* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack(int32_t cap);
    __forceinline ~DynamicStack();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc(hkLifoAllocator* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree(hkLifoAllocator* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack::DynamicStack(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    Slot* p = (Slot*)FastBlockAlloc(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack::~DynamicStack() {
    Slot* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot));
    }
}

extern "C" void hkcdTreeQueries_unary_hknpExternMeshShape_6(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x141688270
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hknpExternMeshShape_6(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpExternMeshShape_13

// @f4 0x1416883a0
namespace ns_hkcdTreeQueries_unary_hknpExternMeshShape_14 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot { uint8_t data[48]; };

struct DynamicStack {
    Slot* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack(int32_t cap);
    __forceinline ~DynamicStack();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc(hkLifoAllocator* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree(hkLifoAllocator* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack::DynamicStack(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    Slot* p = (Slot*)FastBlockAlloc(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack::~DynamicStack() {
    Slot* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot));
    }
}

extern "C" void hkcdTreeQueries_unary_hknpExternMeshShape_7(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x1416883a0
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hknpExternMeshShape_7(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpExternMeshShape_14

// @f4 0x1416884d0
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_updateNmp_1 {
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

extern "C" const __m128 hkVector4fComparison_maskToComparison_56;

// src: PC_PDB_2019 0x1416884d0
struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    struct TransposedAabb : hkcdFourAabb
    {
    };
};

namespace hkcdSimdTreeUtils
{
template <int Mask>
void updateNmp(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp);
}

// src: PC_PDB_2019 0x1416884d0
template <>
void hkcdSimdTreeUtils::updateNmp<1>(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp)
{
    const hkcdFourAabb& query = *aabb;
    const hkcdFourAabb& nodeBounds = *node;
    hkcdFourAabb& region = *nmp;

    hkVector4f ms_lo_x, ms_hi_x, ms_lo_y, ms_hi_y, ms_lo_z, ms_hi_z;
    ms_hi_x.setSub(nodeBounds.m_hx, aabb->m_lx);
    ms_lo_x.setSub(nodeBounds.m_lx, query.m_hx);
    ms_hi_y.setSub(nodeBounds.m_hy, aabb->m_ly);
    ms_lo_y.setSub(nodeBounds.m_ly, query.m_hy);
    ms_hi_z.setSub(nodeBounds.m_hz, query.m_lz);
    ms_lo_z.setSub(nodeBounds.m_lz, query.m_hz);

    hkVector4f zero = hkVector4f::getZero();
    hkVector4f clp_x, clp_y, clp_z;
    clp_x.setMin(zero, ms_hi_x);
    clp_x.setMax(clp_x, ms_lo_x);
    clp_y.setMin(zero, ms_hi_y);
    clp_y.setMax(clp_y, ms_lo_y);
    clp_z.setMin(zero, ms_hi_z);
    clp_z.setMax(clp_z, ms_lo_z);

    hkVector4f sq_x, sq_y, sq_z;
    sq_x.setMul(clp_x, clp_x);
    sq_y.setMul(clp_y, clp_y);
    sq_z.setMul(clp_z, clp_z);

    const hkVector4fComparison neg_x = clp_x.lessZero();
    const hkVector4fComparison neg_y = clp_y.lessZero();
    const hkVector4fComparison neg_z = clp_z.lessZero();

    hkVector4f h_bounds = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f l_bounds;
    l_bounds.setZero();
    l_bounds.sub(h_bounds);

    const hkVector4fComparison c_m = hkVector4fComparison::convert(hkVector4fComparison_maskToComparison_56);

    // Use the axes with the greatest separation in each active lane.
    hkVector4fComparison invalid_x, invalid_y, invalid_z;
    invalid_x.setOr(sq_x.less(sq_z), sq_x.less(sq_y));
    invalid_y.setOr(sq_y.less(sq_z), sq_y.less(sq_x));
    invalid_z.setOr(sq_z.less(sq_y), sq_z.less(sq_x));
    invalid_x.setOr(invalid_x, c_m);
    invalid_y.setOr(invalid_y, c_m);
    invalid_z.setOr(invalid_z, c_m);

    hkVector4f prj_x, prj_y, prj_z;
    prj_x.setSelect(neg_x, aabb->m_lx, query.m_hx);
    prj_x.add(clp_x);
    prj_y.setSelect(neg_y, aabb->m_ly, query.m_hy);
    prj_y.add(clp_y);
    prj_z.setSelect(neg_z, query.m_lz, query.m_hz);
    prj_z.add(clp_z);

    hkVector4f c_x, c_y, c_z;
    c_x.setSelect(neg_x, l_bounds, h_bounds);
    c_y.setSelect(neg_y, l_bounds, h_bounds);
    c_z.setSelect(neg_z, l_bounds, h_bounds);

    hkVector4f bnd_x, bnd_y, bnd_z;
    bnd_x.setSelect(invalid_x, c_x, prj_x);
    bnd_y.setSelect(invalid_y, c_y, prj_y);
    bnd_z.setSelect(invalid_z, c_z, prj_z);

    c_x.setSelect(neg_x, h_bounds, l_bounds);
    c_y.setSelect(neg_y, h_bounds, l_bounds);
    c_z.setSelect(neg_z, h_bounds, l_bounds);

    hkVector4f lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;
    lo_x.setMin(bnd_x, c_x);
    lo_x.setMax(lo_x, region.m_lx);
    lo_y.setMin(bnd_y, c_y);
    lo_y.setMax(lo_y, region.m_ly);
    lo_z.setMin(bnd_z, c_z);
    lo_z.setMax(lo_z, region.m_lz);
    hi_x.setMax(bnd_x, c_x);
    hi_x.setMin(hi_x, region.m_hx);
    hi_y.setMax(bnd_y, c_y);
    hi_y.setMin(hi_y, region.m_hy);
    hi_z.setMax(bnd_z, c_z);
    hi_z.setMin(hi_z, region.m_hz);

    region.m_lx = lo_x;
    region.m_ly = lo_y;
    region.m_lz = lo_z;
    region.m_hx = hi_x;
    region.m_hy = hi_y;
    region.m_hz = hi_z;
}
}   // namespace ns_hkcdSimdTreeUtils_updateNmp_1
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141688760
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_updateNmp_2 {
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

extern "C" const __m128 hkVector4fComparison_maskToComparison_52;

// src: PC_PDB_2019 0x141688760
struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    struct TransposedAabb : hkcdFourAabb
    {
    };
};

namespace hkcdSimdTreeUtils
{
template <int Mask>
void updateNmp(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp);
}

// src: PC_PDB_2019 0x141688760
template <>
void hkcdSimdTreeUtils::updateNmp<2>(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp)
{
    const hkcdFourAabb& query = *aabb;
    const hkcdFourAabb& nodeBounds = *node;
    hkcdFourAabb& region = *nmp;

    hkVector4f ms_lo_x, ms_hi_x, ms_lo_y, ms_hi_y, ms_lo_z, ms_hi_z;
    ms_hi_x.setSub(nodeBounds.m_hx, aabb->m_lx);
    ms_lo_x.setSub(nodeBounds.m_lx, query.m_hx);
    ms_hi_y.setSub(nodeBounds.m_hy, aabb->m_ly);
    ms_lo_y.setSub(nodeBounds.m_ly, query.m_hy);
    ms_hi_z.setSub(nodeBounds.m_hz, query.m_lz);
    ms_lo_z.setSub(nodeBounds.m_lz, query.m_hz);

    hkVector4f zero = hkVector4f::getZero();
    hkVector4f clp_x, clp_y, clp_z;
    clp_x.setMin(zero, ms_hi_x);
    clp_x.setMax(clp_x, ms_lo_x);
    clp_y.setMin(zero, ms_hi_y);
    clp_y.setMax(clp_y, ms_lo_y);
    clp_z.setMin(zero, ms_hi_z);
    clp_z.setMax(clp_z, ms_lo_z);

    hkVector4f sq_x, sq_y, sq_z;
    sq_x.setMul(clp_x, clp_x);
    sq_y.setMul(clp_y, clp_y);
    sq_z.setMul(clp_z, clp_z);

    const hkVector4fComparison neg_x = clp_x.lessZero();
    const hkVector4fComparison neg_y = clp_y.lessZero();
    const hkVector4fComparison neg_z = clp_z.lessZero();

    hkVector4f h_bounds = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f l_bounds;
    l_bounds.setZero();
    l_bounds.sub(h_bounds);

    const hkVector4fComparison c_m = hkVector4fComparison::convert(hkVector4fComparison_maskToComparison_52);

    // Use the axes with the greatest separation in each active lane.
    hkVector4fComparison invalid_x, invalid_y, invalid_z;
    invalid_x.setOr(sq_x.less(sq_z), sq_x.less(sq_y));
    invalid_y.setOr(sq_y.less(sq_z), sq_y.less(sq_x));
    invalid_z.setOr(sq_z.less(sq_y), sq_z.less(sq_x));
    invalid_x.setOr(invalid_x, c_m);
    invalid_y.setOr(invalid_y, c_m);
    invalid_z.setOr(invalid_z, c_m);

    hkVector4f prj_x, prj_y, prj_z;
    prj_x.setSelect(neg_x, aabb->m_lx, query.m_hx);
    prj_x.add(clp_x);
    prj_y.setSelect(neg_y, aabb->m_ly, query.m_hy);
    prj_y.add(clp_y);
    prj_z.setSelect(neg_z, query.m_lz, query.m_hz);
    prj_z.add(clp_z);

    hkVector4f c_x, c_y, c_z;
    c_x.setSelect(neg_x, l_bounds, h_bounds);
    c_y.setSelect(neg_y, l_bounds, h_bounds);
    c_z.setSelect(neg_z, l_bounds, h_bounds);

    hkVector4f bnd_x, bnd_y, bnd_z;
    bnd_x.setSelect(invalid_x, c_x, prj_x);
    bnd_y.setSelect(invalid_y, c_y, prj_y);
    bnd_z.setSelect(invalid_z, c_z, prj_z);

    c_x.setSelect(neg_x, h_bounds, l_bounds);
    c_y.setSelect(neg_y, h_bounds, l_bounds);
    c_z.setSelect(neg_z, h_bounds, l_bounds);

    hkVector4f lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;
    lo_x.setMin(bnd_x, c_x);
    lo_x.setMax(lo_x, region.m_lx);
    lo_y.setMin(bnd_y, c_y);
    lo_y.setMax(lo_y, region.m_ly);
    lo_z.setMin(bnd_z, c_z);
    lo_z.setMax(lo_z, region.m_lz);
    hi_x.setMax(bnd_x, c_x);
    hi_x.setMin(hi_x, region.m_hx);
    hi_y.setMax(bnd_y, c_y);
    hi_y.setMin(hi_y, region.m_hy);
    hi_z.setMax(bnd_z, c_z);
    hi_z.setMin(hi_z, region.m_hz);

    region.m_lx = lo_x;
    region.m_ly = lo_y;
    region.m_lz = lo_z;
    region.m_hx = hi_x;
    region.m_hy = hi_y;
    region.m_hz = hi_z;
}

}   // namespace ns_hkcdSimdTreeUtils_updateNmp_2
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1416889f0
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_updateNmp_3 {
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

extern "C" const __m128 hkVector4fComparison_maskToComparison_48;

// src: PC_PDB_2019 0x1416889f0
struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    struct TransposedAabb : hkcdFourAabb
    {
    };
};

namespace hkcdSimdTreeUtils
{
template <int Mask>
void updateNmp(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp);
}

// src: PC_PDB_2019 0x1416889f0
template <>
void hkcdSimdTreeUtils::updateNmp<3>(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp)
{
    const hkcdFourAabb& query = *aabb;
    const hkcdFourAabb& nodeBounds = *node;
    hkcdFourAabb& region = *nmp;

    hkVector4f ms_lo_x, ms_hi_x, ms_lo_y, ms_hi_y, ms_lo_z, ms_hi_z;
    ms_hi_x.setSub(nodeBounds.m_hx, aabb->m_lx);
    ms_lo_x.setSub(nodeBounds.m_lx, query.m_hx);
    ms_hi_y.setSub(nodeBounds.m_hy, aabb->m_ly);
    ms_lo_y.setSub(nodeBounds.m_ly, query.m_hy);
    ms_hi_z.setSub(nodeBounds.m_hz, query.m_lz);
    ms_lo_z.setSub(nodeBounds.m_lz, query.m_hz);

    hkVector4f zero = hkVector4f::getZero();
    hkVector4f clp_x, clp_y, clp_z;
    clp_x.setMin(zero, ms_hi_x);
    clp_x.setMax(clp_x, ms_lo_x);
    clp_y.setMin(zero, ms_hi_y);
    clp_y.setMax(clp_y, ms_lo_y);
    clp_z.setMin(zero, ms_hi_z);
    clp_z.setMax(clp_z, ms_lo_z);

    hkVector4f sq_x, sq_y, sq_z;
    sq_x.setMul(clp_x, clp_x);
    sq_y.setMul(clp_y, clp_y);
    sq_z.setMul(clp_z, clp_z);

    const hkVector4fComparison neg_x = clp_x.lessZero();
    const hkVector4fComparison neg_y = clp_y.lessZero();
    const hkVector4fComparison neg_z = clp_z.lessZero();

    hkVector4f h_bounds = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f l_bounds;
    l_bounds.setZero();
    l_bounds.sub(h_bounds);

    const hkVector4fComparison c_m = hkVector4fComparison::convert(hkVector4fComparison_maskToComparison_48);

    // Use the axes with the greatest separation in each active lane.
    hkVector4fComparison invalid_x, invalid_y, invalid_z;
    invalid_x.setOr(sq_x.less(sq_z), sq_x.less(sq_y));
    invalid_y.setOr(sq_y.less(sq_z), sq_y.less(sq_x));
    invalid_z.setOr(sq_z.less(sq_y), sq_z.less(sq_x));
    invalid_x.setOr(invalid_x, c_m);
    invalid_y.setOr(invalid_y, c_m);
    invalid_z.setOr(invalid_z, c_m);

    hkVector4f prj_x, prj_y, prj_z;
    prj_x.setSelect(neg_x, aabb->m_lx, query.m_hx);
    prj_x.add(clp_x);
    prj_y.setSelect(neg_y, aabb->m_ly, query.m_hy);
    prj_y.add(clp_y);
    prj_z.setSelect(neg_z, query.m_lz, query.m_hz);
    prj_z.add(clp_z);

    hkVector4f c_x, c_y, c_z;
    c_x.setSelect(neg_x, l_bounds, h_bounds);
    c_y.setSelect(neg_y, l_bounds, h_bounds);
    c_z.setSelect(neg_z, l_bounds, h_bounds);

    hkVector4f bnd_x, bnd_y, bnd_z;
    bnd_x.setSelect(invalid_x, c_x, prj_x);
    bnd_y.setSelect(invalid_y, c_y, prj_y);
    bnd_z.setSelect(invalid_z, c_z, prj_z);

    c_x.setSelect(neg_x, h_bounds, l_bounds);
    c_y.setSelect(neg_y, h_bounds, l_bounds);
    c_z.setSelect(neg_z, h_bounds, l_bounds);

    hkVector4f lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;
    lo_x.setMin(bnd_x, c_x);
    lo_x.setMax(lo_x, region.m_lx);
    lo_y.setMin(bnd_y, c_y);
    lo_y.setMax(lo_y, region.m_ly);
    lo_z.setMin(bnd_z, c_z);
    lo_z.setMax(lo_z, region.m_lz);
    hi_x.setMax(bnd_x, c_x);
    hi_x.setMin(hi_x, region.m_hx);
    hi_y.setMax(bnd_y, c_y);
    hi_y.setMin(hi_y, region.m_hy);
    hi_z.setMax(bnd_z, c_z);
    hi_z.setMin(hi_z, region.m_hz);

    region.m_lx = lo_x;
    region.m_ly = lo_y;
    region.m_lz = lo_z;
    region.m_hx = hi_x;
    region.m_hy = hi_y;
    region.m_hz = hi_z;
}

}   // namespace ns_hkcdSimdTreeUtils_updateNmp_3
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141688c80
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_updateNmp_4 {
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

extern "C" const __m128 hkVector4fComparison_maskToComparison_44;

// src: PC_PDB_2019 0x141688c80
struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    struct TransposedAabb : hkcdFourAabb
    {
    };
};

namespace hkcdSimdTreeUtils
{
template <int Mask>
void updateNmp(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp);
}

// src: PC_PDB_2019 0x141688c80
template <>
void hkcdSimdTreeUtils::updateNmp<4>(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp)
{
    const hkcdFourAabb& query = *aabb;
    const hkcdFourAabb& nodeBounds = *node;
    hkcdFourAabb& region = *nmp;

    hkVector4f ms_lo_x, ms_hi_x, ms_lo_y, ms_hi_y, ms_lo_z, ms_hi_z;
    ms_hi_x.setSub(nodeBounds.m_hx, aabb->m_lx);
    ms_lo_x.setSub(nodeBounds.m_lx, query.m_hx);
    ms_hi_y.setSub(nodeBounds.m_hy, aabb->m_ly);
    ms_lo_y.setSub(nodeBounds.m_ly, query.m_hy);
    ms_hi_z.setSub(nodeBounds.m_hz, query.m_lz);
    ms_lo_z.setSub(nodeBounds.m_lz, query.m_hz);

    hkVector4f zero = hkVector4f::getZero();
    hkVector4f clp_x, clp_y, clp_z;
    clp_x.setMin(zero, ms_hi_x);
    clp_x.setMax(clp_x, ms_lo_x);
    clp_y.setMin(zero, ms_hi_y);
    clp_y.setMax(clp_y, ms_lo_y);
    clp_z.setMin(zero, ms_hi_z);
    clp_z.setMax(clp_z, ms_lo_z);

    hkVector4f sq_x, sq_y, sq_z;
    sq_x.setMul(clp_x, clp_x);
    sq_y.setMul(clp_y, clp_y);
    sq_z.setMul(clp_z, clp_z);

    const hkVector4fComparison neg_x = clp_x.lessZero();
    const hkVector4fComparison neg_y = clp_y.lessZero();
    const hkVector4fComparison neg_z = clp_z.lessZero();

    hkVector4f h_bounds = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f l_bounds;
    l_bounds.setZero();
    l_bounds.sub(h_bounds);

    const hkVector4fComparison c_m = hkVector4fComparison::convert(hkVector4fComparison_maskToComparison_44);

    // Use the axes with the greatest separation in each active lane.
    hkVector4fComparison invalid_x, invalid_y, invalid_z;
    invalid_x.setOr(sq_x.less(sq_z), sq_x.less(sq_y));
    invalid_y.setOr(sq_y.less(sq_z), sq_y.less(sq_x));
    invalid_z.setOr(sq_z.less(sq_y), sq_z.less(sq_x));
    invalid_x.setOr(invalid_x, c_m);
    invalid_y.setOr(invalid_y, c_m);
    invalid_z.setOr(invalid_z, c_m);

    hkVector4f prj_x, prj_y, prj_z;
    prj_x.setSelect(neg_x, aabb->m_lx, query.m_hx);
    prj_x.add(clp_x);
    prj_y.setSelect(neg_y, aabb->m_ly, query.m_hy);
    prj_y.add(clp_y);
    prj_z.setSelect(neg_z, query.m_lz, query.m_hz);
    prj_z.add(clp_z);

    hkVector4f c_x, c_y, c_z;
    c_x.setSelect(neg_x, l_bounds, h_bounds);
    c_y.setSelect(neg_y, l_bounds, h_bounds);
    c_z.setSelect(neg_z, l_bounds, h_bounds);

    hkVector4f bnd_x, bnd_y, bnd_z;
    bnd_x.setSelect(invalid_x, c_x, prj_x);
    bnd_y.setSelect(invalid_y, c_y, prj_y);
    bnd_z.setSelect(invalid_z, c_z, prj_z);

    c_x.setSelect(neg_x, h_bounds, l_bounds);
    c_y.setSelect(neg_y, h_bounds, l_bounds);
    c_z.setSelect(neg_z, h_bounds, l_bounds);

    hkVector4f lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;
    lo_x.setMin(bnd_x, c_x);
    lo_x.setMax(lo_x, region.m_lx);
    lo_y.setMin(bnd_y, c_y);
    lo_y.setMax(lo_y, region.m_ly);
    lo_z.setMin(bnd_z, c_z);
    lo_z.setMax(lo_z, region.m_lz);
    hi_x.setMax(bnd_x, c_x);
    hi_x.setMin(hi_x, region.m_hx);
    hi_y.setMax(bnd_y, c_y);
    hi_y.setMin(hi_y, region.m_hy);
    hi_z.setMax(bnd_z, c_z);
    hi_z.setMin(hi_z, region.m_hz);

    region.m_lx = lo_x;
    region.m_ly = lo_y;
    region.m_lz = lo_z;
    region.m_hx = hi_x;
    region.m_hy = hi_y;
    region.m_hz = hi_z;
}

}   // namespace ns_hkcdSimdTreeUtils_updateNmp_4
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141688f10
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_updateNmp_5 {
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

extern "C" const __m128 hkVector4fComparison_maskToComparison_40_hknpExternMeshShape;

// src: PC_PDB_2019 0x141688f10
struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    struct TransposedAabb : hkcdFourAabb
    {
    };
};

namespace hkcdSimdTreeUtils
{
template <int Mask>
void updateNmp(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp);
}

// src: PC_PDB_2019 0x141688f10
template <>
void hkcdSimdTreeUtils::updateNmp<5>(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp)
{
    const hkcdFourAabb& query = *aabb;
    const hkcdFourAabb& nodeBounds = *node;
    hkcdFourAabb& region = *nmp;

    hkVector4f ms_lo_x, ms_hi_x, ms_lo_y, ms_hi_y, ms_lo_z, ms_hi_z;
    ms_hi_x.setSub(nodeBounds.m_hx, aabb->m_lx);
    ms_lo_x.setSub(nodeBounds.m_lx, query.m_hx);
    ms_hi_y.setSub(nodeBounds.m_hy, aabb->m_ly);
    ms_lo_y.setSub(nodeBounds.m_ly, query.m_hy);
    ms_hi_z.setSub(nodeBounds.m_hz, query.m_lz);
    ms_lo_z.setSub(nodeBounds.m_lz, query.m_hz);

    hkVector4f zero = hkVector4f::getZero();
    hkVector4f clp_x, clp_y, clp_z;
    clp_x.setMin(zero, ms_hi_x);
    clp_x.setMax(clp_x, ms_lo_x);
    clp_y.setMin(zero, ms_hi_y);
    clp_y.setMax(clp_y, ms_lo_y);
    clp_z.setMin(zero, ms_hi_z);
    clp_z.setMax(clp_z, ms_lo_z);

    hkVector4f sq_x, sq_y, sq_z;
    sq_x.setMul(clp_x, clp_x);
    sq_y.setMul(clp_y, clp_y);
    sq_z.setMul(clp_z, clp_z);

    const hkVector4fComparison neg_x = clp_x.lessZero();
    const hkVector4fComparison neg_y = clp_y.lessZero();
    const hkVector4fComparison neg_z = clp_z.lessZero();

    hkVector4f h_bounds = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f l_bounds;
    l_bounds.setZero();
    l_bounds.sub(h_bounds);

    const hkVector4fComparison c_m = hkVector4fComparison::convert(hkVector4fComparison_maskToComparison_40_hknpExternMeshShape);

    // Use the axes with the greatest separation in each active lane.
    hkVector4fComparison invalid_x, invalid_y, invalid_z;
    invalid_x.setOr(sq_x.less(sq_z), sq_x.less(sq_y));
    invalid_y.setOr(sq_y.less(sq_z), sq_y.less(sq_x));
    invalid_z.setOr(sq_z.less(sq_y), sq_z.less(sq_x));
    invalid_x.setOr(invalid_x, c_m);
    invalid_y.setOr(invalid_y, c_m);
    invalid_z.setOr(invalid_z, c_m);

    hkVector4f prj_x, prj_y, prj_z;
    prj_x.setSelect(neg_x, aabb->m_lx, query.m_hx);
    prj_x.add(clp_x);
    prj_y.setSelect(neg_y, aabb->m_ly, query.m_hy);
    prj_y.add(clp_y);
    prj_z.setSelect(neg_z, query.m_lz, query.m_hz);
    prj_z.add(clp_z);

    hkVector4f c_x, c_y, c_z;
    c_x.setSelect(neg_x, l_bounds, h_bounds);
    c_y.setSelect(neg_y, l_bounds, h_bounds);
    c_z.setSelect(neg_z, l_bounds, h_bounds);

    hkVector4f bnd_x, bnd_y, bnd_z;
    bnd_x.setSelect(invalid_x, c_x, prj_x);
    bnd_y.setSelect(invalid_y, c_y, prj_y);
    bnd_z.setSelect(invalid_z, c_z, prj_z);

    c_x.setSelect(neg_x, h_bounds, l_bounds);
    c_y.setSelect(neg_y, h_bounds, l_bounds);
    c_z.setSelect(neg_z, h_bounds, l_bounds);

    hkVector4f lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;
    lo_x.setMin(bnd_x, c_x);
    lo_x.setMax(lo_x, region.m_lx);
    lo_y.setMin(bnd_y, c_y);
    lo_y.setMax(lo_y, region.m_ly);
    lo_z.setMin(bnd_z, c_z);
    lo_z.setMax(lo_z, region.m_lz);
    hi_x.setMax(bnd_x, c_x);
    hi_x.setMin(hi_x, region.m_hx);
    hi_y.setMax(bnd_y, c_y);
    hi_y.setMin(hi_y, region.m_hy);
    hi_z.setMax(bnd_z, c_z);
    hi_z.setMin(hi_z, region.m_hz);

    region.m_lx = lo_x;
    region.m_ly = lo_y;
    region.m_lz = lo_z;
    region.m_hx = hi_x;
    region.m_hy = hi_y;
    region.m_hz = hi_z;
}

}   // namespace ns_hkcdSimdTreeUtils_updateNmp_5
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1416891a0
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_updateNmp_6 {
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

extern "C" const __m128 hkVector4fComparison_maskToComparison_36_hknpExternMeshShape;

// src: PC_PDB_2019 0x1416891a0
struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    struct TransposedAabb : hkcdFourAabb
    {
    };
};

namespace hkcdSimdTreeUtils
{
template <int Mask>
void updateNmp(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp);
}

// src: PC_PDB_2019 0x1416891a0
template <>
void hkcdSimdTreeUtils::updateNmp<6>(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp)
{
    const hkcdFourAabb& query = *aabb;
    const hkcdFourAabb& nodeBounds = *node;
    hkcdFourAabb& region = *nmp;

    hkVector4f ms_lo_x, ms_hi_x, ms_lo_y, ms_hi_y, ms_lo_z, ms_hi_z;
    ms_hi_x.setSub(nodeBounds.m_hx, aabb->m_lx);
    ms_lo_x.setSub(nodeBounds.m_lx, query.m_hx);
    ms_hi_y.setSub(nodeBounds.m_hy, aabb->m_ly);
    ms_lo_y.setSub(nodeBounds.m_ly, query.m_hy);
    ms_hi_z.setSub(nodeBounds.m_hz, query.m_lz);
    ms_lo_z.setSub(nodeBounds.m_lz, query.m_hz);

    hkVector4f zero = hkVector4f::getZero();
    hkVector4f clp_x, clp_y, clp_z;
    clp_x.setMin(zero, ms_hi_x);
    clp_x.setMax(clp_x, ms_lo_x);
    clp_y.setMin(zero, ms_hi_y);
    clp_y.setMax(clp_y, ms_lo_y);
    clp_z.setMin(zero, ms_hi_z);
    clp_z.setMax(clp_z, ms_lo_z);

    hkVector4f sq_x, sq_y, sq_z;
    sq_x.setMul(clp_x, clp_x);
    sq_y.setMul(clp_y, clp_y);
    sq_z.setMul(clp_z, clp_z);

    const hkVector4fComparison neg_x = clp_x.lessZero();
    const hkVector4fComparison neg_y = clp_y.lessZero();
    const hkVector4fComparison neg_z = clp_z.lessZero();

    hkVector4f h_bounds = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f l_bounds;
    l_bounds.setZero();
    l_bounds.sub(h_bounds);

    const hkVector4fComparison c_m = hkVector4fComparison::convert(hkVector4fComparison_maskToComparison_36_hknpExternMeshShape);

    // Use the axes with the greatest separation in each active lane.
    hkVector4fComparison invalid_x, invalid_y, invalid_z;
    invalid_x.setOr(sq_x.less(sq_z), sq_x.less(sq_y));
    invalid_y.setOr(sq_y.less(sq_z), sq_y.less(sq_x));
    invalid_z.setOr(sq_z.less(sq_y), sq_z.less(sq_x));
    invalid_x.setOr(invalid_x, c_m);
    invalid_y.setOr(invalid_y, c_m);
    invalid_z.setOr(invalid_z, c_m);

    hkVector4f prj_x, prj_y, prj_z;
    prj_x.setSelect(neg_x, aabb->m_lx, query.m_hx);
    prj_x.add(clp_x);
    prj_y.setSelect(neg_y, aabb->m_ly, query.m_hy);
    prj_y.add(clp_y);
    prj_z.setSelect(neg_z, query.m_lz, query.m_hz);
    prj_z.add(clp_z);

    hkVector4f c_x, c_y, c_z;
    c_x.setSelect(neg_x, l_bounds, h_bounds);
    c_y.setSelect(neg_y, l_bounds, h_bounds);
    c_z.setSelect(neg_z, l_bounds, h_bounds);

    hkVector4f bnd_x, bnd_y, bnd_z;
    bnd_x.setSelect(invalid_x, c_x, prj_x);
    bnd_y.setSelect(invalid_y, c_y, prj_y);
    bnd_z.setSelect(invalid_z, c_z, prj_z);

    c_x.setSelect(neg_x, h_bounds, l_bounds);
    c_y.setSelect(neg_y, h_bounds, l_bounds);
    c_z.setSelect(neg_z, h_bounds, l_bounds);

    hkVector4f lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;
    lo_x.setMin(bnd_x, c_x);
    lo_x.setMax(lo_x, region.m_lx);
    lo_y.setMin(bnd_y, c_y);
    lo_y.setMax(lo_y, region.m_ly);
    lo_z.setMin(bnd_z, c_z);
    lo_z.setMax(lo_z, region.m_lz);
    hi_x.setMax(bnd_x, c_x);
    hi_x.setMin(hi_x, region.m_hx);
    hi_y.setMax(bnd_y, c_y);
    hi_y.setMin(hi_y, region.m_hy);
    hi_z.setMax(bnd_z, c_z);
    hi_z.setMin(hi_z, region.m_hz);

    region.m_lx = lo_x;
    region.m_ly = lo_y;
    region.m_lz = lo_z;
    region.m_hx = hi_x;
    region.m_hy = hi_y;
    region.m_hz = hi_z;
}

}   // namespace ns_hkcdSimdTreeUtils_updateNmp_6
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141689430
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_updateNmp_7 {
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

extern "C" const __m128 hkVector4fComparison_maskToComparison_32_hknpExternMeshShape;

// src: PC_PDB_2019 0x141689430
struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    struct TransposedAabb : hkcdFourAabb
    {
    };
};

namespace hkcdSimdTreeUtils
{
template <int Mask>
void updateNmp(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp);
}

// src: PC_PDB_2019 0x141689430
template <>
void hkcdSimdTreeUtils::updateNmp<7>(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp)
{
    const hkcdFourAabb& query = *aabb;
    const hkcdFourAabb& nodeBounds = *node;
    hkcdFourAabb& region = *nmp;

    hkVector4f ms_lo_x, ms_hi_x, ms_lo_y, ms_hi_y, ms_lo_z, ms_hi_z;
    ms_hi_x.setSub(nodeBounds.m_hx, aabb->m_lx);
    ms_lo_x.setSub(nodeBounds.m_lx, query.m_hx);
    ms_hi_y.setSub(nodeBounds.m_hy, aabb->m_ly);
    ms_lo_y.setSub(nodeBounds.m_ly, query.m_hy);
    ms_hi_z.setSub(nodeBounds.m_hz, query.m_lz);
    ms_lo_z.setSub(nodeBounds.m_lz, query.m_hz);

    hkVector4f zero = hkVector4f::getZero();
    hkVector4f clp_x, clp_y, clp_z;
    clp_x.setMin(zero, ms_hi_x);
    clp_x.setMax(clp_x, ms_lo_x);
    clp_y.setMin(zero, ms_hi_y);
    clp_y.setMax(clp_y, ms_lo_y);
    clp_z.setMin(zero, ms_hi_z);
    clp_z.setMax(clp_z, ms_lo_z);

    hkVector4f sq_x, sq_y, sq_z;
    sq_x.setMul(clp_x, clp_x);
    sq_y.setMul(clp_y, clp_y);
    sq_z.setMul(clp_z, clp_z);

    const hkVector4fComparison neg_x = clp_x.lessZero();
    const hkVector4fComparison neg_y = clp_y.lessZero();
    const hkVector4fComparison neg_z = clp_z.lessZero();

    hkVector4f h_bounds = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f l_bounds;
    l_bounds.setZero();
    l_bounds.sub(h_bounds);

    const hkVector4fComparison c_m = hkVector4fComparison::convert(hkVector4fComparison_maskToComparison_32_hknpExternMeshShape);

    // Use the axes with the greatest separation in each active lane.
    hkVector4fComparison invalid_x, invalid_y, invalid_z;
    invalid_x.setOr(sq_x.less(sq_z), sq_x.less(sq_y));
    invalid_y.setOr(sq_y.less(sq_z), sq_y.less(sq_x));
    invalid_z.setOr(sq_z.less(sq_y), sq_z.less(sq_x));
    invalid_x.setOr(invalid_x, c_m);
    invalid_y.setOr(invalid_y, c_m);
    invalid_z.setOr(invalid_z, c_m);

    hkVector4f prj_x, prj_y, prj_z;
    prj_x.setSelect(neg_x, aabb->m_lx, query.m_hx);
    prj_x.add(clp_x);
    prj_y.setSelect(neg_y, aabb->m_ly, query.m_hy);
    prj_y.add(clp_y);
    prj_z.setSelect(neg_z, query.m_lz, query.m_hz);
    prj_z.add(clp_z);

    hkVector4f c_x, c_y, c_z;
    c_x.setSelect(neg_x, l_bounds, h_bounds);
    c_y.setSelect(neg_y, l_bounds, h_bounds);
    c_z.setSelect(neg_z, l_bounds, h_bounds);

    hkVector4f bnd_x, bnd_y, bnd_z;
    bnd_x.setSelect(invalid_x, c_x, prj_x);
    bnd_y.setSelect(invalid_y, c_y, prj_y);
    bnd_z.setSelect(invalid_z, c_z, prj_z);

    c_x.setSelect(neg_x, h_bounds, l_bounds);
    c_y.setSelect(neg_y, h_bounds, l_bounds);
    c_z.setSelect(neg_z, h_bounds, l_bounds);

    hkVector4f lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;
    lo_x.setMin(bnd_x, c_x);
    lo_x.setMax(lo_x, region.m_lx);
    lo_y.setMin(bnd_y, c_y);
    lo_y.setMax(lo_y, region.m_ly);
    lo_z.setMin(bnd_z, c_z);
    lo_z.setMax(lo_z, region.m_lz);
    hi_x.setMax(bnd_x, c_x);
    hi_x.setMin(hi_x, region.m_hx);
    hi_y.setMax(bnd_y, c_y);
    hi_y.setMin(hi_y, region.m_hy);
    hi_z.setMax(bnd_z, c_z);
    hi_z.setMin(hi_z, region.m_hz);

    region.m_lx = lo_x;
    region.m_ly = lo_y;
    region.m_lz = lo_z;
    region.m_hx = hi_x;
    region.m_hy = hi_y;
    region.m_hz = hi_z;
}

}   // namespace ns_hkcdSimdTreeUtils_updateNmp_7
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1416896c0
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_updateNmp_8 {
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

extern "C" const __m128 hkVector4fComparison_maskToComparison_28_hknpExternMeshShape;

// src: PC_PDB_2019 0x1416896c0
struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    struct TransposedAabb : hkcdFourAabb
    {
    };
};

namespace hkcdSimdTreeUtils
{
template <int Mask>
void updateNmp(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp);
}

// src: PC_PDB_2019 0x1416896c0
template <>
void hkcdSimdTreeUtils::updateNmp<8>(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp)
{
    const hkcdFourAabb& query = *aabb;
    const hkcdFourAabb& nodeBounds = *node;
    hkcdFourAabb& region = *nmp;

    hkVector4f ms_lo_x, ms_hi_x, ms_lo_y, ms_hi_y, ms_lo_z, ms_hi_z;
    ms_hi_x.setSub(nodeBounds.m_hx, aabb->m_lx);
    ms_lo_x.setSub(nodeBounds.m_lx, query.m_hx);
    ms_hi_y.setSub(nodeBounds.m_hy, aabb->m_ly);
    ms_lo_y.setSub(nodeBounds.m_ly, query.m_hy);
    ms_hi_z.setSub(nodeBounds.m_hz, query.m_lz);
    ms_lo_z.setSub(nodeBounds.m_lz, query.m_hz);

    hkVector4f zero = hkVector4f::getZero();
    hkVector4f clp_x, clp_y, clp_z;
    clp_x.setMin(zero, ms_hi_x);
    clp_x.setMax(clp_x, ms_lo_x);
    clp_y.setMin(zero, ms_hi_y);
    clp_y.setMax(clp_y, ms_lo_y);
    clp_z.setMin(zero, ms_hi_z);
    clp_z.setMax(clp_z, ms_lo_z);

    hkVector4f sq_x, sq_y, sq_z;
    sq_x.setMul(clp_x, clp_x);
    sq_y.setMul(clp_y, clp_y);
    sq_z.setMul(clp_z, clp_z);

    const hkVector4fComparison neg_x = clp_x.lessZero();
    const hkVector4fComparison neg_y = clp_y.lessZero();
    const hkVector4fComparison neg_z = clp_z.lessZero();

    hkVector4f h_bounds = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f l_bounds;
    l_bounds.setZero();
    l_bounds.sub(h_bounds);

    const hkVector4fComparison c_m = hkVector4fComparison::convert(hkVector4fComparison_maskToComparison_28_hknpExternMeshShape);

    // Use the axes with the greatest separation in each active lane.
    hkVector4fComparison invalid_x, invalid_y, invalid_z;
    invalid_x.setOr(sq_x.less(sq_z), sq_x.less(sq_y));
    invalid_y.setOr(sq_y.less(sq_z), sq_y.less(sq_x));
    invalid_z.setOr(sq_z.less(sq_y), sq_z.less(sq_x));
    invalid_x.setOr(invalid_x, c_m);
    invalid_y.setOr(invalid_y, c_m);
    invalid_z.setOr(invalid_z, c_m);

    hkVector4f prj_x, prj_y, prj_z;
    prj_x.setSelect(neg_x, aabb->m_lx, query.m_hx);
    prj_x.add(clp_x);
    prj_y.setSelect(neg_y, aabb->m_ly, query.m_hy);
    prj_y.add(clp_y);
    prj_z.setSelect(neg_z, query.m_lz, query.m_hz);
    prj_z.add(clp_z);

    hkVector4f c_x, c_y, c_z;
    c_x.setSelect(neg_x, l_bounds, h_bounds);
    c_y.setSelect(neg_y, l_bounds, h_bounds);
    c_z.setSelect(neg_z, l_bounds, h_bounds);

    hkVector4f bnd_x, bnd_y, bnd_z;
    bnd_x.setSelect(invalid_x, c_x, prj_x);
    bnd_y.setSelect(invalid_y, c_y, prj_y);
    bnd_z.setSelect(invalid_z, c_z, prj_z);

    c_x.setSelect(neg_x, h_bounds, l_bounds);
    c_y.setSelect(neg_y, h_bounds, l_bounds);
    c_z.setSelect(neg_z, h_bounds, l_bounds);

    hkVector4f lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;
    lo_x.setMin(bnd_x, c_x);
    lo_x.setMax(lo_x, region.m_lx);
    lo_y.setMin(bnd_y, c_y);
    lo_y.setMax(lo_y, region.m_ly);
    lo_z.setMin(bnd_z, c_z);
    lo_z.setMax(lo_z, region.m_lz);
    hi_x.setMax(bnd_x, c_x);
    hi_x.setMin(hi_x, region.m_hx);
    hi_y.setMax(bnd_y, c_y);
    hi_y.setMin(hi_y, region.m_hy);
    hi_z.setMax(bnd_z, c_z);
    hi_z.setMin(hi_z, region.m_hz);

    region.m_lx = lo_x;
    region.m_ly = lo_y;
    region.m_lz = lo_z;
    region.m_hx = hi_x;
    region.m_hy = hi_y;
    region.m_hz = hi_z;
}

}   // namespace ns_hkcdSimdTreeUtils_updateNmp_8
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141689950
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_updateNmp_9 {
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

extern "C" const __m128 hkVector4fComparison_maskToComparison_24;

// src: PC_PDB_2019 0x141689950
struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    struct TransposedAabb : hkcdFourAabb
    {
    };
};

namespace hkcdSimdTreeUtils
{
template <int Mask>
void updateNmp(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp);
}

// src: PC_PDB_2019 0x141689950
template <>
void hkcdSimdTreeUtils::updateNmp<9>(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp)
{
    const hkcdFourAabb& query = *aabb;
    const hkcdFourAabb& nodeBounds = *node;
    hkcdFourAabb& region = *nmp;

    hkVector4f ms_lo_x, ms_hi_x, ms_lo_y, ms_hi_y, ms_lo_z, ms_hi_z;
    ms_hi_x.setSub(nodeBounds.m_hx, aabb->m_lx);
    ms_lo_x.setSub(nodeBounds.m_lx, query.m_hx);
    ms_hi_y.setSub(nodeBounds.m_hy, aabb->m_ly);
    ms_lo_y.setSub(nodeBounds.m_ly, query.m_hy);
    ms_hi_z.setSub(nodeBounds.m_hz, query.m_lz);
    ms_lo_z.setSub(nodeBounds.m_lz, query.m_hz);

    hkVector4f zero = hkVector4f::getZero();
    hkVector4f clp_x, clp_y, clp_z;
    clp_x.setMin(zero, ms_hi_x);
    clp_x.setMax(clp_x, ms_lo_x);
    clp_y.setMin(zero, ms_hi_y);
    clp_y.setMax(clp_y, ms_lo_y);
    clp_z.setMin(zero, ms_hi_z);
    clp_z.setMax(clp_z, ms_lo_z);

    hkVector4f sq_x, sq_y, sq_z;
    sq_x.setMul(clp_x, clp_x);
    sq_y.setMul(clp_y, clp_y);
    sq_z.setMul(clp_z, clp_z);

    const hkVector4fComparison neg_x = clp_x.lessZero();
    const hkVector4fComparison neg_y = clp_y.lessZero();
    const hkVector4fComparison neg_z = clp_z.lessZero();

    hkVector4f h_bounds = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f l_bounds;
    l_bounds.setZero();
    l_bounds.sub(h_bounds);

    const hkVector4fComparison c_m = hkVector4fComparison::convert(hkVector4fComparison_maskToComparison_24);

    // Use the axes with the greatest separation in each active lane.
    hkVector4fComparison invalid_x, invalid_y, invalid_z;
    invalid_x.setOr(sq_x.less(sq_z), sq_x.less(sq_y));
    invalid_y.setOr(sq_y.less(sq_z), sq_y.less(sq_x));
    invalid_z.setOr(sq_z.less(sq_y), sq_z.less(sq_x));
    invalid_x.setOr(invalid_x, c_m);
    invalid_y.setOr(invalid_y, c_m);
    invalid_z.setOr(invalid_z, c_m);

    hkVector4f prj_x, prj_y, prj_z;
    prj_x.setSelect(neg_x, aabb->m_lx, query.m_hx);
    prj_x.add(clp_x);
    prj_y.setSelect(neg_y, aabb->m_ly, query.m_hy);
    prj_y.add(clp_y);
    prj_z.setSelect(neg_z, query.m_lz, query.m_hz);
    prj_z.add(clp_z);

    hkVector4f c_x, c_y, c_z;
    c_x.setSelect(neg_x, l_bounds, h_bounds);
    c_y.setSelect(neg_y, l_bounds, h_bounds);
    c_z.setSelect(neg_z, l_bounds, h_bounds);

    hkVector4f bnd_x, bnd_y, bnd_z;
    bnd_x.setSelect(invalid_x, c_x, prj_x);
    bnd_y.setSelect(invalid_y, c_y, prj_y);
    bnd_z.setSelect(invalid_z, c_z, prj_z);

    c_x.setSelect(neg_x, h_bounds, l_bounds);
    c_y.setSelect(neg_y, h_bounds, l_bounds);
    c_z.setSelect(neg_z, h_bounds, l_bounds);

    hkVector4f lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;
    lo_x.setMin(bnd_x, c_x);
    lo_x.setMax(lo_x, region.m_lx);
    lo_y.setMin(bnd_y, c_y);
    lo_y.setMax(lo_y, region.m_ly);
    lo_z.setMin(bnd_z, c_z);
    lo_z.setMax(lo_z, region.m_lz);
    hi_x.setMax(bnd_x, c_x);
    hi_x.setMin(hi_x, region.m_hx);
    hi_y.setMax(bnd_y, c_y);
    hi_y.setMin(hi_y, region.m_hy);
    hi_z.setMax(bnd_z, c_z);
    hi_z.setMin(hi_z, region.m_hz);

    region.m_lx = lo_x;
    region.m_ly = lo_y;
    region.m_lz = lo_z;
    region.m_hx = hi_x;
    region.m_hy = hi_y;
    region.m_hz = hi_z;
}

}   // namespace ns_hkcdSimdTreeUtils_updateNmp_9
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141689be0
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_updateNmp_10 {
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

extern "C" const __m128 hkVector4fComparison_maskToComparison_20_hknpExternMeshShape;

// src: PC_PDB_2019 0x141689be0
struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    struct TransposedAabb : hkcdFourAabb
    {
    };
};

namespace hkcdSimdTreeUtils
{
template <int Mask>
void updateNmp(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp);
}

// src: PC_PDB_2019 0x141689be0
template <>
void hkcdSimdTreeUtils::updateNmp<10>(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp)
{
    const hkcdFourAabb& query = *aabb;
    const hkcdFourAabb& nodeBounds = *node;
    hkcdFourAabb& region = *nmp;

    hkVector4f ms_lo_x, ms_hi_x, ms_lo_y, ms_hi_y, ms_lo_z, ms_hi_z;
    ms_hi_x.setSub(nodeBounds.m_hx, aabb->m_lx);
    ms_lo_x.setSub(nodeBounds.m_lx, query.m_hx);
    ms_hi_y.setSub(nodeBounds.m_hy, aabb->m_ly);
    ms_lo_y.setSub(nodeBounds.m_ly, query.m_hy);
    ms_hi_z.setSub(nodeBounds.m_hz, query.m_lz);
    ms_lo_z.setSub(nodeBounds.m_lz, query.m_hz);

    hkVector4f zero = hkVector4f::getZero();
    hkVector4f clp_x, clp_y, clp_z;
    clp_x.setMin(zero, ms_hi_x);
    clp_x.setMax(clp_x, ms_lo_x);
    clp_y.setMin(zero, ms_hi_y);
    clp_y.setMax(clp_y, ms_lo_y);
    clp_z.setMin(zero, ms_hi_z);
    clp_z.setMax(clp_z, ms_lo_z);

    hkVector4f sq_x, sq_y, sq_z;
    sq_x.setMul(clp_x, clp_x);
    sq_y.setMul(clp_y, clp_y);
    sq_z.setMul(clp_z, clp_z);

    const hkVector4fComparison neg_x = clp_x.lessZero();
    const hkVector4fComparison neg_y = clp_y.lessZero();
    const hkVector4fComparison neg_z = clp_z.lessZero();

    hkVector4f h_bounds = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f l_bounds;
    l_bounds.setZero();
    l_bounds.sub(h_bounds);

    const hkVector4fComparison c_m = hkVector4fComparison::convert(hkVector4fComparison_maskToComparison_20_hknpExternMeshShape);

    // Use the axes with the greatest separation in each active lane.
    hkVector4fComparison invalid_x, invalid_y, invalid_z;
    invalid_x.setOr(sq_x.less(sq_z), sq_x.less(sq_y));
    invalid_y.setOr(sq_y.less(sq_z), sq_y.less(sq_x));
    invalid_z.setOr(sq_z.less(sq_y), sq_z.less(sq_x));
    invalid_x.setOr(invalid_x, c_m);
    invalid_y.setOr(invalid_y, c_m);
    invalid_z.setOr(invalid_z, c_m);

    hkVector4f prj_x, prj_y, prj_z;
    prj_x.setSelect(neg_x, aabb->m_lx, query.m_hx);
    prj_x.add(clp_x);
    prj_y.setSelect(neg_y, aabb->m_ly, query.m_hy);
    prj_y.add(clp_y);
    prj_z.setSelect(neg_z, query.m_lz, query.m_hz);
    prj_z.add(clp_z);

    hkVector4f c_x, c_y, c_z;
    c_x.setSelect(neg_x, l_bounds, h_bounds);
    c_y.setSelect(neg_y, l_bounds, h_bounds);
    c_z.setSelect(neg_z, l_bounds, h_bounds);

    hkVector4f bnd_x, bnd_y, bnd_z;
    bnd_x.setSelect(invalid_x, c_x, prj_x);
    bnd_y.setSelect(invalid_y, c_y, prj_y);
    bnd_z.setSelect(invalid_z, c_z, prj_z);

    c_x.setSelect(neg_x, h_bounds, l_bounds);
    c_y.setSelect(neg_y, h_bounds, l_bounds);
    c_z.setSelect(neg_z, h_bounds, l_bounds);

    hkVector4f lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;
    lo_x.setMin(bnd_x, c_x);
    lo_x.setMax(lo_x, region.m_lx);
    lo_y.setMin(bnd_y, c_y);
    lo_y.setMax(lo_y, region.m_ly);
    lo_z.setMin(bnd_z, c_z);
    lo_z.setMax(lo_z, region.m_lz);
    hi_x.setMax(bnd_x, c_x);
    hi_x.setMin(hi_x, region.m_hx);
    hi_y.setMax(bnd_y, c_y);
    hi_y.setMin(hi_y, region.m_hy);
    hi_z.setMax(bnd_z, c_z);
    hi_z.setMin(hi_z, region.m_hz);

    region.m_lx = lo_x;
    region.m_ly = lo_y;
    region.m_lz = lo_z;
    region.m_hx = hi_x;
    region.m_hy = hi_y;
    region.m_hz = hi_z;
}

}   // namespace ns_hkcdSimdTreeUtils_updateNmp_10
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14168f090
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_compactIndices {
// rewrite: shlmul (insights R1800)

// src: PC_PDB_2019 0x14168f090 (declaration types; members are read and written at byte offsets)

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkcdDynamicTree_Tree_copyTo_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32(uint8_t*, uint8_t*);
void hkArray_hkcdDynamicTree_CodecRawUint_hkContainerHeapAllocator_swap(uint8_t*, uint8_t*);

void hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_compactIndices(uint8_t* self)
{
    uint64_t l38[6];
    uint32_t t0;
    uint32_t t1;
    if ((*(uint32_t*)(self + 0x20) != 0)) {
        *(uint32_t*)((uint8_t*)l38 + 0x8) = 0;
        *(uint64_t*)((uint8_t*)l38) = (uint64_t)0;
        *(uint32_t*)((uint8_t*)l38 + 0x10) = 0;
        *(uint64_t*)((uint8_t*)l38 + 0x1c) = (uint64_t)0;
        *(uint32_t*)((uint8_t*)l38 + 0x18) = 0;
        *(uint32_t*)((uint8_t*)l38 + 0xc) = 0x80000000u;
        hkcdDynamicTree_Tree_copyTo_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32(self, ((uint8_t*)l38));
        hkArray_hkcdDynamicTree_CodecRawUint_hkContainerHeapAllocator_swap(((uint8_t*)l38), self);
        t0 = *(uint32_t*)((uint8_t*)l38 + 0x10);
        *(uint32_t*)((uint8_t*)l38 + 0x10) = ((uint32_t*)(self + 0x10))[0];
        t1 = *(uint32_t*)((uint8_t*)l38 + 0xc);
        *(uint32_t*)(self + 0x10) = t0;
        *(uint32_t*)((uint8_t*)l38 + 0x8) = 0;
        *(uint32_t*)(self + 0x20) = 1;
        if (((int32_t)t1 >= 0)) {
            ((void (*)(uint8_t*, uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)hkContainerHeapAllocator_s_alloc + 0x20))(hkContainerHeapAllocator_s_alloc, *(uint64_t*)((uint8_t*)l38), (((t1 & 0x3fffffff) + ((t1 & 0x3fffffff) * 2)) * 16));
        }
    }
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_compactIndices

// @f4 0x14168f160
namespace ns_hkArrayBase_unsigned_int_copyFromArray {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

// src: PC_PDB_2019 0x14168f160
template <>
hkArrayBase<unsigned int>& hkArrayBase<unsigned int>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>)
{
    if (getCapacity() < a.m_size)
    {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc._bufFree<unsigned int>(m_data, getCapacity());
        int n = a.m_size;
        m_data = alloc._bufAlloc<unsigned int>(n);
        m_capacityAndFlags = n;
    }
    m_size = a.m_size;
    hkArrayUtil::copy<unsigned int>(m_data, a.m_data, m_size);
    return *this;
}
}   // namespace ns_hkArrayBase_unsigned_int_copyFromArray

// @f4 0x14168f2b0
namespace ns_hkcdDynamicTree_DynamicStorage_exchange_hknpExternMeshShape {
extern void hkArray_hkcdDynamicTree_CodecRawUint_hkContainerHeapAllocator_swap(void);

void hkcdDynamicTree_DynamicStorage_exchange_hknpExternMeshShape(int64_t argument1,int64_t argument2)
{
  uint32_t value1;

  hkArray_hkcdDynamicTree_CodecRawUint_hkContainerHeapAllocator_swap();
  value1 = *(uint32_t *)(argument1 + 0x10);
  *(uint32_t *)(argument1 + 0x10) = *(uint32_t *)(argument2 + 0x10);
  *(uint32_t *)(argument2 + 0x10) = value1;
  return;
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_exchange_hknpExternMeshShape

// @f4 0x14168f2e0
namespace ns_hkArray_hkcdDynamicTree_CodecRawUint_hkContainerHeapAllocator_expandBy {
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

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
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

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdDynamicTree {
struct CodecRawUint
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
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
    // src: PC_PDB_2019 0x14168f2e0
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template hkcdDynamicTree::CodecRawUint* hkArray<hkcdDynamicTree::CodecRawUint, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace ns_hkArray_hkcdDynamicTree_CodecRawUint_hkContainerHeapAllocator_expandBy

// @f4 0x14168f9a0
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_internalInsert_u_int_u_int {
namespace hkcdDynamicTree {
struct AnisotropicMetric {
    struct MetricData {
        hkVector4f m_center, m_extent;
        explicit MetricData(const hkAabb &box) {
            m_center.setAdd(box.m_min, box.m_max);
            m_extent.setSub(box.m_max, box.m_min);
        }
    };
    template <class Codec>
    int metricSelect(const MetricData &leaf, const Codec *__restrict a,
                     const Codec *__restrict b) const {
        hkVector4f cx, cy, ex, ey;
        const hkAabb ax = a->m_aabb, ay = b->m_aabb;
        ax.getCenter2(cx);
        ax.getExtents(ex);
        ay.getCenter2(cy);
        ay.getExtents(ey);
        cx.sub(leaf.m_center);
        ex.add(leaf.m_extent);
        cy.sub(leaf.m_center);
        ey.add(leaf.m_extent);
        return (cx.lengthSquared<3>() * ex.horizontalAdd<3>()) >
               (cy.lengthSquared<3>() * ey.horizontalAdd<3>());
    }
};
typedef hkUint32 NodeId;
template <class Index> struct CodecRaw {
    hkAabb m_aabb;
    Index m_parent;
    Index m_children[2];
};
struct CodecRawUint : CodecRaw<NodeId> {};
typedef CodecRawUint Node;
template <int N, class Metric, class Codec> struct DynamicStorage : Metric {
    hkArray<Codec> m_nodes;
    NodeId m_firstFree;
    hkResult reserveNodes(int count);
    NodeId allocateNode() {
        if (!m_firstFree)
            reserveNodes(1);
        NodeId result = m_firstFree;
        m_firstFree = *reinterpret_cast<const NodeId *>(&m_nodes[int(result)]);
        return result;
    }
    Codec &node(NodeId id) { return m_nodes.begin()[id]; }
    NodeId id(const Codec *n) const { return NodeId(n - m_nodes.begin()); }
};
struct DynamicStorage32 : DynamicStorage<0, AnisotropicMetric, CodecRawUint> {};
template <class Storage> struct Tree : Storage {
    unsigned m_numLeaves, m_path;
    NodeId m_root;

  protected:
    void internalInsert(NodeId, NodeId);
};
// src: PC_PDB_2019 0x14168f9a0
template <> void Tree<DynamicStorage32>::internalInsert(NodeId leafIndex, NodeId insertionPoint) {
    hkAabb bounds;
    bounds.m_min = node(leafIndex).m_aabb.m_min;
    bounds.m_max = node(leafIndex).m_aabb.m_max;
    NodeId root = insertionPoint;
    if (root) {
        NodeId branch = allocateNode();
        Node *sibling = &node(root);
        Node *parent = &node(branch);
        NodeId left;
        while ((left = sibling->m_children[0]) != 0) {
            Node *children[2] = {&node(left), &node(sibling->m_children[1])};
            sibling->m_aabb.setUnion(sibling->m_aabb, bounds);
            AnisotropicMetric::MetricData metric(bounds);
            sibling = children[metricSelect(metric, children[0], children[1]) != 0];
        }
        NodeId parentId = id(parent);
        if (sibling->m_parent) {
            NodeId old = sibling->m_parent;
            node(old).m_children[node(old).m_children[1] == id(sibling)] = parentId;
        } else {
            m_root = parentId;
        }
        parent->m_parent = sibling->m_parent;
        parent->m_children[0] = id(sibling);
        parent->m_children[1] = leafIndex;
        sibling->m_parent = parentId;
        node(leafIndex).m_parent = parentId;
        const hkAabb siblingBounds = sibling->m_aabb;
        parent->m_aabb.setUnion(siblingBounds, bounds);
    } else {
        m_root = leafIndex;
        node(leafIndex).m_parent = 0;
    }
}
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_internalInsert_u_int_u_int

// @f4 0x14168fc50
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_internalInsert_u_int_u_int_hkAabb {
namespace hkcdDynamicTree
{
	template <typename T>
	struct CodecRaw
	{
		__forceinline void getAabb(hkAabb& aabb) const { aabb.m_min = m_aabb.m_min; aabb.m_max = m_aabb.m_max; }
		__forceinline void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		__forceinline void merge(const hkAabb& a, const hkAabb& b) { m_aabb.setUnion(a, b); }
		__forceinline hkBool32 isInternal() const { return m_children[0]; }
		__forceinline void setParent(const T& i) { m_parent = i; }
		__forceinline void setChild(int i, const T& c) { m_children[i] = c; }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : public CodecRaw<unsigned int>
	{
	};

	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};

		__forceinline void metricInitialize(MetricData& metricData, const hkAabb& aabb) const
		{
			aabb.getCenter2(metricData.m_center);
			aabb.getExtents(metricData.m_extent);
		}

		template <typename NODE>
		inline int metricSelect(const MetricData& metricData, const NODE* __restrict x, const NODE* __restrict y) const
		{
			hkAabb ax; x->getAabb(ax);
			hkAabb ay; y->getAabb(ay);
			hkVector4 cx; ax.getCenter2(cx); cx.sub(metricData.m_center);
			hkVector4 cy; ay.getCenter2(cy); cy.sub(metricData.m_center);
			hkVector4 ex; ax.getExtents(ex); ex.add(metricData.m_extent);
			hkVector4 ey; ay.getExtents(ey); ey.add(metricData.m_extent);
			return (cx.dot<3>(cx) * ex.horizontalAdd<3>()).isGreater(cy.dot<3>(cy) * ey.horizontalAdd<3>()) ? 1 : 0;
		}
	};

	template <int N, typename METRIC, typename CODEC>
	struct DynamicStorage : public METRIC
	{
		typedef CODEC Node;

		hkResult reserveNodes(int numNodes);

		__forceinline Node& getNode(unsigned int i) { return m_nodes.begin()[i]; }
		__forceinline unsigned int getIndex(const Node* n) const { return (unsigned int)(n - m_nodes.begin()); }
		__forceinline unsigned int allocateNode()
		{
			if (!m_firstFree) reserveNodes(1);
			const unsigned int newNode = m_firstFree;
			m_firstFree = *reinterpret_cast<const unsigned int*>(&m_nodes[newNode]);
			return newNode;
		}

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		unsigned int m_firstFree;
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStorage32 : public DefaultDynamicStorage<CodecRawUint>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		__forceinline void replaceChild(unsigned int parent, unsigned int child, unsigned int newChild)
		{
			this->getNode(parent).setChild(this->getNode(parent).m_children[1] == child, newChild);
		}
	protected:
		void internalInsert(unsigned int leafIndex, unsigned int insertionPoint, const hkAabb& leafAabb);

	public:
		unsigned int m_numLeaves;
		unsigned int m_path;
		unsigned int m_root;
	};

	// src: PC_PDB_2019 0x14168fc50
	template <>
	void Tree<DynamicStorage32>::internalInsert(unsigned int leafIndex, unsigned int insertionPoint, const hkAabb& leafAabb)
	{
		if (insertionPoint)
		{
			Node* newParent = &getNode(allocateNode());
			Node* sibling = &getNode(insertionPoint);
			if (sibling->isInternal())
			{
				AnisotropicMetric::MetricData metric; metricInitialize(metric, leafAabb);
				do
				{
					Node* children[2] = { &getNode(sibling->m_children[0]), &getNode(sibling->m_children[1]) };
					sibling->include(leafAabb);
					sibling = children[metricSelect(metric, children[0], children[1])];
				} while (sibling->isInternal());
			}
			const unsigned int newParentIndex = getIndex(newParent);
			if (sibling->m_parent)
			{
				replaceChild(sibling->m_parent, getIndex(sibling), newParentIndex);
			}
			else
			{
				m_root = newParentIndex;
			}
			newParent->setParent(sibling->m_parent);
			newParent->setChild(0, getIndex(sibling));
			newParent->setChild(1, leafIndex);
			sibling->setParent(newParentIndex);
			getNode(leafIndex).setParent(newParentIndex);
			hkAabb aabb; sibling->getAabb(aabb);
			newParent->merge(aabb, leafAabb);
		}
		else
		{
			m_root = leafIndex;
			getNode(leafIndex).setParent(0);
		}
	}
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_internalInsert_u_int_u_int_hkAabb
