// Functions of Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1414e9aa0
namespace ns_hknpClosestPointFuncs_convexVsConvex_hknpHeightFieldShape {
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

// src: PC_PDB_2019 0x1414e9aa0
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
}   // namespace ns_hknpClosestPointFuncs_convexVsConvex_hknpHeightFieldShape

// @f4 0x1414f9010
namespace ns_hknpTriangleShape_setVertices_hknpHeightFieldShape {
class hkcdVertex : public hkVector4f {};

template <typename T>
class hkRelArray
{
public:
    T* begin()
    {
        return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset);
    }

private:
    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject
{
protected:
    hkUint64 uiUnknown10;   // meaning unknown
    hkUint64 uiUnknown18;   // meaning unknown
    hkUint64 uiUnknown20;   // meaning unknown
    hkUint64 uiUnknown28;   // meaning unknown
};

class hknpConvexShape : public hknpShape
{
protected:
    __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
protected:
    hkRelArray<hkVector4f> m_planes;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    void _setVertices(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c);
};

// src: PC_PDB_2019 0x1414f9010
void hknpTriangleShape::_setVertices(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c)
{
    hkVector4f* __restrict verts = m_vertices.begin();
    hkVector4f* planes = m_planes.begin();

    hkVector4f normal;
    hkVector4UtilImpl<hkFloat32>::setNormalOfTriangle(normal, a, b, c);
    const hkSimdFloat32 invNormalLen = normal.lengthInverse<3>();

    hkVector4f plane;
    plane.setXYZ_W(normal, -a.dot<3>(normal));
    plane.mul(invNormalLen);

    verts[0] = a;
    verts[1] = b;
    verts[2] = c;
    verts[3] = a;
    verts[0].setInt24W(0);
    verts[1].setInt24W(1);
    verts[2].setInt24W(2);
    verts[3].setInt24W(0);

    planes[0] = plane;
    planes[1].setNeg<4>(plane);
    planes[2] = plane;
    planes[3] = plane;
}
}   // namespace ns_hknpTriangleShape_setVertices_hknpHeightFieldShape

// @f4 0x1414f9170
namespace ns_hknpAabbQueryUtil_addHit_hknpHeightFieldShape {
struct IntArray {
    int32_t* data;
    uint32_t unk08;
    uint32_t unk0c;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, IntArray* array, uint32_t allocatorTag);

void hknpAabbQueryUtil_addHit_hknpHeightFieldShape(void* arg1, void* arg2, int32_t value, IntArray* array)
{
    if (array->unk08 == (array->unk0c & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    array->data[(int64_t)(int32_t)array->unk08] = value;
    array->unk08++;
}
}   // namespace ns_hknpAabbQueryUtil_addHit_hknpHeightFieldShape

// @f4 0x1414f91c0
namespace ns_hknpAabbQueryUtil_addHit_hknpBody_hknpBody_u_int_hknpCollisionQueryCollector {
// src: Havok handle types and collision layout
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyId>
{
    __forceinline hknpBodyId() {}
    __forceinline explicit hknpBodyId(int value)
        : hkHandle(value)
    {}
};

struct hknpMaterialId : hkHandle<hkUint16, 0xffff, hknpMaterialId>
{
    __forceinline explicit hknpMaterialId(int value)
        : hkHandle(value)
    {}
};

struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionId>
{};

struct hknpBodyQualityId : hkHandle<hkUint8, 0xff, hknpBodyQualityId>
{};

class hknpShape;

// src: reasoned bounds and key layout
struct hkAabb16
{
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key2;
};

// src: PC_PDB_2019 body layout
class hknpBody
{
public:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    hkUint32 m_broadPhaseId;
    hknpMaterialId m_materialId;
    hknpBodyQualityId m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance;
    hkUint16 m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkUint8 m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;
};

// src: initial fraction used in an AABB hit
extern const hkReal real_7f7fffee;

// src: collision result passed to the hit collector
struct hknpCollisionQueryType
{
    enum Enum
    {
        AABB_QUERY = 5
    };
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        __forceinline BodyInfo()
            : m_materialId(hknpMaterialId::InvalidValue),
              m_shapeKey(0xffffffff),
              m_collisionFilterInfo(0),
              m_userData(0)
        {}

        hknpBodyId m_bodyId;
        hknpMaterialId m_materialId;
        hkUint32 m_shapeKey;
        hkUint32 m_collisionFilterInfo;
        hkUint64 m_userData;
    };

    __forceinline hknpCollisionResult()
        : m_position(_mm_setzero_ps()),
          m_normal(_mm_setzero_ps()),
          m_fraction(real_7f7fffee),
          m_hitFlags(0)
    {}

    hkVector4f m_position;
    hkVector4f m_normal;
    hkReal m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkEnum<hknpCollisionQueryType::Enum, hkUint32> m_queryType;
    hkUint32 m_hitFlags;
};

// src: PC_PDB_2019 collector layout and virtual hit dispatch
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& result) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PC_PDB_2019 0x1414f91c0
struct hknpAabbQueryUtil
{
    static void addHit(const hknpBody* __restrict queryBody,
                       const hknpBody* __restrict targetBody,
                       unsigned int targetShapeKey,
                       hknpCollisionQueryCollector* collector);
};

// src: PC_PDB_2019 0x1414f91c0
void hknpAabbQueryUtil::addHit(const hknpBody* __restrict queryBody,
                             const hknpBody* __restrict targetBody,
                             unsigned int targetShapeKey,
                             hknpCollisionQueryCollector* collector)
{
    // Q14: The result has an explicitly aligned stack allocation.
    __declspec(align(16)) hknpCollisionResult result;
    result.m_queryType = hknpCollisionQueryType::AABB_QUERY;
    result.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->m_id
                                              : hknpBodyId(hknpBodyId::InvalidValue);
    result.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->m_id
                                              : hknpBodyId(hknpBodyId::InvalidValue);
    result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    collector->addHit(result);
}
}   // namespace ns_hknpAabbQueryUtil_addHit_hknpBody_hknpBody_u_int_hknpCollisionQueryCollector

