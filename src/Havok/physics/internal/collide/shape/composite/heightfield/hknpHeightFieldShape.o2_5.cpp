// Functions of Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1414e5ed0
namespace ns_hknpHeightFieldShape_queryAabbImpl_hknpHeightFieldShape {
// Havok height-field shape: AABB overlap queries, with the integer AABB
// conversion used by the height-field midphase.  Types and field names
// follow the shipped symbol data.

typedef int hkBool32;

struct hkVector4Comparison {
    __m128 m_mask;

    void setAnd(const hkVector4Comparison& a, const hkVector4Comparison& b) {
        m_mask = _mm_and_ps(a.m_mask, b.m_mask);
    }
    bool anySetXYZ() const {
        return (_mm_movemask_ps(m_mask) & 0x7) != 0;
    }
    hkBool32 allSetXYZ() const {
        return (_mm_movemask_ps(m_mask) & 0x7) == 0x7;
    }
};

struct Vec4f {
    __m128 m_quad;

    void setMin(const Vec4f& a, const Vec4f& b) {
        m_quad = _mm_min_ps(a.m_quad, b.m_quad);
    }
    void setMax(const Vec4f& a, const Vec4f& b) {
        m_quad = _mm_max_ps(a.m_quad, b.m_quad);
    }
    void setMul(const Vec4f& a, const Vec4f& b) {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    hkVector4Comparison less(const Vec4f& a) const {
        hkVector4Comparison cmp;
        cmp.m_mask = _mm_cmplt_ps(m_quad, a.m_quad);
        return cmp;
    }
    hkVector4Comparison lessEqual(const Vec4f& a) const {
        hkVector4Comparison cmp;
        cmp.m_mask = _mm_cmple_ps(m_quad, a.m_quad);
        return cmp;
    }
    void setSelect(const hkVector4Comparison& cmp, const Vec4f& a, const Vec4f& b) {
        m_quad = _mm_or_ps(_mm_and_ps(cmp.m_mask, a.m_quad), _mm_andnot_ps(cmp.m_mask, b.m_quad));
    }
};

struct Aabb {
    Vec4f m_min;
    Vec4f m_max;

