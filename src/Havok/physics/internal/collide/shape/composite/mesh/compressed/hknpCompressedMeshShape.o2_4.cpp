// Functions of Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstdint>

// @f4 0x141581470
namespace ns_hknpClosestPointFuncs_convexVsConvex_hknpCompressedMeshShape {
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

// src: PC_PDB_2019 0x141581470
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
}   // namespace ns_hknpClosestPointFuncs_convexVsConvex_hknpCompressedMeshShape

// @f4 0x141581ed0
namespace ns_hknpClosestPointFuncs_externMeshVsShape_hknpCompressedMeshShape {
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct KeyPath
{
    // Appends a child index in the next numBits bits; the unused low bits stay set.
    void Append(int index, int numBits)
    {
        int newSize = size + numBits;
        key = (key & hknpShapeKeyPath_usedBitsMaskTable[size]) | (((index + 1) << (sizeof(key) * 8 - newSize)) - 1);
        size += numBits;
    }

    unsigned int key;           // 0x00
    int size;                   // 0x04
};

// A collection of child shapes.
struct ChildCollection
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual int GetCount();
    virtual void GetChild(int index, void* child);
    virtual unsigned short GetChildKey(int index);
};

// A shape whose children are walked.
struct Shape
{
    char pad00[0x12];
    unsigned char keyBits;                  // 0x12
    char pad13[0x60 - 0x13];
    ChildCollection* children;    // 0x60
};

// The shape a child is unpacked into.
struct ChildShape
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// The query being run (0x38 bytes).
struct Query
{
    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    void* unk18;                // 0x18
    void* shape;                // 0x20
    void* unk28;                // 0x28
    void* unk30;                // 0x30
};

// The per-shape context of the query (0x60 bytes).
struct Context
{
    Context(const Context& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    KeyPath path;     // 0x18
    void* unk20;                // 0x20
    void* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

struct Filter
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// Told about each child before it is processed.
struct ChildListener
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void OnChild(unsigned short childKey, int kind, void* context0, void* context8, Shape* shape,
                         unsigned int key, ChildShape* child, void** queryData);
};

struct Walker
{
    void* dispatcher;                       // 0x00
    ChildListener* listener;      // 0x08
    ChildShape* childShape;       // 0x10
};

struct ChildData
{
    __m128 unk00;
};

// The bounds of a child: lower and upper corner.
struct ChildBounds
{
    ChildData lower;
    ChildData upper;
};

void hknpTriangleShape_setVertices(ChildShape* child, ChildData* data, ChildData* out0,
                   ChildData* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker* walker, Query* query, Context* context,
                   const Filter* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape_hknpCompressedMeshShape(Walker* walker, const Query* query, const Context* context,
                   const Filter* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9)
{
    Shape* shape = (Shape*)query->shape;
    ChildCollection* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData data;
        children->GetChild(i, &data);
        ChildShape* child = walker->childShape;
        ChildBounds bounds;
        hknpTriangleShape_setVertices(child, &data, &bounds.lower, &bounds.upper);
        child->filterInfo = filter->filterInfo;

        Context childContext(*context);
        childContext.path.Append(i, shape->keyBits);

        Query childQuery = *query;
        childQuery.shape = child;

        if (walker->listener)
        {
            unsigned short childKey = children->GetChildKey(i);
            walker->listener->OnChild(childKey, 4, context->unk00, context->unk08, shape, childContext.path.key, child,
                                      &childQuery.unk08);
        }
        hknpCollisionQueryDispatcherBase_getClosestPoints(walker->dispatcher, walker, &childQuery, &childContext, filter, arg5, arg6, arg7, arg8, arg9);
    }
}
}   // namespace ns_hknpClosestPointFuncs_externMeshVsShape_hknpCompressedMeshShape

// @f4 0x141582110
namespace ns_hknpClosestPointFuncs_compoundVsShape_hknpCompressedMeshShape {
// stand-in: QueryTransform (rotation columns, then the translation)
struct QueryTransform {
    // sets this to the transform from the query space into the instance space (not bound yet)
    void hkTransformf_setMul(const QueryTransform& a, const QueryTransform& b);

    hkVector4f m_col[4];
};

// aTc = aTb * bTc
inline void SetMul(QueryTransform& out, const QueryTransform& aTb, const QueryTransform& bTc)
{
    const __m128 c0 = aTb.m_col[0].m_quad;
    const __m128 c1 = aTb.m_col[1].m_quad;
    const __m128 c2 = aTb.m_col[2].m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4f& b = bTc.m_col[i];
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_col[i].m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.m_col[3].m_quad = _mm_add_ps(out.m_col[3].m_quad, aTb.m_col[3].m_quad);
}

extern const hkVector4f g_vectorfConstants_3_m128_f32_0;   // (1, 1, 1, 1)
extern const hkVector4f g_vectorfConstants_35_m128_f32_0;   // the scale tolerance
extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];  // key masks by the number of bits used

// stand-in: hknpShape
struct hknpShape {
    uint8_t pad00[0x12];
    uint8_t m_numShapeKeyBits;          // 12
    uint8_t pad13;
    float m_convexRadius;               // 14
};

// stand-in: hknpShapeInstance (0x80 bytes)
struct hknpShapeInstance {
    QueryTransform m_transform;            // 00 (w of the first column holds flags)
    hkVector4f m_scale;                  // 40
    const hknpShape* m_shape;           // 50
    uint16_t m_shapeTag;                // 58
    uint8_t pad5a[0x60 - 0x5a];
    uint8_t m_isFree;                   // 60
    uint8_t pad61[0x80 - 0x61];
};

// stand-in: hknpStaticCompoundShape
struct hknpStaticCompoundShape : hknpShape {
    uint8_t pad18[0x60 - 0x18];
    // walks the instances in use (free slots are skipped)
    struct Iterator {
        Iterator(const hknpStaticCompoundShape& shape) : m_shape(shape), m_index(-1) { next(); }
        void next()
        {
            while (++m_index < m_shape.m_instanceCount) {
                if (!m_shape.m_instances[(int16_t)m_index].m_isFree)
                    return;
            }
            m_index = -1;
        }
        bool isValid() const { return m_index != -1; }
        int16_t getIndex() const { return (int16_t)m_index; }

        const hknpStaticCompoundShape& m_shape;
        int m_index;
    };

    hknpShapeInstance* m_instances;     // 60
    int m_instanceCount;                // 68
};

// stand-in: the shape key path of a query
struct hknpShapeKeyPath {
    // appends the key of a child to the path
    void appendSubKey(uint32_t subKey, uint8_t numBits)
    {
        const uint8_t newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }

    uint32_t m_key;
    int m_size;
};

// stand-in: hknpShapeQueryInfo
struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeAabb = other.m_shapeAabb;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeHasFlippedFaces = other.m_shapeHasFlippedFaces;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const void*> m_body;                 // 00
    hkPadSpu<const hknpShape*> m_rootShape;       // 08
    hkPadSpu<const hknpShape*> m_parentShape;     // 10
    hknpShapeKeyPath m_shapeKeyPath;    // 18
    hkPadSpu<const QueryTransform*> m_shapeToWorld;  // 20
    hkPadSpu<const void*> m_shapeAabb;            // 28
    hkPadSpu<float> m_shapeConvexRadius;          // 30
    hkPadSpu<int> m_shapeIsScaled;                // 34
    hkPadSpu<int> m_shapeHasFlippedFaces;         // 38
    hkVector4f m_shapeScale;             // 40
    hkVector4f m_shapeScaleOffset;       // 50
};

// stand-in: the target of the query and its filter data
struct hknpQueryFilterData {
    uint64_t q0;
    uint64_t q1;
};

struct QueryTarget {
    uint64_t q00;                       // 00
    hknpQueryFilterData m_filterData;   // 08
    uint64_t q18;                       // 18
    const hknpShape* m_shape;           // 20
    uint64_t q28;                       // 28
    uint64_t q30;                       // 30
};

// stand-in: hknpShapeTagCodec
struct hknpShapeTagCodec {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void decode(uint16_t shapeTag, int context, const void* body, const hknpShape* rootShape,
        const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData);
};

struct hknpCollisionQueryContext;