// @f4 0x1414f9270
namespace ns_hknpAabbQueryUtil_addHit_hknpHeightFieldShape_2 {
struct IntArray;

struct IntArray_f9270 {
    int32_t* data;
    uint32_t unk08;
    uint32_t unk0c;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,IntArray*,uint32_t);

void hknpAabbQueryUtil_addHit_hknpHeightFieldShape_2(void* arg1, void* arg2, void* arg3, int32_t value, void* arg5, IntArray_f9270* array)
{
    if (array->unk08 == (array->unk0c & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (IntArray*)array, 4);

    array->data[(int64_t)(int32_t)array->unk08] = value;
    array->unk08++;
}
}   // namespace ns_hknpAabbQueryUtil_addHit_hknpHeightFieldShape_2

// @f4 0x1414f93b0
namespace ns_hknpMinMaxQuadTree_buildTree {
struct hknpMinMaxQuadTree;

struct MinMaxLevel
{
    uint8_t pad[0x10];
    uint16_t m_xRes;    // 0x10
    uint16_t m_yRes;    // 0x12
};

struct hknpMinMaxQuadTree
{
    MinMaxLevel* m_coarseTreeData;   // hkArray data
    int m_size;
    int m_capacityAndFlags;
    uint32_t pad;
    float m_offset[4];
    float m_multiplier;
    float m_invMultiplier;

    void updateRegion(int minX, int minY, int maxX, int maxY, float* newMinOut, float* newMaxOut);
    void buildTree(float* newMinOut, float* newMaxOut);
};

// src: PC_PDB_2019 0x1414f93b0
void hknpMinMaxQuadTree::buildTree(float* newMinOut, float* newMaxOut)
{
    updateRegion(0, 0, m_coarseTreeData[0].m_xRes - 1, m_coarseTreeData[0].m_yRes - 1, newMinOut, newMaxOut);
}
}   // namespace ns_hknpMinMaxQuadTree_buildTree

// @f4 0x1414fb320
namespace ns_hknpMinMaxQuadTree_getMinMax {
extern __declspec(align(16)) const float hkIntVector_convertU32ToF32_two16[4];

// Each lane is split into two signed-convertible 16-bit halves.
static __forceinline void ConvertUnsignedLanes(const hkIntVector& vector, hkVector4f& vOut)
{
    hkQuadUint hi = _mm_srli_epi32(vector.m_quad, 16);
    hkQuadUint lo = _mm_srli_epi32(_mm_slli_epi32(vector.m_quad, 16), 16);
    __m128 fHi = _mm_mul_ps(_mm_cvtepi32_ps(hi), *reinterpret_cast<const __m128*>(hkIntVector_convertU32ToF32_two16));
    __m128 fLo = _mm_cvtepi32_ps(lo);
    __m128 result = _mm_add_ps(fHi, fLo);
    vOut.m_quad = result;
}

class hknpMinMaxQuadTree
{
public:
    struct MinMaxLevel
    {
        hkUint32* m_minMaxTerrainCells;
        hkUint64 m_uiUnknown08;   // meaning unknown
        hkUint16 m_xRes;
        hkUint16 m_zRes;
    };

    void getMinMax(int level, int x, int z, hkVector4f* __restrict minOut, hkVector4f* __restrict maxOut) const;

    hkArray<MinMaxLevel, hkContainerHeapAllocator> m_coarseTreeData;
    hkVector4f m_offset;
    float m_multiplier;
    float m_invMultiplier;
};

// src: PC_PDB_2019 0x1414fb320
void hknpMinMaxQuadTree::getMinMax(int level, int x, int z, hkVector4f* __restrict minOut, hkVector4f* __restrict maxOut) const
{
    const MinMaxLevel& coarseLevel = m_coarseTreeData[level];
    if (x < coarseLevel.m_xRes && z < coarseLevel.m_zRes)
    {
        const int index = (x * coarseLevel.m_zRes + z) * 4;
        hkIntVector minMax;
        minMax.loadNotAligned<4>(&coarseLevel.m_minMaxTerrainCells[index]);

        const hkSimdFloat32 multiplier = hkSimdFloat32::fromFloat(m_multiplier);
        hkIntVector minIntVector;
        hkIntVector maxIntVector;
        hkVector4f minF;
        hkVector4f maxF;

        minIntVector.setConvertLowerU16ToU32(minMax);
        ConvertUnsignedLanes(minIntVector, minF);
        minOut->setAddMul(m_offset, minF, multiplier);
        maxIntVector.setConvertUpperU16ToU32(minMax);
        ConvertUnsignedLanes(maxIntVector, maxF);
        maxOut->setAddMul(m_offset, maxF, multiplier);

    }
}
}   // namespace ns_hknpMinMaxQuadTree_getMinMax