    void setIntersection(const Aabb& aabb0, const Aabb& aabb1) {
        m_min.setMax(aabb0.m_min, aabb1.m_min);
        m_max.setMin(aabb0.m_max, aabb1.m_max);
    }
    bool isEmpty() const {
        hkVector4Comparison cmp = m_max.less(m_min);
        return cmp.anySetXYZ();
    }
    hkBool32 overlapsUpdateSmallestNonExtraHitAabb(const Aabb& other, Aabb& smallestNonHitAabbInOut) const {
        hkVector4Comparison mincomp = m_min.lessEqual(other.m_max);
        hkVector4Comparison maxcomp = other.m_min.lessEqual(m_max);

        Vec4f newMax;
        newMax.setMin(smallestNonHitAabbInOut.m_max, other.m_min);
        Vec4f newMin;
        newMin.setMax(smallestNonHitAabbInOut.m_min, other.m_max);

        smallestNonHitAabbInOut.m_min.setSelect(mincomp, smallestNonHitAabbInOut.m_min, newMin);
        smallestNonHitAabbInOut.m_max.setSelect(maxcomp, smallestNonHitAabbInOut.m_max, newMax);
        return 1;
    }
};

struct HeapAlloc {
};

template <typename T, typename Allocator>
struct Array {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hknpCollisionQueryContext {
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    void* m_queryTriangle;
    void* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery {
    const void* m_filter;
    unsigned char m_filterData[16];
    unsigned char m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery {
    Aabb m_aabb;
};

struct hknpShapeQueryInfo {
    const void* m_body;
    const void* m_rootShape;
    const void* m_parentShape;
    unsigned int m_shapeKeyPathKey;
    int m_shapeKeyPathSize;
    const void* m_shapeToWorld;
};

struct hknpQueryFilterData {
    unsigned int m_materialId;
    unsigned int m_collisionFilterInfo;
    unsigned __int64 m_userData;
};

struct Shape {
    unsigned char m_compositeShape[0x60];
    Aabb m_aabb;                   // +0x60
    Vec4f m_floatToIntScale;    // +0x80
    Vec4f m_intToFloatScale;    // +0x90

    void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery* query,
                       const hknpShapeQueryInfo* queryShapeInfo, const hknpQueryFilterData* targetShapeFilterData,
                       const hknpShapeQueryInfo* targetShapeInfo,
                       Array<unsigned int, HeapAlloc>* hits, Aabb* nmpInOut) const;
};

typedef Array<unsigned int, HeapAlloc> hknpShapeKeyArray;

// Ascends the height-field quad tree for one integer AABB; the templated
// variant that maintains a smallest-non-hit AABB takes it as the last argument.
void hknpHeightFieldShape_queryAabb_hknpHeightFieldShape(hknpCollisionQueryContext* queryContext, const hknpAabbQuery* query,
                   const hknpShapeQueryInfo* queryShapeInfo, const Aabb* intAabb,
                   const Shape* heightField, const hknpShapeQueryInfo* targetShapeInfo,
                   const hknpQueryFilterData* targetShapeFilterData, hknpShapeKeyArray* hits,
                   Aabb* smallestNonHitAabb);
void hknpHeightFieldShape_queryAabb_hknpHeightFieldShape_2(hknpCollisionQueryContext* queryContext, const hknpAabbQuery* query,
                   const hknpShapeQueryInfo* queryShapeInfo, const Aabb* intAabb,
                   const Shape* heightField, const hknpShapeQueryInfo* targetShapeInfo,
                   const hknpQueryFilterData* targetShapeFilterData, hknpShapeKeyArray* hits,
                   Aabb* smallestNonHitAabb);

// Height-field AABB query: rejects a query box that misses the shape, otherwise
// converts the overlap box to the shape's integer grid and descends the tree.
// Real name: Shape::queryAabbImpl  // src: PC_PDB_2019 0x1414e5ed0
void hknpHeightFieldShape_queryAabbImpl_hknpHeightFieldShape(Shape* heightFieldThis,hknpCollisionQueryContext* queryContext,
                                         const hknpAabbQuery* query, const hknpShapeQueryInfo* queryShapeInfo,
                                         const hknpQueryFilterData* targetShapeFilterData,
                                         const hknpShapeQueryInfo* targetShapeInfo,
                                         hknpShapeKeyArray* hits, Aabb* nmpInOut) {
    const Shape* heightField = heightFieldThis;
    Aabb intersectAabb;
    intersectAabb.setIntersection(heightField->m_aabb, query->m_aabb);
    if (intersectAabb.isEmpty()) {
        if (nmpInOut != nullptr) {
            // No overlap: shrink the caller's search box so that a repeat
            // query of it cannot hit the shape either.
            query->m_aabb.overlapsUpdateSmallestNonExtraHitAabb(heightField->m_aabb, *nmpInOut);
        }
        return;
    }

    Aabb intAabb;
    intAabb.m_min.setMul(heightField->m_floatToIntScale, intersectAabb.m_min);
    intAabb.m_max.setMul(heightField->m_floatToIntScale, intersectAabb.m_max);
    if (nmpInOut != nullptr) {
        Aabb nmp;
        nmp.m_min.setMul(heightField->m_floatToIntScale, nmpInOut->m_min);
        nmp.m_max.setMul(heightField->m_floatToIntScale, nmpInOut->m_max);
        hknpHeightFieldShape_queryAabb_hknpHeightFieldShape(queryContext, query, queryShapeInfo, &intAabb, heightField, targetShapeInfo,
                      targetShapeFilterData, hits, &nmp);
        nmpInOut->m_min.setMul(heightField->m_intToFloatScale, nmp.m_min);
        nmpInOut->m_max.setMul(heightField->m_intToFloatScale, nmp.m_max);
    } else {
        hknpHeightFieldShape_queryAabb_hknpHeightFieldShape_2(queryContext, query, queryShapeInfo, &intAabb, heightField, targetShapeInfo,
                      targetShapeFilterData, hits, nullptr);
    }
}
}   // namespace ns_hknpHeightFieldShape_queryAabbImpl_hknpHeightFieldShape

// @f4 0x1414e6090
namespace ns_hknpHeightFieldShape_queryAabbImpl_hknpHeightFieldShape_2 {
// Havok height-field shape: AABB overlap queries, with the integer AABB
// conversion used by the height-field midphase.  Types and field names
// follow the shipped symbol data.

typedef int hkBool32;

struct hkVector4Comparison {
    __m128 m_mask;

    void setAnd(const hkVector4Comparison& a, const hkVector4Comparison& b) {
        m_mask = _mm_and_ps(a.m_mask, b.m_mask);
    }
    bool anySetXYZ() const {
        return (_mm_movemask_ps(m_mask) & 0x7) != 0;
    }
    hkBool32 allSetXYZ() const {
        return (_mm_movemask_ps(m_mask) & 0x7) == 0x7;
    }
};

struct Vec4f {
    __m128 m_quad;

