// Functions of Havok/physics/physics/dynamics/world/hknpWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <utility>

// @f4 0x1414c3010
namespace ns_hknpClosestPointFuncs_heightFieldVsHeightfield_hknpWorld {
void hknpHeightFieldShape_getClosestPointsToHeightfieldImpl(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_heightFieldVsHeightfield_hknpWorld(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	hknpHeightFieldShape_getClosestPointsToHeightfieldImpl(apA, apB, apC, apD, apE, apF, apG, abH);
}
}   // namespace ns_hknpClosestPointFuncs_heightFieldVsHeightfield_hknpWorld

// @f4 0x1414c3030
namespace ns_hknpClosestPointFuncs_externMeshVsShape_hknpWorld {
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

void hknpClosestPointFuncs_externMeshVsShape_hknpWorld(Walker* walker, const Query* query, const Context* context,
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
}   // namespace ns_hknpClosestPointFuncs_externMeshVsShape_hknpWorld

// @f4 0x1414c3270
namespace ns_hknpClosestPointFuncs_compoundVsShape_hknpWorld {
// stand-in: hkVector4 (Havok SIMD vector)
struct hkVector4 {
    hkVector4() {}
    hkVector4(const hkVector4& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// stand-in: hkTransform (rotation columns, then the translation)
struct hkTransform {
    // sets this to the transform from the query space into the instance space (not bound yet)
    void hkTransformf_setMul(const hkTransform& a, const hkTransform& b);

    hkVector4 m_col[4];
};

// aTc = aTb * bTc
inline void SetMul(hkTransform& out, const hkTransform& aTb, const hkTransform& bTc)
{
    const __m128 c0 = aTb.m_col[0].m_quad;
    const __m128 c1 = aTb.m_col[1].m_quad;
    const __m128 c2 = aTb.m_col[2].m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4& b = bTc.m_col[i];
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_col[i].m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.m_col[3].m_quad = _mm_add_ps(out.m_col[3].m_quad, aTb.m_col[3].m_quad);
}

extern const hkVector4 g_vectorfConstants_3_m128_f32_0;   // (1, 1, 1, 1)
extern const hkVector4 g_vectorfConstants_35_m128_f32_0;   // the scale tolerance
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
    hkTransform m_transform;            // 00 (w of the first column holds flags)
    hkVector4 m_scale;                  // 40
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

// stand-in: hkPadSpu<T> (a plain wrapper on PC)
template <class T>
class hkPadSpu {
public:
    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    operator T() const { return m_storage; }
    T operator->() const { return m_storage; }

private:
    T m_storage;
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
    hkPadSpu<const hkTransform*> m_shapeToWorld;  // 20
    hkPadSpu<const void*> m_shapeAabb;            // 28
    hkPadSpu<float> m_shapeConvexRadius;          // 30
    hkPadSpu<int> m_shapeIsScaled;                // 34
    hkPadSpu<int> m_shapeHasFlippedFaces;         // 38
    hkVector4 m_shapeScale;             // 40
    hkVector4 m_shapeScaleOffset;       // 50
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
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void hknpClosestPointFuncs_compoundVsShape_hknpWorld(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
    const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget, bool swapped,
    void* collector)
{
    const hknpStaticCompoundShape* shape = (const hknpStaticCompoundShape*)target.m_shape;
    for (hknpStaticCompoundShape::Iterator it(*shape); it.isValid(); it.next()) {
        const hknpShapeInstance& instance = shape->m_instances[it.getIndex()];

        hkTransform queryToInstance;
        queryToInstance.hkTransformf_setMul(queryToTarget, instance.m_transform);

        hkTransform instanceToWorld;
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
}   // namespace ns_hknpClosestPointFuncs_compoundVsShape_hknpWorld

// @f4 0x1414c35b0
namespace ns_hknpClosestPointFuncs_compoundVsCompound_hknpWorld {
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

void hknpClosestPointFuncs_getClosestPointsFlipped_hknpWorld(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape_hknpWorld(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound_hknpWorld(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data)
{
    if (source->unknown020->unknown012 > context->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped_hknpWorld(object, source, count, context, value, index, flags, mode, data);
    else
        hknpClosestPointFuncs_compoundVsShape_hknpWorld(object, source, count, context, value, index, flags, mode, data);
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsCompound_hknpWorld

// @f4 0x1414c60e0
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_hknpWorld_3 {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransform
{
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_translation;
};

struct QueryFilterData
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_convexVsDynamicCompound_hknpWorld(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransform* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_hknpWorld_3(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData* targetFilterData, void* queryInfo, const hkTransform* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_convexVsDynamicCompound_hknpWorld(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_hknpWorld_3

// @f4 0x1414c6260
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_hknpWorld_4 {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransform
{
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_translation;
};

struct QueryFilterData
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_convexVsExternMesh_hknpWorld(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransform* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_hknpWorld_4(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData* targetFilterData, void* queryInfo, const hkTransform* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_convexVsExternMesh_hknpWorld(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_hknpWorld_4

// @f4 0x1414c63e0
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_hknpWorld_5 {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransform
{
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_translation;
};

struct QueryFilterData
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_convexVsHeightField_hknpWorld(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransform* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_hknpWorld_5(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData* targetFilterData, void* queryInfo, const hkTransform* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_convexVsHeightField_hknpWorld(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_hknpWorld_5

// @f4 0x1414c6560
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_hknpWorld_6 {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransform
{
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_translation;
};

struct QueryFilterData
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_convexVsStaticCompound_hknpWorld(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransform* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_hknpWorld_6(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData* targetFilterData, void* queryInfo, const hkTransform* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_convexVsStaticCompound_hknpWorld(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_hknpWorld_6

// @f4 0x1414c66e0
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_hknpWorld_7 {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransform
{
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_translation;
};

struct QueryFilterData
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_externMeshVsShape_hknpWorld(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransform* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_hknpWorld_7(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData* targetFilterData, void* queryInfo, const hkTransform* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_externMeshVsShape_hknpWorld(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_hknpWorld_7

// @f4 0x1414c6860
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_hknpWorld_8 {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransform
{
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_translation;
};

struct QueryFilterData
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_heightFieldVsCompressedMesh_hknpWorld(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransform* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_hknpWorld_8(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData* targetFilterData, void* queryInfo, const hkTransform* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_heightFieldVsCompressedMesh_hknpWorld(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_hknpWorld_8

// @f4 0x1414c6a10
namespace ns_hkDeallocateChunk_char {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct TlsBlock {
    uint8_t unk00[0x58];
    void* unk58;
};

extern "C" void hkDeallocateChunk_char(void* self, uint32_t value)
{
    TlsBlock* tls = static_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    void** obj = static_cast<void**>(tls->unk58);
    void** vtable = static_cast<void**>(*obj);
    typedef void (*Func)(void*, void*, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[2]);
    func(obj, self, value);
}
}   // namespace ns_hkDeallocateChunk_char

// @f4 0x1414c6b30
namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpWorld {
// src: PC_PDB_2019 0x1414c6b30

inline void* operator new(size_t, void* p) throw() { return p; }

template <typename T>
class hkPadSpu {
public:
    T m_storage;

    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    void operator=(T v) { m_storage = v; }
    operator T() const { return m_storage; }
    T val() const { return m_storage; }
    T operator->() const { return m_storage; }
};

class hkSimdFloat32 {
public:
    __m128 m_real;
    hkSimdFloat32() {}
    hkSimdFloat32(const hkSimdFloat32& o) : m_real(o.m_real) {}
    hkSimdFloat32& operator=(const hkSimdFloat32& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f;

class hkVector4f {
public:
    __m128 m_quad;


    hkVector4f& operator=(const hkVector4f& v) { m_quad = v.m_quad; return *this; }
    void setRotatedDir(const hkMatrix3f& r, const hkVector4f& v);

    template <int I>
    __forceinline void setBroadcast(const hkVector4f& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void addMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
    __forceinline void add(const hkVector4f& a)
    {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }
    template <int N>
    __forceinline void setNeg(const hkVector4f& v);
};

template <>
__forceinline void hkVector4f::setNeg<3>(const hkVector4f& v)
{
    __m128i zero = _mm_setzero_si128();
    __m128i sign16 = _mm_insert_epi16(zero, 0x8000, 1);
    __m128 mask = _mm_castsi128_ps(_mm_shuffle_epi32(sign16, _MM_SHUFFLE(1, 0, 0, 0)));
    m_quad = _mm_xor_ps(v.m_quad, mask);
}

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;

    __forceinline void transpose()
    {
        const __m128 tmp0 = _mm_unpacklo_ps(m_col0.m_quad, m_col1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(m_col0.m_quad, m_col1.m_quad);
        m_col2.m_quad = _mm_shuffle_ps(tmp2, m_col2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
        const __m128 c2 = m_col2.m_quad;
        m_col0.m_quad = _mm_movelh_ps(tmp0, c2);
        m_col1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(m_col0.m_quad, tmp0), c2, _MM_SHUFFLE(3, 1, 1, 0));
    }
};

static __forceinline void Transpose3(hkVector4f& a, hkVector4f& b, hkVector4f& c)
{
    const __m128 tmp = _mm_unpacklo_ps(a.m_quad, b.m_quad);
    const __m128 tmp2 = _mm_unpackhi_ps(a.m_quad, b.m_quad);
    a.m_quad = _mm_movelh_ps(tmp, c.m_quad);
    b.m_quad = _mm_shuffle_ps(_mm_movehl_ps(a.m_quad, tmp), c.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
    c.m_quad = _mm_shuffle_ps(tmp2, c.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
}

class hkRotationf : public hkMatrix3f {};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hknpShape;
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
class hknpTriangleShape;
class hknpShapeKeyMask;
struct hknpCollisionResult;

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    hkPadSpu<uint32_t> m_collisionFilterInfo;
    hkPadSpu<uint64_t> m_userData;

    __forceinline void operator=(const hknpQueryFilterData& o)
    {
        m_materialId = o.m_materialId;
        m_collisionFilterInfo = o.m_collisionFilterInfo.val();
        m_userData = o.m_userData.val();
    }
};

struct hknpCollisionQuery {
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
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
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

extern "C" const hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;

class hkBaseObject {
public:
    virtual ~hkBaseObject() throw() {}
    virtual void __first_virtual_table_function__() {}
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;

    __forceinline hknpCollisionQueryCollector() throw()
        : m_hints(0)
    {
        m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
    }

    virtual void reset() = 0;
    virtual void addHit(const struct hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector {
public:
    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedShapeCastQueryCollector(hknpCollisionQueryCollector* child, const hkVector4f& castDirWS) throw()
    {
        m_castDirectionWS = castDirWS;
        m_childCollector = child;
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedShapeCastQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child) throw()
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedGetClosestPointsQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

template <typename T>
static inline void hkSwap_local(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

extern "C" void hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_hknpWorld(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace hknpCastShapeFuncs {

void shapeCastFlipped(
    hknpCollisionQueryContext* queryContext,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f r0 = queryToTarget.m_rotation.m_col0;
    hkVector4f r1 = queryToTarget.m_rotation.m_col1;
    hkVector4f r2 = queryToTarget.m_rotation.m_col2;
    Transpose3(r0, r1, r2);

    hknpShapeCastQuery flippedQuery(query);
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_shape = targetShape;

    const hkVector4f& qDir = query.m_ray.m_direction;
    hkVector4f xb; xb.setBroadcast<0>(qDir);
    hkVector4f yb; yb.setBroadcast<1>(qDir);
    hkVector4f zb; zb.setBroadcast<2>(qDir);
    hkVector4f rotatedDir;
    rotatedDir.setMul(xb, r0);
    rotatedDir.addMul(yb, r1);
    zb.setMul(r2, zb);
    rotatedDir.add(zb);
    flippedQuery.m_ray.m_direction.setNeg<3>(rotatedDir);
    flippedQuery.m_body = targetShapeInfo.m_body;

    hknpQueryFilterData flippedTargetShapeFilterData(query.m_filterData);

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);

    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->m_rotation, qDir);

    hknpFlippedShapeCastQueryCollector flipBackCollector(collector, castDirectionWS);

    if (startCollector) {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_hknpWorld(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, &flipBackStartCollector);
    } else {
        hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_hknpWorld(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, 0);
    }

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}

} // namespace hknpCastShapeFuncs
}   // namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpWorld

// @f4 0x1414c6d60
namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpWorld_2 {
// src: PC_PDB_2019 0x1414c6d60

inline void* operator new(size_t, void* p) throw() { return p; }

template <typename T>
class hkPadSpu {
public:
    T m_storage;

    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    void operator=(T v) { m_storage = v; }
    operator T() const { return m_storage; }
    T val() const { return m_storage; }
    T operator->() const { return m_storage; }
};

class hkSimdFloat32 {
public:
    __m128 m_real;
    hkSimdFloat32() {}
    hkSimdFloat32(const hkSimdFloat32& o) : m_real(o.m_real) {}
    hkSimdFloat32& operator=(const hkSimdFloat32& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f;

class hkVector4f {
public:
    __m128 m_quad;


    hkVector4f& operator=(const hkVector4f& v) { m_quad = v.m_quad; return *this; }
    void setRotatedDir(const hkMatrix3f& r, const hkVector4f& v);

    template <int I>
    __forceinline void setBroadcast(const hkVector4f& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void addMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
    __forceinline void add(const hkVector4f& a)
    {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }
    template <int N>
    __forceinline void setNeg(const hkVector4f& v);
};

template <>
__forceinline void hkVector4f::setNeg<3>(const hkVector4f& v)
{
    __m128i zero = _mm_setzero_si128();
    __m128i sign16 = _mm_insert_epi16(zero, 0x8000, 1);
    __m128 mask = _mm_castsi128_ps(_mm_shuffle_epi32(sign16, _MM_SHUFFLE(1, 0, 0, 0)));
    m_quad = _mm_xor_ps(v.m_quad, mask);
}

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;

    __forceinline void transpose()
    {
        const __m128 tmp0 = _mm_unpacklo_ps(m_col0.m_quad, m_col1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(m_col0.m_quad, m_col1.m_quad);
        m_col2.m_quad = _mm_shuffle_ps(tmp2, m_col2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
        const __m128 c2 = m_col2.m_quad;
        m_col0.m_quad = _mm_movelh_ps(tmp0, c2);
        m_col1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(m_col0.m_quad, tmp0), c2, _MM_SHUFFLE(3, 1, 1, 0));
    }
};

static __forceinline void Transpose3(hkVector4f& a, hkVector4f& b, hkVector4f& c)
{
    const __m128 tmp = _mm_unpacklo_ps(a.m_quad, b.m_quad);
    const __m128 tmp2 = _mm_unpackhi_ps(a.m_quad, b.m_quad);
    a.m_quad = _mm_movelh_ps(tmp, c.m_quad);
    b.m_quad = _mm_shuffle_ps(_mm_movehl_ps(a.m_quad, tmp), c.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
    c.m_quad = _mm_shuffle_ps(tmp2, c.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
}

class hkRotationf : public hkMatrix3f {};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hknpShape;
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
class hknpTriangleShape;
class hknpShapeKeyMask;
struct hknpCollisionResult;

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    hkPadSpu<uint32_t> m_collisionFilterInfo;
    hkPadSpu<uint64_t> m_userData;

    __forceinline void operator=(const hknpQueryFilterData& o)
    {
        m_materialId = o.m_materialId;
        m_collisionFilterInfo = o.m_collisionFilterInfo.val();
        m_userData = o.m_userData.val();
    }
};

struct hknpCollisionQuery {
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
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
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

extern "C" const hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;

class hkBaseObject {
public:
    virtual ~hkBaseObject() throw() {}
    virtual void __first_virtual_table_function__() {}
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;

    __forceinline hknpCollisionQueryCollector() throw()
        : m_hints(0)
    {
        m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
    }

    virtual void reset() = 0;
    virtual void addHit(const struct hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector {
public:
    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedShapeCastQueryCollector(hknpCollisionQueryCollector* child, const hkVector4f& castDirWS) throw()
    {
        m_castDirectionWS = castDirWS;
        m_childCollector = child;
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedShapeCastQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child) throw()
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedGetClosestPointsQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

template <typename T>
static inline void hkSwap_local(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

extern "C" void hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_hknpWorld(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace hknpCastShapeFuncs {

void shapeCastFlipped(
    hknpCollisionQueryContext* queryContext,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f r0 = queryToTarget.m_rotation.m_col0;
    hkVector4f r1 = queryToTarget.m_rotation.m_col1;
    hkVector4f r2 = queryToTarget.m_rotation.m_col2;
    Transpose3(r0, r1, r2);

    hknpShapeCastQuery flippedQuery(query);
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_shape = targetShape;

    const hkVector4f& qDir = query.m_ray.m_direction;
    hkVector4f xb; xb.setBroadcast<0>(qDir);
    hkVector4f yb; yb.setBroadcast<1>(qDir);
    hkVector4f zb; zb.setBroadcast<2>(qDir);
    hkVector4f rotatedDir;
    rotatedDir.setMul(xb, r0);
    rotatedDir.addMul(yb, r1);
    zb.setMul(r2, zb);
    rotatedDir.add(zb);
    flippedQuery.m_ray.m_direction.setNeg<3>(rotatedDir);
    flippedQuery.m_body = targetShapeInfo.m_body;

    hknpQueryFilterData flippedTargetShapeFilterData(query.m_filterData);

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);

    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->m_rotation, qDir);

    hknpFlippedShapeCastQueryCollector flipBackCollector(collector, castDirectionWS);

    if (startCollector) {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_hknpWorld(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, &flipBackStartCollector);
    } else {
        hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_hknpWorld(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, 0);
    }

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}

} // namespace hknpCastShapeFuncs
}   // namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpWorld_2

// @f4 0x1414c6f90
namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpWorld_3 {
// src: PC_PDB_2019 0x1414c6f90

inline void* operator new(size_t, void* p) throw() { return p; }

template <typename T>
class hkPadSpu {
public:
    T m_storage;

    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    void operator=(T v) { m_storage = v; }
    operator T() const { return m_storage; }
    T val() const { return m_storage; }
    T operator->() const { return m_storage; }
};

class hkSimdFloat32 {
public:
    __m128 m_real;
    hkSimdFloat32() {}
    hkSimdFloat32(const hkSimdFloat32& o) : m_real(o.m_real) {}
    hkSimdFloat32& operator=(const hkSimdFloat32& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f;

class hkVector4f {
public:
    __m128 m_quad;


    hkVector4f& operator=(const hkVector4f& v) { m_quad = v.m_quad; return *this; }
    void setRotatedDir(const hkMatrix3f& r, const hkVector4f& v);

    template <int I>
    __forceinline void setBroadcast(const hkVector4f& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void addMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
    __forceinline void add(const hkVector4f& a)
    {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }
    template <int N>
    __forceinline void setNeg(const hkVector4f& v);
};

template <>
__forceinline void hkVector4f::setNeg<3>(const hkVector4f& v)
{
    __m128i zero = _mm_setzero_si128();
    __m128i sign16 = _mm_insert_epi16(zero, 0x8000, 1);
    __m128 mask = _mm_castsi128_ps(_mm_shuffle_epi32(sign16, _MM_SHUFFLE(1, 0, 0, 0)));
    m_quad = _mm_xor_ps(v.m_quad, mask);
}

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;

    __forceinline void transpose()
    {
        const __m128 tmp0 = _mm_unpacklo_ps(m_col0.m_quad, m_col1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(m_col0.m_quad, m_col1.m_quad);
        m_col2.m_quad = _mm_shuffle_ps(tmp2, m_col2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
        const __m128 c2 = m_col2.m_quad;
        m_col0.m_quad = _mm_movelh_ps(tmp0, c2);
        m_col1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(m_col0.m_quad, tmp0), c2, _MM_SHUFFLE(3, 1, 1, 0));
    }
};

static __forceinline void Transpose3(hkVector4f& a, hkVector4f& b, hkVector4f& c)
{
    const __m128 tmp = _mm_unpacklo_ps(a.m_quad, b.m_quad);
    const __m128 tmp2 = _mm_unpackhi_ps(a.m_quad, b.m_quad);
    a.m_quad = _mm_movelh_ps(tmp, c.m_quad);
    b.m_quad = _mm_shuffle_ps(_mm_movehl_ps(a.m_quad, tmp), c.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
    c.m_quad = _mm_shuffle_ps(tmp2, c.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
}

class hkRotationf : public hkMatrix3f {};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hknpShape;
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
class hknpTriangleShape;
class hknpShapeKeyMask;
struct hknpCollisionResult;

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    hkPadSpu<uint32_t> m_collisionFilterInfo;
    hkPadSpu<uint64_t> m_userData;

    __forceinline void operator=(const hknpQueryFilterData& o)
    {
        m_materialId = o.m_materialId;
        m_collisionFilterInfo = o.m_collisionFilterInfo.val();
        m_userData = o.m_userData.val();
    }
};

struct hknpCollisionQuery {
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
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
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

extern "C" const hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;

class hkBaseObject {
public:
    virtual ~hkBaseObject() throw() {}
    virtual void __first_virtual_table_function__() {}
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;

    __forceinline hknpCollisionQueryCollector() throw()
        : m_hints(0)
    {
        m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
    }

    virtual void reset() = 0;
    virtual void addHit(const struct hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector {
public:
    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedShapeCastQueryCollector(hknpCollisionQueryCollector* child, const hkVector4f& castDirWS) throw()
    {
        m_castDirectionWS = castDirWS;
        m_childCollector = child;
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedShapeCastQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child) throw()
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedGetClosestPointsQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

template <typename T>
static inline void hkSwap_local(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

extern "C" void hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_hknpWorld(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace hknpCastShapeFuncs {

void shapeCastFlipped(
    hknpCollisionQueryContext* queryContext,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f r0 = queryToTarget.m_rotation.m_col0;
    hkVector4f r1 = queryToTarget.m_rotation.m_col1;
    hkVector4f r2 = queryToTarget.m_rotation.m_col2;
    Transpose3(r0, r1, r2);

    hknpShapeCastQuery flippedQuery(query);
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_shape = targetShape;

    const hkVector4f& qDir = query.m_ray.m_direction;
    hkVector4f xb; xb.setBroadcast<0>(qDir);
    hkVector4f yb; yb.setBroadcast<1>(qDir);
    hkVector4f zb; zb.setBroadcast<2>(qDir);
    hkVector4f rotatedDir;
    rotatedDir.setMul(xb, r0);
    rotatedDir.addMul(yb, r1);
    zb.setMul(r2, zb);
    rotatedDir.add(zb);
    flippedQuery.m_ray.m_direction.setNeg<3>(rotatedDir);
    flippedQuery.m_body = targetShapeInfo.m_body;

    hknpQueryFilterData flippedTargetShapeFilterData(query.m_filterData);

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);

    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->m_rotation, qDir);

    hknpFlippedShapeCastQueryCollector flipBackCollector(collector, castDirectionWS);

    if (startCollector) {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_hknpWorld(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, &flipBackStartCollector);
    } else {
        hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_hknpWorld(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, 0);
    }

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}

} // namespace hknpCastShapeFuncs
}   // namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpWorld_3

// @f4 0x1414ca370
namespace ns_unwrapScaledConvexShapeShapeCastFunc_1_hknpWorld {
typedef __m128 hkQuadFloat32;

// Havok's vector constants (one and epsilon).
extern const hkQuadFloat32 g_vectorfConstants_3_m128_f32_0;
extern const hkQuadFloat32 g_vectorfConstants_35_m128_f32_0;

// Storage padded for the SPU (a plain wrapper on the PC).
template <class T>
struct hkPadSpu {
    void operator=(const T& arValue) { m_storage = arValue; }
    operator T() const { return m_storage; }

    T m_storage;
};

class hkVector4f {
public:
    hkVector4f() {}
    hkVector4f(const hkVector4f& arOther) { m_quad = arOther.m_quad; }
    void operator=(const hkVector4f& arOther) { m_quad = arOther.m_quad; }

    // True when the first three components equal those of the other vector within the tolerance.
    bool allEqual3(const hkVector4f& arOther, const hkQuadFloat32& arEpsilon) const {
        const hkQuadFloat32 kDiff = _mm_sub_ps(m_quad, arOther.m_quad);
        const hkQuadFloat32 kAbs = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(kDiff), 1), 1));
        const int iMask = _mm_movemask_ps(_mm_cmple_ps(kAbs, arEpsilon));
        return (iMask & 7) == 7;
    }

    hkQuadFloat32 m_quad;
};

class hknpShape {
public:
    virtual ~hknpShape();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;
    virtual int getType() const;

    uint32_t m_memSizeAndRefCount;
    uint32_t m_pad0c;
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    const void* m_properties;
    uint64_t m_reserved;
};

class hknpScaledConvexShapeBase : public hknpShape {
public:
    const hknpShape* m_childShape;
    int m_childShapeSize;
    hkVector4f m_scale;
    hkVector4f m_translation;
};

struct hknpQueryFilterData {
    void operator=(const hknpQueryFilterData& arOther) {
        m_materialId = arOther.m_materialId;
        m_collisionFilterInfo = arOther.m_collisionFilterInfo;
        m_userData = arOther.m_userData;
    }

    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int m_size;
};

struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& arOther) {
        m_body = arOther.m_body;
        m_rootShape = arOther.m_rootShape;
        m_parentShape = arOther.m_parentShape;
        m_shapeKeyPath = arOther.m_shapeKeyPath;
        m_shapeToWorld = arOther.m_shapeToWorld;
        m_shapeKeyMask = NULL;
        m_shapeIsScaled = arOther.m_shapeIsScaled;
        m_shapeScaleMode = arOther.m_shapeScaleMode;
        m_shapeScale = arOther.m_shapeScale;
        m_shapeScaleOffset = arOther.m_shapeScaleOffset;
        m_shapeConvexRadius = arOther.m_shapeConvexRadius;
    }

    hkPadSpu<const void*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const void*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<int> m_shapeIsScaled;
    hkPadSpu<int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter {
public:
    struct FilterInput {
        hknpQueryFilterData m_filterData;
        const void* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        uint32_t m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual ~hknpCollisionFilter();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;
    virtual void dummy4();
    virtual bool isCollisionEnabled(int aeQueryType, bool abTargetShapeIsB, const FilterInput& arShapeInputA, const FilterInput& arShapeInputB) const;
};

__declspec(align(16)) struct hknpClosestPointsQuery {
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    uint64_t m_reserved18;
    const hknpShape* m_shape;
    uint64_t m_reserved28;
    uint64_t m_reserved30;
    uint64_t m_reserved38;
    hkQuadFloat32 m_data40;
    hkQuadFloat32 m_data50;
    hkQuadFloat32 m_data60;
    hkQuadFloat32 m_data70;
};

struct hknpCollisionQueryContext;

typedef void (*ClosestPointsFunc)(const hknpCollisionQueryContext& arQueryContext, const hknpClosestPointsQuery& arQuery,
                                  const hknpShapeQueryInfo& arQueryShapeInfo, const hknpShape& arTargetShape,
                                  const hknpQueryFilterData& arTargetShapeFilterData, const hknpShapeQueryInfo& arTargetShapeInfo,
                                  const void* apQueryToTarget, bool abQueryAndTargetSwapped, void* apCollector, void* apUnknown);

struct hknpCollisionQueryDispatcher {
    int m_dispatchTypes[0x106];
    ClosestPointsFunc m_closestPointsFuncs[11][11];
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;
};

// Closest points against a scaled convex shape: applies the scale to the target info and dispatches to the child shape.
void unwrapScaledConvexShapeShapeCastFunc_1_hknpWorld(const hknpCollisionQueryContext& arQueryContext, const hknpClosestPointsQuery& arQuery,
                   const hknpShapeQueryInfo& arQueryShapeInfo, const hknpShape& arTargetShape,
                   const hknpQueryFilterData& arTargetShapeFilterData, const hknpShapeQueryInfo& arTargetShapeInfo,
                   const void* apQueryToTarget, bool abQueryAndTargetSwapped, void* apCollector, void* apUnknown) {
    const hknpScaledConvexShapeBase& kScaled = static_cast<const hknpScaledConvexShapeBase&>(arTargetShape);
    hknpClosestPointsQuery kQuery = arQuery;
    hknpShapeQueryInfo kQueryShapeInfo(arQueryShapeInfo);
    hknpShapeQueryInfo kTargetShapeInfo(arTargetShapeInfo);
    kTargetShapeInfo.m_shapeConvexRadius = arTargetShape.m_convexRadius;
    hkVector4f kOne;
    kOne.m_quad = g_vectorfConstants_3_m128_f32_0;
    if (!kScaled.m_scale.allEqual3(kOne, g_vectorfConstants_35_m128_f32_0)) {
        kTargetShapeInfo.m_shapeIsScaled = 1;
        kTargetShapeInfo.m_shapeScale = kScaled.m_scale;
        kTargetShapeInfo.m_shapeScaleOffset = kScaled.m_translation;
    }
    const hknpShape* pChildShape = kScaled.m_childShape;
    ClosestPointsFunc (*pFuncs)[11] = arQueryContext.m_dispatcher->m_closestPointsFuncs;
    if (kQuery.m_filter) {
        hknpCollisionFilter::FilterInput kShapeInputA;
        const hknpQueryFilterData& rQueryFilterData = kQuery.m_filterData;
        kShapeInputA.m_filterData = rQueryFilterData;
        kShapeInputA.m_body = kQueryShapeInfo.m_body;
        kShapeInputA.m_rootShape = kQueryShapeInfo.m_rootShape;
        kShapeInputA.m_parentShape = kQueryShapeInfo.m_parentShape;
        kShapeInputA.m_shapeKey = kQueryShapeInfo.m_shapeKeyPath.m_key;
        kShapeInputA.m_shape = kQuery.m_shape;
        hknpCollisionFilter::FilterInput kShapeInputB;
        kShapeInputB.m_filterData = arTargetShapeFilterData;
        kShapeInputB.m_body = kTargetShapeInfo.m_body;
        kShapeInputB.m_rootShape = kTargetShapeInfo.m_rootShape;
        kShapeInputB.m_parentShape = kTargetShapeInfo.m_parentShape;
        kShapeInputB.m_shapeKey = kTargetShapeInfo.m_shapeKeyPath.m_key;
        kShapeInputB.m_shape = pChildShape;
        if (!kQuery.m_filter->isCollisionEnabled(2, !abQueryAndTargetSwapped, kShapeInputA, kShapeInputB)) {
            return;
        }
    }
    const int iTypeA = arQueryContext.m_dispatcher->m_dispatchTypes[kQuery.m_shape->getType()];
    pFuncs[iTypeA][arQueryContext.m_dispatcher->m_dispatchTypes[pChildShape->getType()]](
        arQueryContext, kQuery, kQueryShapeInfo, *pChildShape, arTargetShapeFilterData, kTargetShapeInfo, apQueryToTarget,
        abQueryAndTargetSwapped, apCollector, apUnknown);
}
}   // namespace ns_unwrapScaledConvexShapeShapeCastFunc_1_hknpWorld