// stand-in: the dispatcher of shape queries
struct hknpCollisionQueryDispatcher {
    // runs the query against a shape (not bound yet)
    void hknpCollisionQueryDispatcherBase_getClosestPoints(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
        const void* query, const void* queryInfo, const void* queryFilterData, const QueryTransform& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void hknpClosestPointFuncs_compoundVsShape_hknpCompressedMeshShape(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
    const void* query, const void* queryInfo, const void* queryFilterData, const QueryTransform& queryToTarget, bool swapped,
    void* collector)
{
    const hknpStaticCompoundShape* shape = (const hknpStaticCompoundShape*)target.m_shape;
    for (hknpStaticCompoundShape::Iterator it(*shape); it.isValid(); it.next()) {
        const hknpShapeInstance& instance = shape->m_instances[it.getIndex()];

        QueryTransform queryToInstance;
        queryToInstance.hkTransformf_setMul(queryToTarget, instance.m_transform);

        QueryTransform instanceToWorld;
        SetMul(instanceToWorld, *targetInfo.m_shapeToWorld, instance.m_transform);

        const hknpShape* childShape = instance.m_shape;
        hknpShapeQueryInfo instanceInfo = targetInfo;
        instanceInfo.m_shapeKeyPath.appendSubKey(it.getIndex(), shape->m_numShapeKeyBits);
        instanceInfo.m_shapeToWorld = &instanceToWorld;
        instanceInfo.m_shapeAabb = 0;
        instanceInfo.m_shapeConvexRadius = childShape->m_convexRadius;

        __m128 diff = _mm_sub_ps(instance.m_scale.m_quad, g_vectorfConstants_3_m128_f32_0.m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        __m128 scale = instance.m_scale.m_quad;
        if ((_mm_movemask_ps(_mm_cmple_ps(diff, g_vectorfConstants_35_m128_f32_0.m_quad)) & 7) != 7) {
            instanceInfo.m_shapeIsScaled = 1;
            instanceInfo.m_shapeHasFlippedFaces = ~(instance.m_transform.m_col[0].m_quad.m128_u32[3] >> 5) & 1;
            instanceInfo.m_shapeScale.m_quad = scale;
            instanceInfo.m_shapeScaleOffset.m_quad = _mm_setzero_ps();
        }

        QueryTarget instanceTarget = target;
        instanceTarget.m_shape = childShape;
        if (context->m_shapeTagCodec)
            context->m_shapeTagCodec->decode(instance.m_shapeTag, 4, targetInfo.m_body, targetInfo.m_rootShape, shape,
                instanceInfo.m_shapeKeyPath.m_key, childShape, &instanceTarget.m_filterData);

        context->m_dispatcher->hknpCollisionQueryDispatcherBase_getClosestPoints(context, instanceTarget, instanceInfo, query, queryInfo, queryFilterData,
            queryToInstance, swapped, collector);
    }
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsShape_hknpCompressedMeshShape

// @f4 0x141582450
namespace ns_hknpClosestPointFuncs_compoundVsCompound_hknpCompressedMeshShape {
struct DispatchField
{
    uint8_t unknown000[0x12];
    uint8_t unknown012;
};

struct DispatchSource
{
    uint8_t unknown000[0x20];
    DispatchField* unknown020;
};

void hknpClosestPointFuncs_getClosestPointsFlipped_hknpCompressedMeshShape(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape_hknpCompressedMeshShape(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound_hknpCompressedMeshShape(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data)
{
    if (source->unknown020->unknown012 > context->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped_hknpCompressedMeshShape(object, source, count, context, value, index, flags, mode, data);
    else
        hknpClosestPointFuncs_compoundVsShape_hknpCompressedMeshShape(object, source, count, context, value, index, flags, mode, data);
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsCompound_hknpCompressedMeshShape

// @f4 0x1415940d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape {
// src: PC_PDB_2019 0x1415940d0
// hkcdTreeQueries<Dynamic,64,0>::AabbCastWrapperExternal<hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled>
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

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in: only the collector pointer (+0x120) is read here.
    struct ShapeCastQueryUnscaled
    {
        hkUint8 m_pad0[0x120];
        hknpCollisionQueryCollector* m_collector;
    };
}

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

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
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

struct hkcdStaticMeshTreeBase
{
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
    };
};

struct hknpCompressedMeshShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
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
            hkAabb aabbs[2];
            aabbs[0].m_min.setSub(children[0].m_aabb.m_min, m_halfExtent);
            aabbs[0].m_max.setAdd(children[0].m_aabb.m_max, m_halfExtent);
            aabbs[1].m_min.setSub(children[1].m_aabb.m_min, m_halfExtent);
            aabbs[1].m_max.setAdd(children[1].m_aabb.m_max, m_halfExtent);

            hkSimdReal entry0, entry1;
            const hkBool32 hit0 = hkcdIntersectRayAabbStandIn(m_ray, aabbs[0], this->m_query->m_collector->m_earlyOutHitFraction, entry0);
            const hkBool32 hit1 = hkcdIntersectRayAabbStandIn(m_ray, aabbs[1], this->m_query->m_collector->m_earlyOutHitFraction, entry1);
            const int result = hit0 | (hit1 ? 2 : 0);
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
typedef hkcdDynamicQueries64::AabbCastWrapperExternal<hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled> AabbCastWrapperUnscaled;

template <>
template <>
template <>
int hkcdDynamicQueries64::IfProcessChildren<AabbCastWrapperUnscaled, hkcdStaticMeshTreeBase::Section>::Member::call<hkcdStaticMeshTreeBase::Section::NodeContext>(
    AabbCastWrapperUnscaled& q, const hkcdStaticMeshTreeBase::Section::NodeContext* c)
{
    return q.processChildren<hkcdStaticMeshTreeBase::Section>(c);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415942d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape_2 {
// src: PC_PDB_2019 0x1415942d0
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

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in: only the collector pointer (+0xd0) is read here.
    template <int FLAGS>
    struct RayCastQuery
    {
        hkUint8 m_pad0[0xd0];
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

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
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

struct hkcdStaticMeshTreeBase
{
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
    };
};

struct hknpCompressedMeshShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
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
            const hkSimdReal& earlyOut = this->m_query->m_collector->m_earlyOutHitFraction;
            hkSimdReal entry0, entry1;
            hkVector4 tMax0, tMax1;
            hkcdRayAabbEntryStandIn(m_ray, children[0].m_aabb, entry0, tMax0);
            hkcdRayAabbEntryStandIn(m_ray, children[1].m_aabb, entry1, tMax1);
            hkSimdReal exit0; exit0.setMin(tMax0.horizontalMin<3>(), earlyOut);
            hkSimdReal exit1; exit1.setMin(tMax1.horizontalMin<3>(), earlyOut);
            const bool hit0 = entry0.isLessEqual(exit0);
            const bool hit1 = entry1.isLessEqual(exit1);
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
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0> > RayCastWrapperCms;

template <>
template <>
template <>
int hkcdDynamicQueries64::IfProcessChildren<RayCastWrapperCms, hkcdStaticMeshTreeBase::Section>::Member::call<hkcdStaticMeshTreeBase::Section::NodeContext>(
    RayCastWrapperCms& q, const hkcdStaticMeshTreeBase::Section::NodeContext* c)
{
    return q.processChildren<hkcdStaticMeshTreeBase::Section>(c);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415943f0
namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape_3 {
extern "C" {
extern __m128 g_vectorfConstants_2_m128_f32_0;
void hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(const void* transform, const void* aabbIn, void* aabbOut);
uint32_t hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(const void* hfShape, const void* t0, const void* t1, const void* aabb, const __m128* maxDistSq, __m128* outDistSq);
}

struct hkAabb {
    __m128 min;
    __m128 max;
};

struct TwoNodes {
    hkAabb aabb0;
    uint8_t unk20[0x20];
    hkAabb aabb1;
};

struct TransformHolder {
    uint8_t unk00[0x20];
    const void* transform;
};

struct Collector {
    __m128 unk00;
    __m128 earlyOutDist;
};

struct Query {
    uint8_t unk0[0xb0];
    const void* hfShape;
    uint8_t unkb8[0x20];
    TransformHolder* tHolder;
    Collector* collector;
    uint8_t unke8[0xbc];
    int32_t order;
    uint8_t unk1a8[0x8];
    uint8_t t0[0x40];
    uint8_t t1[0x40];
};

// src: PC_PDB_2019 0x1415943f0
int32_t IfProcessChildren(Query* q, const TwoNodes* nodes) {
    __m128 maxD = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, q->collector->earlyOutDist);
    __m128 maxDSq = _mm_mul_ps(maxD, maxD);
    hkAabb aabb0;
    hkAabb aabb1;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q->tHolder->transform, &nodes->aabb0, &aabb0);
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q->tHolder->transform, &nodes->aabb1, &aabb1);
    __m128 dist1;
    __m128 dist0;
    bool hit0 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(q->hfShape, q->t0, q->t1, &aabb0, &maxDSq, &dist0) != 0;
    bool hit1 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(q->hfShape, q->t0, q->t1, &aabb1, &maxDSq, &dist1) != 0;
    int32_t mask = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
    if (mask == 3) {
        q->order = _mm_ucomilt_ss(dist1, dist0) ? 1 : 0;
    }
    return mask;
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape_3

// @f4 0x141594510
namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape_4 {
// src: PC_PDB_2019 0x1415932b0 (twin 0x141594510)

extern "C" __m128 g_vectorfConstants_2_m128_f32_0;

struct Aabb16 {
    __m128 m_min;
    __m128 m_max;
};

struct Sub {
    __m128 f0;
    __m128 f10;
};

struct Node {
    uint64_t f0[8];
    uint64_t f40[8];
};

struct Query {
    uint64_t f0[22];
    void* f_b0;
    uint64_t f_b8[5];
    Sub* f_e0;
    uint64_t f_e8[23];
    uint32_t f_1a0;
    int f_1a4;
    uint64_t f_1a8;
    uint8_t f_1b0[16];
};

union SimdReal {
    __m128 m;
    float f[4];
};

extern "C" void hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(void* ctx, const void* node, Aabb16* out);
extern "C" int hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(void* obj, const Aabb16* aabb, const __m128* maxDistSq, SimdReal* outDist);

int hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape(Query& q, const Node* c) {
    __m128 d = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, q.f_e0->f10);
    __m128 d2 = _mm_mul_ps(d, d);
    Aabb16 aabb0;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q.f_1b0, c, &aabb0);
    Aabb16 aabb1;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q.f_1b0, &c->f40, &aabb1);
    SimdReal dist0;
    bool ok0 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(q.f_b0, &aabb0, &d2, &dist0) != 0;
    SimdReal dist1;
    bool ok1 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(q.f_b0, &aabb1, &d2, &dist1) != 0;
    int res = (ok1 ? 2 : 0) | (ok0 ? 1 : 0);
    if (res == 3) {
        q.f_1a4 = (_mm_ucomilt_ss(dist1.m, dist0.m)) ? 1 : 0;
    }
    return res;
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape_4

// @f4 0x1415945f0
namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape_5 {
extern "C" {
extern __m128 g_vectorfConstants_2_m128_f32_0;
void hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(const void* transform, const void* aabbIn, void* aabbOut);
uint32_t hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(const void* hfShape, const void* t0, const void* t1, const void* aabb, const __m128* maxDistSq, __m128* outDistSq);
}

struct hkAabb {
    __m128 min;
    __m128 max;
};

struct TwoNodes {
    hkAabb aabb0;
    uint8_t unk20[0x20];
    hkAabb aabb1;
};

struct Collector {
    __m128 unk00;
    __m128 earlyOutDist;
};

struct Query {
    uint8_t unk0[0xb0];
    const void* hfShape;
    uint8_t unkb8[0x28];
    Collector* collector;
    uint8_t unke8[0xbc];
    int32_t order;
    uint8_t unk1a8[0x8];
    uint8_t t0[0x40];
    uint8_t t1[0x40];
    uint8_t tDirect[0x40];
};

// src: PC_PDB_2019 0x1415945f0
int32_t IfProcessChildren(Query* q, const TwoNodes* nodes) {
    __m128 maxD = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, q->collector->earlyOutDist);
    __m128 maxDSq = _mm_mul_ps(maxD, maxD);
    hkAabb aabb0;
    hkAabb aabb1;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q->tDirect, &nodes->aabb0, &aabb0);
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q->tDirect, &nodes->aabb1, &aabb1);
    __m128 dist1;
    __m128 dist0;
    bool hit0 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(q->hfShape, q->t0, q->t1, &aabb0, &maxDSq, &dist0) != 0;
    bool hit1 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(q->hfShape, q->t0, q->t1, &aabb1, &maxDSq, &dist1) != 0;
    int32_t mask = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
    if (mask == 3) {
        q->order = _mm_ucomilt_ss(dist1, dist0) ? 1 : 0;
    }
    return mask;
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape_5

// @f4 0x141594710
namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape_6 {
// src: PC_PDB_2019 0x1415932b0 (twin 0x141594710)

extern "C" __m128 g_vectorfConstants_2_m128_f32_0;

struct Aabb16 {
    __m128 m_min;
    __m128 m_max;
};

struct Sub {
    __m128 f0;
    __m128 f10;
};

struct Node {
    uint64_t f0[8];
    uint64_t f40[8];
};

struct Query {
    uint64_t f0[22];
    void* f_b0;
    uint64_t f_b8[5];
    Sub* f_e0;
    uint64_t f_e8[15];
    uint8_t f_1b0[16];
    uint64_t f_170[6];
    uint32_t f_1a0;
    int f_1a4;
};

union SimdReal {
    __m128 m;
    float f[4];
};

extern "C" void hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(void* ctx, const void* node, Aabb16* out);
extern "C" int hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(void* obj, const Aabb16* aabb, const __m128* maxDistSq, SimdReal* outDist);

int hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape_2(Query& q, const Node* c) {
    __m128 d = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, q.f_e0->f10);
    __m128 d2 = _mm_mul_ps(d, d);
    Aabb16 aabb0;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q.f_1b0, c, &aabb0);
    Aabb16 aabb1;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q.f_1b0, &c->f40, &aabb1);
    SimdReal dist0;
    bool ok0 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(q.f_b0, &aabb0, &d2, &dist0) != 0;
    SimdReal dist1;
    bool ok1 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(q.f_b0, &aabb1, &d2, &dist1) != 0;
    int res = (ok1 ? 2 : 0) | (ok0 ? 1 : 0);
    if (res == 3) {
        q.f_1a4 = (_mm_ucomilt_ss(dist1.m, dist0.m)) ? 1 : 0;
    }
    return res;
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape_6

// @f4 0x141594c90
namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_12 {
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

// src: PC_PDB_2019 0x141594c90
int Query::Call(const NodeCtx& ctx) {
    hkBool32 h0 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child0, smallestNonHitAabb);
    hkBool32 h1 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child1, smallestNonHitAabb);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_12

// @f4 0x141594d80
namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_13 {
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

// src: PC_PDB_2019 0x141594d80
int Query::Call(const NodeCtx& ctx) {
    hkBool32 h0 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child0, smallestNonHitAabb);
    hkBool32 h1 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child1, smallestNonHitAabb);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_13

// @f4 0x14159d110
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_RayCastWrapperExternal_processChildren_hknpCompressedMeshShape_2 {
// src: PC_PDB_2019 0x14159d110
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

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in: only the collector pointer (+0xd0) is read here.
    template <int FLAGS>
    struct RayCastQuery
    {
        hkUint8 m_pad0[0xd0];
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

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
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

struct hkcdStaticMeshTreeBase
{
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
    };
};

struct hknpCompressedMeshShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
};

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
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0> > RayCastWrapperCms;

template <>
template <>
template <>
int RayCastWrapperCms::processChildren<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree::NodeContext>(const hknpCompressedMeshShapeTree::NodeContext* children) const
{
    return hkcdRayCastProcessChildrenStandIn(*this, children);
}
}   // namespace ns_hkcdTreeQueries_RayCastWrapperExternal_processChildren_hknpCompressedMeshShape_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14159d230
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryScaled0_processChildren_hknpCompressedMeshShape_2 {
extern "C" {
extern __m128 g_vectorfConstants_2_m128_f32_0;
void hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(const void* transform, const void* aabbIn, void* aabbOut);
uint32_t hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(const void* hfShape, const void* t0, const void* t1, const void* aabb, const __m128* maxDistSq, __m128* outDistSq);
}

struct hkAabb {
    __m128 min;
    __m128 max;
};

struct TwoNodes {
    hkAabb aabb0;
    uint8_t unk20[0x20];
    hkAabb aabb1;
};

struct TransformHolder {
    uint8_t unk00[0x20];
    const void* transform;
};

struct Collector {
    __m128 unk00;
    __m128 earlyOutDist;
};

struct Query {
    uint8_t unk0[0xb0];
    const void* hfShape;
    uint8_t unkb8[0x20];
    TransformHolder* tHolder;
    Collector* collector;
    uint8_t unke8[0xbc];
    int32_t order;
    uint8_t unk1a8[0x8];
    uint8_t t0[0x40];
    uint8_t t1[0x40];
};

// src: PC_PDB_2019 0x14159d230
int32_t IfProcessChildren(Query* q, const TwoNodes* nodes) {
    __m128 maxD = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, q->collector->earlyOutDist);
    __m128 maxDSq = _mm_mul_ps(maxD, maxD);
    hkAabb aabb0;
    hkAabb aabb1;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q->tHolder->transform, &nodes->aabb0, &aabb0);
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q->tHolder->transform, &nodes->aabb1, &aabb1);
    __m128 dist1;
    __m128 dist0;
    bool hit0 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(q->hfShape, q->t0, q->t1, &aabb0, &maxDSq, &dist0) != 0;
    bool hit1 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(q->hfShape, q->t0, q->t1, &aabb1, &maxDSq, &dist1) != 0;
    int32_t mask = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
    if (mask == 3) {
        q->order = _mm_ucomilt_ss(dist1, dist0) ? 1 : 0;
    }
    return mask;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryScaled0_processChildren_hknpCompressedMeshShape_2

// @f4 0x14159d350
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryScaled1_processChildren_hknpCompressedMeshShape_2 {
// src: PC_PDB_2019 0x1415932b0 (twin 0x14159d350)

extern "C" __m128 g_vectorfConstants_2_m128_f32_0;

struct Aabb16 {
    __m128 m_min;
    __m128 m_max;
};

struct Sub {
    __m128 f0;
    __m128 f10;
};

struct Node {
    uint64_t f0[8];
    uint64_t f40[8];
};

struct Query {
    uint64_t f0[22];
    void* f_b0;
    uint64_t f_b8[5];
    Sub* f_e0;
    uint64_t f_e8[23];
    uint32_t f_1a0;
    int f_1a4;
    uint64_t f_1a8;
    uint8_t f_1b0[16];
};

union SimdReal {
    __m128 m;
    float f[4];
};

extern "C" void hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(void* ctx, const void* node, Aabb16* out);
extern "C" int hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(void* obj, const Aabb16* aabb, const __m128* maxDistSq, SimdReal* outDist);

int hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryScaled1_processChildren_hknpCompressedMeshShape_2(Query& q, const Node* c) {
    __m128 d = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, q.f_e0->f10);
    __m128 d2 = _mm_mul_ps(d, d);
    Aabb16 aabb0;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q.f_1b0, c, &aabb0);
    Aabb16 aabb1;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q.f_1b0, &c->f40, &aabb1);
    SimdReal dist0;
    bool ok0 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(q.f_b0, &aabb0, &d2, &dist0) != 0;
    SimdReal dist1;
    bool ok1 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(q.f_b0, &aabb1, &d2, &dist1) != 0;
    int res = (ok1 ? 2 : 0) | (ok0 ? 1 : 0);
    if (res == 3) {
        q.f_1a4 = (_mm_ucomilt_ss(dist1.m, dist0.m)) ? 1 : 0;
    }
    return res;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryScaled1_processChildren_hknpCompressedMeshShape_2

// @f4 0x14159d430
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryScaled2_processChildren_hknpCompressedMeshShape_2 {
extern "C" {
extern __m128 g_vectorfConstants_2_m128_f32_0;
void hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(const void* transform, const void* aabbIn, void* aabbOut);
uint32_t hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(const void* hfShape, const void* t0, const void* t1, const void* aabb, const __m128* maxDistSq, __m128* outDistSq);
}

struct hkAabb {
    __m128 min;
    __m128 max;
};

struct TwoNodes {
    hkAabb aabb0;
    uint8_t unk20[0x20];
    hkAabb aabb1;
};

struct Collector {
    __m128 unk00;
    __m128 earlyOutDist;
};

struct Query {
    uint8_t unk0[0xb0];
    const void* hfShape;
    uint8_t unkb8[0x28];
    Collector* collector;
    uint8_t unke8[0xbc];
    int32_t order;
    uint8_t unk1a8[0x8];
    uint8_t t0[0x40];
    uint8_t t1[0x40];
    uint8_t tDirect[0x40];
};

// src: PC_PDB_2019 0x14159d430
int32_t IfProcessChildren(Query* q, const TwoNodes* nodes) {
    __m128 maxD = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, q->collector->earlyOutDist);
    __m128 maxDSq = _mm_mul_ps(maxD, maxD);
    hkAabb aabb0;
    hkAabb aabb1;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q->tDirect, &nodes->aabb0, &aabb0);
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q->tDirect, &nodes->aabb1, &aabb1);
    __m128 dist1;
    __m128 dist0;
    bool hit0 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(q->hfShape, q->t0, q->t1, &aabb0, &maxDSq, &dist0) != 0;
    bool hit1 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(q->hfShape, q->t0, q->t1, &aabb1, &maxDSq, &dist1) != 0;
    int32_t mask = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
    if (mask == 3) {
        q->order = _mm_ucomilt_ss(dist1, dist0) ? 1 : 0;
    }
    return mask;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryScaled2_processChildren_hknpCompressedMeshShape_2

// @f4 0x14159d550
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryUnscaled_processChildren_hknpCompressedMeshShape_2 {
// src: PC_PDB_2019 0x1415932b0 (twin 0x14159d550)

extern "C" __m128 g_vectorfConstants_2_m128_f32_0;

struct Aabb16 {
    __m128 m_min;
    __m128 m_max;
};

struct Sub {
    __m128 f0;
    __m128 f10;
};

struct Node {
    uint64_t f0[8];
    uint64_t f40[8];
};

struct Query {
    uint64_t f0[22];
    void* f_b0;
    uint64_t f_b8[5];
    Sub* f_e0;
    uint64_t f_e8[15];
    uint8_t f_1b0[16];
    uint64_t f_170[6];
    uint32_t f_1a0;
    int f_1a4;
};

union SimdReal {
    __m128 m;
    float f[4];
};

extern "C" void hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(void* ctx, const void* node, Aabb16* out);
extern "C" int hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(void* obj, const Aabb16* aabb, const __m128* maxDistSq, SimdReal* outDist);

int hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryUnscaled_processChildren_hknpCompressedMeshShape_2(Query& q, const Node* c) {
    __m128 d = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, q.f_e0->f10);
    __m128 d2 = _mm_mul_ps(d, d);
    Aabb16 aabb0;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q.f_1b0, c, &aabb0);
    Aabb16 aabb1;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(q.f_1b0, &c->f40, &aabb1);
    SimdReal dist0;
    bool ok0 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(q.f_b0, &aabb0, &d2, &dist0) != 0;
    SimdReal dist1;
    bool ok1 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(q.f_b0, &aabb1, &d2, &dist1) != 0;
    int res = (ok1 ? 2 : 0) | (ok0 ? 1 : 0);
    if (res == 3) {
        q.f_1a4 = (_mm_ucomilt_ss(dist1.m, dist0.m)) ? 1 : 0;
    }
    return res;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryUnscaled_processChildren_hknpCompressedMeshShape_2

// @f4 0x1415ba150
namespace ns_hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpCompressedMeshShape {
// src: reasoned (segment clip against a four-vector bound pair)
//
// Two inclusive range tests build the two masks, then each of the two stored
// bound vectors is blended between "keep" and "clamp", and the caller learns
// whether all three axes overlapped.
__declspec(align(16)) struct Bounds
{
    char pad0[0x10];
    __m128 loA;    // +0x10
    __m128 hiA;    // +0x20
    __m128 loB;    // +0x30
    __m128 hiB;    // +0x40
};

__declspec(align(16)) struct Input
{
    __m128 low;    // +0
    __m128 high;   // +0x10
};

uint32_t hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpCompressedMeshShape(Bounds *self, Input *in)
{
    __m128 maskHigh;
    auto t1 = self->loA;
    maskHigh = _mm_cmple_ps((t1), (in->high));
    __m128 maskLow;
    auto t2 = in->low;
    maskLow = _mm_cmple_ps((t2), self->hiA);

    __m128 upper = _mm_or_ps(_mm_and_ps(self->loB, maskHigh),
                             _mm_andnot_ps(maskHigh, _mm_max_ps(self->loB, in->high)));
    __m128 lower = _mm_or_ps(_mm_andnot_ps(maskLow, _mm_min_ps(self->hiB, in->low)), _mm_and_ps(self->hiB, maskLow));

    self->loB = upper;
    self->hiB = lower;

    return (7 & _mm_movemask_ps(_mm_and_ps(maskLow, maskHigh))) == 7;
}
}   // namespace ns_hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpCompressedMeshShape

// @f4 0x1415ba1c0
namespace ns_hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpCompressedMeshShape_2 {
// src: reasoned (segment clip against a four-vector bound pair)
//
// Two inclusive range tests build the two masks, then each of the two stored
// bound vectors is blended between "keep" and "clamp", and the caller learns
// whether all three axes overlapped.
__declspec(align(16)) struct Bounds
{
    char pad0[0x10];
    __m128 loA;    // +0x10
    __m128 hiA;    // +0x20
    __m128 loB;    // +0x30
    __m128 hiB;    // +0x40
};

__declspec(align(16)) struct Input
{
    __m128 low;    // +0
    __m128 high;   // +0x10
};

uint32_t hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpCompressedMeshShape_2(Bounds *self, Input *in)
{
    __m128 maskHigh;
    auto t1 = self->loA;
    maskHigh = _mm_cmple_ps((t1), (in->high));
    __m128 maskLow;
    auto t2 = in->low;
    maskLow = _mm_cmple_ps((t2), self->hiA);

    __m128 upper = _mm_or_ps(_mm_and_ps(self->loB, maskHigh),
                             _mm_andnot_ps(maskHigh, _mm_max_ps(self->loB, in->high)));
    __m128 lower = _mm_or_ps(_mm_andnot_ps(maskLow, _mm_min_ps(self->hiB, in->low)), _mm_and_ps(self->hiB, maskLow));

    self->loB = upper;
    self->hiB = lower;

    return (7 & _mm_movemask_ps(_mm_and_ps(maskLow, maskHigh))) == 7;
}
}   // namespace ns_hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpCompressedMeshShape_2

// @f4 0x1415ba3f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToConvexQueryScaled_processNode_hknpCompressedMeshShape {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdStaticMeshTreeBase { struct Section; };
namespace hkcdStaticTree {

    class DynamicStorage4;
    struct Codec3Axis4;
    template<class Storage> class Tree {
    public:
        struct Slot { hkAabb m_aabb; hkPadSpu<int> m_index; };
        struct NodeContext : Slot { const Codec3Axis4* m_node; };
    };
}
class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpCompressedMeshShapeInternals {
    struct GetClosestPointsToConvexQueryBase {
        // The bytes preceding m_collector belong to the base query.
        unsigned char queryFields[296];
        hknpCollisionQueryCollector* m_collector;
    };
    struct GetClosestPointsToConvexQueryScaled : GetClosestPointsToConvexQueryBase {
        template<class Tree, class Node> unsigned int processNode(const Node& node) const;
        hkTransformf m_targetToWorldWithScale;
        hkAabb m_queryAabb;
        int m_selectResult;
    };
};
namespace hkAabbUtil {
    void calcAabb(const hkTransformf& transform, const hkAabb& bounds, hkAabb& result);
}

// Compare the closest possible distance between the two bounds to the collector threshold.
// src: PC_PDB_2019 0x1415ba3f0
template<> unsigned int hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryScaled::processNode<hkcdStaticMeshTreeBase::Section, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext>(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& node) const
{
    hkSimdFloat32 threshold;
    threshold.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
    hkAabb targetAabbWS;
    hkAabbUtil::calcAabb(m_targetToWorldWithScale, node.m_aabb, targetAabbWS);
    hkVector4f center, halfExtent;
    m_queryAabb.getCenter(center);
    m_queryAabb.getHalfExtents(halfExtent);
    hkVector4f lower, upper;
    lower.setSub(targetAabbWS.m_min, halfExtent);
    upper.setAdd(targetAabbWS.m_max, halfExtent);
    hkVector4f closest;
    closest.setMax(lower, center);
    closest.setMin(upper, closest);
    hkVector4f delta;
    delta.setSub(center, closest);
    const hkSimdFloat32 squaredDistance = delta.lengthSquared<3>();
    return squaredDistance.isLessEqual(threshold * threshold);
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToConvexQueryScaled_processNode_hknpCompressedMeshShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415ba4a0
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryScaled0_processNode_hknpCompressedMeshShape {
extern __m128 g_vectorfConstants_2_m128_f32_0;
uint32_t hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *);
void hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(uint8_t *, uint8_t *, uint8_t *);

uint32_t hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryScaled0_processNode_hknpCompressedMeshShape(uint8_t *self,uint8_t *a1)
{
    uint32_t v1;
    __m128 v2;
    __m128 s48;
    uint8_t s38[16];
    uint8_t s28[32];

    v2 = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, *(__m128 *)(*(int64_t *)(self + 0xe0) + 0x10));
    s48 = _mm_mul_ps(v2, v2);
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(*(uint8_t **)(*(int64_t *)(self + 0xd8) + 0x20),(uint8_t *)a1,s28);
    v1 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale (*(uint8_t **)(self + 0xb0),(uint8_t *)(self + 0x1b0), (uint8_t *)(self + 0x1f0),s28,(uint8_t *)&s48,s38);
    return v1;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryScaled0_processNode_hknpCompressedMeshShape

// @f4 0x1415ba520
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryScaled1_processNode_hknpCompressedMeshShape {
extern const __m128 g_vectorfConstants_2_m128_f32_0;

class hkSimdFloat32 { public: __m128 m_real; };
class hkVector4f { public: __m128 m_quad; };
class hkAabb { public: hkVector4f m_min; hkVector4f m_max; };
class hkTransformf { public: hkVector4f m_rot[3]; hkVector4f m_translation; };

namespace hkAabbUtil {
void calcAabb(const hkTransformf& localToWorld, const hkAabb& aabbIn, hkAabb& aabbOut);
}

class hknpHeightFieldShape
{
public:
    unsigned int calcClosestDistanceSquaredLowerEstimate(const hkAabb& aabb, const hkSimdFloat32& distanceSquared, hkSimdFloat32* __restrict out) const;
};

struct hkcdStaticMeshTreeBase { struct Section {}; };

namespace hkcdStaticTree {
class DynamicStorage4 {};
struct Codec3Axis4;
template <class S>
struct Tree
{
    struct Slot
    {
        hkAabb m_aabb;
    };
    struct NodeContext : Slot
    {
        const Codec3Axis4* m_node;
    };
};
}

struct QueryParams
{
    char pad00[0x10];
    hkVector4f m_value;
};

namespace hknpCompressedMeshShapeInternals {

struct GetClosestPointsToHeightFieldQueryBase
{
    char pad00[0xb0];
    const hknpHeightFieldShape* m_heightField;  // 0xb0
    char padb8[0x28];
    const QueryParams* m_params;                // 0xe0
    char pade8[0x1b0 - 0xe8];
};

struct GetClosestPointsToHeightFieldQueryScaled1 : GetClosestPointsToHeightFieldQueryBase
{
    hkTransformf m_targetToQueryWithScale;      // 0x1b0

    template <class Section, class NodeContext>
    unsigned int processNode(const NodeContext& node) const;
};

// src: PC_PDB_2019 0x1415ba520
template <class Section, class NodeContext>
unsigned int GetClosestPointsToHeightFieldQueryScaled1::processNode(const NodeContext& node) const
{
    hkSimdFloat32 squaredDistance;
    hkAabb aabb;
    hkSimdFloat32 d0;
    d0.m_real = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, m_params->m_value.m_quad);
    d0.m_real = _mm_mul_ps(d0.m_real, d0.m_real);
    hkAabbUtil::calcAabb(m_targetToQueryWithScale, node.m_aabb, aabb);
    return m_heightField->calcClosestDistanceSquaredLowerEstimate(aabb, d0, &squaredDistance);
}

template unsigned int GetClosestPointsToHeightFieldQueryScaled1::processNode<hkcdStaticMeshTreeBase::Section, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext>(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext&) const;

}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryScaled1_processNode_hknpCompressedMeshShape

// @f4 0x1415ba580
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryScaled2_processNode_hknpCompressedMeshShape {
// src: PC_PDB_2019 0x1415ba580

extern "C" {
extern const __m128 g_vectorfConstants_2_m128_f32_0;
}

class hkVector4f {
public:
    __m128 m_quad;
};

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

class hkTransformf {
public:
    char pad[0x40];
};

class hkSimdFloat32 {
public:
    __m128 m_real;

    __forceinline hkSimdFloat32() {}
    __forceinline hkSimdFloat32(__m128 r) : m_real(r) {}

    __forceinline void setMax(const hkSimdFloat32& a, const hkSimdFloat32& b) {
        m_real = _mm_max_ps(a.m_real, b.m_real);
    }

    __forceinline hkSimdFloat32 operator*(const hkSimdFloat32& b) const {
        return _mm_mul_ps(m_real, b.m_real);
    }

    __forceinline void operator=(const hkSimdFloat32& b) {
        m_real = b.m_real;
    }
};

namespace hkAabbUtil {
    void calcAabb(const hkTransformf&, const hkAabb&, hkAabb&);
}

class hknpHeightFieldShape {
public:
    unsigned int calcClosestDistanceSquaredLowerEstimateWithScale(
        const hkTransformf&,
        const hkTransformf&,
        const hkAabb&,
        const hkSimdFloat32&,
        hkSimdFloat32* __restrict
    ) const;
};

class hknpCollisionQueryCollector {
public:
    char pad0[0x10];
    hkSimdFloat32 m_earlyOutThreshold;
};

struct hkcdStaticMeshTreeBase {
    struct Section {};
};

namespace hkcdStaticTree {
    class DynamicStorage4;
    template <typename Storage>
    struct Tree {
        struct Slot : public hkAabb {
            char pad[16];
        };
        struct NodeContext : public Slot {
            const void* m_node;
            char pad2[8];
        };
    };
}

namespace hknpCompressedMeshShapeInternals {
    struct GetClosestPointsToHeightFieldQueryBase {
        char pad0[0xb0];
        const hknpHeightFieldShape* m_shape;
        char pad1[0x28];
        hknpCollisionQueryCollector* m_collector;
    };

    struct GetClosestPointsToHeightFieldQueryScaled2 : public GetClosestPointsToHeightFieldQueryBase {
        char pad_base[432 - sizeof(GetClosestPointsToHeightFieldQueryBase)];
        hkTransformf m_heightfieldToWorld;
        hkTransformf m_worldToHeightfield;
        hkTransformf m_targetToWorldWithScale;

        template <typename Section, typename NodeContext>
        unsigned int processNode(const NodeContext& node) const;
    };

    template <typename Section, typename NodeContext>
    unsigned int GetClosestPointsToHeightFieldQueryScaled2::processNode(const NodeContext& node) const {
        hkSimdFloat32 squaredDistance;
        squaredDistance.setMax(g_vectorfConstants_2_m128_f32_0, m_collector->m_earlyOutThreshold);
        squaredDistance = squaredDistance * squaredDistance;

        hkAabb aabb;
        hkAabbUtil::calcAabb(m_targetToWorldWithScale, node, aabb);

        hkSimdFloat32 d0;
        return m_shape->calcClosestDistanceSquaredLowerEstimateWithScale(
            m_heightfieldToWorld,
            m_worldToHeightfield,
            aabb,
            squaredDistance,
            &d0
        );
    }
}

template unsigned int hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled2::processNode<
    hkcdStaticMeshTreeBase::Section,
    hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext
>(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext&) const;
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryScaled2_processNode_hknpCompressedMeshShape

// @f4 0x1415ba5f0
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryUnscaled_processNode_hknpCompressedMeshShape {
class hkVector4f {
    __m128 m_quad;
};

class hkAabb {
    hkVector4f m_min;
    hkVector4f m_max;
};

class hkTransformf {
    hkVector4f m_rotation[3];
    hkVector4f m_translation;
};

class hkSimdFloat32 {
public:
    void setMax(const hkSimdFloat32& a, const hkSimdFloat32& b) {
        m_real = _mm_max_ps(a.m_real, b.m_real);
    }

    hkSimdFloat32 operator*(const hkSimdFloat32& other) const {
        hkSimdFloat32 result;
        result.m_real = _mm_mul_ps(m_real, other.m_real);
        return result;
    }

private:
    __m128 m_real;
};

extern const hkSimdFloat32 g_vectorfConstants_2_m128_f32_0;

namespace hkAabbUtil {
void calcAabb(const hkTransformf& transform, const hkAabb& source, hkAabb& destination);
}

class hknpHeightFieldShape {
public:
    unsigned int calcClosestDistanceSquaredLowerEstimate(const hkAabb& aabb,
        const hkSimdFloat32& squaredDistance, hkSimdFloat32* __restrict estimate) const;
};

namespace hkcdStaticMeshTreeBase {
struct Section;
}

namespace hkcdStaticTree {
class DynamicStorage4;
struct Codec3Axis4;

template <class Storage>
class Tree {
public:
    struct Slot {
        hkAabb m_aabb;
        hkVector4f m_site;
    };

    struct NodeContext : Slot {
        const Codec3Axis4* m_node;
    };
};
}

namespace hknpCompressedMeshShapeInternals {
struct ClosestPointsSettings {
    hkSimdFloat32 m_collisionTolerance;
    hkSimdFloat32 m_maxDistance;
};

struct GetClosestPointsToHeightFieldQueryBase {
    hkVector4f m_traversalState[11];
    const hknpHeightFieldShape* m_heightField;
    uintptr_t m_queryState[5];
    const ClosestPointsSettings* m_settings;
    hkVector4f m_closestPointsState[7];
    hkTransformf m_meshToHeightField;
    hkVector4f m_tailState;
};

struct GetClosestPointsToHeightFieldQueryUnscaled : GetClosestPointsToHeightFieldQueryBase {
    template <class Section, class Node>
    unsigned int processNode(const Node& node) const;
};

typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext MeshNode;

// src: PC_PDB_2019 0x1415ba5f0
template <>
unsigned int GetClosestPointsToHeightFieldQueryUnscaled::processNode<hkcdStaticMeshTreeBase::Section, MeshNode>(
    const MeshNode& node) const {
    hkSimdFloat32 squaredDistance;
    squaredDistance.setMax(g_vectorfConstants_2_m128_f32_0, m_settings->m_maxDistance);
    squaredDistance = squaredDistance * squaredDistance;

    hkAabb aabb;
    hkAabbUtil::calcAabb(m_meshToHeightField, node.m_aabb, aabb);

    hkSimdFloat32 d0;
    return m_heightField->calcClosestDistanceSquaredLowerEstimate(aabb, squaredDistance, &d0);
}
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryUnscaled_processNode_hknpCompressedMeshShape

// @f4 0x1415ba7a0
namespace ns_hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpCompressedMeshShape_3 {
// src: reasoned (segment clip against a four-vector bound pair)
//
// Two inclusive range tests build the two masks, then each of the two stored
// bound vectors is blended between "keep" and "clamp", and the caller learns
// whether all three axes overlapped.
__declspec(align(16)) struct Bounds
{
    char pad0[0x10];
    __m128 loA;    // +0x10
    __m128 hiA;    // +0x20
    __m128 loB;    // +0x30
    __m128 hiB;    // +0x40
};

__declspec(align(16)) struct Input
{
    __m128 low;    // +0
    __m128 high;   // +0x10
};

uint32_t hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpCompressedMeshShape_3(Bounds *self, Input *in)
{
    __m128 maskHigh;
    auto t1 = self->loA;
    maskHigh = _mm_cmple_ps((t1), (in->high));
    __m128 maskLow;
    auto t2 = in->low;
    maskLow = _mm_cmple_ps((t2), self->hiA);

    __m128 upper = _mm_or_ps(_mm_and_ps(self->loB, maskHigh),
                             _mm_andnot_ps(maskHigh, _mm_max_ps(self->loB, in->high)));
    __m128 lower = _mm_or_ps(_mm_andnot_ps(maskLow, _mm_min_ps(self->hiB, in->low)), _mm_and_ps(self->hiB, maskLow));

    self->loB = upper;
    self->hiB = lower;

    return (7 & _mm_movemask_ps(_mm_and_ps(maskLow, maskHigh))) == 7;
}
}   // namespace ns_hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpCompressedMeshShape_3

// @f4 0x1415ba810
namespace ns_hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpCompressedMeshShape_4 {
// src: reasoned (segment clip against a four-vector bound pair)
//
// Two inclusive range tests build the two masks, then each of the two stored
// bound vectors is blended between "keep" and "clamp", and the caller learns
// whether all three axes overlapped.
__declspec(align(16)) struct Bounds
{
    char pad0[0x10];
    __m128 loA;    // +0x10
    __m128 hiA;    // +0x20
    __m128 loB;    // +0x30
    __m128 hiB;    // +0x40
};

__declspec(align(16)) struct Input
{
    __m128 low;    // +0
    __m128 high;   // +0x10
};

uint32_t hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpCompressedMeshShape_4(Bounds *self, Input *in)
{
    __m128 maskHigh;
    auto t1 = self->loA;
    maskHigh = _mm_cmple_ps((t1), (in->high));
    __m128 maskLow;
    auto t2 = in->low;
    maskLow = _mm_cmple_ps((t2), self->hiA);

    __m128 upper = _mm_or_ps(_mm_and_ps(self->loB, maskHigh),
                             _mm_andnot_ps(maskHigh, _mm_max_ps(self->loB, in->high)));
    __m128 lower = _mm_or_ps(_mm_andnot_ps(maskLow, _mm_min_ps(self->hiB, in->low)), _mm_and_ps(self->hiB, maskLow));

    self->loB = upper;
    self->hiB = lower;

    return (7 & _mm_movemask_ps(_mm_and_ps(maskLow, maskHigh))) == 7;
}
}   // namespace ns_hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpCompressedMeshShape_4

// @f4 0x1415baa40
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToConvexQueryScaled_processNode_hknpCompressedMeshShape_2 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay {
    hkVector4f m_origin, m_direction, m_invDirection;
};
struct hknpCompressedMeshShapeTree;
namespace hkcdStaticTree {

    class DynamicStorage5;
    struct Codec3Axis5;
    template<class Storage> class Tree {
    public:
        struct Slot { hkAabb m_aabb; hkPadSpu<int> m_index; };
        struct NodeContext : Slot { const Codec3Axis5* m_node; };
    };
}
class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpCompressedMeshShapeInternals {
    struct GetClosestPointsToConvexQueryBase {
        // The bytes preceding m_collector belong to the base query.
        unsigned char queryFields[296];
        hknpCollisionQueryCollector* m_collector;
    };
    struct GetClosestPointsToConvexQueryScaled : GetClosestPointsToConvexQueryBase {
        template<class Tree, class Node> unsigned int processNode(const Node& node) const;
        hkTransformf m_targetToWorldWithScale;
        hkAabb m_queryAabb;
        int m_selectResult;
    };
};
namespace hkAabbUtil {
    void calcAabb(const hkTransformf& transform, const hkAabb& bounds, hkAabb& result);
}

// Compare the closest possible distance between the two bounds to the collector threshold.
// src: PC_PDB_2019 0x1415baa40
template<> unsigned int hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryScaled::processNode<hknpCompressedMeshShapeTree, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext>(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& node) const
{
    hkSimdFloat32 threshold;
    threshold.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
    hkAabb targetAabbWS;
    hkAabbUtil::calcAabb(m_targetToWorldWithScale, node.m_aabb, targetAabbWS);
    hkVector4f center, halfExtent;
    m_queryAabb.getCenter(center);
    m_queryAabb.getHalfExtents(halfExtent);
    hkVector4f lower, upper;
    lower.setSub(targetAabbWS.m_min, halfExtent);
    upper.setAdd(targetAabbWS.m_max, halfExtent);
    hkVector4f closest;
    closest.setMax(lower, center);
    closest.setMin(upper, closest);
    hkVector4f delta;
    delta.setSub(center, closest);
    const hkSimdFloat32 squaredDistance = delta.lengthSquared<3>();
    return squaredDistance.isLessEqual(threshold * threshold);
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToConvexQueryScaled_processNode_hknpCompressedMeshShape_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415baaf0
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryScaled0_processNode_hknpCompressedMeshShape_2 {
extern __m128 g_vectorfConstants_2_m128_f32_0;
uint32_t hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale(uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *);
void hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(uint8_t *, uint8_t *, uint8_t *);

uint32_t hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryScaled0_processNode_hknpCompressedMeshShape_2(uint8_t *self,uint8_t *a1)
{
    uint32_t v1;
    __m128 v2;
    __m128 s48;
    uint8_t s38[16];
    uint8_t s28[32];

    v2 = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, *(__m128 *)(*(int64_t *)(self + 0xe0) + 0x10));
    s48 = _mm_mul_ps(v2, v2);
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(*(uint8_t **)(*(int64_t *)(self + 0xd8) + 0x20),(uint8_t *)a1,s28);
    v1 = hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimateWithScale (*(uint8_t **)(self + 0xb0),(uint8_t *)(self + 0x1b0), (uint8_t *)(self + 0x1f0),s28,(uint8_t *)&s48,s38);
    return v1;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryScaled0_processNode_hknpCompressedMeshShape_2

// @f4 0x1415bab70
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryScaled1_processNode_hknpCompressedMeshShape_2 {
class hkVector4f {
    __m128 m_quad;
};

class hkAabb {
    hkVector4f m_min;
    hkVector4f m_max;
};

class hkTransformf {
    hkVector4f m_rotation[3];
    hkVector4f m_translation;
};

class hkSimdFloat32 {
public:
    void setMax(const hkSimdFloat32& a, const hkSimdFloat32& b) {
        m_real = _mm_max_ps(a.m_real, b.m_real);
    }

    hkSimdFloat32 operator*(const hkSimdFloat32& other) const {
        hkSimdFloat32 result;
        result.m_real = _mm_mul_ps(m_real, other.m_real);
        return result;
    }

private:
    __m128 m_real;
};

extern const hkSimdFloat32 g_vectorfConstants_2_m128_f32_0;

namespace hkAabbUtil {
void calcAabb(const hkTransformf& transform, const hkAabb& source, hkAabb& destination);
}

class hknpHeightFieldShape {
public:
    unsigned int calcClosestDistanceSquaredLowerEstimate(const hkAabb& aabb,
        const hkSimdFloat32& squaredDistance, hkSimdFloat32* __restrict estimate) const;
};

struct hknpCompressedMeshShapeTree;

namespace hkcdStaticTree {
class DynamicStorage5;
struct Codec3Axis5;

template <class Storage>
class Tree {
public:
    struct Slot {
        hkAabb m_aabb;
        hkVector4f m_site;
    };

    struct NodeContext : Slot {
        const Codec3Axis5* m_node;
    };
};
}

namespace hknpCompressedMeshShapeInternals {
struct ClosestPointsSettings {
    hkSimdFloat32 m_collisionTolerance;
    hkSimdFloat32 m_maxDistance;
};

struct GetClosestPointsToHeightFieldQueryBase {
    hkVector4f m_traversalState[11];
    const hknpHeightFieldShape* m_heightField;
    uintptr_t m_queryState[5];
    const ClosestPointsSettings* m_settings;
    hkVector4f m_closestPointsState[7];
    hkTransformf m_meshToHeightField;
    hkVector4f m_tailState;
};

struct GetClosestPointsToHeightFieldQueryScaled1 : GetClosestPointsToHeightFieldQueryBase {
    hkTransformf m_targetToQueryWithScale;

    template <class Section, class Node>
    unsigned int processNode(const Node& node) const;
};

typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext MeshNode;

// src: PC_PDB_2019 0x1415bab70
template <>
unsigned int GetClosestPointsToHeightFieldQueryScaled1::processNode<hknpCompressedMeshShapeTree, MeshNode>(
    const MeshNode& node) const {
    hkSimdFloat32 squaredDistance;
    squaredDistance.setMax(g_vectorfConstants_2_m128_f32_0, m_settings->m_maxDistance);
    squaredDistance = squaredDistance * squaredDistance;

    hkAabb aabb;
    hkAabbUtil::calcAabb(m_targetToQueryWithScale, node.m_aabb, aabb);

    hkSimdFloat32 d0;
    return m_heightField->calcClosestDistanceSquaredLowerEstimate(aabb, squaredDistance, &d0);
}
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryScaled1_processNode_hknpCompressedMeshShape_2

// @f4 0x1415babd0
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryScaled2_processNode_hknpCompressedMeshShape_2 {
extern const __m128 g_vectorfConstants_2_m128_f32_0;

class hkSimdFloat32 { public: __m128 m_real; };
class hkVector4f { public: __m128 m_quad; };
class hkAabb { public: hkVector4f m_min; hkVector4f m_max; };
class hkTransformf { public: hkVector4f m_rot[3]; hkVector4f m_translation; };

namespace hkAabbUtil {
void calcAabb(const hkTransformf& localToWorld, const hkAabb& aabbIn, hkAabb& aabbOut);
}

class hknpHeightFieldShape
{
public:
    unsigned int calcClosestDistanceSquaredLowerEstimateWithScale(const hkTransformf& heightfieldToWorld, const hkTransformf& worldToHeightfield, const hkAabb& aabb, const hkSimdFloat32& distanceSquared, hkSimdFloat32* __restrict out) const;
};

struct hknpCompressedMeshShapeTree {};

namespace hkcdStaticTree {
class DynamicStorage5 {};
struct Codec3Axis5;
template <class S>
struct Tree
{
    struct Slot
    {
        hkAabb m_aabb;
    };
    struct NodeContext : Slot
    {
        const Codec3Axis5* m_node;
    };
};
}

struct QueryParams
{
    char pad00[0x10];
    hkVector4f m_value;
};

namespace hknpCompressedMeshShapeInternals {

struct GetClosestPointsToHeightFieldQueryBase
{
    char pad00[0xb0];
    const hknpHeightFieldShape* m_heightField;  // 0xb0
    char padb8[0x28];
    const QueryParams* m_params;                // 0xe0
    char pade8[0x1b0 - 0xe8];
};

struct GetClosestPointsToHeightFieldQueryScaled2 : GetClosestPointsToHeightFieldQueryBase
{
    hkTransformf m_heightfieldToWorld;          // 0x1b0
    hkTransformf m_worldToHeightfield;          // 0x1f0
    hkTransformf m_targetToWorldWithScale;      // 0x230

    template <class Section, class NodeContext>
    unsigned int processNode(const NodeContext& node) const;
};

// src: PC_PDB_2019 0x1415babd0
template <class Section, class NodeContext>
unsigned int GetClosestPointsToHeightFieldQueryScaled2::processNode(const NodeContext& node) const
{
    hkSimdFloat32 squaredDistance;
    hkAabb aabb;
    hkSimdFloat32 d0;
    d0.m_real = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, m_params->m_value.m_quad);
    d0.m_real = _mm_mul_ps(d0.m_real, d0.m_real);
    hkAabbUtil::calcAabb(m_targetToWorldWithScale, node.m_aabb, aabb);
    return m_heightField->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, aabb, d0, &squaredDistance);
}

template unsigned int GetClosestPointsToHeightFieldQueryScaled2::processNode<hknpCompressedMeshShapeTree, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext>(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext&) const;

}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryScaled2_processNode_hknpCompressedMeshShape_2

// @f4 0x1415bac40
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryUnscaled_processNode_hknpCompressedMeshShape_2 {
extern "C" void hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(void*, void*, void*);
extern "C" unsigned int hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(void*, void*, void*, void*);
extern "C" __m128 g_vectorfConstants_2_m128_f32_0;

struct Vec
{
    char m_pad[0x10];
    float m_v[4];
};

struct Obj
{
    char m_pad[0xe0];
    Vec* m_vec;
    char m_pad2[0x60];
    void* m_transform;
    void* m_shape;
};

struct Res
{
    __declspec(align(16)) unsigned int m_value;
};

// src: PC_PDB_2019 0x1415bac40
unsigned int hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryUnscaled_processNode(Obj* self, void* aabb)
{
    Vec* v = self->m_vec;
    __m128 x = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, _mm_load_ps(v->m_v));
    x = _mm_mul_ps(x, x);
    __m128 extent;
    _mm_store_ps((float*)&extent, x);

    Res result;
    __m128 aabbOut[2];
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb((char*)self + 0x160, aabb, aabbOut);
    return hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_hkAabb_hkSimdFloat32_hkSimdFloat32(*(void**)((char*)self + 0xb0), aabbOut, &extent, &result);
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryUnscaled_processNode_hknpCompressedMeshShape_2

// @f4 0x1415bad60
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToMeshQueryScaled_processNodes_hknpCompressedMeshShape {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled::processNodes<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext> (0x1415bad60, 198 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ??$processNodes@UNodeContext@?$Tree@VDynamicStorage4@hkcdStaticTree@@@hkcdStaticTree@@@GetClosestPointsToMeshQueryScaled@hknpCompressedMeshShapeInternals@@QEBAIAEBUNodeContext@?$Tree@VDynamicStorage4@hkcdStaticTree@@@hkcdStaticTree@@0@Z
// signature:  public: unsigned int __cdecl hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled::processNodes<struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage4>::NodeContext>(struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage4>::NodeContext const &,struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage4>::NodeContext const &)const
// params:     hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext const & a, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext const & b
// locals:     squaredDistance  (names only: the PDB facts carry no local types)
// inlined:    isLessEqual, distanceSquared, operator*, setMax
//   inlined callee candidates (same object file, by name): hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled::distanceSquared, hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryUnscaled::distanceSquared
// callee:     0x1417c3bd0 hkAabbUtil::calcAabb
// lines:      16 statement groups from the dev PDB line table (1.10.155 rva 0x15baed0, relocations only)
//   +0x00..+0x03 hknpcompressedmeshshapeinternalsqueries.inl:802  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x04..+0x0f hknpcompressedmeshshapeinternalsqueries.inl:804  2 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x10..+0x13 hknpcompressedmeshshapeinternalsqueries.inl:806  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x14..+0x16 hknpcompressedmeshshapeinternalsqueries.inl:802  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x17..+0x33 hknpcompressedmeshshapeinternalsqueries.inl:806  6 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x34..+0x40 hknpcompressedmeshshapeinternalsqueries.inl:804  2 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x41..+0x74 hknpcompressedmeshshapeinternalsqueries.inl:806  11 ins  calls ?calcAabb@hkAabbUtil@@YAXAEBVhkTransformf@@AEBVhkAabb@@AEAV3  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x75..+0x78 hknpcompressedmeshshapeinternalsqueries.inl:805  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x79..+0x7e hknpcompressedmeshshapeinternalsqueries.inl:806  2 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x7f..+0x83 hknpcompressedmeshshapeinternalsqueries.inl:807  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x84..+0x90 hknpcompressedmeshshapeinternalsqueries.inl:806  3 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x91..+0x95 hknpcompressedmeshshapeinternalsqueries.inl:807  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x96..+0xb7 hknpcompressedmeshshapeinternalsqueries.inl:806  10 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0xb8..+0xbd hknpcompressedmeshshapeinternalsqueries.inl:807  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0xbe..+0xc0 hknpcompressedmeshshapeinternalsqueries.inl:806  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0xc1..+0xc5 hknpcompressedmeshshapeinternalsqueries.inl:807  2 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   statement order: 802 804 806 802 806 804 806 805 806 807 806 807 806 807 806 807
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hknpCompressedMeshShape.obj  (module hknpCompressedMeshShape.obj, compiler 17.0.61219.0, build_diff relocations only, tier high)
// source:     Havok/Physics/Physics/Collide/Shape/Composite/Mesh/Compressed/hknpCompressedMeshShape.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_PHYSICS_BUILD HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_DISABLE_OLD_VECTOR4_INTERFACE _UNICODE UNICODE
// class hdr:  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:544
// types:      74 defined here, 4 forward-declared, 6 enums
// notes:      written generically to break a definition cycle: hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >, hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >, hkRelArray<hkcdVertex>, hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>, hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>, hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>, hknpSparseCompactMap<unsigned short>
// enums:      hknpBody::SpuFlagsEnum, hknpCollisionDispatchType::Enum, hknpCollisionFilter::Type, hknpCollisionQueryDispatcherBase::BaseType, hknpShape::FlagsEnum, hknpShapeTagCodec::Type (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<class T0> class hknpSparseCompactMap;
template<class T0, class T1, int V2, int V3> struct hkcdStaticMeshTreeCommonConfig;
namespace hkcdStaticTree {
    template<class T0> struct DynamicStorage;
}
namespace hkcdStaticTree {
    template<class T0> class Tree;
}
template<class T0, class T1> struct hkcdStaticMeshTree;
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBitFieldBase;
template<class T0> class hkRelArray;
struct hkAabb16;
class hkBitField;
class hkRefCountedProperties;
struct hkcdFourAabb;
struct hkcdSimdTree;
struct hkcdStaticMeshTreeBase;
namespace hkcdStaticTree {
    struct Codec3Axis;
}
namespace hkcdStaticTree {
    struct Codec3Axis4;
}
namespace hkcdStaticTree {
    struct Codec3Axis5;
}
namespace hkcdStaticTree {
    class DynamicStorage4;
}
namespace hkcdStaticTree {
    class DynamicStorage5;
}
class hkcdVertex;
class hknpBody;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpClosestPointsQuery;
struct hknpCollisionDispatchType;
class hknpCollisionFilter;
struct hknpCollisionFlags;
struct hknpCollisionQuery;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCompositeShape;
class hknpCompressedMeshShape;
struct hknpCompressedMeshShapeData;
struct hknpCompressedMeshShapeInternals;
struct hknpCompressedMeshShapeTree;
struct hknpCompressedMeshShapeTreeDataRun;
struct hknpCompressedMeshShapeTreeDataRunData;
class hknpConvexPolytopeShape;
class hknpConvexShape;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeCastQuery;
struct hknpShapeKeyMask;
struct hknpShapeKeyPath;
struct hknpShapeQueryInfo;
class hknpShapeTagCodec;
class hknpTriangleShape;
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:32  (size 0x3)
    struct Codec3Axis
    {
        unsigned char m_xyz[3];   // 0x0
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:178  (size 0x4)
    struct Codec3Axis4 : public hkcdStaticTree::Codec3Axis
    {
        unsigned char m_data;   // 0x3
    };
}
namespace hkcdStaticTree {
    // generic: one definition for 2 instance(s) here (hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>; hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4>)
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:26  (size 0x10)
    template<class T0> struct DynamicStorage
    {
        hkArray<T0,hkContainerHeapAllocator> m_nodes;   // 0x0
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:81  (size 0x10)
    class DynamicStorage4 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4>
    {
    public:
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:212  (size 0x5)
    struct Codec3Axis5 : public hkcdStaticTree::Codec3Axis
    {
        unsigned char m_hiData;   // 0x3
        unsigned char m_loData;   // 0x4
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:91  (size 0x10)
    class DynamicStorage5 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>
    {
    public:
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:39  (size 0x30)
    template<> class Tree<hkcdStaticTree::DynamicStorage4> : public hkcdStaticTree::DynamicStorage4
    {
    public:
        hkAabb m_domain;   // 0x10
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:39  (size 0x30)
    template<> class Tree<hkcdStaticTree::DynamicStorage5> : public hkcdStaticTree::DynamicStorage5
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
        struct NodeContext : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot
        {
            const hkcdStaticTree::Codec3Axis5* m_node;   // 0x30
        };
        hkAabb m_domain;   // 0x10
    };
}
// Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:31  (size 0x2)
struct hknpCompressedMeshShapeTreeDataRunData
{
    unsigned short m_data;   // 0x0
};
// Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:40  (size 0x70)
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct CodecParameters;
    struct Primitive;
    struct Section;
    // generic: one definition for 1 instance(s) here (hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>)
    // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:99  (size 0x4)
    template<class T0> struct PrimitiveDataRunBase
    {
        T0 m_value;   // 0x0
        unsigned char m_index;   // 0x2
        unsigned char m_count;   // 0x3
    };
    // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:122  (size 0x60)
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        struct DataRuns;
        struct Primitives;
        struct SharedVertices;
        // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:146  (size 0x4)
        struct SharedVertices
        {
            unsigned int m_data;   // 0x0
        };
        // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:149  (size 0x4)
        struct Primitives
        {
            unsigned int m_data;   // 0x0
        };
        // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:152  (size 0x4)
        struct DataRuns
        {
            unsigned int m_data;   // 0x0
        };
        float m_codecParms[6];   // 0x30
        unsigned int m_firstPackedVertex;   // 0x48
        hkcdStaticMeshTreeBase::Section::SharedVertices m_sharedVertices;   // 0x4c
        hkcdStaticMeshTreeBase::Section::Primitives m_primitives;   // 0x50
        hkcdStaticMeshTreeBase::Section::DataRuns m_dataRuns;   // 0x54
        unsigned char m_numPackedVertices;   // 0x58
        unsigned char m_numSharedIndices;   // 0x59
        unsigned short m_leafIndex;   // 0x5a
        unsigned char m_page;   // 0x5c
        unsigned char m_flags;   // 0x5d
        unsigned char m_layerData;   // 0x5e
        unsigned char m_unusedData;   // 0x5f
    };
    // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:181  (size 0x4)
    struct Primitive
    {
        unsigned char m_indices[4];   // 0x0
    };
    // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:86  (size 0x20)
    struct CodecParameters
    {
        hkVector4f m_origin;   // 0x0
        hkVector4f m_scale;   // 0x10
    };
    int m_numPrimitiveKeys;   // 0x30
    int m_bitsPerKey;   // 0x34
    unsigned int m_maxKeyValue;   // 0x38
    hkArray<hkcdStaticMeshTreeBase::Section,hkContainerHeapAllocator> m_sections;   // 0x40
    hkArray<hkcdStaticMeshTreeBase::Primitive,hkContainerHeapAllocator> m_primitives;   // 0x50
    hkArray<unsigned short,hkContainerHeapAllocator> m_sharedVerticesIndex;   // 0x60
};
// generic: one definition for 1 instance(s) here (hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>)
// Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:985  (size 0x1)
template<class T0, class T1, int V2, int V3> struct hkcdStaticMeshTreeCommonConfig
{
};
// Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:45  (size 0x4)
struct hknpCompressedMeshShapeTreeDataRun : public hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>
{
};
// generic: one definition for 1 instance(s) here (hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>)
// Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:551  (size 0xa0)
template<class T0, class T1> struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
    struct BaseBinaryQuery;
    struct Decoder;
    // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:589  (size 0x90)
    struct Decoder
    {
        hkcdStaticMeshTreeBase::CodecParameters m_sharedParms;   // 0x0
        hkcdStaticMeshTreeBase::CodecParameters m_packedParms;   // 0x20
        const hkcdStaticMeshTree* m_mesh;   // 0x40
        const hkcdStaticMeshTreeBase::Section* m_section;   // 0x48
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;   // 0x50
        const unsigned int* m_packedVertices;   // 0x58
        const unsigned __int64* m_sharedVertices;   // 0x60
        const unsigned short* m_sharedVerticesIndex;   // 0x68
        const T1* m_primitiveDataRuns;   // 0x70
        int m_firstSharedIndex;   // 0x78
        int m_sectionIndex;   // 0x7c
        int m_nodeSectionIndex;   // 0x80
    };
    // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:872  (size 0x120)
    struct BaseBinaryQuery
    {
        typename hkcdStaticMeshTree::Decoder m_decoders[2];   // 0x0
    };
    hkArray<unsigned int,hkContainerHeapAllocator> m_packedVertices;   // 0x70
    hkArray<unsigned __int64,hkContainerHeapAllocator> m_sharedVertices;   // 0x80
    hkArray<T1,hkContainerHeapAllocator> m_primitiveDataRuns;   // 0x90
};
// generic: one definition for 1 instance(s) here (hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >)
// havok/source/common/base/container/bitfield/hkbitfield.h:43  (size 0x18)
template<class T0> struct hkBitFieldStorage
{
    T0 m_words;   // 0x0
    int m_numBits;   // 0x10
};
// generic: one definition for 1 instance(s) here (hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >)
// havok/source/common/base/container/bitfield/hkbitfield.h:231  (size 0x18)
template<class T0> class hkBitFieldBase
{
public:
    T0 m_storage;   // 0x0
};
// havok/source/common/base/container/bitfield/hkbitfield.h:455  (size 0x18)
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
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
// generic: one definition for 1 instance(s) here (hknpSparseCompactMap<unsigned short>)
// havok/source/physics/physics/collide/shape/composite/hknpsparsecompactmap.h:32  (size 0x28)
template<class T0> class hknpSparseCompactMap
{
public:
    unsigned int m_secondaryKeyMask;   // 0x0
    unsigned int m_sencondaryKeyBits;   // 0x4
    hkArray<T0,hkContainerHeapAllocator> m_primaryKeyToIndex;   // 0x8
    hkArray<T0,hkContainerHeapAllocator> m_valueAndSecondaryKeys;   // 0x18
};
// havok/source/physics/physics/collide/shape/composite/hknpcompositeshape.h:20  (size 0x60)
class hknpCompositeShape : public hknpShape
{
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;   // 0x30
    unsigned int m_shapeTagCodecInfo;   // 0x58
};
// havok/source/physics/physics/collide/shape/composite/mesh/compressed/hknpcompressedmeshshape.h:31  (size 0xa0)
class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
    hknpCompressedMeshShapeData* m_data;   // 0x60
    hkBitField m_quadIsFlat;   // 0x68
    hkBitField m_triangleIsInterior;   // 0x80
    int m_numTriangles;   // 0x98
    int m_numConvexShapes;   // 0x9c
};
// Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:100  (size 0xa0)
struct hknpCompressedMeshShapeInternals : public hknpCompressedMeshShape
{
    struct BaseBinaryQuery;
    struct GetClosestPointsToMeshQueryBase;
    struct GetClosestPointsToMeshQueryScaled;
    // Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:490  (size 0x130)
    struct BaseBinaryQuery : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::BaseBinaryQuery
    {
        int m_bitsShiftA;   // 0x120
        int m_bitsShiftB;   // 0x124
    };
    // Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:510  (size 0x210)
    struct GetClosestPointsToMeshQueryBase : public hknpCompressedMeshShapeInternals::BaseBinaryQuery
    {
        hknpCollisionQueryContext* m_queryContext;   // 0x130
        const hknpClosestPointsQuery* m_query;   // 0x138
        const hknpCompressedMeshShape* m_queryShape;   // 0x140
        const hknpShapeQueryInfo* m_queryShapeInfo;   // 0x148
        const hknpShapeTagCodec* m_queryShapeTagCodec;   // 0x150
        const hknpCompressedMeshShape* m_targetShape;   // 0x158
        const hknpShapeQueryInfo* m_targetShapeInfo;   // 0x160
        const hknpShapeTagCodec* m_targetShapeTagCodec;   // 0x168
        const hknpQueryFilterData* m_targetShapeFilterData;   // 0x170
        hkTransformf m_queryToTarget;   // 0x180
        hkTransformf m_targetToQuery;   // 0x1c0
        bool m_queryAndTargetSwapped;   // 0x200
        hknpCollisionQueryCollector* m_collector;   // 0x208
    };
    // Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:544  (size 0x210)
    struct GetClosestPointsToMeshQueryScaled : public hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryBase
    {
        // the target is a member template instance: unsigned int processNodes<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext>(hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext const & a, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext const & b) const
        unsigned int processNodes(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& a, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& b) const;
    };
};
// havok/source/common/base/types/properties/hkrefcountedproperties.h:19  (size 0x10)
class hkRefCountedProperties
{
public:
    struct Entry;
    // havok/source/common/base/types/properties/hkrefcountedproperties.h:33  (size 0x10)
    struct Entry
    {
        hkRefPtr<hkReferencedObject> m_object;   // 0x0
        unsigned short m_key;   // 0x8
        unsigned short m_flags;   // 0xa
    };
    hkArray<hkRefCountedProperties::Entry,hkContainerHeapAllocator> m_entries;   // 0x0
};
// Havok/geometry/internal/types/hkcdfouraabb.h:17  (size 0x60)
struct hkcdFourAabb
{
    hkVector4f m_lx;   // 0x0
    hkVector4f m_hx;   // 0x10
    hkVector4f m_ly;   // 0x20
    hkVector4f m_hy;   // 0x30
    hkVector4f m_lz;   // 0x40
    hkVector4f m_hz;   // 0x50
};
// Havok/geometry/internal/datastructures/simdtree/hkcdsimdtree.h:30  (size 0x18)
struct hkcdSimdTree : public hkBaseObject
{
    struct Node;
    // Havok/geometry/internal/datastructures/simdtree/hkcdsimdtree.h:37  (size 0x70)
    struct Node : public hkcdFourAabb
    {
        unsigned int m_data[4];   // 0x60
    };
    hkArray<hkcdSimdTree::Node,hkContainerHeapAllocator> m_nodes;   // 0x8
};
// Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:69  (size 0xa0)
struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>
{
};
// Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:83  (size 0xd0)
struct hknpCompressedMeshShapeData : public hkReferencedObject
{
    hknpCompressedMeshShapeTree m_meshTree;   // 0x10
    hkcdSimdTree m_simdTree;   // 0xb0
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
// havok/source/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h:21  (size 0x7e0)
class hknpCollisionQueryDispatcherBase
{
public:
    enum BaseType {};   // enumerators are not in the PDB facts
    // generic: one definition for 2 instance(s) here (hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpClosestPointsQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *)>; hknpCollisionQuery)
    // havok/source/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h:73  (size 0x3c8)
    template<class T0> struct DispatchTable
    {
        void* m_dispatchTable[11][11];   // 0x0; function pointer of unrecorded signature
    };
    hknpCollisionQueryDispatcherBase::BaseType m_baseTypeMap[20];   // 0x0
    hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpClosestPointsQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *)> m_closestPointsDispatchTable;   // 0x50
    hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpShapeCastQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *,hknpCollisionQueryCollector *)> m_shapeCastDispatchTable;   // 0x418
};
// havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h:24  (size 0x18)
class hknpShapeTagCodec : public hkReferencedObject
{
public:
    enum Type {};   // enumerators are not in the PDB facts
    hkEnum<hknpShapeTagCodec::Type,unsigned char> m_type;   // 0x10
};
// generic: one definition for 4 instance(s) here (hkRelArray<hkcdVertex>; hkRelArray<hkVector4f>; hkRelArray<hknpConvexPolytopeShape::Face>; hkRelArray<unsigned char>)
// havok/source/common/base/container/relarray/hkrelarray.h:13  (size 0x4)
template<class T0> class hkRelArray
{
public:
    unsigned short m_size;   // 0x0
    unsigned short m_offset;   // 0x2
};
// havok/source/geometry/internal/types/hkcdvertex.h:14  (size 0x10)
class hkcdVertex : public hkVector4f
{
public:
};
// havok/source/physics/physics/collide/shape/convex/hknpconvexshape.h:27  (size 0x40)
class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;   // 0x30
    unsigned char pad_0034[0xc];
};
// havok/source/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h:20  (size 0x50)
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face;
    // havok/source/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h:33  (size 0x4)
    struct Face
    {
        unsigned short m_firstIndex;   // 0x0
        unsigned char m_numIndices;   // 0x2
        unsigned char m_minHalfAngle;   // 0x3
    };
    hkRelArray<hkVector4f> m_planes;   // 0x40
    hkRelArray<hknpConvexPolytopeShape::Face> m_faces;   // 0x44
    hkRelArray<unsigned char> m_indices;   // 0x48
};
// havok/source/physics/physics/collide/shape/convex/triangle/hknptriangleshape.h:29  (size 0x50)
class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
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
// havok/source/physics/physics/collide/query/hknpcollisionquery.h:292  (size 0x38)
struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<hknpShape const *> m_shape;   // 0x20
    hkPadSpu<float> m_maxDistance;   // 0x28
    hkPadSpu<hknpBody const *> m_body;   // 0x30
};
// havok/source/physics/physics/collide/filter/hknpcollisionfilter.h:18  (size 0x18)
class hknpCollisionFilter : public hkReferencedObject
{
public:
    enum Type {};   // enumerators are not in the PDB facts
    hkEnum<hknpCollisionFilter::Type,unsigned char> m_type;   // 0x10
};
// havok/source/physics/physics/dynamics/material/hknpmaterialid.h:17  (size 0x1)
struct hknpMaterialIdBaseDiscriminant
{
};
// havok/source/common/base/types/geometry/aabb16/hkaabb16.h:19  (size 0x10)
struct hkAabb16
{
    unsigned short m_min[3];   // 0x0
    unsigned short m_key;   // 0x6
    unsigned short m_max[3];   // 0x8
    unsigned short m_key1;   // 0xe
};
// havok/source/physics/physics/dynamics/body/hknpbodyid.h:18  (size 0x4)
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
    hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/physics/dynamics/body/hknpbodyqualityid.h:18  (size 0x1)
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
    hknpBodyQualityId() {}
    explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
    hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/physics/collide/hknpcollisionflags.h:20  (size 0x4)
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
// havok/source/physics/physics/dynamics/motion/hknpmotionid.h:18  (size 0x4)
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
    hknpMotionId() {}
    explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
    hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/physics/dynamics/body/hknpbody.h:33  (size 0x90)
class hknpBody
{
public:
    enum SpuFlagsEnum {};   // enumerators are not in the PDB facts
    hkTransformf m_transform;   // 0x0
    hknpCollisionFlags m_flags;   // 0x40
    unsigned int m_collisionFilterInfo;   // 0x44
    const hknpShape* m_shape;   // 0x48
    hkAabb16 m_aabb;   // 0x50
    hknpBodyId m_id;   // 0x60
    hknpBodyId m_nextAttachedBodyId;   // 0x64
    hknpMotionId m_motionId;   // 0x68
    unsigned int m_broadPhaseId;   // 0x6c
    hknpMaterialId m_materialId;   // 0x70
    hknpBodyQualityId m_qualityId;   // 0x72
    unsigned char m_timAngle;   // 0x73
    unsigned short m_maxTimDistance;   // 0x74
    unsigned short m_maxContactDistance;   // 0x76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;   // 0x78
    hkHalf m_radiusOfComCenteredBoundingSphere;   // 0x7c
    hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;   // 0x7e
    unsigned char m_shapeSizeDiv16;   // 0x7f
    hkPackedUnitVector<4> m_motionToBodyRotation;   // 0x80
    unsigned __int64 m_userData;   // 0x88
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
// havok/source/physics/physics/collide/shape/hknpshapekeymask.h:16  (size 0x8)
struct hknpShapeKeyMask : public hkBaseObject
{
};
// havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h:17  (size 0x20)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    int m_hints;   // 0x8
    hkSimdFloat32 m_earlyOutThreshold;   // 0x10
};
namespace hkAabbUtil {
    void calcAabb(hkTransformf const & BvToWorld, hkAabb const & aabb, hkAabb & aabbOut);   // callee 0x1417c3bd0
}

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 528 ? 1 : -1];
typedef hknpCompressedMeshShapeInternals hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 160 ? 1 : -1];
typedef hknpCompressedMeshShape hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 160 ? 1 : -1];
typedef char hkl_off2_m_data[offsetof(hkl_t2, m_data) == 96 ? 1 : -1];
typedef char hkl_off2_m_quadIsFlat[offsetof(hkl_t2, m_quadIsFlat) == 104 ? 1 : -1];
typedef char hkl_off2_m_triangleIsInterior[offsetof(hkl_t2, m_triangleIsInterior) == 128 ? 1 : -1];
typedef char hkl_off2_m_numTriangles[offsetof(hkl_t2, m_numTriangles) == 152 ? 1 : -1];
typedef char hkl_off2_m_numConvexShapes[offsetof(hkl_t2, m_numConvexShapes) == 156 ? 1 : -1];
typedef hknpCompositeShape hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 96 ? 1 : -1];
typedef char hkl_off3_m_edgeWeldingMap[offsetof(hkl_t3, m_edgeWeldingMap) == 48 ? 1 : -1];
typedef char hkl_off3_m_shapeTagCodecInfo[offsetof(hkl_t3, m_shapeTagCodecInfo) == 88 ? 1 : -1];
typedef hknpShape hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 48 ? 1 : -1];
typedef char hkl_off4_m_flags[offsetof(hkl_t4, m_flags) == 16 ? 1 : -1];
typedef char hkl_off4_m_numShapeKeyBits[offsetof(hkl_t4, m_numShapeKeyBits) == 18 ? 1 : -1];
typedef char hkl_off4_m_dispatchType[offsetof(hkl_t4, m_dispatchType) == 19 ? 1 : -1];
typedef char hkl_off4_m_convexRadius[offsetof(hkl_t4, m_convexRadius) == 20 ? 1 : -1];
typedef char hkl_off4_m_userData[offsetof(hkl_t4, m_userData) == 24 ? 1 : -1];
typedef char hkl_off4_m_properties[offsetof(hkl_t4, m_properties) == 32 ? 1 : -1];
typedef hknpCollisionDispatchType hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 1 ? 1 : -1];
typedef hkRefCountedProperties hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 16 ? 1 : -1];
typedef char hkl_off6_m_entries[offsetof(hkl_t6, m_entries) == 0 ? 1 : -1];
typedef hkRefCountedProperties::Entry hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 16 ? 1 : -1];
typedef char hkl_off7_m_object[offsetof(hkl_t7, m_object) == 0 ? 1 : -1];
typedef char hkl_off7_m_key[offsetof(hkl_t7, m_key) == 8 ? 1 : -1];
typedef char hkl_off7_m_flags[offsetof(hkl_t7, m_flags) == 10 ? 1 : -1];
typedef hknpSparseCompactMap<unsigned short> hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 40 ? 1 : -1];
typedef char hkl_off8_m_secondaryKeyMask[offsetof(hkl_t8, m_secondaryKeyMask) == 0 ? 1 : -1];
typedef char hkl_off8_m_sencondaryKeyBits[offsetof(hkl_t8, m_sencondaryKeyBits) == 4 ? 1 : -1];
typedef char hkl_off8_m_primaryKeyToIndex[offsetof(hkl_t8, m_primaryKeyToIndex) == 8 ? 1 : -1];
typedef char hkl_off8_m_valueAndSecondaryKeys[offsetof(hkl_t8, m_valueAndSecondaryKeys) == 24 ? 1 : -1];
typedef hknpCompressedMeshShapeData hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 208 ? 1 : -1];
typedef char hkl_off9_m_meshTree[offsetof(hkl_t9, m_meshTree) == 16 ? 1 : -1];
typedef char hkl_off9_m_simdTree[offsetof(hkl_t9, m_simdTree) == 176 ? 1 : -1];
typedef hknpCompressedMeshShapeTree hkl_t10;
typedef char hkl_size10[sizeof(hkl_t10) == 160 ? 1 : -1];
typedef hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21> hkl_t11;
typedef char hkl_size11[sizeof(hkl_t11) == 1 ? 1 : -1];
typedef hknpCompressedMeshShapeTreeDataRun hkl_t12;
typedef char hkl_size12[sizeof(hkl_t12) == 4 ? 1 : -1];
typedef hknpCompressedMeshShapeTreeDataRunData hkl_t13;
typedef char hkl_size13[sizeof(hkl_t13) == 2 ? 1 : -1];
typedef char hkl_off13_m_data[offsetof(hkl_t13, m_data) == 0 ? 1 : -1];
typedef hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData> hkl_t14;
typedef char hkl_size14[sizeof(hkl_t14) == 4 ? 1 : -1];
typedef char hkl_off14_m_value[offsetof(hkl_t14, m_value) == 0 ? 1 : -1];
typedef char hkl_off14_m_index[offsetof(hkl_t14, m_index) == 2 ? 1 : -1];
typedef char hkl_off14_m_count[offsetof(hkl_t14, m_count) == 3 ? 1 : -1];
typedef hkcdStaticMeshTreeBase hkl_t15;
typedef char hkl_size15[sizeof(hkl_t15) == 112 ? 1 : -1];
typedef char hkl_off15_m_numPrimitiveKeys[offsetof(hkl_t15, m_numPrimitiveKeys) == 48 ? 1 : -1];
typedef char hkl_off15_m_bitsPerKey[offsetof(hkl_t15, m_bitsPerKey) == 52 ? 1 : -1];
typedef char hkl_off15_m_maxKeyValue[offsetof(hkl_t15, m_maxKeyValue) == 56 ? 1 : -1];
typedef char hkl_off15_m_sections[offsetof(hkl_t15, m_sections) == 64 ? 1 : -1];
typedef char hkl_off15_m_primitives[offsetof(hkl_t15, m_primitives) == 80 ? 1 : -1];
typedef char hkl_off15_m_sharedVerticesIndex[offsetof(hkl_t15, m_sharedVerticesIndex) == 96 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage5 hkl_t16;
typedef char hkl_size16[sizeof(hkl_t16) == 16 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis5 hkl_t17;
typedef char hkl_size17[sizeof(hkl_t17) == 5 ? 1 : -1];
typedef char hkl_off17_m_hiData[offsetof(hkl_t17, m_hiData) == 3 ? 1 : -1];
typedef char hkl_off17_m_loData[offsetof(hkl_t17, m_loData) == 4 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis hkl_t18;
typedef char hkl_size18[sizeof(hkl_t18) == 3 ? 1 : -1];
typedef char hkl_off18_m_xyz[offsetof(hkl_t18, m_xyz) == 0 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5> hkl_t19;
typedef char hkl_size19[sizeof(hkl_t19) == 16 ? 1 : -1];
typedef char hkl_off19_m_nodes[offsetof(hkl_t19, m_nodes) == 0 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> hkl_t20;
typedef char hkl_size20[sizeof(hkl_t20) == 48 ? 1 : -1];
typedef char hkl_off20_m_domain[offsetof(hkl_t20, m_domain) == 16 ? 1 : -1];
typedef hkcdStaticMeshTreeBase::Section hkl_t21;
typedef char hkl_size21[sizeof(hkl_t21) == 96 ? 1 : -1];
typedef char hkl_off21_m_codecParms[offsetof(hkl_t21, m_codecParms) == 48 ? 1 : -1];
typedef char hkl_off21_m_firstPackedVertex[offsetof(hkl_t21, m_firstPackedVertex) == 72 ? 1 : -1];
typedef char hkl_off21_m_sharedVertices[offsetof(hkl_t21, m_sharedVertices) == 76 ? 1 : -1];
typedef char hkl_off21_m_primitives[offsetof(hkl_t21, m_primitives) == 80 ? 1 : -1];
typedef char hkl_off21_m_dataRuns[offsetof(hkl_t21, m_dataRuns) == 84 ? 1 : -1];
typedef char hkl_off21_m_numPackedVertices[offsetof(hkl_t21, m_numPackedVertices) == 88 ? 1 : -1];
typedef char hkl_off21_m_numSharedIndices[offsetof(hkl_t21, m_numSharedIndices) == 89 ? 1 : -1];
typedef char hkl_off21_m_leafIndex[offsetof(hkl_t21, m_leafIndex) == 90 ? 1 : -1];
typedef char hkl_off21_m_page[offsetof(hkl_t21, m_page) == 92 ? 1 : -1];
typedef char hkl_off21_m_flags[offsetof(hkl_t21, m_flags) == 93 ? 1 : -1];
typedef char hkl_off21_m_layerData[offsetof(hkl_t21, m_layerData) == 94 ? 1 : -1];
typedef char hkl_off21_m_unusedData[offsetof(hkl_t21, m_unusedData) == 95 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage4 hkl_t22;
typedef char hkl_size22[sizeof(hkl_t22) == 16 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis4 hkl_t23;
typedef char hkl_size23[sizeof(hkl_t23) == 4 ? 1 : -1];
typedef char hkl_off23_m_data[offsetof(hkl_t23, m_data) == 3 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4> hkl_t24;
typedef char hkl_size24[sizeof(hkl_t24) == 16 ? 1 : -1];
typedef char hkl_off24_m_nodes[offsetof(hkl_t24, m_nodes) == 0 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> hkl_t25;
typedef char hkl_size25[sizeof(hkl_t25) == 48 ? 1 : -1];
typedef char hkl_off25_m_domain[offsetof(hkl_t25, m_domain) == 16 ? 1 : -1];
typedef hkcdStaticMeshTreeBase::Section::SharedVertices hkl_t26;
typedef char hkl_size26[sizeof(hkl_t26) == 4 ? 1 : -1];
typedef char hkl_off26_m_data[offsetof(hkl_t26, m_data) == 0 ? 1 : -1];
typedef hkcdStaticMeshTreeBase::Section::Primitives hkl_t27;
typedef char hkl_size27[sizeof(hkl_t27) == 4 ? 1 : -1];
typedef char hkl_off27_m_data[offsetof(hkl_t27, m_data) == 0 ? 1 : -1];
typedef hkcdStaticMeshTreeBase::Section::DataRuns hkl_t28;
typedef char hkl_size28[sizeof(hkl_t28) == 4 ? 1 : -1];
typedef char hkl_off28_m_data[offsetof(hkl_t28, m_data) == 0 ? 1 : -1];
typedef hkcdStaticMeshTreeBase::Primitive hkl_t29;
typedef char hkl_size29[sizeof(hkl_t29) == 4 ? 1 : -1];
typedef char hkl_off29_m_indices[offsetof(hkl_t29, m_indices) == 0 ? 1 : -1];
typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun> hkl_t30;
typedef char hkl_size30[sizeof(hkl_t30) == 160 ? 1 : -1];
typedef char hkl_off30_m_packedVertices[offsetof(hkl_t30, m_packedVertices) == 112 ? 1 : -1];
typedef char hkl_off30_m_sharedVertices[offsetof(hkl_t30, m_sharedVertices) == 128 ? 1 : -1];
typedef char hkl_off30_m_primitiveDataRuns[offsetof(hkl_t30, m_primitiveDataRuns) == 144 ? 1 : -1];
typedef hkcdSimdTree hkl_t31;
typedef char hkl_size31[sizeof(hkl_t31) == 24 ? 1 : -1];
typedef char hkl_off31_m_nodes[offsetof(hkl_t31, m_nodes) == 8 ? 1 : -1];
typedef hkcdSimdTree::Node hkl_t32;
typedef char hkl_size32[sizeof(hkl_t32) == 112 ? 1 : -1];
typedef char hkl_off32_m_data[offsetof(hkl_t32, m_data) == 96 ? 1 : -1];
typedef hkcdFourAabb hkl_t33;
typedef char hkl_size33[sizeof(hkl_t33) == 96 ? 1 : -1];
typedef char hkl_off33_m_lx[offsetof(hkl_t33, m_lx) == 0 ? 1 : -1];
typedef char hkl_off33_m_hx[offsetof(hkl_t33, m_hx) == 16 ? 1 : -1];
typedef char hkl_off33_m_ly[offsetof(hkl_t33, m_ly) == 32 ? 1 : -1];
typedef char hkl_off33_m_hy[offsetof(hkl_t33, m_hy) == 48 ? 1 : -1];
typedef char hkl_off33_m_lz[offsetof(hkl_t33, m_lz) == 64 ? 1 : -1];
typedef char hkl_off33_m_hz[offsetof(hkl_t33, m_hz) == 80 ? 1 : -1];
typedef hkBitField hkl_t34;
typedef char hkl_size34[sizeof(hkl_t34) == 24 ? 1 : -1];
typedef hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > hkl_t35;
typedef char hkl_size35[sizeof(hkl_t35) == 24 ? 1 : -1];
typedef char hkl_off35_m_words[offsetof(hkl_t35, m_words) == 0 ? 1 : -1];
typedef char hkl_off35_m_numBits[offsetof(hkl_t35, m_numBits) == 16 ? 1 : -1];
typedef hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > > hkl_t36;
typedef char hkl_size36[sizeof(hkl_t36) == 24 ? 1 : -1];
typedef char hkl_off36_m_storage[offsetof(hkl_t36, m_storage) == 0 ? 1 : -1];
typedef hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryBase hkl_t37;
typedef char hkl_size37[sizeof(hkl_t37) == 528 ? 1 : -1];
typedef char hkl_off37_m_queryContext[offsetof(hkl_t37, m_queryContext) == 304 ? 1 : -1];
typedef char hkl_off37_m_query[offsetof(hkl_t37, m_query) == 312 ? 1 : -1];
typedef char hkl_off37_m_queryShape[offsetof(hkl_t37, m_queryShape) == 320 ? 1 : -1];
typedef char hkl_off37_m_queryShapeInfo[offsetof(hkl_t37, m_queryShapeInfo) == 328 ? 1 : -1];
typedef char hkl_off37_m_queryShapeTagCodec[offsetof(hkl_t37, m_queryShapeTagCodec) == 336 ? 1 : -1];
typedef char hkl_off37_m_targetShape[offsetof(hkl_t37, m_targetShape) == 344 ? 1 : -1];
typedef char hkl_off37_m_targetShapeInfo[offsetof(hkl_t37, m_targetShapeInfo) == 352 ? 1 : -1];
typedef char hkl_off37_m_targetShapeTagCodec[offsetof(hkl_t37, m_targetShapeTagCodec) == 360 ? 1 : -1];
typedef char hkl_off37_m_targetShapeFilterData[offsetof(hkl_t37, m_targetShapeFilterData) == 368 ? 1 : -1];
typedef char hkl_off37_m_queryToTarget[offsetof(hkl_t37, m_queryToTarget) == 384 ? 1 : -1];
typedef char hkl_off37_m_targetToQuery[offsetof(hkl_t37, m_targetToQuery) == 448 ? 1 : -1];
typedef char hkl_off37_m_queryAndTargetSwapped[offsetof(hkl_t37, m_queryAndTargetSwapped) == 512 ? 1 : -1];
typedef char hkl_off37_m_collector[offsetof(hkl_t37, m_collector) == 520 ? 1 : -1];
typedef hknpCompressedMeshShapeInternals::BaseBinaryQuery hkl_t38;
typedef char hkl_size38[sizeof(hkl_t38) == 304 ? 1 : -1];
typedef char hkl_off38_m_bitsShiftA[offsetof(hkl_t38, m_bitsShiftA) == 288 ? 1 : -1];
typedef char hkl_off38_m_bitsShiftB[offsetof(hkl_t38, m_bitsShiftB) == 292 ? 1 : -1];
typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::BaseBinaryQuery hkl_t39;
typedef char hkl_size39[sizeof(hkl_t39) == 288 ? 1 : -1];
typedef char hkl_off39_m_decoders[offsetof(hkl_t39, m_decoders) == 0 ? 1 : -1];
typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::Decoder hkl_t40;
typedef char hkl_size40[sizeof(hkl_t40) == 144 ? 1 : -1];
typedef char hkl_off40_m_sharedParms[offsetof(hkl_t40, m_sharedParms) == 0 ? 1 : -1];
typedef char hkl_off40_m_packedParms[offsetof(hkl_t40, m_packedParms) == 32 ? 1 : -1];
typedef char hkl_off40_m_mesh[offsetof(hkl_t40, m_mesh) == 64 ? 1 : -1];
typedef char hkl_off40_m_section[offsetof(hkl_t40, m_section) == 72 ? 1 : -1];
typedef char hkl_off40_m_primitives[offsetof(hkl_t40, m_primitives) == 80 ? 1 : -1];
typedef char hkl_off40_m_packedVertices[offsetof(hkl_t40, m_packedVertices) == 88 ? 1 : -1];
typedef char hkl_off40_m_sharedVertices[offsetof(hkl_t40, m_sharedVertices) == 96 ? 1 : -1];
typedef char hkl_off40_m_sharedVerticesIndex[offsetof(hkl_t40, m_sharedVerticesIndex) == 104 ? 1 : -1];
typedef char hkl_off40_m_primitiveDataRuns[offsetof(hkl_t40, m_primitiveDataRuns) == 112 ? 1 : -1];
typedef char hkl_off40_m_firstSharedIndex[offsetof(hkl_t40, m_firstSharedIndex) == 120 ? 1 : -1];
typedef char hkl_off40_m_sectionIndex[offsetof(hkl_t40, m_sectionIndex) == 124 ? 1 : -1];
typedef char hkl_off40_m_nodeSectionIndex[offsetof(hkl_t40, m_nodeSectionIndex) == 128 ? 1 : -1];
typedef hkcdStaticMeshTreeBase::CodecParameters hkl_t41;
typedef char hkl_size41[sizeof(hkl_t41) == 32 ? 1 : -1];
typedef char hkl_off41_m_origin[offsetof(hkl_t41, m_origin) == 0 ? 1 : -1];
typedef char hkl_off41_m_scale[offsetof(hkl_t41, m_scale) == 16 ? 1 : -1];
typedef hknpCollisionQueryContext hkl_t42;
typedef char hkl_size42[sizeof(hkl_t42) == 40 ? 1 : -1];
typedef char hkl_off42_m_dispatcher[offsetof(hkl_t42, m_dispatcher) == 0 ? 1 : -1];
typedef char hkl_off42_m_shapeTagCodec[offsetof(hkl_t42, m_shapeTagCodec) == 8 ? 1 : -1];
typedef char hkl_off42_m_queryTriangle[offsetof(hkl_t42, m_queryTriangle) == 16 ? 1 : -1];
typedef char hkl_off42_m_targetTriangle[offsetof(hkl_t42, m_targetTriangle) == 24 ? 1 : -1];
typedef char hkl_off42_m_externallyAllocatedTriangles[offsetof(hkl_t42, m_externallyAllocatedTriangles) == 32 ? 1 : -1];
typedef hknpCollisionQueryDispatcherBase hkl_t43;
typedef char hkl_size43[sizeof(hkl_t43) == 2016 ? 1 : -1];
typedef char hkl_off43_m_baseTypeMap[offsetof(hkl_t43, m_baseTypeMap) == 0 ? 1 : -1];
typedef char hkl_off43_m_closestPointsDispatchTable[offsetof(hkl_t43, m_closestPointsDispatchTable) == 80 ? 1 : -1];
typedef char hkl_off43_m_shapeCastDispatchTable[offsetof(hkl_t43, m_shapeCastDispatchTable) == 1048 ? 1 : -1];
typedef hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpClosestPointsQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *)> hkl_t44;
typedef char hkl_size44[sizeof(hkl_t44) == 968 ? 1 : -1];
typedef char hkl_off44_m_dispatchTable[offsetof(hkl_t44, m_dispatchTable) == 0 ? 1 : -1];
typedef hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpShapeCastQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *,hknpCollisionQueryCollector *)> hkl_t45;
typedef char hkl_size45[sizeof(hkl_t45) == 968 ? 1 : -1];
typedef char hkl_off45_m_dispatchTable[offsetof(hkl_t45, m_dispatchTable) == 0 ? 1 : -1];
typedef hknpShapeTagCodec hkl_t46;
typedef char hkl_size46[sizeof(hkl_t46) == 24 ? 1 : -1];
typedef char hkl_off46_m_type[offsetof(hkl_t46, m_type) == 16 ? 1 : -1];
typedef hknpTriangleShape hkl_t47;
typedef char hkl_size47[sizeof(hkl_t47) == 80 ? 1 : -1];
typedef hknpConvexPolytopeShape hkl_t48;
typedef char hkl_size48[sizeof(hkl_t48) == 80 ? 1 : -1];
typedef char hkl_off48_m_planes[offsetof(hkl_t48, m_planes) == 64 ? 1 : -1];
typedef char hkl_off48_m_faces[offsetof(hkl_t48, m_faces) == 68 ? 1 : -1];
typedef char hkl_off48_m_indices[offsetof(hkl_t48, m_indices) == 72 ? 1 : -1];
typedef hknpConvexShape hkl_t49;
typedef char hkl_size49[sizeof(hkl_t49) == 64 ? 1 : -1];
typedef char hkl_off49_m_vertices[offsetof(hkl_t49, m_vertices) == 48 ? 1 : -1];
typedef hkcdVertex hkl_t50;
typedef char hkl_size50[sizeof(hkl_t50) == 16 ? 1 : -1];
typedef hkRelArray<hkcdVertex> hkl_t51;
typedef char hkl_size51[sizeof(hkl_t51) == 4 ? 1 : -1];
typedef char hkl_off51_m_size[offsetof(hkl_t51, m_size) == 0 ? 1 : -1];
typedef char hkl_off51_m_offset[offsetof(hkl_t51, m_offset) == 2 ? 1 : -1];
typedef hkRelArray<hkVector4f> hkl_t52;
typedef char hkl_size52[sizeof(hkl_t52) == 4 ? 1 : -1];
typedef char hkl_off52_m_size[offsetof(hkl_t52, m_size) == 0 ? 1 : -1];
typedef char hkl_off52_m_offset[offsetof(hkl_t52, m_offset) == 2 ? 1 : -1];
typedef hknpConvexPolytopeShape::Face hkl_t53;
typedef char hkl_size53[sizeof(hkl_t53) == 4 ? 1 : -1];
typedef char hkl_off53_m_firstIndex[offsetof(hkl_t53, m_firstIndex) == 0 ? 1 : -1];
typedef char hkl_off53_m_numIndices[offsetof(hkl_t53, m_numIndices) == 2 ? 1 : -1];
typedef char hkl_off53_m_minHalfAngle[offsetof(hkl_t53, m_minHalfAngle) == 3 ? 1 : -1];
typedef hkRelArray<hknpConvexPolytopeShape::Face> hkl_t54;
typedef char hkl_size54[sizeof(hkl_t54) == 4 ? 1 : -1];
typedef char hkl_off54_m_size[offsetof(hkl_t54, m_size) == 0 ? 1 : -1];
typedef char hkl_off54_m_offset[offsetof(hkl_t54, m_offset) == 2 ? 1 : -1];
typedef hkRelArray<unsigned char> hkl_t55;
typedef char hkl_size55[sizeof(hkl_t55) == 4 ? 1 : -1];
typedef char hkl_off55_m_size[offsetof(hkl_t55, m_size) == 0 ? 1 : -1];
typedef char hkl_off55_m_offset[offsetof(hkl_t55, m_offset) == 2 ? 1 : -1];
typedef hknpClosestPointsQuery hkl_t56;
typedef char hkl_size56[sizeof(hkl_t56) == 56 ? 1 : -1];
typedef char hkl_off56_m_shape[offsetof(hkl_t56, m_shape) == 32 ? 1 : -1];
typedef char hkl_off56_m_maxDistance[offsetof(hkl_t56, m_maxDistance) == 40 ? 1 : -1];
typedef char hkl_off56_m_body[offsetof(hkl_t56, m_body) == 48 ? 1 : -1];
typedef hknpCollisionQuery hkl_t57;
typedef char hkl_size57[sizeof(hkl_t57) == 32 ? 1 : -1];
typedef char hkl_off57_m_filter[offsetof(hkl_t57, m_filter) == 0 ? 1 : -1];
typedef char hkl_off57_m_filterData[offsetof(hkl_t57, m_filterData) == 8 ? 1 : -1];
typedef char hkl_off57_m_levelOfDetail[offsetof(hkl_t57, m_levelOfDetail) == 24 ? 1 : -1];
typedef hknpCollisionFilter hkl_t58;
typedef char hkl_size58[sizeof(hkl_t58) == 24 ? 1 : -1];
typedef char hkl_off58_m_type[offsetof(hkl_t58, m_type) == 16 ? 1 : -1];
typedef hknpQueryFilterData hkl_t59;
typedef char hkl_size59[sizeof(hkl_t59) == 16 ? 1 : -1];
typedef char hkl_off59_m_materialId[offsetof(hkl_t59, m_materialId) == 0 ? 1 : -1];
typedef char hkl_off59_m_collisionFilterInfo[offsetof(hkl_t59, m_collisionFilterInfo) == 4 ? 1 : -1];
typedef char hkl_off59_m_userData[offsetof(hkl_t59, m_userData) == 8 ? 1 : -1];
typedef hknpMaterialId hkl_t60;
typedef char hkl_size60[sizeof(hkl_t60) == 2 ? 1 : -1];
typedef hknpMaterialIdBaseDiscriminant hkl_t61;
typedef char hkl_size61[sizeof(hkl_t61) == 1 ? 1 : -1];
typedef hknpBody hkl_t62;
typedef char hkl_size62[sizeof(hkl_t62) == 144 ? 1 : -1];
typedef char hkl_off62_m_transform[offsetof(hkl_t62, m_transform) == 0 ? 1 : -1];
typedef char hkl_off62_m_flags[offsetof(hkl_t62, m_flags) == 64 ? 1 : -1];
typedef char hkl_off62_m_collisionFilterInfo[offsetof(hkl_t62, m_collisionFilterInfo) == 68 ? 1 : -1];
typedef char hkl_off62_m_shape[offsetof(hkl_t62, m_shape) == 72 ? 1 : -1];
typedef char hkl_off62_m_aabb[offsetof(hkl_t62, m_aabb) == 80 ? 1 : -1];
typedef char hkl_off62_m_id[offsetof(hkl_t62, m_id) == 96 ? 1 : -1];
typedef char hkl_off62_m_nextAttachedBodyId[offsetof(hkl_t62, m_nextAttachedBodyId) == 100 ? 1 : -1];
typedef char hkl_off62_m_motionId[offsetof(hkl_t62, m_motionId) == 104 ? 1 : -1];
typedef char hkl_off62_m_broadPhaseId[offsetof(hkl_t62, m_broadPhaseId) == 108 ? 1 : -1];
typedef char hkl_off62_m_materialId[offsetof(hkl_t62, m_materialId) == 112 ? 1 : -1];
typedef char hkl_off62_m_qualityId[offsetof(hkl_t62, m_qualityId) == 114 ? 1 : -1];
typedef char hkl_off62_m_timAngle[offsetof(hkl_t62, m_timAngle) == 115 ? 1 : -1];
typedef char hkl_off62_m_maxTimDistance[offsetof(hkl_t62, m_maxTimDistance) == 116 ? 1 : -1];
typedef char hkl_off62_m_maxContactDistance[offsetof(hkl_t62, m_maxContactDistance) == 118 ? 1 : -1];
typedef char hkl_off62_m_indexIntoActiveListOrDeactivatedIslandId[offsetof(hkl_t62, m_indexIntoActiveListOrDeactivatedIslandId) == 120 ? 1 : -1];
typedef char hkl_off62_m_radiusOfComCenteredBoundingSphere[offsetof(hkl_t62, m_radiusOfComCenteredBoundingSphere) == 124 ? 1 : -1];
typedef char hkl_off62_m_spuFlags[offsetof(hkl_t62, m_spuFlags) == 126 ? 1 : -1];
typedef char hkl_off62_m_shapeSizeDiv16[offsetof(hkl_t62, m_shapeSizeDiv16) == 127 ? 1 : -1];
typedef char hkl_off62_m_motionToBodyRotation[offsetof(hkl_t62, m_motionToBodyRotation) == 128 ? 1 : -1];
typedef char hkl_off62_m_userData[offsetof(hkl_t62, m_userData) == 136 ? 1 : -1];
typedef hknpCollisionFlags hkl_t63;
typedef char hkl_size63[sizeof(hkl_t63) == 4 ? 1 : -1];
typedef hkAabb16 hkl_t64;
typedef char hkl_size64[sizeof(hkl_t64) == 16 ? 1 : -1];
typedef char hkl_off64_m_min[offsetof(hkl_t64, m_min) == 0 ? 1 : -1];
typedef char hkl_off64_m_key[offsetof(hkl_t64, m_key) == 6 ? 1 : -1];
typedef char hkl_off64_m_max[offsetof(hkl_t64, m_max) == 8 ? 1 : -1];
typedef char hkl_off64_m_key1[offsetof(hkl_t64, m_key1) == 14 ? 1 : -1];
typedef hknpBodyId hkl_t65;
typedef char hkl_size65[sizeof(hkl_t65) == 4 ? 1 : -1];
typedef hknpMotionId hkl_t66;
typedef char hkl_size66[sizeof(hkl_t66) == 4 ? 1 : -1];
typedef hknpBodyQualityId hkl_t67;
typedef char hkl_size67[sizeof(hkl_t67) == 1 ? 1 : -1];
typedef hknpShapeQueryInfo hkl_t68;
typedef char hkl_size68[sizeof(hkl_t68) == 96 ? 1 : -1];
typedef char hkl_off68_m_body[offsetof(hkl_t68, m_body) == 0 ? 1 : -1];
typedef char hkl_off68_m_rootShape[offsetof(hkl_t68, m_rootShape) == 8 ? 1 : -1];
typedef char hkl_off68_m_parentShape[offsetof(hkl_t68, m_parentShape) == 16 ? 1 : -1];
typedef char hkl_off68_m_shapeKeyPath[offsetof(hkl_t68, m_shapeKeyPath) == 24 ? 1 : -1];
typedef char hkl_off68_m_shapeToWorld[offsetof(hkl_t68, m_shapeToWorld) == 32 ? 1 : -1];
typedef char hkl_off68_m_shapeKeyMask[offsetof(hkl_t68, m_shapeKeyMask) == 40 ? 1 : -1];
typedef char hkl_off68_m_shapeConvexRadius[offsetof(hkl_t68, m_shapeConvexRadius) == 48 ? 1 : -1];
typedef char hkl_off68_m_shapeIsScaled[offsetof(hkl_t68, m_shapeIsScaled) == 52 ? 1 : -1];
typedef char hkl_off68_m_shapeScaleMode[offsetof(hkl_t68, m_shapeScaleMode) == 56 ? 1 : -1];
typedef char hkl_off68_m_shapeScale[offsetof(hkl_t68, m_shapeScale) == 64 ? 1 : -1];
typedef char hkl_off68_m_shapeScaleOffset[offsetof(hkl_t68, m_shapeScaleOffset) == 80 ? 1 : -1];
typedef hknpShapeKeyPath hkl_t69;
typedef char hkl_size69[sizeof(hkl_t69) == 8 ? 1 : -1];
typedef char hkl_off69_m_key[offsetof(hkl_t69, m_key) == 0 ? 1 : -1];
typedef char hkl_off69_m_size[offsetof(hkl_t69, m_size) == 4 ? 1 : -1];
typedef hknpShapeKeyMask hkl_t70;
typedef char hkl_size70[sizeof(hkl_t70) == 8 ? 1 : -1];
typedef hknpCollisionQueryCollector hkl_t71;
typedef char hkl_size71[sizeof(hkl_t71) == 32 ? 1 : -1];
typedef char hkl_off71_m_hints[offsetof(hkl_t71, m_hints) == 8 ? 1 : -1];
typedef char hkl_off71_m_earlyOutThreshold[offsetof(hkl_t71, m_earlyOutThreshold) == 16 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext hkl_t72;
typedef char hkl_size72[sizeof(hkl_t72) == 64 ? 1 : -1];
typedef char hkl_off72_m_node[offsetof(hkl_t72, m_node) == 48 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot hkl_t73;
typedef char hkl_size73[sizeof(hkl_t73) == 48 ? 1 : -1];
typedef char hkl_off73_m_aabb[offsetof(hkl_t73, m_aabb) == 0 ? 1 : -1];
typedef char hkl_off73_m_index[offsetof(hkl_t73, m_index) == 32 ? 1 : -1];
unsigned int hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled::processNodes(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& a, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& b) const
{
	hkSimdFloat32 squaredDistance;
	squaredDistance.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
	squaredDistance = squaredDistance * squaredDistance;
	hkAabb aScaled;
	aScaled.m_min.setMul(a.m_aabb.m_min, m_queryShapeInfo->m_shapeScale);
	aScaled.m_max.setMul(a.m_aabb.m_max, m_queryShapeInfo->m_shapeScale);
	hkAabb bq;
	hkAabbUtil::calcAabb(m_targetToQuery, b.m_aabb, bq);
	hkVector4f ctr;
	bq.getCenter(ctr);
	hkVector4f halfExt;
	bq.getHalfExtents(halfExt);
	hkVector4f lo;
	lo.setSub(aScaled.m_min, halfExt);
	hkVector4f hi;
	hi.setAdd(aScaled.m_max, halfExt);
	hkVector4f cl;
	cl.setMax(lo, ctr);
	cl.setMin(hi, cl);
	hkVector4f d;
	d.setSub(ctr, cl);
	hkSimdFloat32 distSq = d.lengthSquared<3>();
	return distSq.isLessEqual(squaredDistance);
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToMeshQueryScaled_processNodes_hknpCompressedMeshShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415bae30
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToMeshQueryUnscaled_processNodes_hknpCompressedMeshShape {
extern "C" const __m128 g_vectorfConstants_2_m128_f32_0;
extern "C" const __m128 g_vectorfConstants_18_m128_f32_0;

struct Vec4x { __m128 q; };

struct AabbX {
    Vec4x m_min;
    Vec4x m_max;
};

struct TransformX {
    Vec4x m_rotation[3];
    Vec4x m_translation;
};

struct CollectorX {
    char pad00[0x10];
    Vec4x m_earlyOutThreshold;
};

struct QueryX {
    char pad00[0x1c0];
    TransformX m_targetToQuery;
    char pad200[8];
    CollectorX* m_collector;
};

struct SlotX {
    AabbX m_aabb;
    char pad20[0x10];
    const void* m_node;
};

extern "C" void hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(const TransformX* transform, const AabbX* aabb, AabbX* out);

// hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryUnscaled::processNodes<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext>  // src: PC_PDB_2019 0x1415bae30
unsigned int hknpCompressedMeshShapeInternals_GetClosestPointsToMeshQueryUnscaled_processNodes_hknpCompressedMeshShape(QueryX* self, const SlotX* a, const SlotX* b)
{
    __m128 threshold = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, self->m_collector->m_earlyOutThreshold.q);

    AabbX aabbOut;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(&self->m_targetToQuery, &b->m_aabb, &aabbOut);

    __m128 center = _mm_mul_ps(_mm_add_ps(aabbOut.m_min.q, aabbOut.m_max.q), g_vectorfConstants_18_m128_f32_0);
    __m128 extent = _mm_mul_ps(_mm_sub_ps(aabbOut.m_max.q, aabbOut.m_min.q), g_vectorfConstants_18_m128_f32_0);
    __m128 aMin = a->m_aabb.m_min.q;
    __m128 aMax = a->m_aabb.m_max.q;
    __m128 lower = _mm_max_ps(_mm_sub_ps(aMin, extent), center);
    __m128 upper = _mm_min_ps(_mm_add_ps(aMax, extent), lower);
    __m128 delta = _mm_sub_ps(center, upper);
    __m128 squared = _mm_mul_ps(delta, delta);
    __m128 sum = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(squared, squared, 0x55),
                                      _mm_shuffle_ps(squared, squared, 0x00)),
                            _mm_shuffle_ps(squared, squared, 0xAA));
    __m128 thresholdSquared = _mm_mul_ps(threshold, threshold);

    return _mm_ucomile_ss(sum, thresholdSquared);
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToMeshQueryUnscaled_processNodes_hknpCompressedMeshShape

// @f4 0x1415baee0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToMeshQueryScaled_processNodes_hknpCompressedMeshShape_2 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled::processNodes<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext> (0x1415baee0, 198 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ??$processNodes@UNodeContext@?$Tree@VDynamicStorage5@hkcdStaticTree@@@hkcdStaticTree@@@GetClosestPointsToMeshQueryScaled@hknpCompressedMeshShapeInternals@@QEBAIAEBUNodeContext@?$Tree@VDynamicStorage5@hkcdStaticTree@@@hkcdStaticTree@@0@Z
// signature:  public: unsigned int __cdecl hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled::processNodes<struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage5>::NodeContext>(struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage5>::NodeContext const &,struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage5>::NodeContext const &)const
// params:     hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext const & a, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext const & b
// locals:     squaredDistance  (names only: the PDB facts carry no local types)
// inlined:    isLessEqual, distanceSquared, operator*, setMax
//   inlined callee candidates (same object file, by name): hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled::distanceSquared, hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryUnscaled::distanceSquared
// callee:     0x1417c3bd0 hkAabbUtil::calcAabb
// lines:      16 statement groups from the dev PDB line table (1.10.155 rva 0x15baed0, relocations only)
//   +0x00..+0x03 hknpcompressedmeshshapeinternalsqueries.inl:802  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x04..+0x0f hknpcompressedmeshshapeinternalsqueries.inl:804  2 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x10..+0x13 hknpcompressedmeshshapeinternalsqueries.inl:806  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x14..+0x16 hknpcompressedmeshshapeinternalsqueries.inl:802  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x17..+0x33 hknpcompressedmeshshapeinternalsqueries.inl:806  6 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x34..+0x40 hknpcompressedmeshshapeinternalsqueries.inl:804  2 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x41..+0x74 hknpcompressedmeshshapeinternalsqueries.inl:806  11 ins  calls ?calcAabb@hkAabbUtil@@YAXAEBVhkTransformf@@AEBVhkAabb@@AEAV3  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x75..+0x78 hknpcompressedmeshshapeinternalsqueries.inl:805  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x79..+0x7e hknpcompressedmeshshapeinternalsqueries.inl:806  2 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x7f..+0x83 hknpcompressedmeshshapeinternalsqueries.inl:807  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x84..+0x90 hknpcompressedmeshshapeinternalsqueries.inl:806  3 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x91..+0x95 hknpcompressedmeshshapeinternalsqueries.inl:807  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0x96..+0xb7 hknpcompressedmeshshapeinternalsqueries.inl:806  10 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0xb8..+0xbd hknpcompressedmeshshapeinternalsqueries.inl:807  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0xbe..+0xc0 hknpcompressedmeshshapeinternalsqueries.inl:806  1 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   +0xc1..+0xc5 hknpcompressedmeshshapeinternalsqueries.inl:807  2 ins  INLINED from hknpcompressedmeshshapeinternalsqueries.inl
//   statement order: 802 804 806 802 806 804 806 805 806 807 806 807 806 807 806 807
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hknpCompressedMeshShape.obj  (module hknpCompressedMeshShape.obj, compiler 17.0.61219.0, build_diff relocations only, tier high)
// source:     Havok/Physics/Physics/Collide/Shape/Composite/Mesh/Compressed/hknpCompressedMeshShape.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_PHYSICS_BUILD HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_DISABLE_OLD_VECTOR4_INTERFACE _UNICODE UNICODE
// class hdr:  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:544
// types:      74 defined here, 4 forward-declared, 6 enums
// notes:      written generically to break a definition cycle: hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >, hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >, hkRelArray<hkcdVertex>, hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>, hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>, hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>, hknpSparseCompactMap<unsigned short>
// enums:      hknpBody::SpuFlagsEnum, hknpCollisionDispatchType::Enum, hknpCollisionFilter::Type, hknpCollisionQueryDispatcherBase::BaseType, hknpShape::FlagsEnum, hknpShapeTagCodec::Type (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<class T0> class hknpSparseCompactMap;
template<class T0, class T1, int V2, int V3> struct hkcdStaticMeshTreeCommonConfig;
namespace hkcdStaticTree {
    template<class T0> struct DynamicStorage;
}
namespace hkcdStaticTree {
    template<class T0> class Tree;
}
template<class T0, class T1> struct hkcdStaticMeshTree;
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBitFieldBase;
template<class T0> class hkRelArray;
struct hkAabb16;
class hkBitField;
class hkRefCountedProperties;
struct hkcdFourAabb;
struct hkcdSimdTree;
struct hkcdStaticMeshTreeBase;
namespace hkcdStaticTree {
    struct Codec3Axis;
}
namespace hkcdStaticTree {
    struct Codec3Axis4;
}
namespace hkcdStaticTree {
    struct Codec3Axis5;
}
namespace hkcdStaticTree {
    class DynamicStorage4;
}
namespace hkcdStaticTree {
    class DynamicStorage5;
}
class hkcdVertex;
class hknpBody;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpClosestPointsQuery;
struct hknpCollisionDispatchType;
class hknpCollisionFilter;
struct hknpCollisionFlags;
struct hknpCollisionQuery;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCompositeShape;
class hknpCompressedMeshShape;
struct hknpCompressedMeshShapeData;
struct hknpCompressedMeshShapeInternals;
struct hknpCompressedMeshShapeTree;
struct hknpCompressedMeshShapeTreeDataRun;
struct hknpCompressedMeshShapeTreeDataRunData;
class hknpConvexPolytopeShape;
class hknpConvexShape;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeCastQuery;
struct hknpShapeKeyMask;
struct hknpShapeKeyPath;
struct hknpShapeQueryInfo;
class hknpShapeTagCodec;
class hknpTriangleShape;
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:32  (size 0x3)
    struct Codec3Axis
    {
        unsigned char m_xyz[3];   // 0x0
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:178  (size 0x4)
    struct Codec3Axis4 : public hkcdStaticTree::Codec3Axis
    {
        unsigned char m_data;   // 0x3
    };
}
namespace hkcdStaticTree {
    // generic: one definition for 2 instance(s) here (hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>; hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4>)
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:26  (size 0x10)
    template<class T0> struct DynamicStorage
    {
        hkArray<T0,hkContainerHeapAllocator> m_nodes;   // 0x0
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:81  (size 0x10)
    class DynamicStorage4 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4>
    {
    public:
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:212  (size 0x5)
    struct Codec3Axis5 : public hkcdStaticTree::Codec3Axis
    {
        unsigned char m_hiData;   // 0x3
        unsigned char m_loData;   // 0x4
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:91  (size 0x10)
    class DynamicStorage5 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>
    {
    public:
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:39  (size 0x30)
    template<> class Tree<hkcdStaticTree::DynamicStorage4> : public hkcdStaticTree::DynamicStorage4
    {
    public:
        hkAabb m_domain;   // 0x10
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:39  (size 0x30)
    template<> class Tree<hkcdStaticTree::DynamicStorage5> : public hkcdStaticTree::DynamicStorage5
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
        struct NodeContext : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot
        {
            const hkcdStaticTree::Codec3Axis5* m_node;   // 0x30
        };
        hkAabb m_domain;   // 0x10
    };
}
// Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:31  (size 0x2)
struct hknpCompressedMeshShapeTreeDataRunData
{
    unsigned short m_data;   // 0x0
};
// Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:40  (size 0x70)
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct CodecParameters;
    struct Primitive;
    struct Section;
    // generic: one definition for 1 instance(s) here (hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>)
    // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:99  (size 0x4)
    template<class T0> struct PrimitiveDataRunBase
    {
        T0 m_value;   // 0x0
        unsigned char m_index;   // 0x2
        unsigned char m_count;   // 0x3
    };
    // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:122  (size 0x60)
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        struct DataRuns;
        struct Primitives;
        struct SharedVertices;
        // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:146  (size 0x4)
        struct SharedVertices
        {
            unsigned int m_data;   // 0x0
        };
        // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:149  (size 0x4)
        struct Primitives
        {
            unsigned int m_data;   // 0x0
        };
        // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:152  (size 0x4)
        struct DataRuns
        {
            unsigned int m_data;   // 0x0
        };
        float m_codecParms[6];   // 0x30
        unsigned int m_firstPackedVertex;   // 0x48
        hkcdStaticMeshTreeBase::Section::SharedVertices m_sharedVertices;   // 0x4c
        hkcdStaticMeshTreeBase::Section::Primitives m_primitives;   // 0x50
        hkcdStaticMeshTreeBase::Section::DataRuns m_dataRuns;   // 0x54
        unsigned char m_numPackedVertices;   // 0x58
        unsigned char m_numSharedIndices;   // 0x59
        unsigned short m_leafIndex;   // 0x5a
        unsigned char m_page;   // 0x5c
        unsigned char m_flags;   // 0x5d
        unsigned char m_layerData;   // 0x5e
        unsigned char m_unusedData;   // 0x5f
    };
    // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:181  (size 0x4)
    struct Primitive
    {
        unsigned char m_indices[4];   // 0x0
    };
    // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:86  (size 0x20)
    struct CodecParameters
    {
        hkVector4f m_origin;   // 0x0
        hkVector4f m_scale;   // 0x10
    };
    int m_numPrimitiveKeys;   // 0x30
    int m_bitsPerKey;   // 0x34
    unsigned int m_maxKeyValue;   // 0x38
    hkArray<hkcdStaticMeshTreeBase::Section,hkContainerHeapAllocator> m_sections;   // 0x40
    hkArray<hkcdStaticMeshTreeBase::Primitive,hkContainerHeapAllocator> m_primitives;   // 0x50
    hkArray<unsigned short,hkContainerHeapAllocator> m_sharedVerticesIndex;   // 0x60
};
// generic: one definition for 1 instance(s) here (hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>)
// Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:985  (size 0x1)
template<class T0, class T1, int V2, int V3> struct hkcdStaticMeshTreeCommonConfig
{
};
// Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:45  (size 0x4)
struct hknpCompressedMeshShapeTreeDataRun : public hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>
{
};
// generic: one definition for 1 instance(s) here (hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>)
// Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:551  (size 0xa0)
template<class T0, class T1> struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
    struct BaseBinaryQuery;
    struct Decoder;
    // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:589  (size 0x90)
    struct Decoder
    {
        hkcdStaticMeshTreeBase::CodecParameters m_sharedParms;   // 0x0
        hkcdStaticMeshTreeBase::CodecParameters m_packedParms;   // 0x20
        const hkcdStaticMeshTree* m_mesh;   // 0x40
        const hkcdStaticMeshTreeBase::Section* m_section;   // 0x48
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;   // 0x50
        const unsigned int* m_packedVertices;   // 0x58
        const unsigned __int64* m_sharedVertices;   // 0x60
        const unsigned short* m_sharedVerticesIndex;   // 0x68
        const T1* m_primitiveDataRuns;   // 0x70
        int m_firstSharedIndex;   // 0x78
        int m_sectionIndex;   // 0x7c
        int m_nodeSectionIndex;   // 0x80
    };
    // Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h:872  (size 0x120)
    struct BaseBinaryQuery
    {
        typename hkcdStaticMeshTree::Decoder m_decoders[2];   // 0x0
    };
    hkArray<unsigned int,hkContainerHeapAllocator> m_packedVertices;   // 0x70
    hkArray<unsigned __int64,hkContainerHeapAllocator> m_sharedVertices;   // 0x80
    hkArray<T1,hkContainerHeapAllocator> m_primitiveDataRuns;   // 0x90
};
// generic: one definition for 1 instance(s) here (hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >)
// havok/source/common/base/container/bitfield/hkbitfield.h:43  (size 0x18)
template<class T0> struct hkBitFieldStorage
{
    T0 m_words;   // 0x0
    int m_numBits;   // 0x10
};
// generic: one definition for 1 instance(s) here (hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >)
// havok/source/common/base/container/bitfield/hkbitfield.h:231  (size 0x18)
template<class T0> class hkBitFieldBase
{
public:
    T0 m_storage;   // 0x0
};
// havok/source/common/base/container/bitfield/hkbitfield.h:455  (size 0x18)
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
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
// generic: one definition for 1 instance(s) here (hknpSparseCompactMap<unsigned short>)
// havok/source/physics/physics/collide/shape/composite/hknpsparsecompactmap.h:32  (size 0x28)
template<class T0> class hknpSparseCompactMap
{
public:
    unsigned int m_secondaryKeyMask;   // 0x0
    unsigned int m_sencondaryKeyBits;   // 0x4
    hkArray<T0,hkContainerHeapAllocator> m_primaryKeyToIndex;   // 0x8
    hkArray<T0,hkContainerHeapAllocator> m_valueAndSecondaryKeys;   // 0x18
};
// havok/source/physics/physics/collide/shape/composite/hknpcompositeshape.h:20  (size 0x60)
class hknpCompositeShape : public hknpShape
{
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;   // 0x30
    unsigned int m_shapeTagCodecInfo;   // 0x58
};
// havok/source/physics/physics/collide/shape/composite/mesh/compressed/hknpcompressedmeshshape.h:31  (size 0xa0)
class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
    hknpCompressedMeshShapeData* m_data;   // 0x60
    hkBitField m_quadIsFlat;   // 0x68
    hkBitField m_triangleIsInterior;   // 0x80
    int m_numTriangles;   // 0x98
    int m_numConvexShapes;   // 0x9c
};
// Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:100  (size 0xa0)
struct hknpCompressedMeshShapeInternals : public hknpCompressedMeshShape
{
    struct BaseBinaryQuery;
    struct GetClosestPointsToMeshQueryBase;
    struct GetClosestPointsToMeshQueryScaled;
    // Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:490  (size 0x130)
    struct BaseBinaryQuery : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::BaseBinaryQuery
    {
        int m_bitsShiftA;   // 0x120
        int m_bitsShiftB;   // 0x124
    };
    // Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:510  (size 0x210)
    struct GetClosestPointsToMeshQueryBase : public hknpCompressedMeshShapeInternals::BaseBinaryQuery
    {
        hknpCollisionQueryContext* m_queryContext;   // 0x130
        const hknpClosestPointsQuery* m_query;   // 0x138
        const hknpCompressedMeshShape* m_queryShape;   // 0x140
        const hknpShapeQueryInfo* m_queryShapeInfo;   // 0x148
        const hknpShapeTagCodec* m_queryShapeTagCodec;   // 0x150
        const hknpCompressedMeshShape* m_targetShape;   // 0x158
        const hknpShapeQueryInfo* m_targetShapeInfo;   // 0x160
        const hknpShapeTagCodec* m_targetShapeTagCodec;   // 0x168
        const hknpQueryFilterData* m_targetShapeFilterData;   // 0x170
        hkTransformf m_queryToTarget;   // 0x180
        hkTransformf m_targetToQuery;   // 0x1c0
        bool m_queryAndTargetSwapped;   // 0x200
        hknpCollisionQueryCollector* m_collector;   // 0x208
    };
    // Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:544  (size 0x210)
    struct GetClosestPointsToMeshQueryScaled : public hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryBase
    {
        // the target is a member template instance: unsigned int processNodes<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext>(hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext const & a, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext const & b) const
        unsigned int processNodes(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& a, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& b) const;
    };
};
// havok/source/common/base/types/properties/hkrefcountedproperties.h:19  (size 0x10)
class hkRefCountedProperties
{
public:
    struct Entry;
    // havok/source/common/base/types/properties/hkrefcountedproperties.h:33  (size 0x10)
    struct Entry
    {
        hkRefPtr<hkReferencedObject> m_object;   // 0x0
        unsigned short m_key;   // 0x8
        unsigned short m_flags;   // 0xa
    };
    hkArray<hkRefCountedProperties::Entry,hkContainerHeapAllocator> m_entries;   // 0x0
};
// Havok/geometry/internal/types/hkcdfouraabb.h:17  (size 0x60)
struct hkcdFourAabb
{
    hkVector4f m_lx;   // 0x0
    hkVector4f m_hx;   // 0x10
    hkVector4f m_ly;   // 0x20
    hkVector4f m_hy;   // 0x30
    hkVector4f m_lz;   // 0x40
    hkVector4f m_hz;   // 0x50
};
// Havok/geometry/internal/datastructures/simdtree/hkcdsimdtree.h:30  (size 0x18)
struct hkcdSimdTree : public hkBaseObject
{
    struct Node;
    // Havok/geometry/internal/datastructures/simdtree/hkcdsimdtree.h:37  (size 0x70)
    struct Node : public hkcdFourAabb
    {
        unsigned int m_data[4];   // 0x60
    };
    hkArray<hkcdSimdTree::Node,hkContainerHeapAllocator> m_nodes;   // 0x8
};
// Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:69  (size 0xa0)
struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>
{
};
// Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h:83  (size 0xd0)
struct hknpCompressedMeshShapeData : public hkReferencedObject
{
    hknpCompressedMeshShapeTree m_meshTree;   // 0x10
    hkcdSimdTree m_simdTree;   // 0xb0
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
// havok/source/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h:21  (size 0x7e0)
class hknpCollisionQueryDispatcherBase
{
public:
    enum BaseType {};   // enumerators are not in the PDB facts
    // generic: one definition for 2 instance(s) here (hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpClosestPointsQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *)>; hknpCollisionQuery)
    // havok/source/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h:73  (size 0x3c8)
    template<class T0> struct DispatchTable
    {
        void* m_dispatchTable[11][11];   // 0x0; function pointer of unrecorded signature
    };
    hknpCollisionQueryDispatcherBase::BaseType m_baseTypeMap[20];   // 0x0
    hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpClosestPointsQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *)> m_closestPointsDispatchTable;   // 0x50
    hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpShapeCastQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *,hknpCollisionQueryCollector *)> m_shapeCastDispatchTable;   // 0x418
};
// havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h:24  (size 0x18)
class hknpShapeTagCodec : public hkReferencedObject
{
public:
    enum Type {};   // enumerators are not in the PDB facts
    hkEnum<hknpShapeTagCodec::Type,unsigned char> m_type;   // 0x10
};
// generic: one definition for 4 instance(s) here (hkRelArray<hkcdVertex>; hkRelArray<hkVector4f>; hkRelArray<hknpConvexPolytopeShape::Face>; hkRelArray<unsigned char>)
// havok/source/common/base/container/relarray/hkrelarray.h:13  (size 0x4)
template<class T0> class hkRelArray
{
public:
    unsigned short m_size;   // 0x0
    unsigned short m_offset;   // 0x2
};
// havok/source/geometry/internal/types/hkcdvertex.h:14  (size 0x10)
class hkcdVertex : public hkVector4f
{
public:
};
// havok/source/physics/physics/collide/shape/convex/hknpconvexshape.h:27  (size 0x40)
class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;   // 0x30
    unsigned char pad_0034[0xc];
};
// havok/source/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h:20  (size 0x50)
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face;
    // havok/source/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h:33  (size 0x4)
    struct Face
    {
        unsigned short m_firstIndex;   // 0x0
        unsigned char m_numIndices;   // 0x2
        unsigned char m_minHalfAngle;   // 0x3
    };
    hkRelArray<hkVector4f> m_planes;   // 0x40
    hkRelArray<hknpConvexPolytopeShape::Face> m_faces;   // 0x44
    hkRelArray<unsigned char> m_indices;   // 0x48
};
// havok/source/physics/physics/collide/shape/convex/triangle/hknptriangleshape.h:29  (size 0x50)
class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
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
// havok/source/physics/physics/collide/query/hknpcollisionquery.h:292  (size 0x38)
struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<hknpShape const *> m_shape;   // 0x20
    hkPadSpu<float> m_maxDistance;   // 0x28
    hkPadSpu<hknpBody const *> m_body;   // 0x30
};
// havok/source/physics/physics/collide/filter/hknpcollisionfilter.h:18  (size 0x18)
class hknpCollisionFilter : public hkReferencedObject
{
public:
    enum Type {};   // enumerators are not in the PDB facts
    hkEnum<hknpCollisionFilter::Type,unsigned char> m_type;   // 0x10
};
// havok/source/physics/physics/dynamics/material/hknpmaterialid.h:17  (size 0x1)
struct hknpMaterialIdBaseDiscriminant
{
};
// havok/source/common/base/types/geometry/aabb16/hkaabb16.h:19  (size 0x10)
struct hkAabb16
{
    unsigned short m_min[3];   // 0x0
    unsigned short m_key;   // 0x6
    unsigned short m_max[3];   // 0x8
    unsigned short m_key1;   // 0xe
};
// havok/source/physics/physics/dynamics/body/hknpbodyid.h:18  (size 0x4)
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
    hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/physics/dynamics/body/hknpbodyqualityid.h:18  (size 0x1)
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
    hknpBodyQualityId() {}
    explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
    hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/physics/collide/hknpcollisionflags.h:20  (size 0x4)
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
// havok/source/physics/physics/dynamics/motion/hknpmotionid.h:18  (size 0x4)
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
    hknpMotionId() {}
    explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
    hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/physics/dynamics/body/hknpbody.h:33  (size 0x90)
class hknpBody
{
public:
    enum SpuFlagsEnum {};   // enumerators are not in the PDB facts
    hkTransformf m_transform;   // 0x0
    hknpCollisionFlags m_flags;   // 0x40
    unsigned int m_collisionFilterInfo;   // 0x44
    const hknpShape* m_shape;   // 0x48
    hkAabb16 m_aabb;   // 0x50
    hknpBodyId m_id;   // 0x60
    hknpBodyId m_nextAttachedBodyId;   // 0x64
    hknpMotionId m_motionId;   // 0x68
    unsigned int m_broadPhaseId;   // 0x6c
    hknpMaterialId m_materialId;   // 0x70
    hknpBodyQualityId m_qualityId;   // 0x72
    unsigned char m_timAngle;   // 0x73
    unsigned short m_maxTimDistance;   // 0x74
    unsigned short m_maxContactDistance;   // 0x76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;   // 0x78
    hkHalf m_radiusOfComCenteredBoundingSphere;   // 0x7c
    hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;   // 0x7e
    unsigned char m_shapeSizeDiv16;   // 0x7f
    hkPackedUnitVector<4> m_motionToBodyRotation;   // 0x80
    unsigned __int64 m_userData;   // 0x88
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
// havok/source/physics/physics/collide/shape/hknpshapekeymask.h:16  (size 0x8)
struct hknpShapeKeyMask : public hkBaseObject
{
};
// havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h:17  (size 0x20)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    int m_hints;   // 0x8
    hkSimdFloat32 m_earlyOutThreshold;   // 0x10
};
namespace hkAabbUtil {
    void calcAabb(hkTransformf const & BvToWorld, hkAabb const & aabb, hkAabb & aabbOut);   // callee 0x1417c3bd0
}

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 528 ? 1 : -1];
typedef hknpCompressedMeshShapeInternals hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 160 ? 1 : -1];
typedef hknpCompressedMeshShape hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 160 ? 1 : -1];
typedef char hkl_off2_m_data[offsetof(hkl_t2, m_data) == 96 ? 1 : -1];
typedef char hkl_off2_m_quadIsFlat[offsetof(hkl_t2, m_quadIsFlat) == 104 ? 1 : -1];
typedef char hkl_off2_m_triangleIsInterior[offsetof(hkl_t2, m_triangleIsInterior) == 128 ? 1 : -1];
typedef char hkl_off2_m_numTriangles[offsetof(hkl_t2, m_numTriangles) == 152 ? 1 : -1];
typedef char hkl_off2_m_numConvexShapes[offsetof(hkl_t2, m_numConvexShapes) == 156 ? 1 : -1];
typedef hknpCompositeShape hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 96 ? 1 : -1];
typedef char hkl_off3_m_edgeWeldingMap[offsetof(hkl_t3, m_edgeWeldingMap) == 48 ? 1 : -1];
typedef char hkl_off3_m_shapeTagCodecInfo[offsetof(hkl_t3, m_shapeTagCodecInfo) == 88 ? 1 : -1];
typedef hknpShape hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 48 ? 1 : -1];
typedef char hkl_off4_m_flags[offsetof(hkl_t4, m_flags) == 16 ? 1 : -1];
typedef char hkl_off4_m_numShapeKeyBits[offsetof(hkl_t4, m_numShapeKeyBits) == 18 ? 1 : -1];
typedef char hkl_off4_m_dispatchType[offsetof(hkl_t4, m_dispatchType) == 19 ? 1 : -1];
typedef char hkl_off4_m_convexRadius[offsetof(hkl_t4, m_convexRadius) == 20 ? 1 : -1];
typedef char hkl_off4_m_userData[offsetof(hkl_t4, m_userData) == 24 ? 1 : -1];
typedef char hkl_off4_m_properties[offsetof(hkl_t4, m_properties) == 32 ? 1 : -1];
typedef hknpCollisionDispatchType hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 1 ? 1 : -1];
typedef hkRefCountedProperties hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 16 ? 1 : -1];
typedef char hkl_off6_m_entries[offsetof(hkl_t6, m_entries) == 0 ? 1 : -1];
typedef hkRefCountedProperties::Entry hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 16 ? 1 : -1];
typedef char hkl_off7_m_object[offsetof(hkl_t7, m_object) == 0 ? 1 : -1];
typedef char hkl_off7_m_key[offsetof(hkl_t7, m_key) == 8 ? 1 : -1];
typedef char hkl_off7_m_flags[offsetof(hkl_t7, m_flags) == 10 ? 1 : -1];
typedef hknpSparseCompactMap<unsigned short> hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 40 ? 1 : -1];
typedef char hkl_off8_m_secondaryKeyMask[offsetof(hkl_t8, m_secondaryKeyMask) == 0 ? 1 : -1];
typedef char hkl_off8_m_sencondaryKeyBits[offsetof(hkl_t8, m_sencondaryKeyBits) == 4 ? 1 : -1];
typedef char hkl_off8_m_primaryKeyToIndex[offsetof(hkl_t8, m_primaryKeyToIndex) == 8 ? 1 : -1];
typedef char hkl_off8_m_valueAndSecondaryKeys[offsetof(hkl_t8, m_valueAndSecondaryKeys) == 24 ? 1 : -1];
typedef hknpCompressedMeshShapeData hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 208 ? 1 : -1];
typedef char hkl_off9_m_meshTree[offsetof(hkl_t9, m_meshTree) == 16 ? 1 : -1];
typedef char hkl_off9_m_simdTree[offsetof(hkl_t9, m_simdTree) == 176 ? 1 : -1];
typedef hknpCompressedMeshShapeTree hkl_t10;
typedef char hkl_size10[sizeof(hkl_t10) == 160 ? 1 : -1];
typedef hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21> hkl_t11;
typedef char hkl_size11[sizeof(hkl_t11) == 1 ? 1 : -1];
typedef hknpCompressedMeshShapeTreeDataRun hkl_t12;
typedef char hkl_size12[sizeof(hkl_t12) == 4 ? 1 : -1];
typedef hknpCompressedMeshShapeTreeDataRunData hkl_t13;
typedef char hkl_size13[sizeof(hkl_t13) == 2 ? 1 : -1];
typedef char hkl_off13_m_data[offsetof(hkl_t13, m_data) == 0 ? 1 : -1];
typedef hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData> hkl_t14;
typedef char hkl_size14[sizeof(hkl_t14) == 4 ? 1 : -1];
typedef char hkl_off14_m_value[offsetof(hkl_t14, m_value) == 0 ? 1 : -1];
typedef char hkl_off14_m_index[offsetof(hkl_t14, m_index) == 2 ? 1 : -1];
typedef char hkl_off14_m_count[offsetof(hkl_t14, m_count) == 3 ? 1 : -1];
typedef hkcdStaticMeshTreeBase hkl_t15;
typedef char hkl_size15[sizeof(hkl_t15) == 112 ? 1 : -1];
typedef char hkl_off15_m_numPrimitiveKeys[offsetof(hkl_t15, m_numPrimitiveKeys) == 48 ? 1 : -1];
typedef char hkl_off15_m_bitsPerKey[offsetof(hkl_t15, m_bitsPerKey) == 52 ? 1 : -1];
typedef char hkl_off15_m_maxKeyValue[offsetof(hkl_t15, m_maxKeyValue) == 56 ? 1 : -1];
typedef char hkl_off15_m_sections[offsetof(hkl_t15, m_sections) == 64 ? 1 : -1];
typedef char hkl_off15_m_primitives[offsetof(hkl_t15, m_primitives) == 80 ? 1 : -1];
typedef char hkl_off15_m_sharedVerticesIndex[offsetof(hkl_t15, m_sharedVerticesIndex) == 96 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage5 hkl_t16;
typedef char hkl_size16[sizeof(hkl_t16) == 16 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis5 hkl_t17;
typedef char hkl_size17[sizeof(hkl_t17) == 5 ? 1 : -1];
typedef char hkl_off17_m_hiData[offsetof(hkl_t17, m_hiData) == 3 ? 1 : -1];
typedef char hkl_off17_m_loData[offsetof(hkl_t17, m_loData) == 4 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis hkl_t18;
typedef char hkl_size18[sizeof(hkl_t18) == 3 ? 1 : -1];
typedef char hkl_off18_m_xyz[offsetof(hkl_t18, m_xyz) == 0 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5> hkl_t19;
typedef char hkl_size19[sizeof(hkl_t19) == 16 ? 1 : -1];
typedef char hkl_off19_m_nodes[offsetof(hkl_t19, m_nodes) == 0 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> hkl_t20;
typedef char hkl_size20[sizeof(hkl_t20) == 48 ? 1 : -1];
typedef char hkl_off20_m_domain[offsetof(hkl_t20, m_domain) == 16 ? 1 : -1];
typedef hkcdStaticMeshTreeBase::Section hkl_t21;
typedef char hkl_size21[sizeof(hkl_t21) == 96 ? 1 : -1];
typedef char hkl_off21_m_codecParms[offsetof(hkl_t21, m_codecParms) == 48 ? 1 : -1];
typedef char hkl_off21_m_firstPackedVertex[offsetof(hkl_t21, m_firstPackedVertex) == 72 ? 1 : -1];
typedef char hkl_off21_m_sharedVertices[offsetof(hkl_t21, m_sharedVertices) == 76 ? 1 : -1];
typedef char hkl_off21_m_primitives[offsetof(hkl_t21, m_primitives) == 80 ? 1 : -1];
typedef char hkl_off21_m_dataRuns[offsetof(hkl_t21, m_dataRuns) == 84 ? 1 : -1];
typedef char hkl_off21_m_numPackedVertices[offsetof(hkl_t21, m_numPackedVertices) == 88 ? 1 : -1];
typedef char hkl_off21_m_numSharedIndices[offsetof(hkl_t21, m_numSharedIndices) == 89 ? 1 : -1];
typedef char hkl_off21_m_leafIndex[offsetof(hkl_t21, m_leafIndex) == 90 ? 1 : -1];
typedef char hkl_off21_m_page[offsetof(hkl_t21, m_page) == 92 ? 1 : -1];
typedef char hkl_off21_m_flags[offsetof(hkl_t21, m_flags) == 93 ? 1 : -1];
typedef char hkl_off21_m_layerData[offsetof(hkl_t21, m_layerData) == 94 ? 1 : -1];
typedef char hkl_off21_m_unusedData[offsetof(hkl_t21, m_unusedData) == 95 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage4 hkl_t22;
typedef char hkl_size22[sizeof(hkl_t22) == 16 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis4 hkl_t23;
typedef char hkl_size23[sizeof(hkl_t23) == 4 ? 1 : -1];
typedef char hkl_off23_m_data[offsetof(hkl_t23, m_data) == 3 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4> hkl_t24;
typedef char hkl_size24[sizeof(hkl_t24) == 16 ? 1 : -1];
typedef char hkl_off24_m_nodes[offsetof(hkl_t24, m_nodes) == 0 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> hkl_t25;
typedef char hkl_size25[sizeof(hkl_t25) == 48 ? 1 : -1];
typedef char hkl_off25_m_domain[offsetof(hkl_t25, m_domain) == 16 ? 1 : -1];
typedef hkcdStaticMeshTreeBase::Section::SharedVertices hkl_t26;
typedef char hkl_size26[sizeof(hkl_t26) == 4 ? 1 : -1];
typedef char hkl_off26_m_data[offsetof(hkl_t26, m_data) == 0 ? 1 : -1];
typedef hkcdStaticMeshTreeBase::Section::Primitives hkl_t27;
typedef char hkl_size27[sizeof(hkl_t27) == 4 ? 1 : -1];
typedef char hkl_off27_m_data[offsetof(hkl_t27, m_data) == 0 ? 1 : -1];
typedef hkcdStaticMeshTreeBase::Section::DataRuns hkl_t28;
typedef char hkl_size28[sizeof(hkl_t28) == 4 ? 1 : -1];
typedef char hkl_off28_m_data[offsetof(hkl_t28, m_data) == 0 ? 1 : -1];
typedef hkcdStaticMeshTreeBase::Primitive hkl_t29;
typedef char hkl_size29[sizeof(hkl_t29) == 4 ? 1 : -1];
typedef char hkl_off29_m_indices[offsetof(hkl_t29, m_indices) == 0 ? 1 : -1];
typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun> hkl_t30;
typedef char hkl_size30[sizeof(hkl_t30) == 160 ? 1 : -1];
typedef char hkl_off30_m_packedVertices[offsetof(hkl_t30, m_packedVertices) == 112 ? 1 : -1];
typedef char hkl_off30_m_sharedVertices[offsetof(hkl_t30, m_sharedVertices) == 128 ? 1 : -1];
typedef char hkl_off30_m_primitiveDataRuns[offsetof(hkl_t30, m_primitiveDataRuns) == 144 ? 1 : -1];
typedef hkcdSimdTree hkl_t31;
typedef char hkl_size31[sizeof(hkl_t31) == 24 ? 1 : -1];
typedef char hkl_off31_m_nodes[offsetof(hkl_t31, m_nodes) == 8 ? 1 : -1];
typedef hkcdSimdTree::Node hkl_t32;
typedef char hkl_size32[sizeof(hkl_t32) == 112 ? 1 : -1];
typedef char hkl_off32_m_data[offsetof(hkl_t32, m_data) == 96 ? 1 : -1];
typedef hkcdFourAabb hkl_t33;
typedef char hkl_size33[sizeof(hkl_t33) == 96 ? 1 : -1];
typedef char hkl_off33_m_lx[offsetof(hkl_t33, m_lx) == 0 ? 1 : -1];
typedef char hkl_off33_m_hx[offsetof(hkl_t33, m_hx) == 16 ? 1 : -1];
typedef char hkl_off33_m_ly[offsetof(hkl_t33, m_ly) == 32 ? 1 : -1];
typedef char hkl_off33_m_hy[offsetof(hkl_t33, m_hy) == 48 ? 1 : -1];
typedef char hkl_off33_m_lz[offsetof(hkl_t33, m_lz) == 64 ? 1 : -1];
typedef char hkl_off33_m_hz[offsetof(hkl_t33, m_hz) == 80 ? 1 : -1];
typedef hkBitField hkl_t34;
typedef char hkl_size34[sizeof(hkl_t34) == 24 ? 1 : -1];
typedef hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > hkl_t35;
typedef char hkl_size35[sizeof(hkl_t35) == 24 ? 1 : -1];
typedef char hkl_off35_m_words[offsetof(hkl_t35, m_words) == 0 ? 1 : -1];
typedef char hkl_off35_m_numBits[offsetof(hkl_t35, m_numBits) == 16 ? 1 : -1];
typedef hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > > hkl_t36;
typedef char hkl_size36[sizeof(hkl_t36) == 24 ? 1 : -1];
typedef char hkl_off36_m_storage[offsetof(hkl_t36, m_storage) == 0 ? 1 : -1];
typedef hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryBase hkl_t37;
typedef char hkl_size37[sizeof(hkl_t37) == 528 ? 1 : -1];
typedef char hkl_off37_m_queryContext[offsetof(hkl_t37, m_queryContext) == 304 ? 1 : -1];
typedef char hkl_off37_m_query[offsetof(hkl_t37, m_query) == 312 ? 1 : -1];
typedef char hkl_off37_m_queryShape[offsetof(hkl_t37, m_queryShape) == 320 ? 1 : -1];
typedef char hkl_off37_m_queryShapeInfo[offsetof(hkl_t37, m_queryShapeInfo) == 328 ? 1 : -1];
typedef char hkl_off37_m_queryShapeTagCodec[offsetof(hkl_t37, m_queryShapeTagCodec) == 336 ? 1 : -1];
typedef char hkl_off37_m_targetShape[offsetof(hkl_t37, m_targetShape) == 344 ? 1 : -1];
typedef char hkl_off37_m_targetShapeInfo[offsetof(hkl_t37, m_targetShapeInfo) == 352 ? 1 : -1];
typedef char hkl_off37_m_targetShapeTagCodec[offsetof(hkl_t37, m_targetShapeTagCodec) == 360 ? 1 : -1];
typedef char hkl_off37_m_targetShapeFilterData[offsetof(hkl_t37, m_targetShapeFilterData) == 368 ? 1 : -1];
typedef char hkl_off37_m_queryToTarget[offsetof(hkl_t37, m_queryToTarget) == 384 ? 1 : -1];
typedef char hkl_off37_m_targetToQuery[offsetof(hkl_t37, m_targetToQuery) == 448 ? 1 : -1];
typedef char hkl_off37_m_queryAndTargetSwapped[offsetof(hkl_t37, m_queryAndTargetSwapped) == 512 ? 1 : -1];
typedef char hkl_off37_m_collector[offsetof(hkl_t37, m_collector) == 520 ? 1 : -1];
typedef hknpCompressedMeshShapeInternals::BaseBinaryQuery hkl_t38;
typedef char hkl_size38[sizeof(hkl_t38) == 304 ? 1 : -1];
typedef char hkl_off38_m_bitsShiftA[offsetof(hkl_t38, m_bitsShiftA) == 288 ? 1 : -1];
typedef char hkl_off38_m_bitsShiftB[offsetof(hkl_t38, m_bitsShiftB) == 292 ? 1 : -1];
typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::BaseBinaryQuery hkl_t39;
typedef char hkl_size39[sizeof(hkl_t39) == 288 ? 1 : -1];
typedef char hkl_off39_m_decoders[offsetof(hkl_t39, m_decoders) == 0 ? 1 : -1];
typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::Decoder hkl_t40;
typedef char hkl_size40[sizeof(hkl_t40) == 144 ? 1 : -1];
typedef char hkl_off40_m_sharedParms[offsetof(hkl_t40, m_sharedParms) == 0 ? 1 : -1];
typedef char hkl_off40_m_packedParms[offsetof(hkl_t40, m_packedParms) == 32 ? 1 : -1];
typedef char hkl_off40_m_mesh[offsetof(hkl_t40, m_mesh) == 64 ? 1 : -1];
typedef char hkl_off40_m_section[offsetof(hkl_t40, m_section) == 72 ? 1 : -1];
typedef char hkl_off40_m_primitives[offsetof(hkl_t40, m_primitives) == 80 ? 1 : -1];
typedef char hkl_off40_m_packedVertices[offsetof(hkl_t40, m_packedVertices) == 88 ? 1 : -1];
typedef char hkl_off40_m_sharedVertices[offsetof(hkl_t40, m_sharedVertices) == 96 ? 1 : -1];
typedef char hkl_off40_m_sharedVerticesIndex[offsetof(hkl_t40, m_sharedVerticesIndex) == 104 ? 1 : -1];
typedef char hkl_off40_m_primitiveDataRuns[offsetof(hkl_t40, m_primitiveDataRuns) == 112 ? 1 : -1];
typedef char hkl_off40_m_firstSharedIndex[offsetof(hkl_t40, m_firstSharedIndex) == 120 ? 1 : -1];
typedef char hkl_off40_m_sectionIndex[offsetof(hkl_t40, m_sectionIndex) == 124 ? 1 : -1];
typedef char hkl_off40_m_nodeSectionIndex[offsetof(hkl_t40, m_nodeSectionIndex) == 128 ? 1 : -1];
typedef hkcdStaticMeshTreeBase::CodecParameters hkl_t41;
typedef char hkl_size41[sizeof(hkl_t41) == 32 ? 1 : -1];
typedef char hkl_off41_m_origin[offsetof(hkl_t41, m_origin) == 0 ? 1 : -1];
typedef char hkl_off41_m_scale[offsetof(hkl_t41, m_scale) == 16 ? 1 : -1];
typedef hknpCollisionQueryContext hkl_t42;
typedef char hkl_size42[sizeof(hkl_t42) == 40 ? 1 : -1];
typedef char hkl_off42_m_dispatcher[offsetof(hkl_t42, m_dispatcher) == 0 ? 1 : -1];
typedef char hkl_off42_m_shapeTagCodec[offsetof(hkl_t42, m_shapeTagCodec) == 8 ? 1 : -1];
typedef char hkl_off42_m_queryTriangle[offsetof(hkl_t42, m_queryTriangle) == 16 ? 1 : -1];
typedef char hkl_off42_m_targetTriangle[offsetof(hkl_t42, m_targetTriangle) == 24 ? 1 : -1];
typedef char hkl_off42_m_externallyAllocatedTriangles[offsetof(hkl_t42, m_externallyAllocatedTriangles) == 32 ? 1 : -1];
typedef hknpCollisionQueryDispatcherBase hkl_t43;
typedef char hkl_size43[sizeof(hkl_t43) == 2016 ? 1 : -1];
typedef char hkl_off43_m_baseTypeMap[offsetof(hkl_t43, m_baseTypeMap) == 0 ? 1 : -1];
typedef char hkl_off43_m_closestPointsDispatchTable[offsetof(hkl_t43, m_closestPointsDispatchTable) == 80 ? 1 : -1];
typedef char hkl_off43_m_shapeCastDispatchTable[offsetof(hkl_t43, m_shapeCastDispatchTable) == 1048 ? 1 : -1];
typedef hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpClosestPointsQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *)> hkl_t44;
typedef char hkl_size44[sizeof(hkl_t44) == 968 ? 1 : -1];
typedef char hkl_off44_m_dispatchTable[offsetof(hkl_t44, m_dispatchTable) == 0 ? 1 : -1];
typedef hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpShapeCastQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *,hknpCollisionQueryCollector *)> hkl_t45;
typedef char hkl_size45[sizeof(hkl_t45) == 968 ? 1 : -1];
typedef char hkl_off45_m_dispatchTable[offsetof(hkl_t45, m_dispatchTable) == 0 ? 1 : -1];
typedef hknpShapeTagCodec hkl_t46;
typedef char hkl_size46[sizeof(hkl_t46) == 24 ? 1 : -1];
typedef char hkl_off46_m_type[offsetof(hkl_t46, m_type) == 16 ? 1 : -1];
typedef hknpTriangleShape hkl_t47;
typedef char hkl_size47[sizeof(hkl_t47) == 80 ? 1 : -1];
typedef hknpConvexPolytopeShape hkl_t48;
typedef char hkl_size48[sizeof(hkl_t48) == 80 ? 1 : -1];
typedef char hkl_off48_m_planes[offsetof(hkl_t48, m_planes) == 64 ? 1 : -1];
typedef char hkl_off48_m_faces[offsetof(hkl_t48, m_faces) == 68 ? 1 : -1];
typedef char hkl_off48_m_indices[offsetof(hkl_t48, m_indices) == 72 ? 1 : -1];
typedef hknpConvexShape hkl_t49;
typedef char hkl_size49[sizeof(hkl_t49) == 64 ? 1 : -1];
typedef char hkl_off49_m_vertices[offsetof(hkl_t49, m_vertices) == 48 ? 1 : -1];
typedef hkcdVertex hkl_t50;
typedef char hkl_size50[sizeof(hkl_t50) == 16 ? 1 : -1];
typedef hkRelArray<hkcdVertex> hkl_t51;
typedef char hkl_size51[sizeof(hkl_t51) == 4 ? 1 : -1];
typedef char hkl_off51_m_size[offsetof(hkl_t51, m_size) == 0 ? 1 : -1];
typedef char hkl_off51_m_offset[offsetof(hkl_t51, m_offset) == 2 ? 1 : -1];
typedef hkRelArray<hkVector4f> hkl_t52;
typedef char hkl_size52[sizeof(hkl_t52) == 4 ? 1 : -1];
typedef char hkl_off52_m_size[offsetof(hkl_t52, m_size) == 0 ? 1 : -1];
typedef char hkl_off52_m_offset[offsetof(hkl_t52, m_offset) == 2 ? 1 : -1];
typedef hknpConvexPolytopeShape::Face hkl_t53;
typedef char hkl_size53[sizeof(hkl_t53) == 4 ? 1 : -1];
typedef char hkl_off53_m_firstIndex[offsetof(hkl_t53, m_firstIndex) == 0 ? 1 : -1];
typedef char hkl_off53_m_numIndices[offsetof(hkl_t53, m_numIndices) == 2 ? 1 : -1];
typedef char hkl_off53_m_minHalfAngle[offsetof(hkl_t53, m_minHalfAngle) == 3 ? 1 : -1];
typedef hkRelArray<hknpConvexPolytopeShape::Face> hkl_t54;
typedef char hkl_size54[sizeof(hkl_t54) == 4 ? 1 : -1];
typedef char hkl_off54_m_size[offsetof(hkl_t54, m_size) == 0 ? 1 : -1];
typedef char hkl_off54_m_offset[offsetof(hkl_t54, m_offset) == 2 ? 1 : -1];
typedef hkRelArray<unsigned char> hkl_t55;
typedef char hkl_size55[sizeof(hkl_t55) == 4 ? 1 : -1];
typedef char hkl_off55_m_size[offsetof(hkl_t55, m_size) == 0 ? 1 : -1];
typedef char hkl_off55_m_offset[offsetof(hkl_t55, m_offset) == 2 ? 1 : -1];
typedef hknpClosestPointsQuery hkl_t56;
typedef char hkl_size56[sizeof(hkl_t56) == 56 ? 1 : -1];
typedef char hkl_off56_m_shape[offsetof(hkl_t56, m_shape) == 32 ? 1 : -1];
typedef char hkl_off56_m_maxDistance[offsetof(hkl_t56, m_maxDistance) == 40 ? 1 : -1];
typedef char hkl_off56_m_body[offsetof(hkl_t56, m_body) == 48 ? 1 : -1];
typedef hknpCollisionQuery hkl_t57;
typedef char hkl_size57[sizeof(hkl_t57) == 32 ? 1 : -1];
typedef char hkl_off57_m_filter[offsetof(hkl_t57, m_filter) == 0 ? 1 : -1];
typedef char hkl_off57_m_filterData[offsetof(hkl_t57, m_filterData) == 8 ? 1 : -1];
typedef char hkl_off57_m_levelOfDetail[offsetof(hkl_t57, m_levelOfDetail) == 24 ? 1 : -1];
typedef hknpCollisionFilter hkl_t58;
typedef char hkl_size58[sizeof(hkl_t58) == 24 ? 1 : -1];
typedef char hkl_off58_m_type[offsetof(hkl_t58, m_type) == 16 ? 1 : -1];
typedef hknpQueryFilterData hkl_t59;
typedef char hkl_size59[sizeof(hkl_t59) == 16 ? 1 : -1];
typedef char hkl_off59_m_materialId[offsetof(hkl_t59, m_materialId) == 0 ? 1 : -1];
typedef char hkl_off59_m_collisionFilterInfo[offsetof(hkl_t59, m_collisionFilterInfo) == 4 ? 1 : -1];
typedef char hkl_off59_m_userData[offsetof(hkl_t59, m_userData) == 8 ? 1 : -1];
typedef hknpMaterialId hkl_t60;
typedef char hkl_size60[sizeof(hkl_t60) == 2 ? 1 : -1];
typedef hknpMaterialIdBaseDiscriminant hkl_t61;
typedef char hkl_size61[sizeof(hkl_t61) == 1 ? 1 : -1];
typedef hknpBody hkl_t62;
typedef char hkl_size62[sizeof(hkl_t62) == 144 ? 1 : -1];
typedef char hkl_off62_m_transform[offsetof(hkl_t62, m_transform) == 0 ? 1 : -1];
typedef char hkl_off62_m_flags[offsetof(hkl_t62, m_flags) == 64 ? 1 : -1];
typedef char hkl_off62_m_collisionFilterInfo[offsetof(hkl_t62, m_collisionFilterInfo) == 68 ? 1 : -1];
typedef char hkl_off62_m_shape[offsetof(hkl_t62, m_shape) == 72 ? 1 : -1];
typedef char hkl_off62_m_aabb[offsetof(hkl_t62, m_aabb) == 80 ? 1 : -1];
typedef char hkl_off62_m_id[offsetof(hkl_t62, m_id) == 96 ? 1 : -1];
typedef char hkl_off62_m_nextAttachedBodyId[offsetof(hkl_t62, m_nextAttachedBodyId) == 100 ? 1 : -1];
typedef char hkl_off62_m_motionId[offsetof(hkl_t62, m_motionId) == 104 ? 1 : -1];
typedef char hkl_off62_m_broadPhaseId[offsetof(hkl_t62, m_broadPhaseId) == 108 ? 1 : -1];
typedef char hkl_off62_m_materialId[offsetof(hkl_t62, m_materialId) == 112 ? 1 : -1];
typedef char hkl_off62_m_qualityId[offsetof(hkl_t62, m_qualityId) == 114 ? 1 : -1];
typedef char hkl_off62_m_timAngle[offsetof(hkl_t62, m_timAngle) == 115 ? 1 : -1];
typedef char hkl_off62_m_maxTimDistance[offsetof(hkl_t62, m_maxTimDistance) == 116 ? 1 : -1];
typedef char hkl_off62_m_maxContactDistance[offsetof(hkl_t62, m_maxContactDistance) == 118 ? 1 : -1];
typedef char hkl_off62_m_indexIntoActiveListOrDeactivatedIslandId[offsetof(hkl_t62, m_indexIntoActiveListOrDeactivatedIslandId) == 120 ? 1 : -1];
typedef char hkl_off62_m_radiusOfComCenteredBoundingSphere[offsetof(hkl_t62, m_radiusOfComCenteredBoundingSphere) == 124 ? 1 : -1];
typedef char hkl_off62_m_spuFlags[offsetof(hkl_t62, m_spuFlags) == 126 ? 1 : -1];
typedef char hkl_off62_m_shapeSizeDiv16[offsetof(hkl_t62, m_shapeSizeDiv16) == 127 ? 1 : -1];
typedef char hkl_off62_m_motionToBodyRotation[offsetof(hkl_t62, m_motionToBodyRotation) == 128 ? 1 : -1];
typedef char hkl_off62_m_userData[offsetof(hkl_t62, m_userData) == 136 ? 1 : -1];
typedef hknpCollisionFlags hkl_t63;
typedef char hkl_size63[sizeof(hkl_t63) == 4 ? 1 : -1];
typedef hkAabb16 hkl_t64;
typedef char hkl_size64[sizeof(hkl_t64) == 16 ? 1 : -1];
typedef char hkl_off64_m_min[offsetof(hkl_t64, m_min) == 0 ? 1 : -1];
typedef char hkl_off64_m_key[offsetof(hkl_t64, m_key) == 6 ? 1 : -1];
typedef char hkl_off64_m_max[offsetof(hkl_t64, m_max) == 8 ? 1 : -1];
typedef char hkl_off64_m_key1[offsetof(hkl_t64, m_key1) == 14 ? 1 : -1];
typedef hknpBodyId hkl_t65;
typedef char hkl_size65[sizeof(hkl_t65) == 4 ? 1 : -1];
typedef hknpMotionId hkl_t66;
typedef char hkl_size66[sizeof(hkl_t66) == 4 ? 1 : -1];
typedef hknpBodyQualityId hkl_t67;
typedef char hkl_size67[sizeof(hkl_t67) == 1 ? 1 : -1];
typedef hknpShapeQueryInfo hkl_t68;
typedef char hkl_size68[sizeof(hkl_t68) == 96 ? 1 : -1];
typedef char hkl_off68_m_body[offsetof(hkl_t68, m_body) == 0 ? 1 : -1];
typedef char hkl_off68_m_rootShape[offsetof(hkl_t68, m_rootShape) == 8 ? 1 : -1];
typedef char hkl_off68_m_parentShape[offsetof(hkl_t68, m_parentShape) == 16 ? 1 : -1];
typedef char hkl_off68_m_shapeKeyPath[offsetof(hkl_t68, m_shapeKeyPath) == 24 ? 1 : -1];
typedef char hkl_off68_m_shapeToWorld[offsetof(hkl_t68, m_shapeToWorld) == 32 ? 1 : -1];
typedef char hkl_off68_m_shapeKeyMask[offsetof(hkl_t68, m_shapeKeyMask) == 40 ? 1 : -1];
typedef char hkl_off68_m_shapeConvexRadius[offsetof(hkl_t68, m_shapeConvexRadius) == 48 ? 1 : -1];
typedef char hkl_off68_m_shapeIsScaled[offsetof(hkl_t68, m_shapeIsScaled) == 52 ? 1 : -1];
typedef char hkl_off68_m_shapeScaleMode[offsetof(hkl_t68, m_shapeScaleMode) == 56 ? 1 : -1];
typedef char hkl_off68_m_shapeScale[offsetof(hkl_t68, m_shapeScale) == 64 ? 1 : -1];
typedef char hkl_off68_m_shapeScaleOffset[offsetof(hkl_t68, m_shapeScaleOffset) == 80 ? 1 : -1];
typedef hknpShapeKeyPath hkl_t69;
typedef char hkl_size69[sizeof(hkl_t69) == 8 ? 1 : -1];
typedef char hkl_off69_m_key[offsetof(hkl_t69, m_key) == 0 ? 1 : -1];
typedef char hkl_off69_m_size[offsetof(hkl_t69, m_size) == 4 ? 1 : -1];
typedef hknpShapeKeyMask hkl_t70;
typedef char hkl_size70[sizeof(hkl_t70) == 8 ? 1 : -1];
typedef hknpCollisionQueryCollector hkl_t71;
typedef char hkl_size71[sizeof(hkl_t71) == 32 ? 1 : -1];
typedef char hkl_off71_m_hints[offsetof(hkl_t71, m_hints) == 8 ? 1 : -1];
typedef char hkl_off71_m_earlyOutThreshold[offsetof(hkl_t71, m_earlyOutThreshold) == 16 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext hkl_t72;
typedef char hkl_size72[sizeof(hkl_t72) == 64 ? 1 : -1];
typedef char hkl_off72_m_node[offsetof(hkl_t72, m_node) == 48 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot hkl_t73;
typedef char hkl_size73[sizeof(hkl_t73) == 48 ? 1 : -1];
typedef char hkl_off73_m_aabb[offsetof(hkl_t73, m_aabb) == 0 ? 1 : -1];
typedef char hkl_off73_m_index[offsetof(hkl_t73, m_index) == 32 ? 1 : -1];
unsigned int hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled::processNodes(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& a, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& b) const
{
	hkSimdFloat32 squaredDistance;
	squaredDistance.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
	squaredDistance = squaredDistance * squaredDistance;
	hkAabb aScaled;
	aScaled.m_min.setMul(a.m_aabb.m_min, m_queryShapeInfo->m_shapeScale);
	aScaled.m_max.setMul(a.m_aabb.m_max, m_queryShapeInfo->m_shapeScale);
	hkAabb bq;
	hkAabbUtil::calcAabb(m_targetToQuery, b.m_aabb, bq);
	hkVector4f ctr;
	bq.getCenter(ctr);
	hkVector4f halfExt;
	bq.getHalfExtents(halfExt);
	hkVector4f lo;
	lo.setSub(aScaled.m_min, halfExt);
	hkVector4f hi;
	hi.setAdd(aScaled.m_max, halfExt);
	hkVector4f cl;
	cl.setMax(lo, ctr);
	cl.setMin(hi, cl);
	hkVector4f d;
	d.setSub(ctr, cl);
	hkSimdFloat32 distSq = d.lengthSquared<3>();
	return distSq.isLessEqual(squaredDistance);
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToMeshQueryScaled_processNodes_hknpCompressedMeshShape_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415bafb0
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToMeshQueryUnscaled_processNodes_hknpCompressedMeshShape_2 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" const __m128 g_vectorfConstants_2_m128_f32_0;
extern "C" const __m128 g_vectorfConstants_18_m128_f32_0;

struct Vec4x { __m128 q; };

struct AabbX {
    Vec4x m_min;
    Vec4x m_max;
};

struct TransformX {
    Vec4x m_rotation[3];
    Vec4x m_translation;
};

struct CollectorX {
    char pad00[0x10];
    Vec4x m_earlyOutThreshold;
};

struct QueryX {
    char pad00[0x1c0];
    TransformX m_targetToQuery;
    char pad200[8];
    CollectorX* m_collector;
};

struct SlotX {
    AabbX m_aabb;
    char pad20[0x10];
    const void* m_node;
};

extern "C" void hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(const TransformX* transform, const AabbX* aabb, AabbX* out);

// hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryUnscaled::processNodes<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext>  // src: PC_PDB_2019 0x1415bae30
// hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryUnscaled::processNodes<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext> in the 2019 PC symbols; placeholder name kept (template: hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryUnscaled::processNodes<hkcdStaticTree::Tree<hkcdS)
unsigned int hknpCompressedMeshShapeInternals_GetClosestPointsToMeshQueryUnscaled_processNodes_hknpCompressedMeshShape_2(QueryX* self, const SlotX* a, const SlotX* b)
{
    __m128 threshold = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, self->m_collector->m_earlyOutThreshold.q);

    AabbX aabbOut;
    hkAabbUtil_calcAabb_hkTransformf_hkAabb_hkAabb(&self->m_targetToQuery, &b->m_aabb, &aabbOut);

    __m128 center = _mm_mul_ps(_mm_add_ps(aabbOut.m_min.q, aabbOut.m_max.q), g_vectorfConstants_18_m128_f32_0);
    __m128 extent = _mm_mul_ps(_mm_sub_ps(aabbOut.m_max.q, aabbOut.m_min.q), g_vectorfConstants_18_m128_f32_0);
    __m128 aMin = a->m_aabb.m_min.q;
    __m128 aMax = a->m_aabb.m_max.q;
    __m128 lower = _mm_max_ps(_mm_sub_ps(aMin, extent), center);
    __m128 upper = _mm_min_ps(_mm_add_ps(aMax, extent), lower);
    __m128 delta = _mm_sub_ps(center, upper);
    __m128 squared = _mm_mul_ps(delta, delta);
    __m128 sum = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(squared, squared, 0x55),
                                      _mm_shuffle_ps(squared, squared, 0x00)),
                            _mm_shuffle_ps(squared, squared, 0xAA));
    __m128 thresholdSquared = _mm_mul_ps(threshold, threshold);

    return _mm_ucomile_ss(sum, thresholdSquared);
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToMeshQueryUnscaled_processNodes_hknpCompressedMeshShape_2