    void setMin(const Vec4f& a, const Vec4f& b) {
        m_quad = _mm_min_ps(a.m_quad, b.m_quad);
    }
    void setMax(const Vec4f& a, const Vec4f& b) {
        m_quad = _mm_max_ps(a.m_quad, b.m_quad);
    }
    void setMul(const Vec4f& a, const Vec4f& b) {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    hkVector4Comparison less(const Vec4f& a) const {
        hkVector4Comparison cmp;
        cmp.m_mask = _mm_cmplt_ps(m_quad, a.m_quad);
        return cmp;
    }
    hkVector4Comparison lessEqual(const Vec4f& a) const {
        hkVector4Comparison cmp;
        cmp.m_mask = _mm_cmple_ps(m_quad, a.m_quad);
        return cmp;
    }
    void setSelect(const hkVector4Comparison& cmp, const Vec4f& a, const Vec4f& b) {
        m_quad = _mm_or_ps(_mm_and_ps(cmp.m_mask, a.m_quad), _mm_andnot_ps(cmp.m_mask, b.m_quad));
    }
};

struct Aabb {
    Vec4f m_min;
    Vec4f m_max;

    void setIntersection(const Aabb& aabb0, const Aabb& aabb1) {
        m_min.setMax(aabb0.m_min, aabb1.m_min);
        m_max.setMin(aabb0.m_max, aabb1.m_max);
    }
    bool isEmpty() const {
        hkVector4Comparison cmp = m_max.less(m_min);
        return cmp.anySetXYZ();
    }
    hkBool32 overlapsUpdateSmallestNonExtraHitAabb(const Aabb& other, Aabb& smallestNonHitAabbInOut) const {
        hkVector4Comparison mincomp = m_min.lessEqual(other.m_max);
        hkVector4Comparison maxcomp = other.m_min.lessEqual(m_max);

        Vec4f newMax;
        newMax.setMin(smallestNonHitAabbInOut.m_max, other.m_min);
        Vec4f newMin;
        newMin.setMax(smallestNonHitAabbInOut.m_min, other.m_max);

        smallestNonHitAabbInOut.m_min.setSelect(mincomp, smallestNonHitAabbInOut.m_min, newMin);
        smallestNonHitAabbInOut.m_max.setSelect(maxcomp, smallestNonHitAabbInOut.m_max, newMax);
        return 1;
    }
};

struct HeapAlloc {
};

template <typename T, typename Allocator>
struct Array {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hknpCollisionQueryContext {
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    void* m_queryTriangle;
    void* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery {
    const void* m_filter;
    unsigned char m_filterData[16];
    unsigned char m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery {
    Aabb m_aabb;
};

struct hknpShapeQueryInfo {
    const void* m_body;
    const void* m_rootShape;
    const void* m_parentShape;
    unsigned int m_shapeKeyPathKey;
    int m_shapeKeyPathSize;
    const void* m_shapeToWorld;
};

struct hknpQueryFilterData {
    unsigned int m_materialId;
    unsigned int m_collisionFilterInfo;
    unsigned __int64 m_userData;
};

struct Shape {
    unsigned char m_compositeShape[0x60];
    Aabb m_aabb;                   // +0x60
    Vec4f m_floatToIntScale;    // +0x80
    Vec4f m_intToFloatScale;    // +0x90

    void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery* query,
                       const hknpShapeQueryInfo* queryShapeInfo, const hknpQueryFilterData* targetShapeFilterData,
                       const hknpShapeQueryInfo* targetShapeInfo,
                       Array<unsigned int, HeapAlloc>* hits, Aabb* nmpInOut) const;
};

typedef Array<unsigned int, HeapAlloc> hknpShapeKeyArray;

// Ascends the height-field quad tree for one integer AABB; the templated
// variant that maintains a smallest-non-hit AABB takes it as the last argument.
void hknpHeightFieldShape_queryAabb_hknpCollisionQueryCollector_1(hknpCollisionQueryContext* queryContext, const hknpAabbQuery* query,
                   const hknpShapeQueryInfo* queryShapeInfo, const Aabb* intAabb,
                   const Shape* heightField, const hknpShapeQueryInfo* targetShapeInfo,
                   const hknpQueryFilterData* targetShapeFilterData, hknpShapeKeyArray* hits,
                   Aabb* smallestNonHitAabb);
void hknpHeightFieldShape_queryAabb_hknpCollisionQueryCollector_0(hknpCollisionQueryContext* queryContext, const hknpAabbQuery* query,
                   const hknpShapeQueryInfo* queryShapeInfo, const Aabb* intAabb,
                   const Shape* heightField, const hknpShapeQueryInfo* targetShapeInfo,
                   const hknpQueryFilterData* targetShapeFilterData, hknpShapeKeyArray* hits,
                   Aabb* smallestNonHitAabb);

// Height-field AABB query: rejects a query box that misses the shape, otherwise
// converts the overlap box to the shape's integer grid and descends the tree.
// Real name: Shape::queryAabbImpl  // src: PC_PDB_2019 0x1414e6090
void hknpHeightFieldShape_queryAabbImpl_hknpHeightFieldShape_2(Shape* heightFieldThis,hknpCollisionQueryContext* queryContext,
                                         const hknpAabbQuery* query, const hknpShapeQueryInfo* queryShapeInfo,
                                         const hknpQueryFilterData* targetShapeFilterData,
                                         const hknpShapeQueryInfo* targetShapeInfo,
                                         hknpShapeKeyArray* hits, Aabb* nmpInOut) {
    const Shape* heightField = heightFieldThis;
    Aabb intersectAabb;
    intersectAabb.setIntersection(heightField->m_aabb, query->m_aabb);
    if (intersectAabb.isEmpty()) {
        if (nmpInOut != nullptr) {
            // No overlap: shrink the caller's search box so that a repeat
            // query of it cannot hit the shape either.
            query->m_aabb.overlapsUpdateSmallestNonExtraHitAabb(heightField->m_aabb, *nmpInOut);
        }
        return;
    }

    Aabb intAabb;
    intAabb.m_min.setMul(heightField->m_floatToIntScale, intersectAabb.m_min);
    intAabb.m_max.setMul(heightField->m_floatToIntScale, intersectAabb.m_max);
    if (nmpInOut != nullptr) {
        Aabb nmp;
        nmp.m_min.setMul(heightField->m_floatToIntScale, nmpInOut->m_min);
        nmp.m_max.setMul(heightField->m_floatToIntScale, nmpInOut->m_max);
        hknpHeightFieldShape_queryAabb_hknpCollisionQueryCollector_1(queryContext, query, queryShapeInfo, &intAabb, heightField, targetShapeInfo,
                      targetShapeFilterData, hits, &nmp);
        nmpInOut->m_min.setMul(heightField->m_intToFloatScale, nmp.m_min);
        nmpInOut->m_max.setMul(heightField->m_intToFloatScale, nmp.m_max);
    } else {
        hknpHeightFieldShape_queryAabb_hknpCollisionQueryCollector_0(queryContext, query, queryShapeInfo, &intAabb, heightField, targetShapeInfo,
                      targetShapeFilterData, hits, nullptr);
    }
}
}   // namespace ns_hknpHeightFieldShape_queryAabbImpl_hknpHeightFieldShape_2

// @f4 0x1414e8050
namespace ns_hknpHeightFieldShapeUtils_createRotationMasks {
struct hkVector4f { __m128 m_quad; };
struct hkVector4fComparison { __m128 m_mask; };

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
};

extern const unsigned int hkVector4fComparison_maskToComparison_hknpHeightFieldShape[];

inline void setMask(hkVector4fComparison& c, int mask)
{
    c.m_mask = *(const __m128*)&hkVector4fComparison_maskToComparison_hknpHeightFieldShape[mask << 2];
}

// src: PC_PDB_2019 0x1414e8050
void createRotationMasks(const hkcdRay& ray, int& rotOffsetOut, hkVector4fComparison& mask0Out,
                         hkVector4fComparison& mask1Out, hkVector4fComparison& mask2Out,
                         hkVector4fComparison& mask3Out)
{
    int minMasks[4] = { 0, 1, 5, 4 };
    int signs = _mm_movemask_ps(_mm_cmplt_ps(ray.m_direction.m_quad, _mm_setzero_ps())) & 5;
    rotOffsetOut = 0;
    switch (signs)
    {
    case 1: rotOffsetOut = 1; break;
    case 5: rotOffsetOut = 2; break;
    case 4: rotOffsetOut = 3; break;
    case 0: rotOffsetOut = 0; break;
    }
    setMask(mask0Out, minMasks[rotOffsetOut]);
    setMask(mask1Out, minMasks[(rotOffsetOut + 1) & 3]);
    setMask(mask2Out, minMasks[(rotOffsetOut - 2) & 3]);
    setMask(mask3Out, minMasks[(rotOffsetOut - 1) & 3]);
}
}   // namespace ns_hknpHeightFieldShapeUtils_createRotationMasks

// @f4 0x1414f69a0
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_hknpHeightFieldShape {
// src: PC_PDB_2019 0x1414f69a0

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

extern "C" void hknpClosestPointFuncs_compoundVsShape_hknpHeightFieldShape(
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

void hknpClosestPointFuncs_getClosestPointsFlipped_hknpHeightFieldShape(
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

    hknpClosestPointFuncs_compoundVsShape_hknpHeightFieldShape(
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
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_hknpHeightFieldShape
