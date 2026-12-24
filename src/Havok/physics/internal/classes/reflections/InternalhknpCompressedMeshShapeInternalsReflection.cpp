// Functions of Havok/physics/internal/classes/reflections/InternalhknpCompressedMeshShapeInternalsReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x141e0b060
namespace ns_hknpClosestPointFuncs_externMeshVsShape_InternalhknpCompressedMeshShapeInternals {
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

void hknpClosestPointFuncs_externMeshVsShape_InternalhknpCompressedMeshShapeInternals(Walker* walker, const Query* query, const Context* context,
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
}   // namespace ns_hknpClosestPointFuncs_externMeshVsShape_InternalhknpCompressedMeshShapeInternals

// @f4 0x141e0b2a0
namespace ns_hknpClosestPointFuncs_compoundVsShape_InternalhknpCompressedMeshShapeInternals {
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
void hknpClosestPointFuncs_compoundVsShape_InternalhknpCompressedMeshShapeInternals(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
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
}   // namespace ns_hknpClosestPointFuncs_compoundVsShape_InternalhknpCompressedMeshShapeInternals

// @f4 0x141e0b5e0
namespace ns_hknpClosestPointFuncs_compoundVsCompound_InternalhknpCompressedMeshShapeInternals {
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

void hknpClosestPointFuncs_getClosestPointsFlipped_InternalhknpCompressedMeshShapeInternals(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape_InternalhknpCompressedMeshShapeInternals(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound_InternalhknpCompressedMeshShapeInternals(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data)
{
    if (source->unknown020->unknown012 > context->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped_InternalhknpCompressedMeshShapeInternals(object, source, count, context, value, index, flags, mode, data);
    else
        hknpClosestPointFuncs_compoundVsShape_InternalhknpCompressedMeshShapeInternals(object, source, count, context, value, index, flags, mode, data);
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsCompound_InternalhknpCompressedMeshShapeInternals

// @f4 0x141e0c270
namespace ns_finishLoadedObjecthknpCompressedMeshShapeData {
extern void* hknpCompressedMeshShapeData_vftable;

void hkcdStaticMeshTreeBase_ctor(void* object);
void hkcdSimdTree_ctor(void* object, int value);

struct CompressedMeshShapeData
{
    void* vtable;
    uint8_t unk08[0xa8];
    uint32_t unkB0;
};

void finishLoadedObjecthknpCompressedMeshShapeData(CompressedMeshShapeData* shape, int value)
{
    if (shape == 0)
        return;
    shape->vtable = &hknpCompressedMeshShapeData_vftable;
    hkcdStaticMeshTreeBase_ctor((char*)shape + 0x10);
    hkcdSimdTree_ctor(&shape->unkB0, value);
}
}   // namespace ns_finishLoadedObjecthknpCompressedMeshShapeData

// @f4 0x141e0c2c0
namespace ns_cleanupLoadedObjecthknpCompressedMeshShapeData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpCompressedMeshShapeData(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpCompressedMeshShapeData

// @f4 0x141e0c2d0
namespace ns_getVtablehknpCompressedMeshShapeData {
extern "C" void hkcdStaticMeshTreeBase_ctor(void* self, uint32_t flag);
extern "C" void hkcdSimdTree_ctor(void* self, uint32_t flag);
extern "C" void* hknpCompressedMeshShapeData_vftable;

struct Local
{
    char data[0xc8];
};

void* getVtablehknpCompressedMeshShapeData()
{
    Local local;
    void** vptr = (void**)local.data;
    *vptr = &hknpCompressedMeshShapeData_vftable;
    hkcdStaticMeshTreeBase_ctor(local.data + 0x10, 0);
    hkcdSimdTree_ctor(local.data + 0xb0, 0);
    void* result = *vptr;
    return result;
}
}   // namespace ns_getVtablehknpCompressedMeshShapeData

// @f4 0x141e0c320
namespace ns_finishLoadedObjecthknpCompressedMeshShapeInternalsKeyMask {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hknpCompressedMeshShapeInternals_KeyMask_vftable;

void finishLoadedObjecthknpCompressedMeshShapeInternalsKeyMask(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpCompressedMeshShapeInternals_KeyMask_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthknpCompressedMeshShapeInternalsKeyMask

// @f4 0x141e0c340
namespace ns_cleanupLoadedObjecthknpCompressedMeshShapeInternalsKeyMask {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpCompressedMeshShapeInternalsKeyMask(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpCompressedMeshShapeInternalsKeyMask

// @f4 0x141e0c350
namespace ns_getVtablehknpCompressedMeshShapeInternalsKeyMask {
extern unsigned char hknpCompressedMeshShapeInternals_KeyMask_vftable[];

void* getVtablehknpCompressedMeshShapeInternalsKeyMask()
{
    return hknpCompressedMeshShapeInternals_KeyMask_vftable;
}
}   // namespace ns_getVtablehknpCompressedMeshShapeInternalsKeyMask

// @f4 0x141e0c360
namespace ns_finishLoadedObjecthknpCompressedMeshShapeTree {
void hkcdStaticMeshTreeBase_ctor(void* object);

void finishLoadedObjecthknpCompressedMeshShapeTree(void* object)
{
    if (object != 0)
        hkcdStaticMeshTreeBase_ctor(object);
}
}   // namespace ns_finishLoadedObjecthknpCompressedMeshShapeTree

// @f4 0x141e0c380
namespace ns_cleanupLoadedObjecthknpCompressedMeshShapeTree {
// src: PC_PDB_2019 0x141e0c380
struct hknpCompressedMeshShapeTreeDataRun;

template <class Index, class Key, int SectionBits, int PrimitiveBits>
struct hkcdStaticMeshTreeCommonConfig;

template <class Config, class DataRun>
class hkcdStaticMeshTree
{
public:
    ~hkcdStaticMeshTree();
};

typedef hkcdStaticMeshTree<
    hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>,
    hknpCompressedMeshShapeTreeDataRun> hknpCompressedMeshShapeTree;

// src: PC_PDB_2019 0x141e0c380
void cleanupLoadedObjecthknpCompressedMeshShapeTree(void* p)
{
    static_cast<hknpCompressedMeshShapeTree*>(p)->~hknpCompressedMeshShapeTree();
}
}   // namespace ns_cleanupLoadedObjecthknpCompressedMeshShapeTree

// @f4 0x141e0c390
namespace ns_cleanupLoadedObjecthknpCompressedMeshShapeTreeDataRun {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpCompressedMeshShapeTreeDataRun() {
}
}   // namespace ns_cleanupLoadedObjecthknpCompressedMeshShapeTreeDataRun

// @f4 0x141e0c3a0
namespace ns_cleanupLoadedObjecthknpCompressedMeshShapeTreeDataRunData {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpCompressedMeshShapeTreeDataRunData() {
}
}   // namespace ns_cleanupLoadedObjecthknpCompressedMeshShapeTreeDataRunData

// @f4 0x141e0c3b0
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_InternalhknpCompressedMeshShapeInternals {
// src: PC_PDB_2019 0x141e0c3b0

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

extern "C" void hknpClosestPointFuncs_compoundVsShape_InternalhknpCompressedMeshShapeInternals(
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

void hknpClosestPointFuncs_getClosestPointsFlipped_InternalhknpCompressedMeshShapeInternals(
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

    hknpClosestPointFuncs_compoundVsShape_InternalhknpCompressedMeshShapeInternals(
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
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_InternalhknpCompressedMeshShapeInternals

// @f4 0x141e0c550
namespace ns_hkcdStaticMeshTree_ctor {
void hkcdStaticMeshTreeBase_ctor(void*);

void* hkcdStaticMeshTree_ctor(void* apArg1)
{
    hkcdStaticMeshTreeBase_ctor(apArg1);
    return apArg1;
}
}   // namespace ns_hkcdStaticMeshTree_ctor

// @f4 0x141e0c5c0
namespace ns_hknpCompressedMeshShapeTree_ctor {
void hkcdStaticMeshTreeBase_ctor(void*);

void* hknpCompressedMeshShapeTree_ctor(void* apArg1)
{
    hkcdStaticMeshTreeBase_ctor(apArg1);
    return apArg1;
}
}   // namespace ns_hknpCompressedMeshShapeTree_ctor

// @f4 0x141e0c610
namespace ns_hknpCompressedMeshShapeTree_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    char m_pad[0x58];
    hkMemoryAllocator* m_heap;

    static hkMemoryRouter& getInstance() {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    hkMemoryAllocator& heap() {
        return *m_heap;
    }
};

struct hknpCompressedMeshShapeTree {
    char m_pad[160];

    static void operator delete(void* p, unsigned __int64 nbytes);
};

// src: PC_PDB_2019 0x141e0c610
void hknpCompressedMeshShapeTree::operator delete(void* p, unsigned __int64 nbytes) {
    (void)nbytes;
    if (p) {
        hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hknpCompressedMeshShapeTree));
    }
}
}   // namespace ns_hknpCompressedMeshShapeTree_operator_delete

// @f4 0x141e0c650
namespace ns_hknpCompressedMeshShapeTree_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdStaticMeshTree_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkcdStaticMeshTree_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0xa0);
    }
    return self;
}
}   // namespace ns_hknpCompressedMeshShapeTree_scalar_deleting_dtor
